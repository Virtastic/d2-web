#pragma once

#include "Source/D2Lang/Unicode/UNISYS.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Lang::Unicode::UNISYS {

#ifndef D2_DEFINED_INLINE_StringZeroOneWCHAR
#define D2_DEFINED_INLINE_StringZeroOneWCHAR
__attribute__((noinline)) inline void __fastcall StringZeroOneWCHAR(void * pBuffer) {
    *(uint16_t*)pBuffer = 0;
}
#endif

} // namespace D2Lang::Unicode::UNISYS