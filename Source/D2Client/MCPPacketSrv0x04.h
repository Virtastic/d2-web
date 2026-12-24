#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_MCPPacketSrv0x04
#define D2_DEFINED_MCPPacketSrv0x04
D2_PACKED_BEGIN struct __attribute__((packed)) MCPPacketSrv0x04 {
    uint8_t nPacketId;
    short nRequestId;
    int nGameToken;
    int nGameIp;
    int nGameHash;
    int nResult;
}; D2_PACKED_END

#endif // D2_DEFINED_MCPPacketSrv0x04