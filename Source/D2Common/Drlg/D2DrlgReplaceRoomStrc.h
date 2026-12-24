#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2DrlgReplaceRoomStrc
#define D2_DEFINED_D2DrlgReplaceRoomStrc
struct D2DrlgReplaceRoomStrc {
    int nSourceLevelPrestId;
    int nDestLevelPrestId;
    int nDestPickedFile;
    int nDirection;
};

#endif // D2_DEFINED_D2DrlgReplaceRoomStrc