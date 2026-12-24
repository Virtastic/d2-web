#include "Source/Fog/Src/QServer/QServer.h"
#include "Source/Fog/Memory.h"
#include "Source/Fog/Src/ErrorManager.h"
#include "Source/Fog/Src/LogManager.h"
#include "Source/Fog/Src/QServer/QServer98.h"
#include "Source/Fog/Src/QServer/QServerNT.h"
#include "Source/Fog/Src/Safesock.h"
#include "Source/Fog/Fog.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/Fog/FogRoot.h"
#include "Source/Fog/QServer.h"

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_AT
#define D2_NEW_AT(T, szFile, nLine) ((T*)D2_ALLOC_AT(sizeof(T), (szFile), (nLine)))
#endif

#ifndef D2_DEFINED_FN_fpD2QServerLineHook
#define D2_DEFINED_FN_fpD2QServerLineHook
typedef void (__fastcall *fpD2QServerLineHook)(uint32_t nIpAddress, char * szFile, int nLine);
#endif
#ifndef D2_DEFINED_FN_fpD2QServerPacketClassifier
#define D2_DEFINED_FN_fpD2QServerPacketClassifier
typedef int32_t (__fastcall *fpD2QServerPacketClassifier)(uint8_t * pbPacket, size_t nSize, uint32_t * pnPacketSize, int * pnUnknown, int * pnPacketClass, int * pnTimeoutMs, uint32_t dwClientToken, uint32_t dwServerToken, uint32_t dwClientIpAddress);
#endif
#ifndef D2_DEFINED_FN_fpD2QServerSourceLineHook
#define D2_DEFINED_FN_fpD2QServerSourceLineHook
typedef int32_t (__fastcall *fpD2QServerSourceLineHook)(D2QServerStrc * pQServer, uint32_t nClientId, char * pszSourceFile, int nLine);
#endif
#ifndef D2_DEFINED_FN_fpD2QServerSinglePlayerSendHook
#define D2_DEFINED_FN_fpD2QServerSinglePlayerSendHook
typedef int32_t (__fastcall *fpD2QServerSinglePlayerSendHook)(D2QServerStrc * pQServer, char * pBytes, uint32_t nSize);
#endif

static int TokenHashMapBucketSize = 0x10;
static uint32_t nTokenBucketMask = 0xf;
static uint32_t gnQServerIpConnCountModulo = 0x11;
static uint32_t gnQServerHacklistBucketCount = 0x1;
static uint32_t gbQServerUseDedicatedIoWorkers = 0;
static unsigned int gdwHacklistLastLogTime = {};

namespace Fog::Src {

void __stdcall Unknown1(D2QServerStrc * pQServer, uint32_t dwUnused) {

}

void __stdcall Unknown2(uint32_t dwUnused) {

}

BOOL __stdcall ClearModePacketQueues(D2QServerStrc * pQServer) {
    for (int nMode = 0; nMode < pQServer->nModeCount; nMode++) {
      EnterCriticalSection(&pQServer->csClientLifecycle);
      D2QServerModePacketNodeStrc* pNode = pQServer->ppModePacketQueueHeads[nMode];
      pQServer->ppModePacketQueueHeads[nMode] = 0;
      pQServer->ppModePacketQueueTails[nMode] = 0;
      LeaveCriticalSection(&pQServer->csClientLifecycle);
      while (pNode) {
        D2QServerModePacketNodeStrc* pMemoryToFree = pNode;
        pNode = pNode->pNext;
        D2_FREE_AT(pMemoryToFree, ".\\Src\\QServer\\QServer.cpp", 0x1b9);
      }
    }

    return true;
}

int __stdcall GetConnectedClients(D2QServerStrc * pQServer) {
    if (!pQServer) {
      return 0;
    }

    return pQServer->nConnectedClients;
}

uint32_t __stdcall IsSingleplayer(D2QServerStrc * pQServer) {
    if (!pQServer) {
      return 0;
    }
    if (!(pQServer->neD2GSConnectionType == CONNECTIONTYPE_SINGLEPLAYER || pQServer->neD2GSConnectionType == CONNECTIONTYPE_SINGLEPLAYERUNCAPPED)) {
      return 0;
    }

    return 1;
}

void __stdcall SetPerIpConnectionLimit(D2QServerStrc * pQServer, int nPerIpConnectionLimit) {
    if (!pQServer) {
      return;
    }
    if ((uint32_t)nPerIpConnectionLimit <= 0) {
      nPerIpConnectionLimit = 1;
    }

    EnterCriticalSection(&pQServer->csClientLifecycle);
    pQServer->nPerIpConnectionLimit = nPerIpConnectionLimit;
    LeaveCriticalSection(&pQServer->csClientLifecycle);
}

D2QServerClientConnectionStrc * __fastcall FindClientByClientId(D2QServerStrc * pQServer, int nClientId) {
    D2QServerClientConnectionStrc* pClientConn;
    if (!pQServer) {
      return nullptr;
    }

    uint32_t nBucketIndex = pQServer->nClientHashMask & nClientId;
    EnterCriticalSection(pQServer->pClientBucketLocks + nBucketIndex);
    for (pClientConn = pQServer->pQServerClientList[nBucketIndex]; pClientConn && pClientConn->nClientToken != nClientId; pClientConn = pClientConn->pNextByToken) {}

    LeaveCriticalSection(pQServer->pClientBucketLocks + nBucketIndex);
    return pClientConn;
}

D2QServerClientConnectionStrc * __fastcall FindClientBySocket(D2QServerStrc * pQServer, SOCKET Socket) {
    D2QServerClientConnectionStrc* pResult;
    D2QServerClientConnectionStrc* pClientConn = nullptr;
    for (uint32_t nBucketIndex = 0; nBucketIndex < (uint32_t)pQServer->nClientBucketCount; nBucketIndex++) {
      EnterCriticalSection(&pQServer->pClientBucketLocks[nBucketIndex]);
      for (pClientConn = pQServer->pQServerClientList[nBucketIndex]; pClientConn; pClientConn = pClientConn->pNextByToken) {
        if (pClientConn->socket == Socket) {
          LeaveCriticalSection(&pQServer->pClientBucketLocks[nBucketIndex]);
          pResult = pClientConn;
          goto done;
        }
      }

      LeaveCriticalSection(&pQServer->pClientBucketLocks[nBucketIndex]);
    }

    pResult = pClientConn;
done:
    return pResult;
}

void __fastcall IncrementClientRefCount(D2QServerStrc * pQServer, D2QServerClientConnectionStrc * pQServerClient) {
    InterlockedIncrement((LONG*)&pQServerClient->nRefCount);
}

static void __stdcall ClientPacketFreeAllPackets(D2QServerClientConnectionStrc * pQServerClient) {
    if (pQServerClient->pNextByToken) {
      Log("QSRV", "  ptClient->ptNextClient =  %08X", pQServerClient->pNextByToken);
    }

    D2QServerClientPacketStrc* pPacket = pQServerClient->pSendQueueHead;
    while (pPacket) {
      D2QServerClientPacketStrc* pCurrent = pPacket;
      pPacket = pPacket->pQServerClientPacketNext;
      D2_FREE_AT(pCurrent, ".\\Src\\QServer\\QServer.cpp", 0x3a7);
    }

    pQServerClient->pSendQueueHead = 0;
    DeleteCriticalSection(&pQServerClient->clientLock);
    D2_FREE_AT(pQServerClient, ".\\Src\\QServer\\QServer.cpp", 0x3ae);
}

void __stdcall LogHackList(int nHacklistSize) {
    DWORD dwTickNow = GetTickCount();
    if (!(dwTickNow - gdwHacklistLastLogTime > 2000)) {
      return;
    }

    LogManager::TraceToModuleLog("HACK", "[HACKLIST]  Hacklist size is %d", nHacklistSize);
    gdwHacklistLastLogTime = dwTickNow;
}

void __fastcall SweepExpiredHackEntries(D2QServerStrc * pQServer) {
    D2QServerHacklistEntryStrc* pNextEntry;
    int nNewPrimaryTtl;
    uint32_t nBucketIndex;
    BOOL bAnyExpired;
    uint32_t nTtlSec;
    D2QServerHacklistEntryStrc* pEntry;
    D2QServerHacklistEntryStrc* pPrevEntry;
    if (pQServer->dwLastHacklistSweepTick == -1) {
      uint32_t dwTickCount;
      dwTickCount = GetTickCount();
      pQServer->dwLastHacklistSweepTick = dwTickCount;
    }

    DWORD dwTickCountLog = GetTickCount();
    uint32_t nElapsedSecs = dwTickCountLog - pQServer->dwLastHacklistSweepTick;
    if (nElapsedSecs < 1000) {
      return;
    }

    nElapsedSecs /= 1000;
    bAnyExpired = FALSE;
    EnterCriticalSection(&pQServer->csHacklist);
    pQServer->dwLastHacklistSweepTick = dwTickCountLog;
    for (nBucketIndex = 0; nBucketIndex < pQServer->nHacklistBucketCount; nBucketIndex++) {
      pEntry = pQServer->ppHacklistBuckets[nBucketIndex];
      pPrevEntry = 0;
      while (true) {
        pNextEntry = pPrevEntry;
        pPrevEntry = pEntry;
        if (!pPrevEntry) {
          break;
        }

        nTtlSec = pPrevEntry->nSecondaryTtlSec;
        pEntry = pPrevEntry->pNext;
        if (nTtlSec) {
          if (nTtlSec > nElapsedSecs) {
            pPrevEntry->nSecondaryTtlSec = nTtlSec - nElapsedSecs;
          } else {
            pPrevEntry->nSecondaryTtlSec = 0;
            if (nElapsedSecs < 0x78) {
              pPrevEntry->nPrimaryTtlSec = 0x78 - nElapsedSecs;
            } else {
              pPrevEntry->nPrimaryTtlSec = 0;
            }

            pPrevEntry->nPrimaryTtlSec += nElapsedSecs;
          }
        }

        nTtlSec = pPrevEntry->nPrimaryTtlSec;
        if (nTtlSec) {
          if (nTtlSec > nElapsedSecs) {
            pPrevEntry->nPrimaryTtlSec = nTtlSec - nElapsedSecs;
          } else {
            if (pNextEntry) {
              pNextEntry->pNext = pEntry;
              pPrevEntry->pNext = pQServer->pHacklistEntryFreeList;
              pQServer->pHacklistEntryFreeList = pPrevEntry;
              pPrevEntry = pNextEntry;
            } else {
              pQServer->ppHacklistBuckets[nBucketIndex] = pQServer->ppHacklistBuckets[nBucketIndex]->pNext;
              pPrevEntry->pNext = pQServer->pHacklistEntryFreeList;
              pQServer->pHacklistEntryFreeList = pPrevEntry;
              pPrevEntry = 0;
            }

            pQServer->nHacklistSize--;
            bAnyExpired = TRUE;
          }
        }
      }
    }

    LeaveCriticalSection(&pQServer->csHacklist);
    if (!bAnyExpired) {
      return;
    }

    nNewPrimaryTtl = pQServer->nHacklistSize;
    dwTickCountLog = GetTickCount();
    if (!(dwTickCountLog - gdwHacklistLastLogTime > 2000)) {
      return;
    }

    LogManager::TraceToModuleLog("HACK", "[HACKLIST]  Hacklist size is %d", nNewPrimaryTtl);
    gdwHacklistLastLogTime = dwTickCountLog;
}

void __fastcall HacklRemoveIpFromHacklist(D2QServerStrc * pQServer, char * szFile, uint32_t nIpAddress, uint32_t nLine) {
    D2QServerHacklistEntryStrc* pCurEntry;
    if (!pQServer->bUseQServerHack) {
      return;
    }

    EnterCriticalSection(&pQServer->csHacklist);
    uint32_t nBucketIndex = nIpAddress % pQServer->nHacklistBucketCount;
    D2QServerHacklistEntryStrc* pPrevEntry = 0;
    D2QServerHacklistEntryStrc* pEntry = pQServer->ppHacklistBuckets[nBucketIndex];
    while (true) {
      D2QServerHacklistEntryStrc* pNextEntry;
      pCurEntry = pEntry;
      pNextEntry = pPrevEntry;
      if (!pCurEntry) {
        break;
      }

      pEntry = pCurEntry->pNext;
      if (pCurEntry->ipAddress.S_un.S_addr == nIpAddress) {
        if (pNextEntry) {
          pNextEntry->pNext = pEntry;
          D2_FREE_AT(pCurEntry, ".\\Src\\QServer\\QServer.cpp", 0x4d0);
          pCurEntry = pNextEntry;
        } else {
          pQServer->ppHacklistBuckets[nBucketIndex] = pQServer->ppHacklistBuckets[nBucketIndex]->pNext;
          D2_FREE_AT(pCurEntry, ".\\Src\\QServer\\QServer.cpp", 0x4d7);
          pCurEntry = 0;
        }

        pQServer->nHacklistSize--;
      }
      pPrevEntry = pCurEntry;
    }

    LeaveCriticalSection(&pQServer->csHacklist);
    int nHacklistSize = pQServer->nHacklistSize;
    uint32_t dwTickCount = GetTickCount();
    if (!(dwTickCount - gdwHacklistLastLogTime > 2000)) {
      return;
    }

    LogManager::TraceToModuleLog("HACK", "[HACKLIST]  Hacklist size is %d", nHacklistSize);
    gdwHacklistLastLogTime = dwTickCount;
}

int __thiscall HacklCheckAndResetHacklistEntry(D2QServerStrc * pQServer, uint32_t nIpAddress) {
    CRITICAL_SECTION* lpCriticalSection = &pQServer->csHacklist;
    EnterCriticalSection(lpCriticalSection);
    D2QServerHacklistEntryStrc* pEntry = pQServer->ppHacklistBuckets[nIpAddress % pQServer->nHacklistBucketCount];
    do {
      if (!pEntry) {
        LeaveCriticalSection(lpCriticalSection);
        return 0;
      }
      if (pEntry->ipAddress.S_un.S_addr == nIpAddress) {
        if (!pEntry->nSecondaryTtlSec) {
          LeaveCriticalSection(lpCriticalSection);
          return 0;
        } else {
          pEntry->nSecondaryTtlSec = 0x78;
          LeaveCriticalSection(lpCriticalSection);
          return 1;
        }
      }

      pEntry = pEntry->pNext;
    } while (true);
}

// Checks whether the given IP currently has at least the configured per-IP connection limit.
BOOL __fastcall IsPerIpLimitReached(D2QServerStrc * pQServer, in_addr * pClientIp) {
    if (pQServer->nPerIpConnectionLimit < 0) {
      return 0;
    }

    uint32_t nIpAddr = pClientIp->S_un.S_addr;
    uint32_t nBucket = nIpAddr % pQServer->nIpConnCountModulo;
    EnterCriticalSection(&pQServer->csClientLifecycle);
    for (D2QServerIpConnCountEntryStrc* pIpEntry = pQServer->ppIpConnCountBuckets[nBucket]; pIpEntry; pIpEntry = pIpEntry->pNext) {
      if (pIpEntry->nIpAddress == nIpAddr) {
        int nActiveConns = pIpEntry->nActiveConnectionCount;
        LeaveCriticalSection(&pQServer->csClientLifecycle);
        return nActiveConns >= pQServer->nPerIpConnectionLimit;
      }
    }

    LeaveCriticalSection(&pQServer->csClientLifecycle);
    return 0;
}

int __stdcall CountQueuedPacketsInMode(D2QServerStrc * pQServer, int nMode) {
    D2QServerModePacketNodeStrc* pPacketNode;
    if (nMode >= pQServer->nModeCount) {
      return -1;
    }

    int nPacketCount = 0;
    EnterCriticalSection(&pQServer->csClientLifecycle);
    for (pPacketNode = pQServer->ppModePacketQueueHeads[nMode]; pPacketNode; pPacketNode = pPacketNode->pNext) {
      nPacketCount++;
    }

    LeaveCriticalSection(&pQServer->csClientLifecycle);
    return nPacketCount;
}

int __stdcall DequeueModePacket(D2QServerStrc * pQServer, int nMode, char * pBytes, uint32_t nSize) {
    if (!pQServer) {
      return -1;
    }
    if (nMode >= pQServer->nModeCount) {
      return -1;
    }
    if (nSize > 0x5b4) {
      nSize = 0x5b4;
    }

    EnterCriticalSection(&pQServer->csClientLifecycle);
    D2QServerModePacketNodeStrc* pNode = pQServer->ppModePacketQueueHeads[nMode];
    if (!pNode) {
      LeaveCriticalSection(&pQServer->csClientLifecycle);
      return -1;
    }

    pQServer->ppModePacketQueueHeads[nMode] = pNode->pNext;
    if (pQServer->ppModePacketQueueTails[nMode] == pNode) {
      pQServer->ppModePacketQueueTails[nMode] = 0;
    }
    LeaveCriticalSection(&pQServer->csClientLifecycle);

    const int nCopySize = (pNode->nPacketPayloadSize + 4 > (int)nSize) ? nSize : pNode->nPacketPayloadSize + 4;
    memcpy(pBytes, pNode, nCopySize);
    int nPayloadSize = pNode->nPacketPayloadSize;
    memset(pNode, 0, sizeof(*pNode));

    EnterCriticalSection(&pQServer->csClientLifecycle);
    pNode->pNext = pQServer->pModePacketFreeList;
    pQServer->pModePacketFreeList = pNode;
    LeaveCriticalSection(&pQServer->csClientLifecycle);
    // The payload bytes actually copied: a payload longer than pBytes holds was cut short,
    // and the shipped code still returned its full size, so the handler read past the copy.
    nPayloadSize = nCopySize - (int)offsetof(D2QServerModePacketNodeStrc, aPacketPayload);
    if (nPayloadSize < 0) {
      nPayloadSize = 0;
    }
    return nPayloadSize;
}

D2QServerClientConnectionStrc * __fastcall GetTokenHashMapByTokenId(D2QServerStrc * pQServer, uint32_t nToken, D2TSExplicitListHeadStrc * * pBucket) {
    uint32_t nBucket = pQServer->nClientHashMask & nToken;
    EnterCriticalSection(pQServer->pClientBucketLocks + nBucket);
    D2QServerClientConnectionStrc* pClientBucket = pQServer->pQServerClientList[nBucket];
    while (true) {
      if (!pClientBucket) {
        LeaveCriticalSection(pQServer->pClientBucketLocks + nBucket);
        return nullptr;
      }
      if (pClientBucket->nClientToken == nToken) {
        break;
      }

      pClientBucket = pClientBucket->pNextByToken;
    }

    *pBucket = (D2TSExplicitListHeadStrc*)(pQServer->pClientBucketLocks + nBucket);
    return pClientBucket;
}

uint32_t __stdcall GetClientLocalIpByToken(D2QServerStrc * pQServer, uint32_t nToken) {
    D2TSExplicitListHeadStrc* pQServerTokenHashMap = 0;
    D2QServerClientConnectionStrc* pClient = GetTokenHashMapByTokenId(pQServer, nToken, &pQServerTokenHashMap);
    ULONG nLocalIp = 0;
    if (pClient) {
      nLocalIp = pClient->localSockaddr.sin_addr.S_un.S_addr;
    }
    if (pQServerTokenHashMap) {
      LeaveCriticalSection((LPCRITICAL_SECTION)pQServerTokenHashMap);
    }

    return nLocalIp;
}

uint16_t __stdcall GetClientPeerPortByToken(D2QServerStrc * pQServer, uint32_t nToken) {
    LPCRITICAL_SECTION pBucketLock = (LPCRITICAL_SECTION)0x0;
    D2QServerClientConnectionStrc* pClient = GetTokenHashMapByTokenId(pQServer, nToken, (D2TSExplicitListHeadStrc**)&pBucketLock);
    u_short uPeerPort = 0;
    if (pClient) {
      uPeerPort = htons(pClient->peerSockaddr.sin_port);
    }
    if (pBucketLock) {
      LeaveCriticalSection(pBucketLock);
    }

    return uPeerPort;
}

void __stdcall GetClientIpStringByClientId(D2QServerStrc * pQServer, int nClientId, char * szIpAddress, int nBufferSize) {
    uint32_t nBucketIndex = pQServer->nClientHashMask & nClientId;
    EnterCriticalSection(pQServer->pClientBucketLocks + nBucketIndex);
    for (D2QServerClientConnectionStrc* pClient = pQServer->pQServerClientList[nBucketIndex]; pClient; pClient = pClient->pNextByToken) {
      if (pClient->nClientToken == nClientId) {
        char* szBufferInput = inet_ntoa(pClient->ipAddress);
        Storm::Source::SSTR::SStrCopy(szIpAddress, szBufferInput, nBufferSize);
        LeaveCriticalSection(pQServer->pClientBucketLocks + nBucketIndex);
        return;
      }
    }

    LeaveCriticalSection(pQServer->pClientBucketLocks + nBucketIndex);
    *szIpAddress = '\0';
}

uint32_t __stdcall GetClientIpByToken(D2QServerStrc * pQServer, uint32_t nToken) {
    uint32_t nBucketIndex = pQServer->nClientHashMask & nToken;
    EnterCriticalSection(pQServer->pClientBucketLocks + nBucketIndex);
    D2QServerClientConnectionStrc* pClient = pQServer->pQServerClientList[nBucketIndex];
    for (; pClient; pClient = pClient->pNextByToken) {
      if (pClient->nClientToken == nToken) {
        uint32_t nClientIp = pClient->ipAddress.S_un.S_addr;
        LeaveCriticalSection(pQServer->pClientBucketLocks + nBucketIndex);
        return nClientIp;
      }
    }
    LeaveCriticalSection(pQServer->pClientBucketLocks + nBucketIndex);
    return 0;
}

SOCKET __stdcall GetClientSocketByToken(D2QServerStrc * pQServer, uint32_t nClientToken) {
    uint32_t nBucketIndex = pQServer->nClientHashMask & nClientToken;
    EnterCriticalSection(pQServer->pClientBucketLocks + nBucketIndex);
    D2QServerClientConnectionStrc* pClientConn = pQServer->pQServerClientList[nBucketIndex];
    while (true) {
      if (pClientConn) {
        if (pClientConn->nClientToken == nClientToken) {
          break;
        }

        pClientConn = pClientConn->pNextByToken;
      } else {
        LeaveCriticalSection(pQServer->pClientBucketLocks + nBucketIndex);
        return -1;
      }
    }

    SOCKET dwSocket = pClientConn->socket;
    LeaveCriticalSection(pQServer->pClientBucketLocks + nBucketIndex);
    return dwSocket;
}

void __stdcall QSHackUnlistIP(D2QServerStrc * pQServer, in_addr pIp, char * szFile2, uint32_t nLine) {
    if (pQServer->bUseQServerHack) {
      LogManager::TraceToModuleLog("HACK", "[HACKLIST]  IP:%s  QSHackUnlistIP() from FILE:%s  LINE:%d", inet_ntoa(pIp), szFile2, nLine);
      HacklRemoveIpFromHacklist(pQServer, szFile2, (uint32_t)pIp.S_un, nLine);
    }
}

void __stdcall QSHackListSize(D2QServerStrc * pQServer, char * szFile, uint32_t nLine) {
    if (!pQServer->bUseQServerHack) {
      return;
    }

#if defined(__EMSCRIPTEN__)
    // The original game prints the size with %s. wasm passes an int in 4 bytes and reads a pointer as 8: widen it.
    LogManager::TraceToModuleLog("HACK", "[HACKLIST]  Size:%s  QSHackListSize() from FILE:%s  LINE:%d", (char *)(uintptr_t)(uint32_t)pQServer->nHacklistSize, szFile, nLine);
#else
    LogManager::TraceToModuleLog("HACK", "[HACKLIST]  Size:%s  QSHackListSize() from FILE:%s  LINE:%d", pQServer->nHacklistSize, szFile, nLine);
#endif
}

void __stdcall SetHacklistLineHook(D2QServerStrc * pQServer, fpD2QServerLineHook pfnHook) {
    if (!pQServer) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x842);
      exit(-1);
    }

    pQServer->pfnOnHacklistAddLineHook = pfnHook;
}

void __stdcall SetReservedHook(D2QServerStrc * pQServer, void * pfnHook) {
    pQServer->pfnReservedHook0xBBC = pfnHook;
}

void __stdcall SetClientServerTokenByClientId(D2QServerStrc * pQServer, int nClientId, uint32_t nServerToken) {
    if (!nClientId) {
      return;
    }

    D2QServerClientConnectionStrc* pClient = FindClientByClientId(pQServer, nClientId);
    if (!pClient) {
      return;
    }

    pClient->nServerToken = nServerToken;
}

#if D2_TARGET_SERVER
// An addition (Fog.h).
static uint32_t gnServerBindAddress = 0;
void __stdcall SetServerBindAddress(uint32_t nAddress) {
    gnServerBindAddress = nAddress;
}
uint32_t __stdcall GetServerBindAddress() {
    return gnServerBindAddress;
}

// An addition (Fog.h). Under csClientLifecycle, as QSrvCloseRemoteConnection looks a client up.
BOOL __stdcall IsClientConnectionOpen(D2QServerStrc * pQServer, uint32_t nClientId) {
    if (!pQServer || !nClientId) {
      return 0;
    }
    BOOL bOpen = 0;
    EnterCriticalSection(&pQServer->csClientLifecycle);
    D2QServerClientConnectionStrc* pClientConn = FindClientByClientId(pQServer, nClientId);
    if (pClientConn) {
      EnterCriticalSection(&pClientConn->clientLock);
      bOpen = !pClientConn->bClosePending;
      LeaveCriticalSection(&pClientConn->clientLock);
    }
    LeaveCriticalSection(&pQServer->csClientLifecycle);
    return bOpen;
}
#endif

uint32_t __stdcall GetClientServerTokenByClientId(D2QServerStrc * pQServer, uint32_t nClientId) {
    if (!nClientId) {
      return 0;
    }

    D2QServerClientConnectionStrc* pClientConn = FindClientByClientId(pQServer, nClientId);
    if (!pClientConn) {
      return 0;
    }

    return pClientConn->nServerToken;
}

static void sFreeHacklistBuckets(D2QServerStrc * pQServer) {
    uint32_t nBucketIndex;
    EnterCriticalSection(&pQServer->csHacklist);
    for (nBucketIndex = 0; nBucketIndex < pQServer->nHacklistBucketCount; nBucketIndex++) {
      D2QServerHacklistEntryStrc* pEntry = pQServer->ppHacklistBuckets[nBucketIndex];
      while (pEntry) {
        D2QServerHacklistEntryStrc* pCurrent = pEntry;
        pEntry = pEntry->pNext;
        D2_FREE_AT(pCurrent, ".\\Src\\QServer\\QServer.cpp", 0x8be);
      }

      pQServer->ppHacklistBuckets[nBucketIndex] = 0;
    }

    pQServer->nHacklistSize = 0;
    LeaveCriticalSection(&pQServer->csHacklist);
}

void __fastcall CloseAllConnections(D2QServerStrc * pQServer) {
    if (pQServer->bUseNtLocalMode) {
      QServer::QServerNT::AwaitAndClose(pQServer);
      return;
    }

    QServer::QServer98::CloseAllConnections(pQServer);
}

// Increments active-connection counter for a client IP in QServer's per-IP hash table.
static int sIncrementPerIpConnCount(D2QServerStrc * pQServer, in_addr * pClientIp) {
    D2QServerIpConnCountEntryStrc* pNewEntry;
    uint32_t nIpAddress = pClientIp->S_un.S_addr;
    uint32_t nBucketIndex = nIpAddress % pQServer->nIpConnCountModulo;
    D2QServerIpConnCountEntryStrc* pEntry = pQServer->ppIpConnCountBuckets[nBucketIndex];
    while (true) {
      if (!pEntry) {
        pNewEntry = D2_NEW_AT(D2QServerIpConnCountEntryStrc, ".\\Src\\QServer\\QServer.cpp", 0x919);
        pNewEntry->nIpAddress = nIpAddress;
        pNewEntry->nActiveConnectionCount = 1;
        pNewEntry->pNext = pQServer->ppIpConnCountBuckets[nBucketIndex];
        pQServer->ppIpConnCountBuckets[nBucketIndex] = pNewEntry;
        return 1;
      }
      if (pEntry->nIpAddress == nIpAddress) {
        break;
      }

      pEntry = pEntry->pNext;
    }

    pEntry->nActiveConnectionCount++;
    return 1;
}

// Decrements active-connection counter for a client IP and removes hash entry when count reaches zero.
static int sDecrementPerIpConnectionCount(in_addr * pClientIp, D2QServerStrc * pQServer) {
    uint32_t nBucketIndex = pClientIp->S_un.S_addr % pQServer->nIpConnCountModulo;
    D2QServerIpConnCountEntryStrc* pPrevEntry = 0;
    D2QServerIpConnCountEntryStrc* pMemoryToFree = pQServer->ppIpConnCountBuckets[nBucketIndex];
    while (true) {
      if (!pMemoryToFree) {
        return 0;
      }
      if (pMemoryToFree->nIpAddress == pClientIp->S_un.S_addr) {
        break;
      }

      pPrevEntry = pMemoryToFree;
      pMemoryToFree = pMemoryToFree->pNext;
    }

    pMemoryToFree->nActiveConnectionCount--;
    if (pMemoryToFree->nActiveConnectionCount <= 0) {
      if (pPrevEntry) {
        pPrevEntry->pNext = pMemoryToFree->pNext;
      } else {
        pQServer->ppIpConnCountBuckets[nBucketIndex] = pMemoryToFree->pNext;
      }

      D2_FREE_AT(pMemoryToFree, ".\\Src\\QServer\\QServer.cpp", 0x940);
    }

    return 1;
}

static int sPruneIpRateList(D2QServerStrc * pQServer) {
    DWORD dwNow = GetTickCount();
    EnterCriticalSection(&pQServer->csClientLifecycle);
    D2QServerIpRateEntryStrc* pEntry;
    while (pQServer->pIpRateListHead) {
      pEntry = pQServer->pIpRateListHead;
      if (dwNow - pEntry->dwLastAttemptTick <= 15000) {
        break;
      }

      pQServer->pIpRateListHead = pEntry->pNext;
      D2_FREE_AT(pEntry, ".\\Src\\QServer\\QServer.cpp", 0x980);
    }

    pEntry = pQServer->pIpRateListHead;
    if (pEntry) {
      D2QServerIpRateEntryStrc* pMemoryToFree;
      pMemoryToFree = pEntry->pNext;
      while (pMemoryToFree) {
        if (dwNow - pMemoryToFree->dwLastAttemptTick > 0x3a98) {
          pEntry->pNext = pMemoryToFree->pNext;
          D2_FREE_AT(pMemoryToFree, ".\\Src\\QServer\\QServer.cpp", 0x993);
          pMemoryToFree = pEntry->pNext;
        } else {
          pEntry = pMemoryToFree;
          pMemoryToFree = pMemoryToFree->pNext;
        }
      }
    }

    LeaveCriticalSection(&pQServer->csClientLifecycle);
    return 1;
}

static void sFreeIpRateList(D2QServerStrc * pQServer) {
    EnterCriticalSection(&pQServer->csClientLifecycle);
    D2QServerIpRateEntryStrc* pNext = pQServer->pIpRateListHead;
    while (pNext) {
      D2QServerIpRateEntryStrc* pMemoryToFree = pNext;
      pNext = pMemoryToFree->pNext;
      D2_FREE_AT(pMemoryToFree, ".\\Src\\QServer\\QServer.cpp", 0x9b0);
    }

    pQServer->pIpRateListHead = 0;
    LeaveCriticalSection(&pQServer->csClientLifecycle);
}

int __stdcall EnqueueClientPacket(D2QServerStrc * pQServer, char * pBytes, int nSize, int nClientId) {
    D2QServerModePacketNodeStrc* pModePacketNode;
    uint32_t nClassifierOuts[4];
    nClassifierOuts[2] = 0;
    nClassifierOuts[0] = 0;
    nClassifierOuts[3] = 0;
    nClassifierOuts[1] = 0;
    int32_t nClassifierResult = pQServer->pfnPacketClassifier((uint8_t*)pBytes, nSize, nClassifierOuts, (int*)(nClassifierOuts + 2), (int*)(nClassifierOuts + 3), (int*)(nClassifierOuts + 1), 0, 0, 0);
    if (nClassifierResult != 2 && nClassifierResult != 1) {
      return 0;
    }
    if (pQServer->pModePacketFreeList) {
      EnterCriticalSection(&pQServer->csClientLifecycle);
      pModePacketNode = pQServer->pModePacketFreeList;
      if (pModePacketNode) {
        pQServer->pModePacketFreeList = pModePacketNode->pNext;
        LeaveCriticalSection(&pQServer->csClientLifecycle);
      } else {
        pModePacketNode = D2_NEW_AT(D2QServerModePacketNodeStrc, ".\\Src\\QServer\\QServer.cpp", 0xa09);
        LeaveCriticalSection(&pQServer->csClientLifecycle);
      }
    } else {
      pModePacketNode = D2_NEW_AT(D2QServerModePacketNodeStrc, ".\\Src\\QServer\\QServer.cpp", 0xa12);
    }

    memcpy(pModePacketNode->aPacketPayload, pBytes + nClassifierOuts[2], nSize - nClassifierOuts[2]);
    pModePacketNode->nPacketPayloadSize = nSize - nClassifierOuts[2];
    DWORD dwTick = GetTickCount();
    pModePacketNode->dwEnqueueTick = dwTick;
    pModePacketNode->pNext = 0;
    pModePacketNode->nClientToken = nClientId;
    if ((int)nClassifierOuts[3] < pQServer->nModeCount) {
      EnterCriticalSection(&pQServer->csClientLifecycle);
      D2QServerModePacketNodeStrc* pTail = pQServer->ppModePacketQueueTails[nClassifierOuts[3]];
      if (!pTail) {
        pQServer->ppModePacketQueueHeads[nClassifierOuts[3]] = pModePacketNode;
      } else {
        pTail->pNext = pModePacketNode;
      }

      pQServer->ppModePacketQueueTails[nClassifierOuts[3]] = pModePacketNode;
      LeaveCriticalSection(&pQServer->csClientLifecycle);
    }

    return 1;
}

void __stdcall SetHackMode(D2QServerStrc * pQServer, BOOL bUseQServerHack) {
    pQServer->bUseQServerHack = bUseQServerHack;
}

int __stdcall CountAllQueuedPackets(D2QServerStrc * pQServer) {
    D2QServerModePacketNodeStrc* pNode;
    int nModesLeft = 0;
    if (!pQServer) {
      return 0;
    }

    EnterCriticalSection(&pQServer->csClientLifecycle);
    int nTotal = pQServer->nModeCount;
    if (nTotal > 0) {
      D2QServerModePacketNodeStrc** ppModeHead;
      ppModeHead = pQServer->ppModePacketQueueHeads;
      int nModeCount = nTotal;
      do {
        for (pNode = *ppModeHead; pNode; pNode = pNode->pNext) {
          nModesLeft++;
        }

        ppModeHead++;
        --nModeCount;
      } while (nModeCount);
    }

    LeaveCriticalSection(&pQServer->csClientLifecycle);
    return nModesLeft;
}

// Sole caller is D2Game::Game::Server::Unknown7. The name states the stack cleanup, which is the only
// recoverable fact.
void __stdcall Unknown3(D2QServerStrc * pQServer) {

}

// Sole caller is D2Game::Game::Server::Unknown7, itself the two-argument member of that overload pair. The
// name states the stack cleanup, which is the only recoverable fact.
void __stdcall Unknown6(D2QServerStrc * pQServer, uint32_t dwUnused) {

}

// Adds a token-filter entry (expected masked token + mask-table index) to QServer's game-token filter table.
void __fastcall AddGameTokenFilter(D2QServerStrc * pQServer, uint32_t nMaskTableIndex, uint32_t nExpectedMaskedToken) {
    if (pQServer->nGameTokenFilterCount >= 0x100) {
      return;
    }

    for (int nFilterIdx = 0; nFilterIdx < pQServer->nGameTokenFilterCount; nFilterIdx++) {
      if (pQServer->aGameTokenFilters[nFilterIdx].nExpectedMaskedToken == nExpectedMaskedToken) {
        return;
      }
    }

    pQServer->aGameTokenFilters[pQServer->nGameTokenFilterCount].nExpectedMaskedToken = nExpectedMaskedToken;
    pQServer->aGameTokenFilters[pQServer->nGameTokenFilterCount].nMaskTableIndex = nMaskTableIndex;
    pQServer->nGameTokenFilterCount++;
}

// Checks whether a value matches any configured game-token filter entry.
int __thiscall MatchesGameTokenFilter(D2QServerStrc * pQServer, uint32_t nValue) {
static uint32_t gadwQServerPrefixMasks[33] = {
    0x0,
    0x80,
    0xc0,
    0xe0,
    0xf0,
    0xf8,
    0xfc,
    0xfe,
    0xff,
    0x80ff,
    0xc0ff,
    0xe0ff,
    0xf0ff,
    0xf8ff,
    0xfcff,
    0xfeff,
    0xffff,
    0x80ffff,
    0xc0ffff,
    0xe0ffff,
    0xf0ffff,
    0xf8ffff,
    0xfcffff,
    0xfeffff,
    0xffffff,
    0x80ffffff,
    0xc0ffffff,
    0xe0ffffff,
    0xf0ffffff,
    0xf8ffffff,
    0xfcffffff,
    0xfeffffff,
    0xffffffff
};

    const int nFilterCount = pQServer->nGameTokenFilterCount;
    for (int nFilterIndex = 0; nFilterIndex < nFilterCount; ++nFilterIndex) {
      struct ExpectedToken { uint32_t nToken; };
      const ExpectedToken tExpected = *(const ExpectedToken*)&pQServer->aGameTokenFilters[nFilterIndex].nExpectedMaskedToken;
      if ((gadwQServerPrefixMasks[pQServer->aGameTokenFilters[nFilterIndex].nMaskTableIndex] & nValue) == tExpected.nToken) {
        return 1;
      }
    }

    return 0;
}

int __fastcall MatchesGameTokenFilterThunk(D2QServerStrc * pQServer, uint32_t nValue) {
    int bMatches = MatchesGameTokenFilter(pQServer, nValue);
    return bMatches;
}

void __cdecl Unknown5() {
}

void __stdcall Unknown7() {

}

// Allocates and initializes QServer structure with hash-map game storage, client connection tables, per-IP
// rate limiting, and hacklist tracking. Creates 32 worker threads for BNet mode or uses cooperative
// single-player loop. Initializes Winsock, allocates TokenHashMapBucketSize (1024) hash buckets with
// individual critical sections, and sets up three packet-mode queues for setup/in-game/system dispatch.
D2QServerStrc * __stdcall QSInit(eD2GSConnectionType neD2GSConnectionType, int nType, int nPort, eD2GSGameType eD2GameType, fpD2QServerPacketClassifier pfnPacketClassifier, fpD2QServerSourceLineHook pfnOnClientAcceptedHook, fpD2QServerSourceLineHook pfnOnClientFreedHook, fpD2QServerSinglePlayerSendHook pfnSinglePlayerSendHook) {
    WSADATA wsaData;
    D2QServerStrc* pQServer = D2_NEW_AT(D2QServerStrc, ".\\Src\\QServer\\QServer.cpp", 0x94);
    memset(pQServer, 0, sizeof(D2QServerStrc));
    pQServer->nClientBucketCount = TokenHashMapBucketSize;
    pQServer->nClientHashMask = nTokenBucketMask;
    pQServer->nIpConnCountModulo = gnQServerIpConnCountModulo;
    pQServer->bUseDedicatedIoWorkers = gbQServerUseDedicatedIoWorkers;
    pQServer->nClientBucketCountForScan = TokenHashMapBucketSize;
    pQServer->pQServerClientList = (D2QServerClientConnectionStrc**)D2_ALLOC_AT(TokenHashMapBucketSize * sizeof(D2QServerClientConnectionStrc*), ".\\Src\\QServer\\QServer.cpp", 0x9f);
    memset(pQServer->pQServerClientList, 0, TokenHashMapBucketSize * sizeof(D2QServerClientConnectionStrc*));
    pQServer->pClientBucketLocks = (CRITICAL_SECTION*)D2_ALLOC_AT(TokenHashMapBucketSize * sizeof(CRITICAL_SECTION), ".\\Src\\QServer\\QServer.cpp", 0xa2);
    memset(pQServer->pClientBucketLocks, 0, TokenHashMapBucketSize * sizeof(CRITICAL_SECTION));
    for (int nBucket = 0; nBucket < TokenHashMapBucketSize; nBucket++) {
      InitializeCriticalSection(&pQServer->pClientBucketLocks[nBucket]);
    }

    pQServer->nGameTokenHashMask = TokenHashMapBucketSize;
    pQServer->pIpHashBuckets = (D2QServerClientIpHashBucketTable)D2_ALLOC_AT(TokenHashMapBucketSize * sizeof(D2QServerClientConnectionStrc*), ".\\Src\\QServer\\QServer.cpp", 0xa9);
    memset(pQServer->pIpHashBuckets, 0, TokenHashMapBucketSize * sizeof(D2QServerClientConnectionStrc*));
    InitializeCriticalSection(&pQServer->csTokenHash);
    pQServer->nIpConnCountBucketCount = gnQServerIpConnCountModulo;
    pQServer->ppIpConnCountBuckets = (D2QServerIpConnCountEntryStrc**)D2_ALLOC_AT(gnQServerIpConnCountModulo * sizeof(D2QServerIpConnCountEntryStrc*), ".\\Src\\QServer\\QServer.cpp", 0xaf);
    memset(pQServer->ppIpConnCountBuckets, 0, gnQServerIpConnCountModulo * sizeof(D2QServerIpConnCountEntryStrc*));
    pQServer->nHacklistBucketCount = gnQServerHacklistBucketCount;
    pQServer->ppHacklistBuckets = (D2QServerHacklistEntryStrc**)D2_ALLOC_AT(gnQServerHacklistBucketCount * sizeof(D2QServerHacklistEntryStrc*), ".\\Src\\QServer\\QServer.cpp", 0xb4);
    memset(pQServer->ppHacklistBuckets, 0, gnQServerHacklistBucketCount * sizeof(D2QServerHacklistEntryStrc*));
    Log("QSRV", "[QSInit]       Allocated TQSERVER = 0x%08X", pQServer);
    pQServer->nConnectedClients = 0;
    pQServer->pIpRateListHead = 0;
    pQServer->pIpRateListTail = 0;
    pQServer->pfnPacketClassifier = pfnPacketClassifier;
    pQServer->pfnOnClientAcceptedHook = pfnOnClientAcceptedHook;
    pQServer->pfnOnClientFreedHook = pfnOnClientFreedHook;
    pQServer->pfnSinglePlayerSendHook = pfnSinglePlayerSendHook;
    pQServer->dwLastHacklistSweepTick = -1;
    pQServer->nHacklistSize = 0;
    pQServer->bUseQServerHack = 1;
    InitializeCriticalSection(&pQServer->csHacklist);
    InitializeCriticalSection(&pQServer->csWorkerTelemetry);
    pQServer->aListenSockets[0] = -1;
    pQServer->aListenSockets[1] = -1;
    pQServer->aListenSockets[2] = -1;
    pQServer->aListenSockets[3] = -1;
    pQServer->ppModePacketQueueHeads = (D2QServerModePacketNodeStrc**)D2_ALLOC_AT(nType * sizeof(D2QServerModePacketNodeStrc*), ".\\Src\\QServer\\QServer.cpp", 0xda);
    for (int nMode = 0; nMode < nType; nMode++) {
      pQServer->ppModePacketQueueHeads[nMode] = 0;
    }

    pQServer->ppModePacketQueueTails = (D2QServerModePacketNodeStrc**)D2_ALLOC_AT(nType * sizeof(D2QServerModePacketNodeStrc*), ".\\Src\\QServer\\QServer.cpp", 0xde);
    for (int nMode = 0; nMode < nType; nMode++) {
      pQServer->ppModePacketQueueTails[nMode] = 0;
    }

    pQServer->nModeCount = nType;
    pQServer->pModePacketFreeList = 0;
    pQServer->pHacklistEntryFreeList = 0;
    InitializeCriticalSection(&pQServer->csClientLifecycle);
    if (LogManager::IsWindowsNT() && eD2GameType == GAMETYPE_SINGLEPLAYER) {
      pQServer->bUseNtLocalMode = 1;
    } else {
      pQServer->bUseNtLocalMode = 0;
    }

    pQServer->neD2GSConnectionType = neD2GSConnectionType;
    if (neD2GSConnectionType != CONNECTIONTYPE_SINGLEPLAYER && neD2GSConnectionType != CONNECTIONTYPE_SINGLEPLAYERUNCAPPED) {
      if (!WSAStartup(0x101, &wsaData)) {
        if (pQServer->bUseNtLocalMode) {
          QServer::QServerNT::CreateSocketLocal(pQServer, nPort);
        } else {
          QServer::QServer98::CreateSocketOnline(pQServer, (u_short)nPort);
        }
      }
    }

    return pQServer;
}

int __stdcall BroadcastToAllClients(D2QServerStrc * pQServer, char * pBytes, int nSize) {
    for (uint32_t nBucketIndex = 0; nBucketIndex < (uint32_t)pQServer->nClientBucketCount; nBucketIndex++) {
      EnterCriticalSection(&pQServer->pClientBucketLocks[nBucketIndex]);
      D2QServerClientConnectionStrc* pQServerClient = pQServer->pQServerClientList[nBucketIndex];
      do {
        if (!pQServerClient) {
          break;
        }

        if (!pQServerClient->bClosePending) {
          if (pQServer->bUseNtLocalMode) {
            QServer::QServerNT::SendToClientLocal(pQServer, pQServerClient, pBytes, nSize);
          } else {
            QServer::QServer98::SendToClientOnline(pQServer, pQServerClient, pBytes, nSize);
          }
        }

        pQServerClient = pQServerClient->pNextByToken;
      } while (pQServerClient);

      LeaveCriticalSection(&pQServer->pClientBucketLocks[nBucketIndex]);
    }

    return 1;
}

D2QServerClientContainerStrc * __fastcall QSrvAddClient(D2QServerStrc * pQServer, SOCKET pSock, uint32_t nIp) {
    D2QServerClientContainerStrc* client = D2_NEW_AT(D2QServerClientContainerStrc, ".\\Src\\QServer\\QServer.cpp", 0x23b);
    memset(client, 0, sizeof(*client));
    EnterCriticalSection(&pQServer->csClientLifecycle);
    pQServer->clientsCount++;
    uint32_t nToken = pQServer->clientsCount;
    LeaveCriticalSection(&pQServer->csClientLifecycle);
    client->client.nClientToken = nToken;
    client->client.socket = pSock;
    client->client.ipAddress.S_un.S_addr = nIp;
    client->client.dwSpamWindowStartTick = 0;
    client->client.nSpamBytesAccum = 0;
    client->client.pSendQueueHead = 0;
    client->client.dwReadFlags = QSRV_READFLAG_ENABLED;
    client->client.dwWriteFlags = QSRV_WRITEFLAG_ENABLED;
    uint32_t hiResTime = LogManager::GetHighResolutionTime();
    client->client.dwCreatedTick = hiResTime;
    client->client.dwLastRecvTick = hiResTime;
    client->client.dwLastSendTick = hiResTime;
    client->client.dwReservedInitTickA4 = hiResTime;
    InitializeCriticalSection(&client->client.clientLock);
    uint32_t nBucket = pQServer->nClientHashMask & nToken;
    EnterCriticalSection(pQServer->pClientBucketLocks + nBucket);
    client->client.pNextByToken = pQServer->pQServerClientList[nBucket];
    pQServer->pQServerClientList[nBucket] = &client->client;
    LeaveCriticalSection(pQServer->pClientBucketLocks + nBucket);
    EnterCriticalSection(&pQServer->csTokenHash);
    nToken = pQServer->nClientHashMask & nIp;
    client->client.pNextByIpHash = pQServer->pIpHashBuckets[nToken];
    pQServer->pIpHashBuckets[nToken] = &client->client;
    LeaveCriticalSection(&pQServer->csTokenHash);
    EnterCriticalSection(&pQServer->csClientLifecycle);
    sIncrementPerIpConnCount(pQServer, (in_addr*)&nIp);
    InterlockedIncrement((LONG*)&client->client.nRefCount);
    pQServer->nConnectedClients++;
    LeaveCriticalSection(&pQServer->csClientLifecycle);
    Log("QSRV", "[QSrvAddClient]  Added client %d %s on socket %d", client->client.nClientToken, inet_ntoa(client->client.ipAddress), client->client.socket);
    return client;
}

// Removes a client from the QServer by token ID. Finds the client in the token hash bucket, unlinks it from
// the chain, decrements the connection count, and frees the client structure. The original game takes the bucket lock and
// then csClientLifecycle, the other order from every other path (sServerThread and QSrvCloseRemoteConnection
// hold csClientLifecycle when they look a client up), so the accept thread dropping its last reference here
// and the game thread closing a client in the same bucket wait on each other for good. csClientLifecycle is
// taken first.
static void __stdcall sRemoveClient(D2QServerStrc * pQServer, uint32_t nClientToken) {
    EnterCriticalSection(&pQServer->csClientLifecycle);
    uint32_t nBucketIdx = nClientToken & pQServer->nClientHashMask;
    EnterCriticalSection(pQServer->pClientBucketLocks + nBucketIdx);
    D2QServerClientConnectionStrc* pPrevClient = nullptr;
    D2QServerClientConnectionStrc* pClient = pQServer->pQServerClientList[nBucketIdx];
    while (pClient) {
      if (pClient->nClientToken == nClientToken) {
        break;
      }

      pPrevClient = pClient;
      pClient = pClient->pNextByToken;
    }

    if (!pClient) {
      TraceError("", "[sRemoveClient]  Couldn\'t remove TCLIENT id = %d", nClientToken);
      Log("QSRV", "[sRemoveClient]  Couldn\'t remove TCLIENT id = %d", nClientToken);
      LeaveCriticalSection(pQServer->pClientBucketLocks + nBucketIdx);
      LeaveCriticalSection(&pQServer->csClientLifecycle);
      return;
    }

    EnterCriticalSection(&pQServer->csClientLifecycle);
    pQServer->nConnectedClients--;
    LeaveCriticalSection(&pQServer->csClientLifecycle);
    if (pClient != pQServer->pQServerClientList[nBucketIdx]) {
      pPrevClient->pNextByToken = pClient->pNextByToken;
    } else {
      pQServer->pQServerClientList[nBucketIdx] = pClient->pNextByToken;
    }

    pClient->pNextByToken = nullptr;
    LeaveCriticalSection(pQServer->pClientBucketLocks + nBucketIdx);
    if (nClientToken != pClient->nClientToken) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x3e0);
      exit(-1);
    }

    in_addr* pClientIp = &pClient->ipAddress;
    Log("QSRV", "[sRemoveClient]  Remove client %d %s refcount=%d life=%d", nClientToken, inet_ntoa(*pClientIp), pClient->nRefCount, LogManager::GetHighResolutionTime() - pClient->dwCreatedTick);
    EnterCriticalSection(&pQServer->csTokenHash);
    uint32_t nIpBucketIdx = pClientIp->S_un.S_addr & pQServer->nClientHashMask;
    D2QServerClientIpHashBucketTable ppIpHashBucket = pQServer->pIpHashBuckets + nIpBucketIdx;
    pPrevClient = nullptr;
    pClient = *ppIpHashBucket;
    while (pClient) {
      if (pClient->nClientToken == nClientToken) {
        break;
      }

      pPrevClient = pClient;
      pClient = pClient->pNextByIpHash;
    }

    if (!pClient) {
      TraceError("", "[sRemoveClient]  Couldn\'t remove TCLIENT %d %s from IP-hash", nClientToken, inet_ntoa(*pClientIp));
    } else {
      D2QServerClientConnectionStrc* pNextClient = pClient->pNextByIpHash;
      if (pClient != pQServer->pIpHashBuckets[nIpBucketIdx]) {
        pPrevClient->pNextByIpHash = pNextClient;
      } else {
        *ppIpHashBucket = pNextClient;
      }
    }

    LeaveCriticalSection(&pQServer->csTokenHash);
    EnterCriticalSection(&pQServer->csClientLifecycle);
    sDecrementPerIpConnectionCount(pClientIp, pQServer);
    LeaveCriticalSection(&pQServer->csClientLifecycle);
    LeaveCriticalSection(&pQServer->csClientLifecycle);
}

void __fastcall BanIpAddress(D2QServerStrc * pQServer, char * szFile, uint32_t nIpAddress, int nLine) {
    D2QServerHacklistEntryStrc* pHacklistEntry;
    if (!pQServer->bUseQServerHack) {
      return;
    }

    int bMatchesTokenFilter = MatchesGameTokenFilter(pQServer, nIpAddress);
    if (bMatchesTokenFilter) {
      return;
    }
    if (pQServer->pfnOnHacklistAddLineHook) {
      pQServer->pfnOnHacklistAddLineHook(nIpAddress, szFile, nLine);
    }

    CRITICAL_SECTION* lpCriticalSection = &pQServer->csHacklist;
    EnterCriticalSection(lpCriticalSection);
    uint32_t nBucketIndex = nIpAddress % pQServer->nHacklistBucketCount;
    for (pHacklistEntry = pQServer->ppHacklistBuckets[nBucketIndex]; pHacklistEntry; pHacklistEntry = pHacklistEntry->pNext) {
      if (pHacklistEntry->ipAddress.S_un.S_addr == nIpAddress) {
        pHacklistEntry->nSecondaryTtlSec = 0x78;
        LeaveCriticalSection(lpCriticalSection);
        return;
      }
    }

    pHacklistEntry = pQServer->pHacklistEntryFreeList;
    if (pHacklistEntry) {
      pQServer->pHacklistEntryFreeList = pHacklistEntry->pNext;
    } else {
      pHacklistEntry = D2_NEW_AT(D2QServerHacklistEntryStrc, ".\\Src\\QServer\\QServer.cpp", 0x4aa);
    }

    pHacklistEntry->ipAddress.S_un.S_addr = nIpAddress;
    pHacklistEntry->nPrimaryTtlSec = 0x78;
    pHacklistEntry->nSecondaryTtlSec = 0;
    pHacklistEntry->pNext = pQServer->ppHacklistBuckets[nBucketIndex];
    pQServer->ppHacklistBuckets[nBucketIndex] = pHacklistEntry;
    pQServer->nHacklistSize++;
    LeaveCriticalSection(lpCriticalSection);
    LogHackList(pQServer->nHacklistSize);
}

int __fastcall CheckIpConnectionRate(D2QServerStrc * pQServer, in_addr * pIpAddress) {
    D2QServerIpRateEntryStrc* pRateEntry;
    if (pQServer->nPerIpConnectionLimit < 1) {
      return 1;
    }

    _struct_1227 ipAddrBytes = d2_bits_as<_struct_1227>(pIpAddress->S_un.S_addr);
    DWORD dwNow = GetTickCount();
    uint32_t nMaxAttempts = pQServer->nPerIpConnectionLimit * 2 + 3;
    sPruneIpRateList(pQServer);
    CRITICAL_SECTION* lpCriticalSection = &pQServer->csClientLifecycle;
    EnterCriticalSection(lpCriticalSection);
    for (pRateEntry = pQServer->pIpRateListHead; pRateEntry; pRateEntry = pRateEntry->pNext) {
      if (d2_bits_as<_struct_1227>(pRateEntry->ipAddress.S_un.S_addr) == ipAddrBytes) {
        if (dwNow - pRateEntry->dwLastAttemptTick < 15000) {
          pRateEntry->nAttemptsInWindow++;
          if (pRateEntry->nAttemptsInWindow > nMaxAttempts) {
            LeaveCriticalSection(lpCriticalSection);
            return 0;
          }
        } else {
          pRateEntry->dwLastAttemptTick = dwNow;
          pRateEntry->nAttemptsInWindow = 1;
        }
      }
    }

    pRateEntry = D2_NEW_AT(D2QServerIpRateEntryStrc, ".\\Src\\QServer\\QServer.cpp", 0x553);
    pRateEntry->ipAddress.S_un.S_un_b = ipAddrBytes;
    pRateEntry->dwLastAttemptTick = dwNow;
    pRateEntry->nAttemptsInWindow = 1;
    pRateEntry->pNext = 0;
    if (!pQServer->pIpRateListHead) {
      pQServer->pIpRateListHead = pRateEntry;
    } else {
      pQServer->pIpRateListTail->pNext = pRateEntry;
    }

    pQServer->pIpRateListTail = pRateEntry;
    LeaveCriticalSection(lpCriticalSection);
    return 1;
}

static BOOL __stdcall SpamCheck(D2QServerClientConnectionStrc * pQServerClientConnectionStrc, D2QServerStrc * pQServer, int nBytes) {
    DWORD dwTickNow = GetTickCount();
    CRITICAL_SECTION* lpCriticalSection = &pQServerClientConnectionStrc->clientLock;
    EnterCriticalSection(lpCriticalSection);
    pQServerClientConnectionStrc->nSpamBytesAccum += nBytes;
    LeaveCriticalSection(lpCriticalSection);
    if ((uint32_t)pQServerClientConnectionStrc->nSpamBytesAccum > 1000) {
      int bMatchesFilter;
      bMatchesFilter = MatchesGameTokenFilter(pQServer, pQServerClientConnectionStrc->ipAddress.S_un.S_addr);
      return (uint32_t)(bMatchesFilter != 0);
    }
    if (!(dwTickNow - pQServerClientConnectionStrc->dwSpamWindowStartTick > 1000)) {
      return 1;
    }

    EnterCriticalSection(lpCriticalSection);
    pQServerClientConnectionStrc->dwSpamWindowStartTick = dwTickNow;
    if ((uint32_t)pQServerClientConnectionStrc->nSpamBytesAccum >= 200) {
      pQServerClientConnectionStrc->nSpamBytesAccum -= 200;
    } else {
      pQServerClientConnectionStrc->nSpamBytesAccum = 0;
    }
    LeaveCriticalSection(lpCriticalSection);
    return 1;
}

// Shuts down and frees QServer structure. Optionally broadcasts final packet to all clients before cleanup.
// Closes all worker threads, frees hash-map buckets, deletes critical sections, closes sockets, and invokes
// WSACleanup. Iterates through mode packet free list and hacklist free list to release all pooled
// allocations.
int __stdcall Shutdown(D2QServerStrc * pQServer, char * pBytes, int nSize) {
    if (!pQServer) {
      return 1;
    }
    if (pBytes) {
      BroadcastToAllClients(pQServer, pBytes, nSize);
    }
    if (pQServer->neD2GSConnectionType != CONNECTIONTYPE_SINGLEPLAYER && pQServer->neD2GSConnectionType != CONNECTIONTYPE_SINGLEPLAYERUNCAPPED) {
      if (pQServer->bUseNtLocalMode) {
        QServer::QServerNT::AwaitAndClose(pQServer);
      } else {
        QServer::QServer98::CloseAllConnections(pQServer);
      }
    }

    sFreeIpRateList(pQServer);
    sFreeHacklistBuckets(pQServer);
    ClearModePacketQueues(pQServer);
    SOCKET* pListenSocketSlot = pQServer->aListenSockets;
    int i = 4;
    do {
      if (*pListenSocketSlot != -1) {
        Safesock::CloseSocket(*pListenSocketSlot);
        *pListenSocketSlot = -1;
      }

      pListenSocketSlot++;
      i--;
    } while (i);

    WSACleanup();
    DeleteCriticalSection(&pQServer->csClientLifecycle);
    DeleteCriticalSection(&pQServer->csHacklist);
    DeleteCriticalSection(&pQServer->csWorkerTelemetry);
    D2QServerModePacketNodeStrc* pModePacketFreeNode = pQServer->pModePacketFreeList;
    while (pModePacketFreeNode) {
      pModePacketFreeNode = pQServer->pModePacketFreeList->pNext;
      D2_FREE_AT(pQServer->pModePacketFreeList, ".\\Src\\QServer\\QServer.cpp", 0x183);
      pQServer->pModePacketFreeList = pModePacketFreeNode;
    }

    D2QServerHacklistEntryStrc* pHacklistFreeEntry = pQServer->pHacklistEntryFreeList;
    while (pHacklistFreeEntry) {
      pHacklistFreeEntry = pQServer->pHacklistEntryFreeList->pNext;
      D2_FREE_AT(pQServer->pHacklistEntryFreeList, ".\\Src\\QServer\\QServer.cpp", 0x189);
      pQServer->pHacklistEntryFreeList = pHacklistFreeEntry;
    }

    D2_FREE_AT(pQServer->ppModePacketQueueHeads, ".\\Src\\QServer\\QServer.cpp", 0x18d);
    D2_FREE_AT(pQServer->ppModePacketQueueTails, ".\\Src\\QServer\\QServer.cpp", 0x18e);
    D2_FREE_AT(pQServer->ppIpConnCountBuckets, ".\\Src\\QServer\\QServer.cpp", 0x192);
    D2_FREE_AT(pQServer->ppHacklistBuckets, ".\\Src\\QServer\\QServer.cpp", 0x193);
    D2_FREE_AT(pQServer->pIpHashBuckets, ".\\Src\\QServer\\QServer.cpp", 0x195);
    DeleteCriticalSection(&pQServer->csTokenHash);
    D2_FREE_AT(pQServer->pQServerClientList, ".\\Src\\QServer\\QServer.cpp", 0x198);
    i = 0;
    if (TokenHashMapBucketSize > 0) {
      int nLockByteOffset;
      nLockByteOffset = 0;
      do {
        DeleteCriticalSection(&pQServer->pClientBucketLocks[nLockByteOffset]);
        i++;
        nLockByteOffset++;
      } while (i < TokenHashMapBucketSize);
    }

    D2_FREE_AT(pQServer->pClientBucketLocks, ".\\Src\\QServer\\QServer.cpp", 0x19c);
    D2_FREE_AT(pQServer, ".\\Src\\QServer\\QServer.cpp", 0x19f);
    return 1;
}

// Decrements pClient refcount via InterlockedDecrement. If zero: invokes optional cleanup callback at
// the server, removes client from server, and frees all queued packets.
void __fastcall RemoveClientAndClearLog(D2QServerStrc * pQServer, D2QServerClientConnectionStrc * pClient) {
    LONG lRefCount = InterlockedDecrement((LONG*)&pClient->nRefCount);
    if (lRefCount) {
      return;
    }
    if (pQServer->pfnOnClientFreedHook) {
      pQServer->pfnOnClientFreedHook(pQServer, pClient->nClientToken, ".\\Src\\QServer\\QServer.cpp", 0x37b);
    }

    sRemoveClient(pQServer, pClient->nClientToken);
    ClientPacketFreeAllPackets(pClient);
}

int __stdcall SendPacketByClientId(D2QServerStrc * pQServer, int nClientId, char * pBytes, uint32_t nSize) {
    BOOL nClientSendResult;
    if (!pQServer) {
      return 0;
    }
    if ((pQServer->neD2GSConnectionType == CONNECTIONTYPE_SINGLEPLAYER || pQServer->neD2GSConnectionType == CONNECTIONTYPE_SINGLEPLAYERUNCAPPED) && pQServer->pfnSinglePlayerSendHook) {
      int32_t nSinglePlayerSendResult;
      nSinglePlayerSendResult = pQServer->pfnSinglePlayerSendHook(pQServer, pBytes, nSize);
      return nSinglePlayerSendResult;
    }

    D2QServerClientConnectionStrc* pQServerClient = FindClientByClientId(pQServer, nClientId);
    if (pQServerClient && !pQServerClient->bClosePending) {
      if (pQServer->bUseNtLocalMode) {
        nClientSendResult = QServer::QServerNT::SendToClientLocal(pQServer, pQServerClient, pBytes, nSize);
        return nClientSendResult;
      }

      nClientSendResult = QServer::QServer98::SendToClientOnline(pQServer, pQServerClient, pBytes, nSize);
      return nClientSendResult;
    }

    return 0;
}

// Holds a critical section for its scope: the frame and unwind entry in CloseRemoteConnection.
class CQServerLock {
    CRITICAL_SECTION* m_pCritSect;
  public:
    CQServerLock(CRITICAL_SECTION* pCritSect) : m_pCritSect(pCritSect) { EnterCriticalSection(m_pCritSect); }
    ~CQServerLock() { LeaveCriticalSection(m_pCritSect); }
};

void __fastcall QSrvCloseRemoteConnection(D2QServerStrc * pQServer, int nClientId, char * szFile, int nLine) {
    CQServerLock tLock(&pQServer->csClientLifecycle);
    D2QServerClientConnectionStrc* pClient = FindClientByClientId(pQServer, nClientId);
    if (!pClient) {
      return;
    }

    EnterCriticalSection(&pClient->clientLock);
    if (pClient->bClosePending) {
      LeaveCriticalSection(&pClient->clientLock);
      return;
    }

    pClient->bClosePending = 1;
    int nCloseRc = Safesock::CloseSocket(pClient->socket);
    pClient->socket = -1;
    LeaveCriticalSection(&pClient->clientLock);
    if (nCloseRc) {
      LogManager::TraceToModuleLog("", "[QSrvCloseRemoteConnection] *** closesocket() err = %d ***", WSAGetLastError());
    }

    RemoveClientAndClearLog(pQServer, pClient);
    if (nCloseRc == -1) {
      WSAGetLastError();
    }
}

void __stdcall QSHackList(D2QServerStrc * pQServer, int nClientId, char * szFile, int nLine) {
    D2QServerClientConnectionStrc* pClientConn;
    if (!pQServer->bUseQServerHack) {
      return;
    }

    uint32_t nHashBucket = pQServer->nClientHashMask & nClientId;
    EnterCriticalSection(pQServer->pClientBucketLocks + nHashBucket);
    for (pClientConn = pQServer->pQServerClientList[nHashBucket]; pClientConn && pClientConn->nClientToken != nClientId; pClientConn = pClientConn->pNextByToken) {}

    LeaveCriticalSection(pQServer->pClientBucketLocks + nHashBucket);
    if (!pClientConn) {
      LogManager::TraceToModuleLog("HACK", "[HACKLIST]  Couldn\'t hacklist client %d (closed) from FILE:%s  LINE:%d", nClientId, szFile, nLine);
      return;
    }

    _struct_1227 sClientIpAddr = pClientConn->ipAddress.S_un.S_un_b;
    char* szLogFile = szFile;
    int nLogLine = nLine;
    LogManager::TraceToModuleLog("HACK", "[HACKLIST]  IP:%s  QSHackList() from FILE:%s  LINE:%d", inet_ntoa((in_addr)sClientIpAddr), szLogFile, nLogLine);
    QSrvCloseRemoteConnection(pQServer, nClientId, szFile, nLine);
    BanIpAddress(pQServer, szFile, (uint32_t)d2_bits_of(sClientIpAddr), nLine);
}

void __stdcall QSHackListIP(D2QServerStrc * pQServer, uint32_t nIpAddress, char * szFile, int nLine) {
    D2QServerClientConnectionStrc* pClientConn;
    char* szLogFile;
    if (!pQServer->bUseQServerHack) {
      return;
    }

    uint32_t nHashIdx = pQServer->nClientHashMask & nIpAddress;
    EnterCriticalSection(&pQServer->csTokenHash);
    for (pClientConn = pQServer->pIpHashBuckets[nHashIdx]; pClientConn && pClientConn->ipAddress.S_un.S_addr != nIpAddress; pClientConn = pClientConn->pNextByIpHash) {}

    LeaveCriticalSection(&pQServer->csTokenHash);
    if (pClientConn) {
      QSrvCloseRemoteConnection(pQServer, pClientConn->nClientToken, szFile, nLine);
    } else {
      szLogFile = inet_ntoa((in_addr)nIpAddress);
      LogManager::TraceToModuleLog("HACK", "[HACKLIST]  Client %s is already closed", szLogFile);
    }

    LogManager::TraceToModuleLog("HACK", "[HACKLIST]  IP:%s  QSHackListIP() from FILE:%s  LINE:%d", inet_ntoa((in_addr)nIpAddress), szFile, nLine);
    BanIpAddress(pQServer, szFile, nIpAddress, nLine);
}

void __stdcall QSrvCloseRemoteConnectionThunk(D2QServerStrc * pQServer, int nClientId, char * szText, int nLine) {
    QSrvCloseRemoteConnection(pQServer, nClientId, szText, nLine);
}

void __stdcall QSDisconnectIP(D2QServerStrc * pQServer, in_addr addr, char * szText, int nLine) {
    D2QServerClientConnectionStrc* pFoundClient;
    uint32_t nBucket = pQServer->nClientHashMask & (uint32_t)addr.S_un;
    EnterCriticalSection(&pQServer->csTokenHash);
    for (pFoundClient = pQServer->pIpHashBuckets[nBucket]; pFoundClient && (_union_1226)pFoundClient->ipAddress.S_un.S_addr != addr.S_un; pFoundClient = pFoundClient->pNextByIpHash) {}

    LeaveCriticalSection(&pQServer->csTokenHash);
    if (pFoundClient) {
      QSrvCloseRemoteConnection(pQServer, pFoundClient->nClientToken, szText, nLine);
    } else {
      LogManager::TraceToModuleLog("HACK", "[HACKLIST]  Client %s is already closed", inet_ntoa(addr));
    }

    LogManager::TraceToModuleLog("HACK", "[HACKLIST]  IP:%s  QSDisconnectIP() from FILE:%s  LINE:%d", inet_ntoa(addr), szText, nLine);
}

static void __stdcall HacklDisconnectAndBanClient(int nClientToken, char * pReason, int nLine, D2QServerStrc * pQServerStrc) {
    if (!pQServerStrc->bUseQServerHack) {
      return;
    }

    uint32_t nBucketIdx = pQServerStrc->nClientHashMask & nClientToken;
    EnterCriticalSection(pQServerStrc->pClientBucketLocks + nBucketIdx);
    D2QServerClientConnectionStrc* pFoundClient = pQServerStrc->pQServerClientList[nBucketIdx];
    uint32_t ipAddrBytes = 0;
    for (; pFoundClient; pFoundClient = pFoundClient->pNextByToken) {
      if (pFoundClient->nClientToken == nClientToken) {
        ipAddrBytes = pFoundClient->ipAddress.S_un.S_addr;
        break;
      }
    }

    LeaveCriticalSection(pQServerStrc->pClientBucketLocks + nBucketIdx);
    QSrvCloseRemoteConnection(pQServerStrc, nClientToken, pReason, nLine);
    if (!ipAddrBytes) {
      return;
    }

    BanIpAddress(pQServerStrc, pReason, ipAddrBytes, nLine);
}

int __fastcall QSBanByAddr(D2QServerStrc * pQServer, in_addr * pAddr, char * szFile, int32_t nLine) {
    D2QServerClientConnectionStrc* pFoundClient;
    uint32_t nIpAddr = pAddr->S_un.S_addr;
    uint32_t nHashIdx = pQServer->nClientHashMask & nIpAddr;
    EnterCriticalSection(&pQServer->csTokenHash);
    for (pFoundClient = pQServer->pIpHashBuckets[nHashIdx]; pFoundClient && pFoundClient->ipAddress.S_un.S_addr != nIpAddr; pFoundClient = pFoundClient->pNextByIpHash) {}

    LeaveCriticalSection(&pQServer->csTokenHash);
    if (!pFoundClient) {
      return 1;
    }

    int nBanCheck = MatchesGameTokenFilter(pQServer, pFoundClient->ipAddress.S_un.S_addr);
    if (nBanCheck) {
      return 1;
    }

    char* szIpStr = inet_ntoa(*pAddr);
    LogManager::TraceToModuleLog("HACK", "[HACKLIST]  Client %d at %s banned via QSBanByAddr()", pFoundClient->nClientToken, szIpStr);
    HacklDisconnectAndBanClient(pFoundClient->nClientToken, ".\\Src\\QServer\\QServer.cpp", 0x584, pQServer);
    return 1;
}

void __fastcall QSrvProcessMsg(D2QServerStrc * pQServer, D2QServerClientConnectionStrc * pClient) {
    int nPayloadStart = 0;
    uint32_t nPacketEnd = 0;
    int nQueueModeIdx = 0;
    int nSpamCharge = 0;
    while (pQServer->pfnPacketClassifier) {
      EnterCriticalSection(&pClient->clientLock);
      uint32_t nByteCount = pClient->nBytesRead;
      LeaveCriticalSection(&pClient->clientLock);
      int32_t nClassifyResult = pQServer->pfnPacketClassifier((uint8_t*)pClient->aRecvBuffer, nByteCount, &nPacketEnd, &nPayloadStart, &nQueueModeIdx, &nSpamCharge, pClient->nClientToken, pClient->nServerToken, pClient->ipAddress.S_un.S_addr);
      switch (nClassifyResult) {
        case 2:
          if (pQServer->bUseQServerHack && !SpamCheck(pClient, pQServer, nSpamCharge)) {
            LogManager::TraceToModuleLog("HACK", "[HACKLIST]  User at %s banned due to sQSSpamCheck in QSrvProcessMsg", inet_ntoa(pClient->ipAddress));
            HacklDisconnectAndBanClient(pClient->nClientToken, ".\\Src\\QServer\\QServer.cpp", 0x649, pQServer);
            return;
          }
          break;
        case 3:
          return;
        case 4:
          LogManager::TraceToModuleLog("HACK", "[HACKLIST]  User at %s banned due to PACKET_INVALID in QSrvProcessMsg", inet_ntoa(pClient->ipAddress));
          HacklDisconnectAndBanClient(pClient->nClientToken, ".\\Src\\QServer\\QServer.cpp", 0x635, pQServer);
          return;
      }

      if (nClassifyResult != 5) {
        D2QServerModePacketNodeStrc* pPacketNode;
        if (pQServer->pModePacketFreeList) {
          EnterCriticalSection(&pQServer->csClientLifecycle);
          pPacketNode = pQServer->pModePacketFreeList;
          if (pPacketNode) {
            pQServer->pModePacketFreeList = pPacketNode->pNext;
          } else {
            pPacketNode = D2_NEW_AT(D2QServerModePacketNodeStrc, ".\\Src\\QServer\\QServer.cpp", 0x664);
          }
          LeaveCriticalSection(&pQServer->csClientLifecycle);
        } else {
          pPacketNode = D2_NEW_AT(D2QServerModePacketNodeStrc, ".\\Src\\QServer\\QServer.cpp", 0x66d);
        }

        int nPayloadSize = nPacketEnd - nPayloadStart;
        if (nPayloadSize > 0) {
          EnterCriticalSection(&pClient->clientLock);
          memcpy(pPacketNode->aPacketPayload, pClient->aRecvBuffer + nPayloadStart, nPayloadSize);
          LeaveCriticalSection(&pClient->clientLock);
        } else {
          *(uint8_t*)&pPacketNode->nClientToken = 0;
        }

        pPacketNode->nPacketPayloadSize = nPayloadSize;
        pPacketNode->dwEnqueueTick = GetTickCount();
        pPacketNode->pNext = nullptr;
        pPacketNode->nClientToken = pClient->nClientToken;
        if (nQueueModeIdx >= pQServer->nModeCount) {
          ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x6a1);
          exit(-1);
        }

        EnterCriticalSection(&pQServer->csClientLifecycle);
        D2QServerModePacketNodeStrc* pTail = pQServer->ppModePacketQueueTails[nQueueModeIdx];
        if (!pTail) {
          pQServer->ppModePacketQueueHeads[nQueueModeIdx] = pPacketNode;
        } else {
          pTail->pNext = pPacketNode;
        }

        pQServer->ppModePacketQueueTails[nQueueModeIdx] = pPacketNode;
        LeaveCriticalSection(&pQServer->csClientLifecycle);
      }

      EnterCriticalSection(&pClient->clientLock);
      pClient->nBytesRead -= nPacketEnd;
      if ((int)(pClient->nBytesRead + nPacketEnd) > 0x5b4) {
        ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x6ad);
        exit(-1);
      }

      memmove(pClient->aRecvBuffer, pClient->aRecvBuffer + nPacketEnd, pClient->nBytesRead);
      LeaveCriticalSection(&pClient->clientLock);
      nPayloadStart = 0;
      nPacketEnd = 0;
      nQueueModeIdx = 0;
      nSpamCharge = 0;
    }
}

} // namespace Fog::Src