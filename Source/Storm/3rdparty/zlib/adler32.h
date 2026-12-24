#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

namespace Storm::_3rdparty::zlib::adler32 {

// Adler-32 checksum for DEFLATE algorithm. Combines two 16-bit checksums: sum of
// uncompressed bytes mod 65521 and sum-of-sums mod 65521. Optimized with 16-byte blocks for speed.
uint32_t __fastcall adler32(uint32_t adler, uint8_t * buf, uint32_t len);
uint32_t __fastcall adler32_combine(uint32_t adler1, uint32_t adler2, uint32_t len2);
uint32_t __fastcall adler32_combine64(uint32_t nAdler1, uint32_t nAdler2, int64_t nLen2);
// 1 internal function (defined in .cpp)

} // namespace Storm::_3rdparty::zlib::adler32