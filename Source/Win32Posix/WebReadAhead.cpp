// Win32Posix in the browser: see WebReadAhead.h.
#if defined(__EMSCRIPTEN__)

#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <algorithm>
#include <new>

#include "Source/Win32Posix/Win32PosixHost.h"
#include "Source/Win32Posix/WebReadAhead.h"

namespace {

// The largest video read is about 300 KB a second: this is well over twenty seconds of it.
constexpr int kWindow = 8 * 1024 * 1024;
constexpr int kPiece = 256 * 1024;
constexpr int kKeepBehind = 1024 * 1024;  // for the demuxer's short steps back

}  // namespace

struct WebReadAhead {
    pthread_t tThread;
    pthread_mutex_t tLock;
    pthread_cond_t tChanged;
    void* hFile;
    int64_t nBase, nSize;
    // The window: [nStart, nStart + nHeld) of the video is in aData, from aData[0].
    int64_t nStart;
    int nHeld;
    int64_t nWanted;  // where the decoder reads
    uint32_t nSeek;   // counts the window's restarts: a piece read for an older one is dropped
    bool bEnd, bError, bQuit;
    uint8_t aData[kWindow];
    uint8_t aPiece[kPiece];
};

namespace {

void* Run(void* pArg) {
    WebReadAhead* p = (WebReadAhead*)pArg;
    pthread_mutex_lock(&p->tLock);
    while (!p->bQuit) {
        int64_t nDrop = p->nWanted - kKeepBehind - p->nStart;
        if (p->nHeld > kWindow - kPiece && nDrop > 0) {
            if (nDrop > p->nHeld) {
                nDrop = p->nHeld;
            }
            memmove(p->aData, p->aData + nDrop, (size_t)(p->nHeld - nDrop));
            p->nStart += nDrop;
            p->nHeld -= (int)nDrop;
        }
        if (p->bEnd || p->bError || p->nHeld > kWindow - kPiece) {
            pthread_cond_wait(&p->tChanged, &p->tLock);
            continue;
        }
        int64_t nAt = p->nStart + p->nHeld;
        int nPiece = kPiece;
        if (p->nSize > 0 && p->nSize - nAt < nPiece) {
            nPiece = (int)std::max<int64_t>(p->nSize - nAt, 0);
        }
        uint32_t nSeek = p->nSeek;
        pthread_mutex_unlock(&p->tLock);

        DWORD nRead = 0;
        bool bOk = true;
        if (nPiece) {
            int64_t nFile = p->nBase + nAt;
            LONG nHigh = (LONG)(nFile >> 32);
            SetLastError(0);
            DWORD nLow = SetFilePointer((HANDLE)p->hFile, (LONG)(uint32_t)nFile, &nHigh, 0 /* FILE_BEGIN */);
            bOk = !(nLow == 0xffffffffu && GetLastError() != 0) &&
                  ReadFile((HANDLE)p->hFile, p->aPiece, (DWORD)nPiece, &nRead, nullptr);
        }

        pthread_mutex_lock(&p->tLock);
        if (nSeek != p->nSeek) {
            continue;
        }
        if (!bOk) {
            p->bError = true;
        } else if (nRead == 0) {
            p->bEnd = true;
        } else {
            memcpy(p->aData + p->nHeld, p->aPiece, nRead);
            p->nHeld += (int)nRead;
        }
        pthread_cond_broadcast(&p->tChanged);
    }
    pthread_mutex_unlock(&p->tLock);
    return nullptr;
}

}  // namespace

WebReadAhead* WebReadAhead_Open(void* hFile, int64_t nBase, int64_t nSize) {
    WebReadAhead* p = new (std::nothrow) WebReadAhead();
    if (!p) {
        return nullptr;
    }
    p->hFile = hFile;
    p->nBase = nBase;
    p->nSize = nSize;
    pthread_mutex_init(&p->tLock, nullptr);
    pthread_cond_init(&p->tChanged, nullptr);
    if (pthread_create(&p->tThread, nullptr, Run, p) != 0) {
        delete p;
        return nullptr;
    }
    return p;
}

void WebReadAhead_Close(WebReadAhead* p) {
    if (!p) {
        return;
    }
    pthread_mutex_lock(&p->tLock);
    p->bQuit = true;
    pthread_cond_broadcast(&p->tChanged);
    pthread_mutex_unlock(&p->tLock);
    pthread_join(p->tThread, nullptr);
    pthread_cond_destroy(&p->tChanged);
    pthread_mutex_destroy(&p->tLock);
    delete p;
}

int WebReadAhead_Read(WebReadAhead* p, int64_t nAt, uint8_t* pOut, int nWanted) {
    pthread_mutex_lock(&p->tLock);
    p->nWanted = nAt;
    if (nAt < p->nStart || nAt > p->nStart + p->nHeld) {
        p->nStart = nAt;
        p->nHeld = 0;
        p->bEnd = false;
        p->nSeek++;
    }
    pthread_cond_broadcast(&p->tChanged);
    int nGot = 0;
    for (;;) {
        int64_t nHave = p->nStart + p->nHeld - nAt;
        if (nHave > 0) {
            nGot = (int)std::min<int64_t>(nHave, nWanted);
            memcpy(pOut, p->aData + (nAt - p->nStart), (size_t)nGot);
            break;
        }
        if (p->bError) {
            nGot = -1;
            break;
        }
        if (p->bEnd || (p->nSize > 0 && nAt >= p->nSize)) {
            break;
        }
        pthread_cond_wait(&p->tChanged, &p->tLock);
    }
    pthread_mutex_unlock(&p->tLock);
    return nGot;
}

#endif  // __EMSCRIPTEN__
