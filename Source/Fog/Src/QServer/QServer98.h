#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2QServerClientConnectionStrc;
struct D2QServerStrc;

union SocketThreadMain_Slotm634 {
    LPCRITICAL_SECTION pScanClientLock;
    uint32_t nSelectResult;
    SOCKET hSocketCur;
};

union SocketThreadMain_Slotm638 {
    int nScanIdx;
    LPCRITICAL_SECTION pClientLock;
};

namespace Fog::Src::QServer::QServer98 {

void __fastcall CloseAllConnections(struct D2QServerStrc * pQServer);
BOOL __fastcall SendToClientOnline(struct D2QServerStrc * pQServer, struct D2QServerClientConnectionStrc * pQServerClient, char * pBytes, int nSize);
DWORD __stdcall sServerThread(struct D2QServerStrc * pQServer);
BOOL __fastcall CreateSocketOnline(struct D2QServerStrc * pQServer, u_short nPort);
// 1 internal function (defined in .cpp)

} // namespace Fog::Src::QServer::QServer98