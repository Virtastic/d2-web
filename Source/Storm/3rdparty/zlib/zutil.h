#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

namespace Storm::_3rdparty::zlib::zutil {

char * zlibVersion();
uint32_t zlibCompileFlags();
char * __fastcall zError(int err);
void * __fastcall zcalloc(void * opaque, uint32_t items, uint32_t size);
// From zcfree (zlib zutil.c)
void __fastcall zcfree(void * opaque, void * ptr);

} // namespace Storm::_3rdparty::zlib::zutil