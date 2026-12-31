// Win32Posix: the browser's transport for SocketsBsd.cpp, which includes this inside namespace
// Win32PosixBsd in place of its BSD calls. A browser has no TCP: a connect is a WebSocket the
// page opens to Module.d2netUrl + the port, carrying the connection's bytes and nothing else to
// whatever the far end joins them to (web/bridge.mjs). The address is the bridge's to know: the
// one the game asks for is not used.
//
// The page's thread owns the WebSockets and never waits: what arrives goes into a ring per
// socket, and a counter it bumps wakes the game's threads. A game thread that opens or closes
// runs that on the page's thread and waits for it; a send it queues there and does not.
//
// Outgoing connections only: a browser cannot listen.

namespace {

constexpr int kWebSockets = 16;
constexpr int kFirstFd = 1024;
constexpr uint32_t kRingSize = 1u << 20;  // a power of two

enum : uint32_t { WEB_IDLE, WEB_CONNECTING, WEB_OPEN, WEB_CLOSED, WEB_FAILED };

// The page writes nState, nHead and the ring; the game reads them and writes nTail.
struct WebSocketSlot {
    bool bUsed;
    bool bNonBlocking;
    bool bErrorRead;  // the failed connect's SO_ERROR has been reported
    uint32_t nState;
    uint32_t nHead;
    uint32_t nTail;
    uint8_t* pRing;
    sockaddr_in tPeer;
};

std::mutex gWebLock;  // the slots' allocation and nTail; the page's thread never takes it
WebSocketSlot gaWebSockets[kWebSockets];
uint32_t gnWebEvents;  // bumped by the page on every change of any socket

constexpr int kGamePort = 4000;  // the game server's (D2Net/Src/Client.cpp)
constexpr uint32_t kArrivals = 256;
double gafArrival[kArrivals];  // when each of its last messages reached the page
uint32_t gnArrivals;

WebSocketSlot* WebSlot(int nFd) {
    const int nSlot = nFd - kFirstFd;
    return nSlot >= 0 && nSlot < kWebSockets && gaWebSockets[nSlot].bUsed ? &gaWebSockets[nSlot] : nullptr;
}

uint32_t Load(const uint32_t& nWord) {
    return __atomic_load_n(&nWord, __ATOMIC_SEQ_CST);
}

uint32_t Buffered(const WebSocketSlot& s) {
    return Load(s.nHead) - s.nTail;
}

// Waits for the page to report something after nSeen, at most nMs (< 0: for ever).
void WaitWebEvent(uint32_t nSeen, int64_t nMs) {
    emscripten_atomic_wait_u32(&gnWebEvents, nSeen, nMs < 0 ? -1 : nMs * 1000000);
}

uint8_t ReadyBits(const WebSocketSlot& s) {
    const uint32_t nState = Load(s.nState);
    uint8_t nBits = 0;
    if (Buffered(s) || nState == WEB_CLOSED) {
        nBits |= POLL_READ;
    }
    if (nState == WEB_OPEN) {
        nBits |= POLL_WRITE;
    }
    if (nState == WEB_FAILED) {
        nBits |= POLL_EXCEPT;
    }
    return nBits;
}

// What one Send gives the page's thread; the bytes follow.
struct PageSend {
    int nSlot;
    int nLen;
};

void SendOnPage(void* pArg) {
    PageSend* pSend = (PageSend*)pArg;
    EM_ASM({
        const ws = Module.d2net && Module.d2net[$0];
        // A copy: a WebSocket takes no view of shared memory.
        if (ws && ws.readyState === 1) ws.send(HEAPU8.slice($1, $1 + $2));
    }, pSend->nSlot, (double)(uintptr_t)(pSend + 1), pSend->nLen);
    free(pSend);
}

}  // namespace

uint32_t WebArrivalCount() {
    return Load(gnArrivals);
}

double WebArrivalAt(uint32_t nIndex) {
    return gafArrival[nIndex % kArrivals];
}

int Socket(int nAf, int nType, int nProtocol) {
    if (MapFamily(nAf) < 0) {
        return Fail(WSA_EAFNOSUPPORT);
    }
    if (nType != WIN_SOCK_STREAM) {
        return Fail(WSA_ESOCKTNOSUPPORT);
    }
    std::lock_guard<std::mutex> tLock(gWebLock);
    for (int i = 0; i < kWebSockets; i++) {
        WebSocketSlot& s = gaWebSockets[i];
        if (s.bUsed) {
            continue;
        }
        uint8_t* pRing = s.pRing ? s.pRing : (uint8_t*)malloc(kRingSize);
        if (!pRing) {
            return Fail(WSA_ENOBUFS);
        }
        s = WebSocketSlot();
        s.pRing = pRing;
        s.bUsed = true;
        return Succeed(kFirstFd + i);
    }
    return Fail(WSA_EMFILE);
}

int Close(int nFd) {
    WebSocketSlot* s = WebSlot(nFd);
    if (!s) {
        return Fail(WSA_ENOTSOCK);
    }
    MAIN_THREAD_EM_ASM({
        const ws = Module.d2net && Module.d2net[$0];
        if (!ws) return;
        delete Module.d2net[$0];
        ws.onopen = ws.onmessage = ws.onclose = ws.onerror = null;
        ws.close();
    }, nFd - kFirstFd);
    {
        std::lock_guard<std::mutex> tLock(gWebLock);
        __atomic_store_n(&s->nState, (uint32_t)WEB_CLOSED, __ATOMIC_SEQ_CST);
        s->bUsed = false;
    }
    // A closesocket ends another thread's wait on the socket, and the page reports nothing more of it.
    __atomic_fetch_add(&gnWebEvents, 1, __ATOMIC_SEQ_CST);
    emscripten_atomic_notify(&gnWebEvents, EMSCRIPTEN_NOTIFY_ALL_WAITERS);
    return Succeed(0);
}

int Connect(int nFd, const void* pWinAddr, int nLen) {
    WebSocketSlot* s = WebSlot(nFd);
    sockaddr_in tAddr;
    if (!s) {
        return Fail(WSA_ENOTSOCK);
    }
    if (!ToBsdAddr(pWinAddr, nLen, &tAddr)) {
        return -1;
    }
    if (Load(s->nState) != WEB_IDLE) {
        return Fail(WSA_EISCONN);
    }
    s->tPeer = tAddr;
    __atomic_store_n(&s->nState, (uint32_t)WEB_CONNECTING, __ATOMIC_SEQ_CST);
    MAIN_THREAD_EM_ASM({
        const slot = $0;
        const port = $1;
        const state = $2 / 4;
        const head = $3 / 4;
        const tail = $4 / 4;
        const ring = $5;
        const size = $6;
        const events = $7 / 4;
        const times = $8 / 8;
        const count = $9 / 4;
        const slots = $10;
        const wake = () => {
            Atomics.add(HEAP32, events, 1);
            Atomics.notify(HEAP32, events);
        };
        const finish = (value) => {
            Atomics.store(HEAP32, state, value);
            wake();
        };
        let ws;
        try {
            ws = new WebSocket(Module.d2netUrl + port);
        } catch (error) {
            err('net: ' + error.message);
            finish(4);
            return;
        }
        ws.binaryType = 'arraybuffer';
        let opened = false;
        ws.onopen = () => {
            opened = true;
            finish(2);
        };
        ws.onmessage = (event) => {
            const data = new Uint8Array(event.data);
            const at = Atomics.load(HEAP32, head) >>> 0;
            const used = (at - (Atomics.load(HEAP32, tail) >>> 0)) >>> 0;
            if (data.length > size - used) {
                err('net: receive ring full, closing');
                ws.onmessage = null;
                ws.close();
                return;
            }
            const offset = at % size;
            const first = Math.min(data.length, size - offset);
            HEAPU8.set(data.subarray(0, first), ring + offset);
            HEAPU8.set(data.subarray(first), ring);
            Atomics.store(HEAP32, head, (at + data.length) | 0);
            if (slots) {
                const n = Atomics.load(HEAP32, count) >>> 0;
                HEAPF64[times + n % slots] = performance.timeOrigin + performance.now();
                Atomics.store(HEAP32, count, (n + 1) | 0);
            }
            wake();
        };
        ws.onclose = () => finish(opened ? 3 : 4);
        (Module.d2net ||= {})[slot] = ws;
    }, nFd - kFirstFd, (int)ntohs(tAddr.sin_port), (double)(uintptr_t)&s->nState, (double)(uintptr_t)&s->nHead,
        (double)(uintptr_t)&s->nTail, (double)(uintptr_t)s->pRing, kRingSize, (double)(uintptr_t)&gnWebEvents,
        (double)(uintptr_t)gafArrival, (double)(uintptr_t)&gnArrivals, ntohs(tAddr.sin_port) == kGamePort ? kArrivals : 0);
    if (s->bNonBlocking) {
        return Fail(WSA_EWOULDBLOCK);
    }
    for (;;) {
        const uint32_t nSeen = Load(gnWebEvents);
        const uint32_t nState = Load(s->nState);
        if (nState != WEB_CONNECTING) {
            return nState == WEB_FAILED ? Fail(WSA_ECONNREFUSED) : Succeed(0);
        }
        WaitWebEvent(nSeen, -1);
    }
}

int Bind(int, const void*, int) {
    return Fail(WSA_EOPNOTSUPP);
}

int Listen(int, int) {
    return Fail(WSA_EOPNOTSUPP);
}

int Accept(int, void*, int*) {
    return Fail(WSA_EOPNOTSUPP);
}

int Send(int nFd, const char* pBuf, int nLen, int nFlags) {
    (void)nFlags;
    WebSocketSlot* s = WebSlot(nFd);
    if (!s) {
        return Fail(WSA_ENOTSOCK);
    }
    if (nLen < 0) {
        return Fail(WSA_EFAULT);
    }
    const uint32_t nState = Load(s->nState);
    if (nState != WEB_OPEN) {
        return Fail(nState == WEB_CONNECTING ? WSA_ENOTCONN : WSA_ECONNRESET);
    }
    // The page's thread sends it in its own time, so a frame it is busy with costs the game nothing.
    // Its queue keeps the order: of one send and the next, and of the sends and a Close after them.
    PageSend* pSend = (PageSend*)malloc(sizeof(PageSend) + nLen);
    if (!pSend) {
        return Fail(WSA_ENOBUFS);
    }
    *pSend = {nFd - kFirstFd, nLen};
    memcpy(pSend + 1, pBuf, nLen);
    if (emscripten_is_main_runtime_thread()) {
        SendOnPage(pSend);
    } else if (!emscripten_proxy_async(emscripten_proxy_get_system_queue(), emscripten_main_runtime_thread_id(), SendOnPage, pSend)) {
        free(pSend);
        return Fail(WSA_ENOBUFS);
    }
    return Succeed(nLen);
}

int RecvFrom(int nFd, char* pBuf, int nLen, int nFlags, void* pWinAddr, int* pnAddrLen) {
    WebSocketSlot* s = WebSlot(nFd);
    if (!s) {
        return Fail(WSA_ENOTSOCK);
    }
    if (nLen < 0 || (pWinAddr && (!pnAddrLen || *pnAddrLen < WIN_SOCKADDR_IN_SIZE))) {
        return Fail(WSA_EFAULT);
    }
    for (;;) {
        const uint32_t nSeen = Load(gnWebEvents);
        const uint32_t nState = Load(s->nState);
        {
            std::lock_guard<std::mutex> tLock(gWebLock);
            const uint32_t nHave = Buffered(*s);
            if (nHave) {
                const uint32_t nCopy = nHave < (uint32_t)nLen ? nHave : (uint32_t)nLen;
                const uint32_t nOffset = s->nTail % kRingSize;
                const uint32_t nFirst = nCopy < kRingSize - nOffset ? nCopy : kRingSize - nOffset;
                memcpy(pBuf, s->pRing + nOffset, nFirst);
                memcpy(pBuf + nFirst, s->pRing, nCopy - nFirst);
                if (!(nFlags & WIN_MSG_PEEK)) {
                    __atomic_store_n(&s->nTail, s->nTail + nCopy, __ATOMIC_SEQ_CST);
                }
                sockaddr_storage tFrom = {};
                memcpy(&tFrom, &s->tPeer, sizeof(s->tPeer));
                FromBsdAddr(tFrom, pWinAddr, pnAddrLen);
                return Succeed((int)nCopy);
            }
        }
        if (nState == WEB_CLOSED) {
            return Succeed(0);
        }
        if (nState == WEB_IDLE || nState == WEB_FAILED) {
            return Fail(WSA_ENOTCONN);
        }
        if (s->bNonBlocking) {
            return Fail(WSA_EWOULDBLOCK);
        }
        WaitWebEvent(nSeen, -1);
    }
}

int Recv(int nFd, char* pBuf, int nLen, int nFlags) {
    return RecvFrom(nFd, pBuf, nLen, nFlags, nullptr, nullptr);
}

int SendTo(int nFd, const char* pBuf, int nLen, int nFlags, const void*, int) {
    return Send(nFd, pBuf, nLen, nFlags);
}

int Shutdown(int nFd, int) {
    return WebSlot(nFd) ? Succeed(0) : Fail(WSA_ENOTSOCK);
}

// The options are a TCP stack's, which the browser keeps to itself: taken and dropped.
int SetSockOpt(int nFd, int, int, const char*, int) {
    return WebSlot(nFd) ? Succeed(0) : Fail(WSA_ENOTSOCK);
}

int GetSockOpt(int nFd, int nLevel, int nOptName, char* pOptVal, int* pnOptLen) {
    WebSocketSlot* s = WebSlot(nFd);
    if (!s) {
        return Fail(WSA_ENOTSOCK);
    }
    if (!pOptVal || !pnOptLen || *pnOptLen < (int)sizeof(int)) {
        return Fail(WSA_EFAULT);
    }
    int nValue = 0;
    if (nLevel == WIN_SOL_SOCKET && nOptName == WIN_SO_ERROR) {
        if (Load(s->nState) == WEB_FAILED && !s->bErrorRead) {
            s->bErrorRead = true;
            nValue = WSA_ECONNREFUSED;
        }
    } else if (nLevel == WIN_SOL_SOCKET && nOptName == WIN_SO_TYPE) {
        nValue = WIN_SOCK_STREAM;
    } else {
        return Fail(WSA_ENOPROTOOPT);
    }
    memcpy(pOptVal, &nValue, sizeof(nValue));
    *pnOptLen = sizeof(nValue);
    return Succeed(0);
}

int IoctlSocket(int nFd, uint32_t nCmd, uint32_t* pArg) {
    WebSocketSlot* s = WebSlot(nFd);
    if (!s) {
        return Fail(WSA_ENOTSOCK);
    }
    if (!pArg) {
        return Fail(WSA_EFAULT);
    }
    if (nCmd == WIN_FIONBIO) {
        s->bNonBlocking = *pArg != 0;
        return Succeed(0);
    }
    if (nCmd == WIN_FIONREAD) {
        *pArg = Buffered(*s);
        return Succeed(0);
    }
    return Fail(WSA_EINVAL);
}

int GetSockName(int nFd, void* pWinAddr, int* pnLen) {
    if (!WebSlot(nFd)) {
        return Fail(WSA_ENOTSOCK);
    }
    if (!pWinAddr || !pnLen) {
        return Fail(WSA_EFAULT);
    }
    sockaddr_storage tAddr = {};
    tAddr.ss_family = AF_INET;
    return FromBsdAddr(tAddr, pWinAddr, pnLen) ? Succeed(0) : -1;
}

int GetPeerName(int nFd, void* pWinAddr, int* pnLen) {
    WebSocketSlot* s = WebSlot(nFd);
    if (!s) {
        return Fail(WSA_ENOTSOCK);
    }
    if (!pWinAddr || !pnLen) {
        return Fail(WSA_EFAULT);
    }
    sockaddr_storage tAddr = {};
    memcpy(&tAddr, &s->tPeer, sizeof(s->tPeer));
    tAddr.ss_family = AF_INET;
    return FromBsdAddr(tAddr, pWinAddr, pnLen) ? Succeed(0) : -1;
}

int Select(PollEntry* pEntries, int nCount, int nTimeoutMs) {
    if (nCount <= 0) {
        return Fail(WSA_EINVAL);
    }
    const int64_t nDeadline = nTimeoutMs < 0 ? -1 : NowMs() + nTimeoutMs;
    for (;;) {
        const uint32_t nSeen = Load(gnWebEvents);
        int nReady = 0;
        for (int i = 0; i < nCount; i++) {
            const WebSocketSlot* s = WebSlot(pEntries[i].nFd);
            if (!s) {
                return Fail(WSA_ENOTSOCK);
            }
            pEntries[i].nReady = ReadyBits(*s) & pEntries[i].nWant;
            for (uint8_t nBits = pEntries[i].nReady; nBits; nBits &= nBits - 1) {
                nReady++;
            }
        }
        const int64_t nLeft = nDeadline < 0 ? -1 : nDeadline - NowMs();
        if (nReady || (nDeadline >= 0 && nLeft <= 0)) {
            return Succeed(nReady);
        }
        WaitWebEvent(nSeen, nLeft);
    }
}
