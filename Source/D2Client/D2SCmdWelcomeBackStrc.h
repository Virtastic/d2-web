#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdWelcomeBackStrc
#define D2_DEFINED_D2SCmdWelcomeBackStrc
struct D2SCmdWelcomeBackStrc {
    uint8_t nPacketId;
    uint8_t nAct;
    uint16_t nNpcID[12];
};

#endif // D2_DEFINED_D2SCmdWelcomeBackStrc