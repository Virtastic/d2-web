#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgLevelPlacementStrc;
typedef uint32_t eD2LevelId;
#ifndef D2_DEFINED_FN_fpLevelDataEntry
#define D2_DEFINED_FN_fpLevelDataEntry
typedef BOOL (__fastcall *fpLevelDataEntry)(struct D2DrlgLevelPlacementStrc * pLevelPlacement);
#endif

#ifndef D2_DEFINED_D2DrlgLevelDataEntry
#define D2_DEFINED_D2DrlgLevelDataEntry
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgLevelDataEntry {
    BOOL (__fastcall *nfpLevelDataEntry)(struct D2DrlgLevelPlacementStrc *);
    eD2LevelId neD2LevelId;
    int nNodeLevelEntryIdPrev;
    int nNodeLevelEntryIdNext;
}; D2_PACKED_END

#endif // D2_DEFINED_D2DrlgLevelDataEntry