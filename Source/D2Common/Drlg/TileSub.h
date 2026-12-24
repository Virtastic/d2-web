#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2LvlSubTxt;
struct D2PoolManagerStrc;
struct D2UnkOutdoorStrc;

namespace D2Common::Drlg::TileSub {

// Ensures pLvlSubTxtRecord->pDrlgFile
// is loaded, then initializes per-layer grids (wall/floor/shadow) from the DS1 tile-type layers. Also applies
// a per-wall-layer flag mask and validates that substitution groups exist.
void __fastcall InitDrlgFile(struct D2PoolManagerStrc * pMemory, struct D2LvlSubTxt * pLvlSubTxtRecord);
void __fastcall AddSecondaryBorder(struct D2UnkOutdoorStrc * pOutdoorCtx);
// 1 internal function (defined in .cpp)

} // namespace D2Common::Drlg::TileSub