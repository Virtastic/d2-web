#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdPlayerButtonStrc
#define D2_DEFINED_D2SCmdPlayerButtonStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdPlayerButtonStrc {
    uint8_t nPacketId; // Packet opcode (0x8B)
    uint32_t nUnitGUID; // GUID of the roster unit whose party flag changed
    uint8_t bInParty; // Nonzero when unit is in player's party
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdPlayerButtonStrc