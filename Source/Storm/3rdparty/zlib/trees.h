#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct deflate_state;
struct tree_desc;

#ifndef D2_DEFINED_ct_data
#define D2_DEFINED_ct_data
struct ct_data {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint16_t fc; // freq (tree building) / code (bit string)
    uint16_t dl; // dad (tree building) / len (bit length)
};

#endif // D2_DEFINED_ct_data
namespace Storm::_3rdparty::zlib::trees {

void tr_static_init();
uint32_t __fastcall bi_reverse(uint32_t code, int len);
void __fastcall _tr_init(deflate_state * s);
void __fastcall _tr_stored_block(deflate_state * s, char * buf, uint32_t stored_len, int32_t last);
void __fastcall _tr_flush_bits(deflate_state * s);
void __fastcall _tr_align(deflate_state * s);
void __fastcall _tr_flush_block(deflate_state * s, char * buf, uint32_t stored_len, int32_t last);
// 14 internal functions (defined in .cpp)

} // namespace Storm::_3rdparty::zlib::trees