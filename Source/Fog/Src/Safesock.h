#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2NetDataStrc;
struct sockaddr;

namespace Fog::Src::Safesock {

int __fastcall CloseSocket(SOCKET hSocket);
BOOL __stdcall StartUp();
int __stdcall WSACleanup();
struct D2NetDataStrc * __fastcall Create(char * szHostName, u_short nPort, LPTHREAD_START_ROUTINE pThreadProc, LPVOID pThreadParam, char * szConnectionAlias, uint32_t dwFlags);
void __fastcall Free(struct D2NetDataStrc * pNetData);
int32_t __fastcall WSASocket2Read(struct D2NetDataStrc * pNetData, char * pBuffer, uint32_t nSize);
int32_t __fastcall WSASocket2Send(struct D2NetDataStrc * pNetData, char * pBytes, uint32_t nSize);
int __fastcall PollReadReady(struct D2NetDataStrc * pNetData);
int32_t __fastcall GetPeerNameDoesReturn(struct D2NetDataStrc * pNetData, sockaddr * pName, int * pNameLen);
uint32_t __fastcall GetSockNameDoesReturn(struct D2NetDataStrc * pNetData, sockaddr * pName, int * pNameLen);
char * __stdcall GetLocalIp();
char * __fastcall MakeIPV4AddressHumanFriendly(uint32_t sAddr);
int __fastcall GetSocketStatusAndWsaResultToArguments(struct D2NetDataStrc * pNetData, int * dwSocketStatus, int * dwWSAResult);
char * __fastcall InetNameToIp(char * szText);
int __fastcall SetSocketNonBlocking(struct D2NetDataStrc * pNetData, u_long bNonBlocking);
int32_t __fastcall WSASocket2SendOrCloseOnTimeout(struct D2NetDataStrc * pNetData, char * pBytes, uint32_t nSize);
void __fastcall SafesockEnterCriticalSection(struct D2NetDataStrc * pNetData);
// Leaves the critical section embedded within the safesock structure. Thin wrapper around Win32 LeaveCriticalSection.
void __fastcall LeaveCriticalSectionSafesock(struct D2NetDataStrc * pSafesockStrc);
void __fastcall EnableNonBlocking(struct D2NetDataStrc * pNetData);
void __fastcall DisableNonBlocking(struct D2NetDataStrc * pNetData);
struct D2NetDataStrc * __fastcall CreateBlocking(char * szText1, int nPort, LPTHREAD_START_ROUTINE pThreadProc, LPVOID pThreadParam, char * szText2);

} // namespace Fog::Src::Safesock