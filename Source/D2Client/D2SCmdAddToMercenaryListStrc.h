#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdAddToMercenaryListStrc
#define D2_DEFINED_D2SCmdAddToMercenaryListStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdAddToMercenaryListStrc {
    uint8_t nPacketId;
    short nNameStringID;
    int nSeed;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdAddToMercenaryListStrc