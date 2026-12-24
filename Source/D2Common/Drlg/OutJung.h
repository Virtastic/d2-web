#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgLevelStrc;

namespace D2Common::Drlg::OutJung {

// Populates jungle-area outdoor levels
// (Spider Forest 0x4C, Flayer Jungle 0x4D, Great Marsh 0x4E) by iterating preset-grid cells from
// pLevel->pAutomapEx. Applies per-difficulty SizeX/SizeY from LevelDefs.txt, spawns special presets at
// row/column boundaries using a seed-derived random offset, and calls SpawnOutdoorLevelPresetEx for each
// non-zero preset id. Halts on invalid preset count (>2 specials) or null automap pointer.
void __fastcall BuildJungle(struct D2DrlgLevelStrc * pLevel);
void __fastcall SpawnRandomPreset(struct D2DrlgLevelStrc * pLevel, int32_t nLevelPrestId1, int32_t nLevelPrestId2, int32_t nMaxSpawns);

} // namespace D2Common::Drlg::OutJung