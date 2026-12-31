#include "Source/Fog/Src/QServer/QServer98.h"
#include "Source/Fog/Fog.h"
#include "Source/Fog/Src/ErrorManager.h"
#include "Source/Fog/Src/LogManager.h"
#include "Source/Fog/Src/QServer/QServer.h"
#include "Source/Fog/Src/QServer/QServerNT.h"
#include "Source/Fog/Src/Safesock.h"
#include "Source/D2Headers/d2_platform.h"

// Forward declarations (used only by pointer here)
struct QServer;

namespace Fog::Src::QServer::QServer98 {

void __fastcall CloseAllConnections(D2QServerStrc * pQServer) {
    EnterCriticalSection(&pQServer->csClientLifecycle);
    pQServer->aAcceptThreadStopFlags[0] = 1;
    LeaveCriticalSection(&pQServer->csClientLifecycle);
    // The original game waits 2000 ms and Shutdown then frees the server and its clients whether the thread
    // has gone or not; a thread still in its loop reads them after the free. sServerThread now
    // sees the stop flag on every pass, so the wait ends within one select timeout.
    WaitForSingleObject(pQServer->aAcceptThreadHandles[0], INFINITE);
}

BOOL __fastcall SendToClientOnline(D2QServerStrc * pQServer, D2QServerClientConnectionStrc * pQServerClient, char * pBytes, int nSize) {
    SOCKET socket = pQServerClient->socket;
    int nBytesSent = send(socket, pBytes, nSize, 0);
    if (nBytesSent == -1) {
      WSAGetLastError();
      return 0;
    }

    return 1;
}

// Accepts a client: AddClient, then the accepted hook.
static inline void __fastcall AllocConnectionStruct(int nSocket, in_addr nIpAddress, D2QServerStrc * pQServerStrc) {
    D2QServerClientContainerStrc* pClientContainer = QSrvAddClient(pQServerStrc, nSocket, nIpAddress);
    if (pQServerStrc->pfnOnClientAcceptedHook) {
      pQServerStrc->pfnOnClientAcceptedHook(pQServerStrc, pClientContainer->client.nClientToken, ".\\Src\\QServer\\QServer98.cpp", 0x91);
    }
}

// The clients one select serves: a set holds 64 sockets and the listener is one of them. The
// original game takes 64, which leaves no room for the listener, so from 64 clients on nobody
// else is accepted. Above this many the clients are served in turns.
static constexpr int kClientsPerSelect = 63;

DWORD __stdcall sServerThread(D2QServerStrc * pQServer) {
    D2QServerClientConnectionStrc* aScannedClients[kClientsPerSelect];
    SOCKET aScannedSockets[kClientsPerSelect];
    fd_set sReadSet;
    fd_set sExceptSet;
    timeval tvTimeout;
    int nAddrLen;
    struct {
        sockaddr_in sClientAddr;
        char szErrBuf[100];
    } sBuffers;
    int nBucket = 0;
    int nSkip = 0;
    for (;;) {
      int nCount = 0;
      SweepExpiredHackEntries(pQServer);
      EnterCriticalSection(&pQServer->csClientLifecycle);
      sReadSet.fd_count = 0;
      sExceptSet.fd_count = 0;
      // The turn starts after the nSkip clients of bucket nBucket the last one ended with. The
      // original game loses that place from one pass to the next and can put a client in a turn
      // twice; the second read of it finds nothing and drops it.
      D2QServerClientConnectionStrc* pClient = pQServer->pQServerClientList[nBucket];
      for (int i = 0; i < nSkip && pClient; ++i) {
        pClient = pClient->pNextByToken;
      }
      for (int i = 0; i < kClientsPerSelect; ++i) {
        if (i >= pQServer->nConnectedClients) {
          break;
        }
        while (!pClient) {
          nSkip = 0;
          if (++nBucket == pQServer->nClientBucketCountForScan) {
            nBucket = 0;
          }
          pClient = pQServer->pQServerClientList[nBucket];
        }
        CRITICAL_SECTION* pClientLock = &pClient->clientLock;
        EnterCriticalSection(pClientLock);
        if (pClient->socket != INVALID_SOCKET) {
          IncrementClientRefCount(pQServer, pClient);
          aScannedClients[nCount] = pClient;
          aScannedSockets[nCount++] = pClient->socket;
          if (sReadSet.fd_count < 64) {
            sReadSet.fd_array[sReadSet.fd_count++] = pClient->socket;
          }
          if (sExceptSet.fd_count < 64) {
            sExceptSet.fd_array[sExceptSet.fd_count++] = pClient->socket;
          }
        }
        ++nSkip;
        pClient = pClient->pNextByToken;
        LeaveCriticalSection(pClientLock);
      }
      tvTimeout.tv_sec = 0;
      // In turns, a wait on one turn's quiet sockets delays the next turn's packets: wait 2 ms.
      tvTimeout.tv_usec = pQServer->nConnectedClients > kClientsPerSelect ? 2000 : 100000;
      LeaveCriticalSection(&pQServer->csClientLifecycle);
      if (pQServer->aListenSockets[0] != INVALID_SOCKET) {
        if (sReadSet.fd_count < 64) {
          sReadSet.fd_array[sReadSet.fd_count++] = pQServer->aListenSockets[0];
        }
        if (sExceptSet.fd_count < 64) {
          sExceptSet.fd_array[sExceptSet.fd_count++] = pQServer->aListenSockets[0];
        }
      }
      int nSelected = select(64, &sReadSet, nullptr, &sExceptSet, &tvTimeout);
      // The original game holds every scanned client's lock over the select, so the game thread closing
      // one waits the select out, up to 100 ms, and every game with it. No lock is held here: a record
      // lives by the reference taken above, and its socket may have been closed meanwhile, which fails
      // this select (the next pass leaves it out) or is seen when it is served.
      // The references are dropped after the sockets are served, not here (the original game reads
      // the records after letting them go: a connection the game had closed meanwhile was freed
      // under the loop).
      // The original game reads the stop flag only after a select that found nothing, so a socket that stays
      // ready (or a select that keeps failing) keeps the thread past CloseAllConnections' wait.
      // The flag is read on every pass.
      EnterCriticalSection(&pQServer->csClientLifecycle);
      int bStop = pQServer->aAcceptThreadStopFlags[0];
      pQServer->aAcceptThreadStopFlags[0] = 0;
      LeaveCriticalSection(&pQServer->csClientLifecycle);
      if (bStop) {
        for (int j = 0; j < nCount; ++j) {
          RemoveClientAndClearLog(pQServer, aScannedClients[j]);
        }
        OutputDebugStringA("Server thread close #1\n");
        ErrorManager::UnregisterThread(0);
        ExitThread(0);
      }
      const int nServe = (!nSelected || nSelected == -1) ? -1 : nCount;
      for (int j = -1; j < nServe; ++j) {
        // The number the select was asked about. A client's record keeps it until the connection is
        // closed (under csClientLifecycle) and then holds none, so a record that still has it is the
        // one the select saw, even if another connection has taken the number of a closed one.
        SOCKET hSocket = j == -1 ? pQServer->aListenSockets[0] : aScannedSockets[j];
        // An urgent byte is no part of the protocol, and unread it keeps the socket in
        // the except set, so the select never waits again. The original game skips the socket; its
        // connection is dropped here.
        if (__WSAFDIsSet(hSocket, &sExceptSet)) {
          if (j >= 0) {
            EnterCriticalSection(&pQServer->csClientLifecycle);
            pClient = aScannedClients[j];
            if (pClient->socket == hSocket) {
              QSrvCloseRemoteConnection(pQServer, pClient->nClientToken, ".\\Src\\QServer\\QServer98.cpp", 0x192);
            }
            LeaveCriticalSection(&pQServer->csClientLifecycle);
          }
          continue;
        }
        if (!__WSAFDIsSet(hSocket, &sReadSet)) {
          continue;
        }
        if (j == -1) {
          nAddrLen = sizeof(sBuffers.sClientAddr);
          memset(&sBuffers.sClientAddr, 0, sizeof(sBuffers.sClientAddr));
          uint32_t nRetries = 0;
          BOOL bDone = 0;
          while (!bDone) {
            _Wrappers::WSASetLastError(0);
            EnterCriticalSection(&pQServer->csClientLifecycle);
            SOCKET hAccepted = _Wrappers::accept(hSocket, (sockaddr*)&sBuffers.sClientAddr, &nAddrLen);
            if (hAccepted == INVALID_SOCKET) {
              int nError = WSAGetLastError();
              if (nError != 10035) { // WSAEWOULDBLOCK
                sprintf(sBuffers.szErrBuf, "Accept failed.  Error %d", nError);
                OutputDebugStringA("Server thread close #2\n");
                LeaveCriticalSection(&pQServer->csClientLifecycle);
                ExitThread(0);
              }
              if (++nRetries > 100) {
                LeaveCriticalSection(&pQServer->csClientLifecycle);
                break;
              }
              LeaveCriticalSection(&pQServer->csClientLifecycle);
              continue;
            }
            if (HacklCheckAndResetHacklistEntry(pQServer, sBuffers.sClientAddr.sin_addr)) {
              Safesock::CloseSocket(hAccepted);
            } else if (IsPerIpLimitReached(pQServer, (in_addr*)&sBuffers.sClientAddr.sin_addr)) {
              QSBanByAddr(pQServer, (in_addr*)&sBuffers.sClientAddr.sin_addr, ".\\Src\\QServer\\QServer98.cpp", 0x138);
              Safesock::CloseSocket(hAccepted);
            } else if (!CheckIpConnectionRate(pQServer, (in_addr*)&sBuffers.sClientAddr.sin_addr)) {
              LogManager::TraceToModuleLog("HACK", "[HACKLIST] sServerThread(spamming server with reconnects)");
              BanIpAddress(pQServer, ".\\Src\\QServer\\QServer98.cpp", sBuffers.sClientAddr.sin_addr, 0x142);
              Safesock::CloseSocket(hAccepted);
            } else {
              AllocConnectionStruct(hAccepted, sBuffers.sClientAddr.sin_addr, pQServer);
            }
            LeaveCriticalSection(&pQServer->csClientLifecycle);
            bDone = 1;
          }
        } else {
          EnterCriticalSection(&pQServer->csClientLifecycle);
          pClient = aScannedClients[j];
          if (pClient->socket == hSocket) {
            EnterCriticalSection(&pClient->clientLock);
            int nReceived = 0;
            if (pClient->nBytesRead <= sizeof(pClient->aRecvBuffer)) {
              nReceived = recv(hSocket, pClient->aRecvBuffer + pClient->nBytesRead, sizeof(pClient->aRecvBuffer) - pClient->nBytesRead, 0);
            }
            LeaveCriticalSection(&pClient->clientLock);
            if (nReceived != -1) {
              if (nReceived) {
                EnterCriticalSection(&pClient->clientLock);
                pClient->nBytesRead += nReceived;
                LeaveCriticalSection(&pClient->clientLock);
                QSrvProcessMsg(pQServer, pClient);
                SetEvent(pQServer->hEmptyEvent);
              } else {
                QSrvCloseRemoteConnection(pQServer, pClient->nClientToken, ".\\Src\\QServer\\QServer98.cpp", 0x192);
              }
            } else {
              QSrvCloseRemoteConnection(pQServer, pClient->nClientToken, ".\\Src\\QServer\\QServer98.cpp", 0x192);
            }
          }
          LeaveCriticalSection(&pQServer->csClientLifecycle);
        }
      }
      for (int j = 0; j < nCount; ++j) {
        RemoveClientAndClearLog(pQServer, aScannedClients[j]);
      }
    }
}

// The thread's start routine by its own type, not sServerThread cast to it.
static DWORD __stdcall sServerThreadStart(LPVOID pQServer) {
    return sServerThread(static_cast<D2QServerStrc *>(pQServer));
}

BOOL __fastcall CreateSocketOnline(D2QServerStrc * pQServer, u_short nPort) {
    sockaddr bindAddr;
    pQServer->nPerIpConnectionLimit = 1;
    SOCKET s = socket(2, 1, 0);
    if (s == -1) {
      return 0;
    }

    pQServer->aListenSockets[0] = s;
    int optTcpNoDelay = 1;
    setsockopt(s, 6, 1, (char*)&optTcpNoDelay, 4);
    int optKeepAlive = 1;
    setsockopt(s, 0xffff, 8, (char*)&optKeepAlive, 4);
    int optReuseAddr = 1;
    setsockopt(pQServer->aListenSockets[0], 0xffff, 4, (char*)&optReuseAddr, 4);
    u_long ulNonBlocking = 1;
    ioctlsocket(s, -0x7ffb9982, &ulNonBlocking);
    memset(&bindAddr, 0, sizeof(bindAddr));
    bindAddr.sa_family = 2;
    *(u_short*)bindAddr.sa_data = ntohs(nPort);
#if D2_TARGET_SERVER
    *(uint32_t*)(bindAddr.sa_data + 2) = Fog::Src::GetServerBindAddress();
#endif
    pQServer->aListenPorts[0] = nPort;
    if (_Wrappers::bind(pQServer->aListenSockets[0], &bindAddr, 0x10) == -1) {
      Safesock::CloseSocket(s);
      return 0;
    }

    if (_Wrappers::listen(s, 0x19) == -1) {
      Safesock::CloseSocket(s);
    }

    pQServer->hEmptyEvent = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    HANDLE hThread = CreateThread(nullptr, 0, sServerThreadStart, pQServer, 0, (LPDWORD)pQServer->aAcceptThreadIds);
    pQServer->aAcceptThreadHandles[0] = hThread;
    ErrorManager::RegisterThread(pQServer->aAcceptThreadIds[0], hThread);
    return 1;
}

} // namespace Fog::Src::QServer::QServer98