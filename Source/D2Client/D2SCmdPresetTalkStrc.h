#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdPresetTalkEntryStrc
#define D2_DEFINED_D2SCmdPresetTalkEntryStrc
struct D2SCmdPresetTalkEntryStrc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint8_t bShow;
    uint8_t nColor; // Color/type byte for NPC chat message
    short nMessage;
};

#endif // D2_DEFINED_D2SCmdPresetTalkEntryStrc
#ifndef D2_DEFINED_D2SCmdPresetTalkStrc
#define D2_DEFINED_D2SCmdPresetTalkStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdPresetTalkStrc {
    uint8_t nId;
    uint8_t eUnitType;
    int nUnitGUID;
    uint8_t nMessageCount;
    uint8_t field_0x7;
    D2SCmdPresetTalkEntryStrc aMessages[8];
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdPresetTalkStrc