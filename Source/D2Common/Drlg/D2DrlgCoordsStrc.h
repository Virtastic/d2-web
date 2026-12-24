#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2DrlgCoordsStrc
#define D2_DEFINED_D2DrlgCoordsStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgCoordsStrc {
    POINT WorldPosition;
    POINT WorldSize;
}; D2_PACKED_END

#endif // D2_DEFINED_D2DrlgCoordsStrc