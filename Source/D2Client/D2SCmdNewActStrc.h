#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdNewActStrc
#define D2_DEFINED_D2SCmdNewActStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdNewActStrc {
    uint8_t nPacketId;
    uint8_t nAct;
    int nMapSeed;
    short nArea;
    int nAutomap;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdNewActStrc