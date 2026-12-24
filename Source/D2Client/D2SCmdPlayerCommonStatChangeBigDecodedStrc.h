#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdPlayerCommonStatChangeBigDecodedStrc
#define D2_DEFINED_D2SCmdPlayerCommonStatChangeBigDecodedStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdPlayerCommonStatChangeBigDecodedStrc {
    uint8_t nPacketId;
    uint16_t nHP;
    uint16_t nMP;
    uint16_t nStamina;
    uint8_t nHPRegen;
    uint8_t nMPRegen;
    uint16_t nX;
    uint16_t nY;
    uint8_t dX;
    uint8_t dY;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdPlayerCommonStatChangeBigDecodedStrc