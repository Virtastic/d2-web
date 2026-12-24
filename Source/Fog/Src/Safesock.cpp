#include "Source/Fog/Src/Safesock.h"
#include "Source/Fog/D2QSSocketStrc.h"
#include "Source/Fog/Memory.h"
#include "Source/Fog/Src/ErrorManager.h"
#include "Source/Fog/Src/LogManager.h"
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_AT
#define D2_NEW_AT(T, szFile, nLine) ((T*)D2_ALLOC_AT(sizeof(T), (szFile), (nLine)))
#endif

static char gszLocalIp[256] = {};

namespace Fog::Src::Safesock {

int __fastcall CloseSocket(SOCKET hSocket) {
    int nResult = closesocket(hSocket);
    return nResult;
}

BOOL __stdcall StartUp() {
    WSADATA wsaData;
    int nResult = WSAStartup(0x101, &wsaData);
    return (uint32_t)!nResult;
}

int __stdcall WSACleanup() {
    return ::WSACleanup();
}

D2NetDataStrc * __fastcall Create(char * szHostName, u_short nPort, LPTHREAD_START_ROUTINE pThreadProc, LPVOID pThreadParam, char * szConnectionAlias, uint32_t dwFlags) {
    WSADATA wsaData;
    int nNoDelayOpt;
    int nKeepAliveOpt;
    int nSendTimeout;
    u_long nNonBlockArg;
    int nResult;
    D2NetDataStrc* pSafesockStrc = D2_NEW_AT(D2NetDataStrc, ".\\Src\\Safesock.cpp", 0xcc);
    memset(pSafesockStrc, 0, sizeof(*pSafesockStrc));
    if (szConnectionAlias) {
      Storm::Source::SSTR::SStrCopy(pSafesockStrc->szHost, szConnectionAlias, sizeof(pSafesockStrc->szHost));
    } else {
      Storm::Source::SSTR::SStrCopy(pSafesockStrc->szHost, "UNKNOWN", sizeof(pSafesockStrc->szHost));
    }

    InitializeCriticalSection(&pSafesockStrc->pSync);
    nResult = WSAStartup(0x101, &wsaData);
    if (nResult) {
      pSafesockStrc->nWSALastError = nResult;
      pSafesockStrc->nError = 1;
      DeleteCriticalSection(&pSafesockStrc->pSync);
      D2_FREE_AT(pSafesockStrc, ".\\Src\\Safesock.cpp", 0xdf);
      return nullptr;
    }

    SOCKET hSocket = socket(AF_INET, SOCK_STREAM, 0);
    pSafesockStrc->hSocket = hSocket;
    if (hSocket == INVALID_SOCKET) {
      nResult = WSAGetLastError();
      pSafesockStrc->nWSALastError = nResult;
      pSafesockStrc->nError = 2;
      DeleteCriticalSection(&pSafesockStrc->pSync);
      D2_FREE_AT(pSafesockStrc, ".\\Src\\Safesock.cpp", 0xf3);
      return nullptr;
    }

    nNoDelayOpt = 1;
    setsockopt(hSocket, IPPROTO_TCP, TCP_NODELAY, (const char*)&nNoDelayOpt, sizeof(nNoDelayOpt));
    nKeepAliveOpt = 1;
    setsockopt(hSocket, SOL_SOCKET, SO_KEEPALIVE, (const char*)&nKeepAliveOpt, sizeof(nKeepAliveOpt));
    nSendTimeout = 3000;
    setsockopt(hSocket, SOL_SOCKET, SO_SNDTIMEO, (const char*)&nSendTimeout, sizeof(nSendTimeout));

    if (dwFlags & 1) {
      nNonBlockArg = 1;
      ioctlsocket(hSocket, FIONBIO, &nNonBlockArg);
    }

    pSafesockStrc->bInit = 1;
    sockaddr_in connectAddr;
    memset(&connectAddr, 0, sizeof(connectAddr));
    connectAddr.sin_family = AF_INET;
    u_short nPortBE = ntohs(nPort);
    connectAddr.sin_port = nPortBE;
    connectAddr.sin_addr = inet_addr(szHostName);
    nResult = connect(hSocket, (sockaddr*)&connectAddr, sizeof(connectAddr));
    if (nResult == SOCKET_ERROR) {
      nResult = WSAGetLastError();
      if (!(dwFlags & 1) || (nResult != WSAEWOULDBLOCK && nResult != WSAEINPROGRESS)) {
        pSafesockStrc->nWSALastError = nResult;
        pSafesockStrc->nError = 3;
        DeleteCriticalSection(&pSafesockStrc->pSync);
        D2_FREE_AT(pSafesockStrc, ".\\Src\\Safesock.cpp", 0x123);
        return nullptr;
      }
    }
    if (!(dwFlags & 1)) {
      pSafesockStrc->bConnected = 1;
      pSafesockStrc->bInit = 0;
    }
    if (gszLocalIp[0] == '\0' || !inet_addr(gszLocalIp)) {
      sockaddr_in sockName;
      int nSockNameLen = sizeof(sockName);
      nResult = getsockname(hSocket, (sockaddr*)&sockName, &nSockNameLen);
      if (nResult != SOCKET_ERROR) {
        char* pSrcIp;
        pSrcIp = inet_ntoa(sockName.sin_addr);
        strcpy(gszLocalIp, pSrcIp);
      }
    }
    if (pThreadProc) {
      pSafesockStrc->hSocketThread = CreateThread((LPSECURITY_ATTRIBUTES)0x0, 0, pThreadProc, pThreadParam, 0, (LPDWORD)&pSafesockStrc->lpThreadId);
    }

    return pSafesockStrc;
}

void __fastcall Free(D2NetDataStrc * pNetData) {
    CRITICAL_SECTION* lpCriticalSection = &pNetData->pSync;
    EnterCriticalSection(lpCriticalSection);
    pNetData->bBlocked = 1;
    LeaveCriticalSection(lpCriticalSection);
    if (pNetData->hSocketThread) {
      WaitForSingleObject(pNetData->hSocketThread, 5000);
    }
    if (pNetData->hSocketThread) {
      CloseHandle(pNetData->hSocketThread);
      pNetData->hSocketThread = nullptr;
    }

    SOCKET hSocket = pNetData->hSocket;
    if (hSocket != -1) {
      int nResult;
      pNetData->hSocket = -1;
      pNetData->bConnected = 0;
      nResult = closesocket(hSocket);
      if (nResult == -1) {
        nResult = WSAGetLastError();
        pNetData->nWSALastError = nResult;
        pNetData->nError = 5;
      }
    }

    DeleteCriticalSection(lpCriticalSection);
    D2_FREE_AT(pNetData, ".\\Src\\Safesock.cpp", 0x183);
}

int32_t __fastcall WSASocket2Read(D2NetDataStrc * pNetData, char * pBuffer, uint32_t nSize) {
    int nWSAError;
    if (pNetData && !pNetData->bBlocked) {
      int nBytesRead;
      EnterCriticalSection(&pNetData->pSync);
      nBytesRead = recv(pNetData->hSocket, pBuffer, nSize, 0);
      LeaveCriticalSection(&pNetData->pSync);
      if (nBytesRead <= 0) {
        nWSAError = WSAGetLastError();
        pNetData->nWSALastError = nWSAError;
        pNetData->nError = 4;
      }

      return nBytesRead;
    }

    return 0;
}

int32_t __fastcall WSASocket2Send(D2NetDataStrc * pNetData, char * pBytes, uint32_t nSize) {
    if (!pNetData || pNetData->bBlocked) {
      return 0;
    }

    EnterCriticalSection(&pNetData->pSync);
    int nResult;
    int nBytesSent = send(pNetData->hSocket, pBytes, nSize, 0);
    if (nBytesSent == nSize) {
      nResult = nBytesSent;
    } else if (nBytesSent == SOCKET_ERROR) {
      pNetData->nWSALastError = WSAGetLastError();
      if (pNetData->nWSALastError == WSAEWOULDBLOCK) {
        nResult = 0;
      } else {
        pNetData->nError = 4;
        nResult = -1;
      }
    } else {
      pNetData->nWSALastError = WSAGetLastError();
      pNetData->nError = 4;
      nResult = 0;
    }

    LeaveCriticalSection(&pNetData->pSync);
    return nResult;
}

int32_t __fastcall WSASocket2SendOrCloseOnTimeout(D2NetDataStrc * pNetData, char * pBytes, uint32_t nSize) {
    int nBytesSent = send(pNetData->hSocket, pBytes, nSize, 0);
    int nWSAError = WSAGetLastError();
    if (nBytesSent == -1 && nWSAError == 0x274c) {
      nBytesSent = 0;
      LogManager::LogFileWriteStringToFile("ERROR: Disconnecting socket due to WSAETIMEDOUT\n");
      closesocket(pNetData->hSocket);
    }

    return nBytesSent;
}

void __fastcall SafesockEnterCriticalSection(D2NetDataStrc * pNetData) {
    EnterCriticalSection(&pNetData->pSync);
}

// Leaves the critical section embedded within the safesock structure. Thin wrapper around Win32 LeaveCriticalSection.
void __fastcall LeaveCriticalSectionSafesock(D2NetDataStrc * pSafesockStrc) {
    LeaveCriticalSection(&pSafesockStrc->pSync);
}

int __fastcall PollReadReady(D2NetDataStrc * pNetData) {
    fd_set readFds;
    fd_set exceptFds;
    timeval selectTimeout;
    if (!(pNetData && !pNetData->bBlocked && pNetData->bConnected)) {
      return 0;
    }

    readFds.fd_array[0] = pNetData->hSocket;
    readFds.fd_count = 1;
    exceptFds.fd_count = 1;
    selectTimeout.tv_sec = 0;
    selectTimeout.tv_usec = 100000;
    exceptFds.fd_array[0] = readFds.fd_array[0];
    int nResult = select(0x40, &readFds, nullptr, &exceptFds, &selectTimeout);
    if (!(!pNetData->bBlocked && pNetData->bConnected && nResult)) {
      return 0;
    }
    if (nResult == -1) {
      nResult = WSAGetLastError();
      pNetData->nWSALastError = nResult;
      pNetData->nError = 4;
    } else {
      nResult = __WSAFDIsSet(pNetData->hSocket, &exceptFds);
      if (!nResult) {
        nResult = __WSAFDIsSet(pNetData->hSocket, &readFds);
        if (nResult) {
          return 1;
        }

        ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x22e);
        exit(-1);
      }
    }

    return 0;
}

int32_t __fastcall GetPeerNameDoesReturn(D2NetDataStrc * pNetData, sockaddr * pName, int * pNameLen) {
    EnterCriticalSection(&pNetData->pSync);
    int nResult = getpeername(pNetData->hSocket, pName, pNameLen);
    LeaveCriticalSection(&pNetData->pSync);
    return (uint32_t)(nResult != -1);
}

uint32_t __fastcall GetSockNameDoesReturn(D2NetDataStrc * pNetData, sockaddr * pName, int * pNameLen) {
    EnterCriticalSection(&pNetData->pSync);
    int nResult = getsockname(pNetData->hSocket, pName, pNameLen);
    LeaveCriticalSection(&pNetData->pSync);
    return (uint32_t)(nResult != -1);
}

char * __stdcall GetLocalIp() {
    hostent* pHostEnt;
    SOCKET hSocket;
    int nNameLen;
    WSADATA wsaData;
    sockaddr_in connectAddr;
    sockaddr_in sLocalSockAddr;
    char szHostName[256];
    sLocalSockAddr.sin_addr = 0;
    WSAStartup(0x101, &wsaData);
    int nResult = gethostname(szHostName, 0x100);
    if (nResult != -1) {
      pHostEnt = gethostbyname(szHostName);
      if (pHostEnt) {
        sLocalSockAddr.sin_addr = *(uint32_t*)*pHostEnt->h_addr_list;
      }
    }
    if (!sLocalSockAddr.sin_addr) {
      hSocket = socket(2, 2, 0);
      if (hSocket != -1) {
        connectAddr.sin_family = 2;
        connectAddr.sin_port = ntohs(7);
        connectAddr.sin_addr = inet_addr("24.105.29.30");
        nResult = connect(hSocket, (sockaddr*)&connectAddr, 0x10);
        if (nResult != -1) {
          nNameLen = 0x10;
          getsockname(hSocket, (sockaddr*)&sLocalSockAddr, &nNameLen);
        }

        closesocket(hSocket);
      }
    }

    char* szIpAddress = inet_ntoa((in_addr)sLocalSockAddr.sin_addr);
    sprintf(gszLocalIp, "%s", szIpAddress);
    ::WSACleanup();
    return gszLocalIp;
}

char * __fastcall MakeIPV4AddressHumanFriendly(uint32_t sAddr) {
    static char szIPV4Address[32] = {};

    char cChar;
    char* pSrc = inet_ntoa((in_addr)sAddr);
    char* pDst = szIPV4Address;
    do {
      cChar = *pSrc;
      *pDst = cChar;
      pSrc++;
      pDst++;
    } while (cChar != '\0');

    return szIPV4Address;
}

int __fastcall GetSocketStatusAndWsaResultToArguments(D2NetDataStrc * pNetData, int * dwSocketStatus, int * dwWSAResult) {
    *dwSocketStatus = pNetData->nError;
    *dwWSAResult = pNetData->nWSALastError;
    return 1;
}

char * __fastcall InetNameToIp(char * szText) {
    char* pDstIp;
    int nOctet0;
    int nOctets;
    int nOctet2;
    int nOctet3;
    char cChar;
    BOOL bDidStartUp;
    bDidStartUp = 0;
    int nResult;
    nResult = sscanf(szText, "%d.%d.%d.%d", &nOctet0, &nOctets, &nOctet2, &nOctet3);
    if (nResult == 4) {
      return szText;
    }

    hostent* pHostEnt;
    pHostEnt = gethostbyname(szText);
    if (pHostEnt && pHostEnt->h_addr_list && *pHostEnt->h_addr_list) {
      char* pSrcIp;
      copy_resolved_ip:
      pSrcIp = inet_ntoa((in_addr)((_union_1226*)*pHostEnt->h_addr_list)->S_un_b);
      pDstIp = gszLocalIp;
      do {
        cChar = *pSrcIp;
        *pDstIp = cChar;
        pSrcIp++;
        pDstIp++;
      } while (cChar != '\0');

      if (bDidStartUp) {
        ::WSACleanup();
      }

      return gszLocalIp;
    }

    nResult = WSAGetLastError();
    if (nResult != 0x276d) {
      return nullptr;
    }

    BOOL nWSAStartupResult = StartUp();
    if (!nWSAStartupResult) {
      return nullptr;
    }

    pHostEnt = gethostbyname(szText);
    if (pHostEnt && pHostEnt->h_addr_list && *pHostEnt->h_addr_list) {
      bDidStartUp = 1;
      goto copy_resolved_ip;
    }

    ::WSACleanup();
    return nullptr;
}

int __fastcall SetSocketNonBlocking(D2NetDataStrc * pNetData, u_long bNonBlocking) {
    u_long nIoctlArg = bNonBlocking;
    SOCKET hSocket = pNetData->hSocket;
    ioctlsocket(hSocket, -0x7ffb9982, &nIoctlArg);
    return 1;
}

void __fastcall EnableNonBlocking(D2NetDataStrc * pNetData) {
    u_long nIoctlArg = 1;
    SOCKET hSocket = pNetData->hSocket;
    ioctlsocket(hSocket, -0x7ffb9982, &nIoctlArg);
}

void __fastcall DisableNonBlocking(D2NetDataStrc * pNetData) {
    u_long nIoctlArg = 0;
    SOCKET hSocket = pNetData->hSocket;
    ioctlsocket(hSocket, -0x7ffb9982, &nIoctlArg);
}

D2NetDataStrc * __fastcall CreateBlocking(char * szText1, int nPort, LPTHREAD_START_ROUTINE pThreadProc, LPVOID pThreadParam, char * szText2) {
    D2NetDataStrc* pNetData = Create(szText1, (u_short)nPort, pThreadProc, pThreadParam, szText2, 0);
    return pNetData;
}

} // namespace Fog::Src::Safesock