// Data of module Fog that no single translation unit holds. Declarations another
// module references come first; the rest compile only inside Fog.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"

namespace Fog::BitBuffer {
// Bit masks 1<<n for n=0..31 (0x1..0x80000000), to set a bit or test it
// test one (e.g. SetControlVisible); InitErrorManager checks every entry against 1<<n at startup.
extern uint32_t gadwBitMasks[32];
// Inverted bit masks ~(1<<n) for n=0..31 (0xfffffffe..0x7fffffff), to
// clear a bit (e.g. SetControlVisible).
extern uint32_t gadwInvBitMasks[32];
} // namespace Fog::BitBuffer

namespace Fog::Source::SSComp {
extern uint8_t gabHuffmanCodeLengths[256];
extern uint8_t * gaHuffmanFastDecodeTable[256];
extern uint8_t gabHuffmanNextTable[256];
} // namespace Fog::Source::SSComp
