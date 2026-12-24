#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
typedef uint32_t eD2LevelId;

#ifndef D2_DEFINED_D2DrlgActWarpsInfoStrc
#define D2_DEFINED_D2DrlgActWarpsInfoStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgActWarpsInfoStrc {
    eD2LevelId nLevelId;
    eD2LevelId nTargetArea[8];
    int nWarpId[8];
    struct D2DrlgActWarpsInfoStrc * pNext;
}; D2_PACKED_END

#endif // D2_DEFINED_D2DrlgActWarpsInfoStrc