#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2DrlgRoomCoordsStrc
#define D2_DEFINED_D2DrlgRoomCoordsStrc
struct D2DrlgRoomCoordsStrc {
    int dwXStart;
    int dwYStart;
    int dwXSize;
    int dwYSize;
    RECT sTileRect;
};

#endif // D2_DEFINED_D2DrlgRoomCoordsStrc