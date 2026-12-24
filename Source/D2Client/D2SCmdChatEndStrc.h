#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdChatEndStrc
#define D2_DEFINED_D2SCmdChatEndStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdChatEndStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t nUnitGUID;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdChatEndStrc