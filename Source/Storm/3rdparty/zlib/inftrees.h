#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct inflate_code;

namespace Storm::_3rdparty::zlib::inftrees {

// Module-private: no other module references these Build Huffman decoding table from
// bit lengths. Generates lookup tables for inflate decompression. Uses intermediate code arrays and
// calculates bit-level offsets for dynamic Huffman tree construction.
int __fastcall inflate_table(int32_t type, uint16_t * lens, uint32_t codes, inflate_code * * table, uint32_t * bits, uint16_t * work);

} // namespace Storm::_3rdparty::zlib::inftrees