#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdQuestAlertStrc
#define D2_DEFINED_D2SCmdQuestAlertStrc
struct D2SCmdQuestAlertStrc {
    uint8_t nPacketId; // 0x5D
    uint8_t nQuestId;
    uint8_t nAlertFlags;
    uint8_t nFilterStatus;
    int16_t nExtra;
};
#endif // D2_DEFINED_D2SCmdQuestAlertStrc
