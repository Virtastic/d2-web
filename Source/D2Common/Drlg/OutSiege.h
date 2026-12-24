#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgLevelDataWildernessLevel;
struct D2DrlgLevelStrc;

#ifndef D2_DEFINED_D2Act5SpecialPresetStrc
#define D2_DEFINED_D2Act5SpecialPresetStrc
struct D2Act5SpecialPresetStrc {
    int eLevelId;
    int nPresetArg; // last-but-one argument of SpawnOutdoorLevelPresetEx
    int bFarSide;
    int nLvlPrestVert; // used when the level is not wider than tall
    int nLvlPrestHorz; // used when the level is wider than tall
};

#endif // D2_DEFINED_D2Act5SpecialPresetStrc
namespace D2Common::Drlg::OutSiege {

// Scans grid edges for 0x400 flag and spawns border connector presets (0x38B-0x38E).
void __stdcall PlaceAct5BorderPresets(struct D2DrlgLevelStrc * pLevel);
int32_t __fastcall GetGridDivisionSize(struct D2DrlgLevelStrc * pLevel);
// Lays down road presets along the DrlgVertex path chain for Act5 outdoor levels.
void __stdcall PlaceAct5RoadPath(struct D2DrlgLevelStrc * pLevel);
// Walks grid perimeter spawning cliff/wall border presets. Adds corner caps.
void __stdcall PlaceAct5OuterWalls(struct D2DrlgLevelStrc * pLevel);
int32_t __fastcall GetSecondaryBorderPresetFromLvlSub(struct D2DrlgLevelStrc * pLevel, int32_t nBorderType, int32_t nPresetIndex);
BOOL __fastcall CheckSecondaryBorderCell(struct D2DrlgLevelStrc * pLevel, int32_t nX, int32_t nY, int32_t nExpectedPreset, int32_t nUnused, uint32_t nGridFlags);
// Places random scenery presets for Act5 outdoor levels from static table.
void __stdcall PlaceAct5SceneryPresets(struct D2DrlgLevelStrc * pLevel);
void __stdcall PlaceAct5WallPresets(struct D2DrlgLevelStrc * pLevel);
void __fastcall InitAct5OutdoorLevel(struct D2DrlgLevelStrc * pLevel);
// 5 internal functions (defined in .cpp)

} // namespace D2Common::Drlg::OutSiege