#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Fog/Memory.h"

#ifndef D2_DEFINED_D2PoolBlockEntryStrc
#define D2_DEFINED_D2PoolBlockEntryStrc
struct D2PoolBlockEntryStrc {
    struct D2PoolBlockStrc * pBlock;
    void * pCommit;
};

#endif // D2_DEFINED_D2PoolBlockEntryStrc
#ifndef D2_DEFINED_D2PoolManagerStrc
#define D2_DEFINED_D2PoolManagerStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2PoolManagerStrc {
    int nPoolId; // related to pool count..
    CRITICAL_SECTION pSync;
    uint32_t nPools;
    D2PoolStrc pPools[40];
    uint32_t nBlocks;
    uint32_t nTotalBlocks;
    struct D2PoolBlockEntryStrc * pBlocks;
    BYTE * pOverflow[1023];
    DWORD dwMemory;
    char szName[32];
}; D2_PACKED_END

#endif // D2_DEFINED_D2PoolManagerStrc