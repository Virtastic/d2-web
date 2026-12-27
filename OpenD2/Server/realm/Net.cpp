/*
 * d2realm's sockets: one poll() loop for every listener and connection, with bounded buffers,
 * a connection limit for the process and one for each address, and a deadline for a connection
 * that has not logged on.
 */
#include "Realm.h"
#include "Account.h"
#include "Admin.h"
#include "Restore.h"
#include "Store.h"

#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/random.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#include <algorithm>
#include <list>
#include <map>

namespace Realm {

namespace {

constexpr int64_t kRefusalMs = 60 * 1000;
constexpr size_t kMaxRefusals = 1000; /* past this, addresses are counted together */

struct Refusal {
    int64_t nSinceMs; /* when its line was last written */
    uint32_t nMore;   /* refusals since then */
};
std::map<std::pair<std::string, std::string>, Refusal> gaRefusals; /* by who and why */

/* The counts whose minute is over, or all of them: written, or forgotten when quiet. */
void WriteRefusals(int64_t nNow, bool bAll) {
    for (auto it = gaRefusals.begin(); it != gaRefusals.end();) {
        Refusal& tRefusal = it->second;
        if (!bAll && nNow - tRefusal.nSinceMs < kRefusalMs) {
            ++it;
        } else if (tRefusal.nMore) {
            Log("%s refused: %s, %u more since the last line", it->first.first.c_str(), it->first.second.c_str(),
                tRefusal.nMore);
            tRefusal = {nNow, 0};
            ++it;
        } else {
            it = gaRefusals.erase(it);
        }
    }
}

constexpr size_t kMaxFrame = 4096;       /* the client's largest is SID_AUTH_CHECK, under 700 */
constexpr size_t kMaxQueued = 64 * 1024; /* a reader that does not read is dropped */
/* Long enough to read the terms and make an account at the login screen. */
constexpr int64_t kLogonDeadlineMs = 10 * 60 * 1000;

volatile sig_atomic_t gbStop = 0;
std::list<Conn> gaConns;
uint32_t gnNextConn = 1;
const Config* gpConfig = nullptr;

void OnSignal(int) { gbStop = 1; }

int Listen(const std::string& sAddress, uint16_t nPort) {
    sockaddr_in tAddr = {};
    tAddr.sin_family = AF_INET;
    tAddr.sin_port = htons(nPort);
    if (inet_pton(AF_INET, sAddress.c_str(), &tAddr.sin_addr) != 1) {
        Log("not an IPv4 address: %s", sAddress.c_str());
        return -1;
    }
    int nFd = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0);
    int nOne = 1;
    setsockopt(nFd, SOL_SOCKET, SO_REUSEADDR, &nOne, sizeof(nOne));
    if (nFd < 0 || bind(nFd, (sockaddr*)&tAddr, sizeof(tAddr)) || listen(nFd, 128)) {
        Log("cannot listen on %s:%u: %s", sAddress.c_str(), nPort, strerror(errno));
        return -1;
    }
    return nFd;
}

/* Each service counts its own: a player holds a chat and a realm connection at once. */
int FromAddress(const std::string& sIp, Service eService) {
    const std::string sFrom = Guesser(sIp);
    int nSame = 0;
    for (const Conn& tConn : gaConns) {
        nSame += !tConn.bAwaitProxy && !tConn.bDead && tConn.eService == eService && Guesser(tConn.sIp) == sFrom;
    }
    return nSame;
}

/* Takes one connection that waits; false when none does. pAdded: it, unless it was refused. */
bool Accept(const Config& tConfig, int nListener, Service eService, Conn*& pAdded) {
    sockaddr_in tPeer = {};
    socklen_t nLen = sizeof(tPeer);
    pAdded = nullptr;
    int nFd = accept4(nListener, (sockaddr*)&tPeer, &nLen, SOCK_NONBLOCK | SOCK_CLOEXEC);
    if (nFd < 0) {
        return false;
    }
    char szIp[INET_ADDRSTRLEN] = "?";
    inet_ntop(AF_INET, &tPeer.sin_addr, szIp, sizeof(szIp));
    /* A trusted proxy's connections are many players': each is counted once it has said whose
       it is (ReadProxyLine). */
    bool bProxied = tConfig.aTrustedProxies.count(szIp) != 0;
    if (!bProxied && AddressBanned(szIp)) {
        LogRefused(szIp, "banned address");
        close(nFd);
        return true;
    }
    int nOpen = 0;
    for (const Conn& tOther : gaConns) {
        nOpen += !tOther.bDead;
    }
    if (nOpen >= tConfig.nMaxConnections || (!bProxied && FromAddress(szIp, eService) >= tConfig.nMaxPerIp)) {
        LogRefused(szIp, "too many connections");
        close(nFd);
        return true;
    }
    gaConns.emplace_back();
    Conn& tConn = gaConns.back();
    tConn.nFd = nFd;
    tConn.eService = eService;
    tConn.nId = gnNextConn++;
    tConn.sIp = szIp;
    tConn.bAwaitProxy = bProxied;
    tConn.nOpenedMs = tConn.nLastRxMs = NowMs();
    pAdded = &tConn;
    return true;
}

/* The PROXY protocol's version 1 line, which a trusted proxy sends before anything else:
   "PROXY TCP4|TCP6 source destination sourceport destinationport\r\n". The source is the
   player's address from here on. 1: read, nUsed set; 0: not all here; -1: not such a line;
   -2: the address is banned or has too many, already logged. */
int ReadProxyLine(Conn& tConn, size_t& nUsed) {
    constexpr size_t kMaxLine = 107;
    const std::string sHead((const char*)tConn.aIn.data(), std::min(tConn.aIn.size(), kMaxLine));
    size_t nEnd = sHead.find("\r\n");
    if (nEnd == std::string::npos) {
        return sHead.size() < kMaxLine && !sHead.compare(0, 6, std::string("PROXY ").substr(0, sHead.size())) ? 0 : -1;
    }
    char szFamily[5], szSource[46], szDestination[46];
    unsigned nSourcePort, nDestinationPort;
    if (sscanf(sHead.substr(0, nEnd).c_str(), "PROXY %4s %45s %45s %u %u", szFamily, szSource, szDestination,
            &nSourcePort, &nDestinationPort) != 5) {
        return -1;
    }
    int nFamily = !strcmp(szFamily, "TCP4") ? AF_INET : !strcmp(szFamily, "TCP6") ? AF_INET6 : 0;
    uint8_t aAddress[16];
    char szIp[INET6_ADDRSTRLEN];
    if (!nFamily || inet_pton(nFamily, szSource, aAddress) != 1 || !inet_ntop(nFamily, aAddress, szIp, sizeof(szIp))) {
        return -1;
    }
    const bool bBanned = AddressBanned(szIp);
    if (bBanned || FromAddress(szIp, tConn.eService) >= gpConfig->nMaxPerIp) {
        tConn.sIp = szIp;
        LogRefused(szIp, bBanned ? "banned address" : "too many connections");
        return -2;
    }
    tConn.sIp = szIp;
    tConn.bAwaitProxy = false;
    nUsed = nEnd + 2;
    return 1;
}

/* A connection that has sent a whole good frame is one to log; before that, nothing. */
void Announce(Conn& tConn) {
    if (!tConn.bAnnounced) {
        tConn.bAnnounced = true;
        Log("#%u %s connected to %s", tConn.nId, tConn.sIp.c_str(),
            tConn.eService == SERVICE_MCP ? "mcp" : "bncs");
    }
}

/* Hands every whole frame in aIn to its service; false closes the connection, as soon as
   what has arrived cannot be the start of a good frame. */
bool Consume(Conn& tConn) {
    size_t nAt = 0;
    if (tConn.bAwaitProxy) {
        int nRead = ReadProxyLine(tConn, nAt);
        if (nRead == -2) {
            tConn.bDead = true;
            return true;
        }
        if (nRead <= 0) {
            return nRead == 0;
        }
    }
    if (!tConn.bSelector && tConn.aIn.size() > nAt) {
        /* The protocol byte: 1 for the game's packets (BnSend.cpp LogonSequence,
           McpConnect.cpp ThreadHandler), 2 for a file download (BnDownload.cpp). */
        if (tConn.aIn[nAt] == 2 && tConn.eService == SERVICE_BNCS) {
            tConn.eService = SERVICE_FILE;
        } else if (tConn.aIn[nAt] != 1) {
            return false;
        }
        tConn.bSelector = true;
        nAt++;
    }
    for (;;) {
        const uint8_t* p = tConn.aIn.data() + nAt;
        size_t nLeft = tConn.aIn.size() - nAt;
        if (tConn.eService == SERVICE_BNCS) {
            /* FF id length-with-header (BnSend.cpp IncomingPacketHandlerLoop). */
            if (nLeft && p[0] != 0xff) {
                return false;
            }
            if (nLeft < 4) {
                break;
            }
            size_t nSize = p[2] | p[3] << 8;
            if (nSize < 4 || nSize > kMaxFrame) {
                return false;
            }
            if (nLeft < nSize) {
                break;
            }
            Announce(tConn);
            Reader tBody(p + 4, nSize - 4);
            if (!HandleBncs(tConn, p[1], tBody) || !tBody.Ok()) {
                return false;
            }
            nAt += nSize;
        } else if (tConn.eService == SERVICE_FILE) {
            /* length-with-itself, then the request: one for each connection. */
            if (nLeft < 2) {
                break;
            }
            size_t nSize = p[0] | p[1] << 8;
            if (nSize < 2 || nSize > 0x200 || tConn.bClosing) {
                return false;
            }
            if (nLeft < nSize) {
                break;
            }
            Announce(tConn);
            Reader tBody(p + 2, nSize - 2);
            if (!HandleFileRequest(tConn, tBody) || !tBody.Ok()) {
                return false;
            }
            tConn.bClosing = true;
            nAt += nSize;
        } else {
            /* length-with-itself, id, body (Fog D2QSSocket MCPSend). */
            if (nLeft < 2) {
                break;
            }
            size_t nSize = p[0] | p[1] << 8;
            if (nSize < 3 || nSize > kMaxFrame) {
                return false;
            }
            if (nLeft < nSize) {
                break;
            }
            Announce(tConn);
            Reader tBody(p + 3, nSize - 3);
            if (!HandleMcp(tConn, p[2], tBody) || !tBody.Ok()) {
                return false;
            }
            nAt += nSize;
        }
    }
    tConn.aIn.erase(tConn.aIn.begin(), tConn.aIn.begin() + nAt);
    return true;
}

void Receive(Conn& tConn) {
    uint8_t a[2048];
    ssize_t n = recv(tConn.nFd, a, sizeof(a), 0);
    if (n == 0 || (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR)) {
        tConn.bDead = true;
        return;
    }
    if (n < 0 || tConn.bClosing) {
        return;
    }
    tConn.nLastRxMs = NowMs();
    tConn.aIn.insert(tConn.aIn.end(), a, a + n);
    if (!Consume(tConn) || tConn.aIn.size() > 2 * kMaxFrame) {
        LogRefused(tConn.sIp, "bad or refused frame");
        tConn.bDead = true;
    }
}

void Flush(Conn& tConn) {
    while (!tConn.aOut.empty()) {
        ssize_t n = send(tConn.nFd, tConn.aOut.data(), tConn.aOut.size(), MSG_NOSIGNAL);
        if (n <= 0) {
            if (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR) {
                tConn.bDead = true;
            }
            return;
        }
        tConn.aOut.erase(tConn.aOut.begin(), tConn.aOut.begin() + n);
    }
    if (tConn.bClosing) {
        tConn.bDead = true;
    }
}

}  // namespace

int64_t NowMs() {
    timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (int64_t)t.tv_sec * 1000 + t.tv_nsec / 1000000;
}

void Log(const char* szFormat, ...) {
    va_list aArgs;
    va_start(aArgs, szFormat);
    flockfile(stdout);
    fputs("d2realm: ", stdout);
    vfprintf(stdout, szFormat, aArgs);
    fputc('\n', stdout);
    fflush(stdout);
    funlockfile(stdout);
    va_end(aArgs);
}

void LogRefused(const std::string& sWho, const std::string& sWhy) {
    std::pair<std::string, std::string> tKey(sWho, sWhy);
    if (!gaRefusals.count(tKey) && gaRefusals.size() >= kMaxRefusals) {
        tKey.first = "other addresses";
    }
    auto it = gaRefusals.find(tKey);
    if (it != gaRefusals.end()) {
        it->second.nMore++;
    } else {
        gaRefusals[tKey] = {NowMs(), 0};
        Log("%s refused: %s", tKey.first.c_str(), sWhy.c_str());
    }
}

void RandomBytes(void* p, size_t n) {
    uint8_t* pOut = (uint8_t*)p;
    while (n) {
        ssize_t nGot = getrandom(pOut, n, 0);
        if (nGot < 0) {
            if (errno == EINTR) {
                continue;
            }
            Log("no random source: %s", strerror(errno));
            abort();
        }
        pOut += nGot;
        n -= (size_t)nGot;
    }
}

void SendBncs(Conn& tConn, uint8_t nId, const Writer& tBody) {
    size_t nSize = tBody.a.size() + 4;
    if (nSize > 0xffff || tConn.aOut.size() + nSize > kMaxQueued) {
        tConn.bDead = true;
        return;
    }
    Writer tFrame;
    tFrame.U8(0xff).U8(nId).U16((uint32_t)nSize).Raw(tBody.a.data(), tBody.a.size());
    tConn.aOut.insert(tConn.aOut.end(), tFrame.a.begin(), tFrame.a.end());
}

void SendMcp(Conn& tConn, uint8_t nId, const Writer& tBody) {
    size_t nSize = tBody.a.size() + 3;
    if (nSize > 0xffff || tConn.aOut.size() + nSize > kMaxQueued) {
        tConn.bDead = true;
        return;
    }
    Writer tFrame;
    tFrame.U16((uint32_t)nSize).U8(nId).Raw(tBody.a.data(), tBody.a.size());
    tConn.aOut.insert(tConn.aOut.end(), tFrame.a.begin(), tFrame.a.end());
}

std::list<Conn>& Connections() { return gaConns; }

Conn* FindConn(uint32_t nId) {
    for (Conn& tConn : gaConns) {
        if (tConn.nId == nId && !tConn.bDead) {
            return &tConn;
        }
    }
    return nullptr;
}

const Config& Settings() { return *gpConfig; }

namespace {

struct Listener {
    uint16_t nPort;
    Service eService;
    int nFd;
};
std::vector<Listener> gaListeners;

}  // namespace

bool OpenServices(const Config& tConfig) {
    gpConfig = &tConfig;
    signal(SIGINT, OnSignal);
    signal(SIGTERM, OnSignal);
    signal(SIGPIPE, SIG_IGN);
    /* A restore cut short is finished before anything makes or reads a file. */
    if (!RestoreRecover(tConfig.sData) || !StoreOpen(tConfig.sData)) {
        return false;
    }
    gaListeners = {{tConfig.nBncsPort, SERVICE_BNCS, -1}, {tConfig.nMcpPort, SERVICE_MCP, -1}};
    for (Listener& tListener : gaListeners) {
        tListener.nFd = Listen(tConfig.sListen, tListener.nPort);
        if (tListener.nFd < 0) {
            return false;
        }
        Log("listening on %s:%u", tConfig.sListen.c_str(), tListener.nPort);
    }
    OpenAdmin(tConfig.sAdmin);
    return true;
}

bool PollServices(int nTimeoutMs) {
    std::vector<pollfd> aPoll;
    std::vector<Conn*> aOwner;
    for (Listener& tListener : gaListeners) {
        aPoll.push_back({tListener.nFd, POLLIN, 0});
        aOwner.push_back(nullptr);
    }
    for (Conn& tConn : gaConns) {
        bool bSend = !tConn.aOut.empty() && NowMs() >= tConn.nHoldUntilMs;
        aPoll.push_back({tConn.nFd, (short)(POLLIN | (bSend ? POLLOUT : 0)), 0});
        aOwner.push_back(&tConn);
    }
    if (poll(aPoll.data(), aPoll.size(), nTimeoutMs) < 0) {
        if (errno != EINTR) {
            Log("poll: %s", strerror(errno));
            return false;
        }
        return !gbStop;
    }
    for (size_t i = 0; i < aPoll.size(); i++) {
        if (!aOwner[i]) {
            /* Every one that waits, not one a pass: a pass is one tick of the game server, so
               one address opening connections faster than that left everybody else's in the
               backlog. What has already said whose it is is judged at once. */
            if (aPoll[i].revents & POLLIN) {
                Conn* pAdded;
                for (int n = 0; n < 1024 && Accept(*gpConfig, aPoll[i].fd, gaListeners[i].eService, pAdded); n++) {
                    if (pAdded && pAdded->bAwaitProxy) {
                        Receive(*pAdded);
                    }
                }
            }
        } else if (aPoll[i].revents & (POLLIN | POLLERR | POLLHUP)) {
            Receive(*aOwner[i]);
        }
    }
    PollAdmin(); /* before what it ended is closed below */
    int64_t nNow = NowMs();
    for (auto it = gaConns.begin(); it != gaConns.end();) {
        Conn& tConn = *it;
        if (!tConn.bDead && nNow >= tConn.nHoldUntilMs) {
            Flush(tConn);
        }
        /* A player sends nothing for as long as they sit at the character screen, in the lobby
           or in a game. So a logged on client is asked (SID_PING, which it answers from any
           screen), and its realm connection lives as long as that one does. */
        const int64_t nIdleMs = gpConfig->nIdleSeconds * INT64_C(1000);
        if (tConn.eService == SERVICE_BNCS && !tConn.bDead && !tConn.sAccount.empty() &&
            nNow - tConn.nPingMs >= nIdleMs / 3) {
            tConn.nPingMs = nNow;
            Writer tPing;
            tPing.U32((uint32_t)nNow);
            SendBncs(tConn, 0x25, tPing);
        }
        if (tConn.eService == SERVICE_MCP) {
            const Conn* pBncs = FindConn(tConn.nBncsConn);
            if (pBncs && !pBncs->bDead) {
                tConn.nLastRxMs = nNow;
            }
        }
        if ((tConn.sAccount.empty() && nNow - tConn.nOpenedMs > kLogonDeadlineMs) ||
            nNow - tConn.nLastRxMs > nIdleMs) {
            tConn.bDead = true;
        }
        if (tConn.bDead) {
            LeaveChat(tConn);
            if (tConn.bAnnounced) {
                Log("#%u %s closed", tConn.nId, tConn.sIp.c_str());
            }
            close(tConn.nFd);
            it = gaConns.erase(it);
        } else {
            ++it;
        }
    }
    WriteRefusals(nNow, false);
    return !gbStop;
}

void CloseServices() {
    WriteRefusals(NowMs(), true);
    CloseAdmin();
    for (Conn& tConn : gaConns) {
        close(tConn.nFd);
    }
    gaConns.clear();
    for (Listener& tListener : gaListeners) {
        close(tListener.nFd);
    }
    gaListeners.clear();
}

}  // namespace Realm
