#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgLevelStrc;

namespace D2Common::Drlg::OutDesr {

// Places the Lut Gholein exit preset
// in Act 2 desert levels. Searches the outdoor room linked list for the town connection (level 0x28), then
// spawns the appropriate exit preset (0x16A or 0x16B) based on the connection direction.
void __fastcall PlaceAct2CanyonExitPresets(struct D2DrlgLevelStrc * pLevel);
void __fastcall AddExits(struct D2DrlgLevelStrc * pLevel);
void __fastcall InitAct2OutdoorLevel(struct D2DrlgLevelStrc * pLevel);
// 11 internal functions (defined in .cpp)

} // namespace D2Common::Drlg::OutDesr