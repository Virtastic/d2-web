#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgGridStrc;
struct D2DrlgLevelStrc;

#ifndef D2_DEFINED_D2UnkOutdoorStrc
#define D2_DEFINED_D2UnkOutdoorStrc
struct D2UnkOutdoorStrc {
    struct D2DrlgLevelStrc * pLevel;
    struct D2DrlgGridStrc * pCoordsGrid; // Pointer into pDrlgLevelData (bounds/coord grid)
    struct D2DrlgGridStrc * pPrimaryFloorGrid; // Pointer into pDrlgLevelData (primary floor grid)
    struct D2DrlgGridStrc * pWallGrid; // Pointer into pDrlgLevelData (wall/collision grid)
    int nLevelPrestId; // Base preset ID for border lookups
    int nPrevBorderPresetId; // Previous border preset index to avoid repeats; init -1, max 0x3E
    int nLvlSubId;
    BOOL (__fastcall *pfnIsPresetFree)(struct D2DrlgLevelStrc *, int32_t, int32_t); // Callback: test if grid cell preset slot is free (IsGridCellPresetFree)
    BOOL (__fastcall *pfnTestPreset)(struct D2DrlgLevelStrc *, int32_t, int32_t, int32_t, int32_t, int32_t);
    BOOL (__fastcall *pfnValidateBorderCell)(struct D2DrlgLevelStrc *, int32_t, int32_t, int32_t, int32_t, uint32_t);
    int32_t (__fastcall *pfnGetBorderPreset)(struct D2DrlgLevelStrc *, int32_t, int32_t);
    void (__fastcall *pfnAlterAdjacentCells)(struct D2DrlgLevelStrc *, int32_t, int32_t);
    void (__fastcall *pfnSetBlankCell)(struct D2DrlgLevelStrc *, int32_t, int32_t);
    void (__fastcall *pfnSpawnPreset)(struct D2DrlgLevelStrc *, int, int, int, int, int);
};

#endif // D2_DEFINED_D2UnkOutdoorStrc