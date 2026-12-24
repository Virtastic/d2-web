#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/H/stpl.h"

D2_PACKED_BEGIN struct __attribute__((packed)) TCELENTRY {
    TSLink<TCELENTRY> m_link;
    uint32_t dwFlip;
    uint32_t nWidth;
    uint32_t nHeight;
    uint32_t nPixelCount;
    int32_t nOffsetX;
    int32_t nOffsetY;
    uint8_t * pPixels;
}; D2_PACKED_END

namespace D2CMP::SRC::CelCmp::TCELENTRY {

::TCELENTRY * __thiscall ScalarDeletingDestructor(::TCELENTRY * pThis, uint32_t dwFlags);

} // namespace D2CMP::SRC::CelCmp::TCELENTRY