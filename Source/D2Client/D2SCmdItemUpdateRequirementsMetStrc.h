#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdItemUpdateRequirementsMetStrc
#define D2_DEFINED_D2SCmdItemUpdateRequirementsMetStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdItemUpdateRequirementsMetStrc {
    uint8_t nPacketId;
    uint8_t eUnitType;
    uint8_t byActionByte; // Action byte set by sender (byActionByte param in Send_0x48)
    uint32_t nUnitGUID;
    uint8_t byPad0; // Zeroed padding byte
    uint16_t wPad1; // Zeroed padding word
    uint8_t byPad2; // Zeroed padding byte
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdItemUpdateRequirementsMetStrc