#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2OnePacketClientStrc;

namespace D2Net::SRC::D2Net {

// Gets local IP address as string. Calls getsockname on CLIENT_SocketToServer, converts sockaddr to string via inet_ntoa, copies to output buffer.
void __stdcall GetLocalIPAddressString(char * szIpAddressOut);
uint32_t __fastcall ExtractPacketSize(LPCRITICAL_SECTION * lpCriticalSection, struct D2OnePacketClientStrc * * pD2OnePacketClient, char * pBytes, uint32_t nSize);
BOOL __fastcall FreeAllClientD2Packets(LPCRITICAL_SECTION lpCriticalSection, struct D2OnePacketClientStrc * * pD2PacketClient);

} // namespace D2Net::SRC::D2Net