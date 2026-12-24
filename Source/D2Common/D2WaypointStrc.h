#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2WaypointStrc
#define D2_DEFINED_D2WaypointStrc
struct D2WaypointStrc {
    uint16_t nSignature; // valid signatures are 0x102(default), 0 and 0x101
    uint16_t aWaypointBits[7];
};

#endif // D2_DEFINED_D2WaypointStrc