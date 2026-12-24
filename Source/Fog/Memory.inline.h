#pragma once

#include <cstdint>
#include "Source/D2Headers/d2_platform.h"

namespace Fog::Memory {

#ifndef D2_DEFINED_INLINE_BitLength
#define D2_DEFINED_INLINE_BitLength
// The number of bits needed to hold nValue (0 for 0): BSR plus one.
inline uint32_t __fastcall BitLength(uint32_t nValue) {
    if (!nValue) {
      return 0;
    }
    return 32 - __builtin_clz(nValue);
}
#endif

} // namespace Fog::Memory
