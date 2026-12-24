#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Fog/D2PoolManagerStrc.h"

#ifndef D2_DEFINED_D2MemoryManagerStrc
#define D2_DEFINED_D2MemoryManagerStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2MemoryManagerStrc {
    BOOL bInit;
    CRITICAL_SECTION pSync;
    D2PoolManagerStrc pManagers[8];
    int nManagers;
    size_t nManagerIndex[8];
    size_t nFreeManagerIndex;
}; D2_PACKED_END

#endif // D2_DEFINED_D2MemoryManagerStrc