#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2BNetGatewayAccessStr
#define D2_DEFINED_D2BNetGatewayAccessStr
struct D2BNetGatewayAccessStr {
    int nCurrentGateway; // Selected gateway index (1-based); stored as char-sized int
    int bDirty; // 1 = selection was modified and needs to be saved
    int nGatewayCount; // Number of gateways in the loaded list
    int nCurGatewayIdx; // Current gateway index; returned by CurGateway(), set by SetCurGateway()
    char * pGatewayData; // Allocated buffer containing raw registry gateway list data
    uint32_t nGatewayDataSize; // Size in bytes of pGatewayData buffer
    uint32_t nFormatVersion; // Parsed version number from list header; must be >= 1000 or list is auto-deleted
    int bIsOverride; // 1 = loaded from Override Battle.net gateways key; 0 = default Diablo II key
    void * pRealmsData; // Realms.bin loaded into memory; iterated as double-null-terminated string list
};

#endif // D2_DEFINED_D2BNetGatewayAccessStr