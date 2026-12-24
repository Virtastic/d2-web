#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdInteractionEnableStrc
#define D2_DEFINED_D2SCmdInteractionEnableStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdInteractionEnableStrc {
    uint8_t nPacketId;
    uint8_t nUpdateType;
    int nUnitGUID;
    uint8_t nActionType;
    uint8_t szQuestBits[96];
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdInteractionEnableStrc