#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2DataArrayStrc
#define D2_DEFINED_D2DataArrayStrc
struct D2DataArrayStrc {
    char szName[256];
    int numObjects; // Total capacity
    int nObjectSize; // Size of each element in bytes
    int bInitialized; // 0=uninitialized, 1=initialized; InitDataArray checks this
    int nNextFreeIndex; // Zeroed on init
    int nHighestUsedIndex; // Set to -1 on init (free list head?)
    int nUsedCount; // Zeroed on init
    short nMagic; // Set to 0x8000 on init
    short pad_0x11A; // Padding
    uint8_t * pData; // Points to inline data buffer (allocated at this+1 in CreateDataArray)
};

#endif // D2_DEFINED_D2DataArrayStrc