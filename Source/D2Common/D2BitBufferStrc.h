#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2BitBufferStrc
#define D2_DEFINED_D2BitBufferStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2BitBufferStrc {
    uint8_t * pBuffer;
    uint32_t nBitsInBuffer;
    uint32_t nCurrentPos;
    uint32_t nBitsAtPos;
    BOOL bEnd;
}; D2_PACKED_END

#endif // D2_DEFINED_D2BitBufferStrc