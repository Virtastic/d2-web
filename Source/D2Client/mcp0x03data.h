#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_mcp0x03data
#define D2_DEFINED_mcp0x03data
D2_PACKED_BEGIN struct __attribute__((packed)) mcp0x03data {
    char szGameName[16];
    char szGamePassword[16];
    char szGameDescription[32];
    int nGameFlags;
    uint8_t nAlways1;
    char nDifference;
    char nMaxPlayers;
}; D2_PACKED_END

#endif // D2_DEFINED_mcp0x03data