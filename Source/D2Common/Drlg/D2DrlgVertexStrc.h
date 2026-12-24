#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2DrlgVertexStrc
#define D2_DEFINED_D2DrlgVertexStrc
struct D2DrlgVertexStrc {
    int nPosX;
    int nPosY;
    uint8_t nDirection;
    uint32_t dwFlags;
    struct D2DrlgVertexStrc * pNext;
};

#endif // D2_DEFINED_D2DrlgVertexStrc