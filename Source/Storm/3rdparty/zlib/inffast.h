#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct z_stream;

namespace Storm::_3rdparty::zlib::inffast {

// Module-private: no other module references these Fast-path inflate decompression main
// loop. Processes compressed data using precomputed Huffman tables with 15-bit lookahead for literal/distance
// pairs. Copies match data with optimized 3-byte blocking pattern.
void __fastcall inflate_fast(z_stream * strm, int32_t start);

} // namespace Storm::_3rdparty::zlib::inffast