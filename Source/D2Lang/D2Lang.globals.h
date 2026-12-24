// Data of module D2Lang that no single translation unit holds. Declarations another
// module references come first; the rest compile only inside D2Lang.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2FogArchiveStrc;

namespace D2Lang::Unicode::UNISYS {
extern uint16_t CharacterLookupTable[256];
} // namespace D2Lang::Unicode::UNISYS

extern D2FogArchiveStrc * MPQ_d2data;
extern D2FogArchiveStrc * MPQ_patch_d2;
extern D2FogArchiveStrc * MPQ_d2exp;
