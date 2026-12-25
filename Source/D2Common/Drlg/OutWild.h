#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgLevelStrc;

namespace D2Common::Drlg::OutWild {

// Spawns border column presets (0x1A
// and 0x1B) for two adjacent columns. Iterates all Y rows, determining the preset orientation from grid flags
// using lookup tables. If the level has road flags (0x14), also places a road transition preset. Called by
// FillBorderCornersAndPresets and SpawnTownTransitionsAndCaves.
void __stdcall SpawnVerticalBorderPresets(struct D2DrlgLevelStrc * pLevel, int32_t nColumn);
int __fastcall Get0x34ForLevel2Else0x33(struct D2DrlgLevelStrc * pLevel);
void __stdcall FillBorderCornersAndPresets(struct D2DrlgLevelStrc * pLevel);
void __fastcall InitAct1OutdoorLevel(struct D2DrlgLevelStrc * pLevel);
// 8 internal functions (defined in .cpp)

} // namespace D2Common::Drlg::OutWild