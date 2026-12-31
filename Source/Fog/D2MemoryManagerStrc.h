#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Fog/D2PoolManagerStrc.h"
#include "OpenD2/Server/include/opend2/server.h"

#ifndef D2_DEFINED_D2MemoryManagerStrc
#define D2_DEFINED_D2MemoryManagerStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2MemoryManagerStrc {
    BOOL bInit;
    CRITICAL_SECTION pSync;
    D2PoolManagerStrc pManagers[OD2_ENGINE_MAX_GAMES + 1];  /* the global one and one a game */
    int nManagers;
    size_t nManagerIndex[OD2_ENGINE_MAX_GAMES + 1];
    size_t nFreeManagerIndex;
}; D2_PACKED_END

#endif // D2_DEFINED_D2MemoryManagerStrc