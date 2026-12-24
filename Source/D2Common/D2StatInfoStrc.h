#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Stats/StatsEx.h"

struct D2StatStrc;

#ifndef D2_DEFINED_D2StatInfoStrc
#define D2_DEFINED_D2StatInfoStrc
struct D2StatInfoStrc {
    struct D2StatStrc * pStatInfo; // Pointer to sorted array of D2StatStrc
    short wStatCount; // Number of stats in array
    short wStatCapacity; // Allocated capacity (grows by 4)
};

#endif // D2_DEFINED_D2StatInfoStrc
#ifndef D2_DEFINED_D2StatKeyUnion
#define D2_DEFINED_D2StatKeyUnion
union D2StatKeyUnion {
    D2StatKeyStrc sKey;
    int32_t nPackedStatId; // wStatIndex<<16 | wSubIndex as one key
};

#endif // D2_DEFINED_D2StatKeyUnion
#ifndef D2_DEFINED_D2StatStrc
#define D2_DEFINED_D2StatStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2StatStrc {
    D2StatKeyUnion uKey; // stat key: halves or packed (see D2StatKeyUnion)
    int nStatValue;
}; D2_PACKED_END

#endif // D2_DEFINED_D2StatStrc