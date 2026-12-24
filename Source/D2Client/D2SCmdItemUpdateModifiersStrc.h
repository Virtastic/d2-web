#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdItemUpdateModifiersStrc
#define D2_DEFINED_D2SCmdItemUpdateModifiersStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdItemUpdateModifiersStrc {
    uint8_t nPacketId; // Packet identifier (0x47)
    uint8_t eUnitType; // Client-side unit type
    uint8_t nActionByte; // Incoming flag/opcode
    uint32_t nUnitGUID; // GUID of inventory owner
    uint8_t nReserved7; // Reserved/padding byte
    uint16_t wPad1; // Observed flags from packet stream
    uint8_t byPad2; // Trailing payload byte
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdItemUpdateModifiersStrc