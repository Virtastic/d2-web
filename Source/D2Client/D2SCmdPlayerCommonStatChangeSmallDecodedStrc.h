#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdPlayerCommonStatChangeSmallDecodedStrc
#define D2_DEFINED_D2SCmdPlayerCommonStatChangeSmallDecodedStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdPlayerCommonStatChangeSmallDecodedStrc {
    uint8_t nPacketId;
    uint16_t nStamina;
    uint16_t nX;
    uint16_t nY;
    uint8_t dX;
    uint8_t dY;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdPlayerCommonStatChangeSmallDecodedStrc