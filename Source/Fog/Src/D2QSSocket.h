#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2NetDataStrc;
struct D2QSSocketStrc;

namespace Fog::Src::D2QSSocket {

void __stdcall SetCallbackHandler1(struct D2QSSocketStrc * pQSSocket, void * fpCallback, void * pContext);
BOOL __stdcall SendWithTimeout(struct D2QSSocketStrc * pQSSocket, char * pBuffer, uint16_t nLength);
int __stdcall ReadBytesFromSocket(struct D2QSSocketStrc * pMCPQSocket, char * pOutBuf, int nMaxBytes);
void __stdcall MCPCreateConnectionThread(struct D2QSSocketStrc * NET_MCP_CLIENT_D2QSSocket);
void __stdcall BlockSocketIfValid(struct D2QSSocketStrc * pQSSocket);
struct D2QSSocketStrc * __stdcall D2QSSocketInit(char * szIpAddress, int nPort, char * szName);
void __stdcall FreeD2QSSocket(struct D2QSSocketStrc * pSocket);
struct D2NetDataStrc * __stdcall GetSafesock(struct D2QSSocketStrc * pQSSocket);
int32_t __stdcall MCPSend(struct D2QSSocketStrc * pQSocket, char * pBytes, uint16_t nDataSizeNoHeader);
int __fastcall MCPSendPacketToSafesocket(struct D2NetDataStrc * pSafesocket, char * pBytes, uint32_t nSize);
// Socket receive loop, passed as thread proc to Fog::Safesock::Create_Flag0
int __stdcall ReceiveLoopCallback(struct D2QSSocketStrc * pQSSocket);
// lpStartAddress parameter of CreateThread
DWORD __stdcall ThreadEntryPoint(struct D2QSSocketStrc * lpThreadParam);
HANDLE __stdcall Init(struct D2QSSocketStrc * pQSSocket);
int __stdcall MCPSendPacketToQSocket(struct D2QSSocketStrc * pQSocket, char * pBytes, uint16_t nSize);
// 3 internal functions (defined in .cpp)

} // namespace Fog::Src::D2QSSocket