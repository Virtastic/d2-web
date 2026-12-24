#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

namespace Storm::_3rdparty::zlib::crc32 {

uint32_t __fastcall crc32(uint32_t crc, uint8_t * buf, uint32_t len);
uint32_t * get_crc_table();
uint32_t __fastcall gf2_matrix_times(uint32_t vec, uint32_t * mat);
uint32_t __fastcall crc32_combine(uint32_t crc1, uint32_t crc2, int32_t len2);
uint32_t __fastcall crc32_combine64(uint32_t crc1, uint32_t crc2, int64_t len2);
// 3 internal functions (defined in .cpp)

} // namespace Storm::_3rdparty::zlib::crc32