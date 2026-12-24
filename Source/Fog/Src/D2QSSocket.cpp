#include "Source/Fog/Src/D2QSSocket.h"
#include "Source/Fog/D2QSSocketStrc.h"
#include "Source/Fog/Memory.h"
#include "Source/Fog/Src/D2QSQueue.h"
#include "Source/Fog/Src/ErrorManager.h"
#include "Source/Fog/Src/Safesock.h"
#include "Source/Storm/Storm.h"
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_AT
#define D2_NEW_AT(T, szFile, nLine) ((T*)D2_ALLOC_AT(sizeof(T), (szFile), (nLine)))
#endif

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_DEFINED_FN_fpD2QSSocketPacketHandler
#define D2_DEFINED_FN_fpD2QSSocketPacketHandler
typedef int (__fastcall *fpD2QSSocketPacketHandler)(uint8_t * pPacketBuf, int nPacketSize, void * pContext);
#endif

namespace Fog::Src::D2QSSocket {

void __stdcall SetCallbackHandler1(D2QSSocketStrc * pQSSocket, void * fpCallback, void * pContext) {
    if (!pQSSocket) {
      return;
    }

    pQSSocket->pfnPacketHandler = (fpD2QSSocketPacketHandler)fpCallback;
    pQSSocket->pHandlerContext = pContext;
}

int __fastcall MCPSendPacketToSafesocket(D2NetDataStrc * pSafesocket, char * pBytes, uint32_t nSize) {
    if (!pSafesocket || pSafesocket->bBlocked) {
      return -1;
    }

    LPCRITICAL_SECTION lpCriticalSection = &pSafesocket->pSync;
    EnterCriticalSection(lpCriticalSection);
    int nResult;
    int nBytesSent = send(pSafesocket->hSocket, pBytes, nSize, 0);
    if (nBytesSent == -1) {
      int nWSAError = WSAGetLastError();
      pSafesocket->nWSALastError = nWSAError;
      if (nWSAError == 0x2733) {
        nResult = 0;
      } else {
        pSafesocket->nError = 4;
        return -1;
      }
    } else {
      nResult = nBytesSent;
    }

    LeaveCriticalSection(lpCriticalSection);
    return nResult;
}

BOOL __stdcall SendWithTimeout(D2QSSocketStrc * pQSSocket, char * pBuffer, uint16_t nLength) {
    D2NetDataStrc* pSafesock = pQSSocket ? pQSSocket->pSafesock : 0;
    if (pSafesock && pSafesock->bConnected) {
      int32_t nBytesSent = 0;
      Safesock::SafesockEnterCriticalSection(pSafesock);
      if (pBuffer && nLength) {
        nBytesSent = Safesock::WSASocket2SendOrCloseOnTimeout(pQSSocket->pSafesock, pBuffer, nLength);
      }

      Safesock::LeaveCriticalSectionSafesock(pQSSocket->pSafesock);
      return nLength == (uint16_t)nBytesSent;
    }

    return 0;
}

int __stdcall ReadBytesFromSocket(D2QSSocketStrc * pMCPQSocket, char * pOutBuf, int nMaxBytes) {
    if (!pMCPQSocket) {
      return 0;
    }

    uint32_t nBytesRead = D2QSQueue::D2QSQueueDequeue(&pMCPQSocket->aQueue, pOutBuf, nMaxBytes);
    return nBytesRead;
}

static int __stdcall ProcessReceivedData(D2QSSocketStrc * pQServerStrc, void * pBuffer, int nBufferSize) {
    uint8_t* pCursor = (uint8_t*)pBuffer;
    int nRemaining;
    int nPacketSize;
    int nHeaderSize;
    while (nRemaining = (int)((uint8_t*)pBuffer - pCursor + nBufferSize), nPacketSize = *(uint16_t*)(pCursor + pQServerStrc->nSizeFieldOffset), nHeaderSize = pQServerStrc->nHeaderSize, nRemaining >= nHeaderSize && nRemaining >= nPacketSize) {
      if (nPacketSize >= 0x2064) {
        ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0xfb);
        exit(-1);
      }

      uint8_t* pPayload = pCursor + nHeaderSize;
      uint16_t nPayloadSize = (uint16_t)(nPacketSize - nHeaderSize);
      if (pQServerStrc->pfnPacketHandler) {
        if (IsBadCodePtr((FARPROC)pQServerStrc->pfnPacketHandler)) {
          ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x101);
          exit(-1);
        }

        int bHandled;
        if (pQServerStrc->nSizeFieldOffset > 0) {
          bHandled = pQServerStrc->pfnPacketHandler(pCursor, nPacketSize, pQServerStrc->pHandlerContext);
        } else {
          bHandled = pQServerStrc->pfnPacketHandler(pPayload, nPayloadSize, pQServerStrc->pHandlerContext);
        }
        if (!bHandled) {
          if (pQServerStrc->nSizeFieldOffset > 0) {
            D2QSQueue::EnqueueMessage(&pQServerStrc->aQueue, pCursor, nPacketSize);
          } else {
            D2QSQueue::EnqueueMessage(&pQServerStrc->aQueue, pPayload, nPayloadSize);
          }

          SetEvent(pQServerStrc->pEvent);
        }
      } else {
        D2QSQueue::EnqueueMessage(&pQServerStrc->aQueue, pPayload, nPayloadSize);
        SetEvent(pQServerStrc->pEvent);
      }

      pCursor += nPacketSize;
    }

    int nLeft = (int)((uint8_t*)pBuffer - pCursor + nBufferSize);
    memcpy(pBuffer, pCursor, nLeft);
    return nLeft;
}

static void __stdcall BlockSocket(D2QSSocketStrc * pQSSocketStrc) {
    if (!pQSSocketStrc) {
      return;
    }

    D2NetDataStrc* pSafesock = pQSSocketStrc->pSafesock;
    if (!(pSafesock && pSafesock->hSocketThread)) {
      return;
    }

    pQSSocketStrc->bStopRequested = 1;
    EnterCriticalSection(&pSafesock->pSync);
    pQSSocketStrc->pSafesock->bBlocked = 1;
    LeaveCriticalSection(&pQSSocketStrc->pSafesock->pSync);
}

// Thread-safe socket close with critical section protection
static void __stdcall CloseSocket(D2QSSocketStrc * pQServer) {
    if (!pQServer) {
      return;
    }

    D2NetDataStrc* pSafesock = pQServer->pSafesock;
    if (!(pSafesock && pSafesock->bConnected && pSafesock->hSocket)) {
      return;
    }

    EnterCriticalSection(&pSafesock->pSync);
    Safesock::CloseSocket(pQServer->pSafesock->hSocket);
    pQServer->pSafesock->hSocket = -1;
    pQServer->pSafesock->bConnected = 0;
    LeaveCriticalSection(&pQServer->pSafesock->pSync);
}

// Socket receive loop, passed as thread proc to Fog::Safesock::Create_Flag0
int __stdcall ReceiveLoopCallback(D2QSSocketStrc * pQSSocket) {
    uint32_t nBytesRecv;
    uint32_t nBufferSpace;
    int nWsaError;
    int nSocketStatus;
    char aRecvBuffer[8296];
    int nPendingOffset;
    nPendingOffset = 0;
    D2NetDataStrc* pSafesock;
    pSafesock = pQSSocket->pSafesock;
    while (!pSafesock) {
      if (pQSSocket->bStopRequested) {
        goto cleanup;
      }

      Sleep(0);
      pSafesock = pQSSocket->pSafesock;
    }

    int nPollResult;
    nPollResult = pQSSocket->bStopRequested;
    while (!nPollResult && (pSafesock = pQSSocket->pSafesock) && pSafesock->bConnected && !pSafesock->bBlocked && !pSafesock->nError) {
      nPollResult = Safesock::PollReadReady(pSafesock);
      if (!pQSSocket->pSafesock || pQSSocket->pSafesock->bBlocked) {
        break;
      }
      if (nPollResult) {
        while (!pQSSocket->bStopRequested) {

          nBufferSpace = 0x2064 - nPendingOffset;
          nBytesRecv = Safesock::WSASocket2Read(pQSSocket->pSafesock, aRecvBuffer + nPendingOffset, nBufferSpace);
          Safesock::GetSocketStatusAndWsaResultToArguments(pQSSocket->pSafesock, &nSocketStatus, &nWsaError);
          if (nSocketStatus || !nBytesRecv || nBytesRecv == -1) {
            pSafesock = pQSSocket->pSafesock;
            if (pSafesock && pSafesock->bConnected && pSafesock->hSocket) {
              EnterCriticalSection(&pSafesock->pSync);
              Safesock::CloseSocket(pQSSocket->pSafesock->hSocket);
              pQSSocket->pSafesock->hSocket = -1;
              pQSSocket->pSafesock->bConnected = 0;
              LeaveCriticalSection(&pQSSocket->pSafesock->pSync);
            }

            return 0;
          }

          nPendingOffset = ProcessReceivedData(pQSSocket, aRecvBuffer, nBytesRecv + nPendingOffset);
          if (nBytesRecv < nBufferSpace) {
            break;
          }
        }
      }

      nPollResult = pQSSocket->bStopRequested;
    }

    cleanup:
    CloseSocket(pQSSocket);
    return 0;
}

// lpStartAddress parameter of CreateThread
DWORD __stdcall ThreadEntryPoint(D2QSSocketStrc * lpThreadParam) {
    D2NetDataStrc* pSafesock = Safesock::CreateBlocking(lpThreadParam->szIpAddress, lpThreadParam->nPort, (LPTHREAD_START_ROUTINE)ReceiveLoopCallback, lpThreadParam, lpThreadParam->szName);
    lpThreadParam->pSafesock = pSafesock;
    return 1;
}

void __stdcall MCPCreateConnectionThread(D2QSSocketStrc * NET_MCP_CLIENT_D2QSSocket) {
    if (!(NET_MCP_CLIENT_D2QSSocket && !NET_MCP_CLIENT_D2QSSocket->hThread)) {
      return;
    }

    NET_MCP_CLIENT_D2QSSocket->bStopRequested = 0;
    HANDLE hHandle = CreateEventA((LPSECURITY_ATTRIBUTES)0x0, 0, 0, (LPCSTR)0x0);
    NET_MCP_CLIENT_D2QSSocket->pEvent = hHandle;
    hHandle = CreateThread((LPSECURITY_ATTRIBUTES)0x0, 0, (LPTHREAD_START_ROUTINE)ThreadEntryPoint, NET_MCP_CLIENT_D2QSSocket, 0, &NET_MCP_CLIENT_D2QSSocket->dwThreadId);
    NET_MCP_CLIENT_D2QSSocket->hThread = hHandle;
    DWORD dwWaitResult = WaitForSingleObject(hHandle, 0);
    while (dwWaitResult) {
      Sleep(10);
      dwWaitResult = WaitForSingleObject(NET_MCP_CLIENT_D2QSSocket->hThread, 0);
    }
}

HANDLE __stdcall Init(D2QSSocketStrc * pQSSocket) {
    if (!pQSSocket) {
      return nullptr;
    }
    if (pQSSocket->hThread) {
      return nullptr;
    }

    pQSSocket->bStopRequested = 0;
    HANDLE hHandle = CreateEventA((LPSECURITY_ATTRIBUTES)0x0, 0, 0, (LPCSTR)0x0);
    pQSSocket->pEvent = hHandle;
    hHandle = CreateThread((LPSECURITY_ATTRIBUTES)0x0, 0, (LPTHREAD_START_ROUTINE)ThreadEntryPoint, pQSSocket, 0, &pQSSocket->dwThreadId);
    pQSSocket->hThread = hHandle;
    return hHandle;
}

void __stdcall BlockSocketIfValid(D2QSSocketStrc * pQSSocket) {
    if (!pQSSocket) {
      return;
    }

    BlockSocket(pQSSocket);
}

D2QSSocketStrc * __stdcall D2QSSocketInit(char * szIpAddress, int nPort, char * szName) {
    if (!szIpAddress) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x242);
      exit(-1);
    } else {
      D2QSSocketStrc* pD2QSSocket;
      int nLen = (int)strlen(szIpAddress);
      if (!((uint32_t)nLen < 0x103)) {
        ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x243);
        exit(-1);
      }

      pD2QSSocket = D2_NEW_AT(D2QSSocketStrc, ".\\Src\\D2QSSocket.cpp", 0x245);
      if (pD2QSSocket) {
        memset(pD2QSSocket, 0, sizeof(*pD2QSSocket));
        Storm::Source::SSTR::SStrCopy(pD2QSSocket->szIpAddress, szIpAddress, sizeof(pD2QSSocket->szIpAddress));
        if (szName) {
          Storm::Source::SSTR::SStrCopy(pD2QSSocket->szName, szName, 4);
        } else {
          szName = "UNKNOWN";
          Storm::Source::SSTR::SStrCopy(pD2QSSocket->szName, szName, sizeof(pD2QSSocket->szName));
        }

        pD2QSSocket->nPort = nPort;
        D2QSQueue::Init(&pD2QSSocket->aQueue);
        pD2QSSocket->nHeaderSize = 2;
        pD2QSSocket->nSizeFieldOffset = 0;
      }

      return pD2QSSocket;
    }
}

void __stdcall FreeD2QSSocket(D2QSSocketStrc * pSocket) {
    if (!pSocket) {
      return;
    }

    BlockSocket(pSocket);
    D2QSQueue::Free(&pSocket->aQueue);
    D2NetDataStrc* pNetData = pSocket->pSafesock;
    if (pNetData && pNetData->hSocketThread) {
      Safesock::Free(pNetData);
      pSocket->pSafesock = 0;
    }

    D2_FREE_AT(pSocket, ".\\Src\\D2QSSocket.cpp", 0x27c);
}

D2NetDataStrc * __stdcall GetSafesock(D2QSSocketStrc * pQSSocket) {
    if (!pQSSocket) {
      return nullptr;
    }

    return pQSSocket->pSafesock;
}

int __stdcall MCPSendPacketToQSocket(D2QSSocketStrc * pQSocket, char * pBytes, uint16_t nSize) {
    int nResult;
    if (pQSocket) {
      D2NetDataStrc* pSafesocket;
      pSafesocket = pQSocket->pSafesock;
      if (pSafesocket && pSafesocket->bConnected) {
        nResult = MCPSendPacketToSafesocket(pSafesocket, pBytes, (uint32_t)nSize);
        return nResult;
      }
    }

    return -1;
}

int32_t __stdcall MCPSend(D2QSSocketStrc * pQSocket, char * pBytes, uint16_t nDataSizeNoHeader) {
    uint32_t nTotalSendSize;
    uint8_t abLenHeader[4];
    uint8_t aSendBuf[8292];
    if (!pQSocket || !pQSocket->pSafesock || !pQSocket->pSafesock->bConnected) {
      return -1;
    }
    if (pQSocket->nHeaderSize == 4 && pQSocket->nSizeFieldOffset == 2) {
      if (!pBytes || (uint16_t)(nDataSizeNoHeader - 1) > 0x205e) {
        ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x5d);
        exit(-1);
      }

      Storm::Source::SMem::SMemCopy(aSendBuf + 3, pBytes, nDataSizeNoHeader - 1);
      *(uint16_t*)&abLenHeader[2] = nDataSizeNoHeader + 3;
      abLenHeader[1] = *pBytes;
      abLenHeader[0] = (uint8_t)pQSocket->nHeaderLeadByte;
      Storm::Source::SMem::SMemCopy(aSendBuf, abLenHeader, sizeof(abLenHeader));
      nTotalSendSize = nDataSizeNoHeader + 3;
    } else {
      *(uint16_t*)(char*)&abLenHeader = nDataSizeNoHeader + 2;
      if ((uint16_t)*(uint16_t*)(char*)&abLenHeader >= 0x2064) {
        ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x71);
        exit(-1);
      }

      Storm::Source::SMem::SMemCopy(aSendBuf, abLenHeader, 2);
      if (!pBytes) {
        nDataSizeNoHeader = 0;
      }

      nTotalSendSize = nDataSizeNoHeader + 2;
      if (pBytes && nTotalSendSize < 0x2064) {
        Storm::Source::SMem::SMemCopy(aSendBuf + 2, pBytes, nDataSizeNoHeader);
      }
    }

    int nSendResult = MCPSendPacketToQSocket(pQSocket, (char*)aSendBuf, (uint16_t)nTotalSendSize);
    return nSendResult + (nDataSizeNoHeader - nTotalSendSize);
}

} // namespace Fog::Src::D2QSSocket