#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgLevelStrc;

namespace D2Common::Drlg::DrlgWarp {

// Gets the warp destination level ID from the vis/warp array at the given warp index for a level.
int __fastcall GetWarpDestinationFromArray(struct D2DrlgLevelStrc * pLevel, uint8_t nWarpIndex);

} // namespace D2Common::Drlg::DrlgWarp