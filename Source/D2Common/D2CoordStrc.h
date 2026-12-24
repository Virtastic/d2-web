#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2CoordStrc
#define D2_DEFINED_D2CoordStrc
struct D2CoordStrc {
    D2CoordStrc() = default;
    D2CoordStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2CoordStrc(int nPosX, int nPosY) : nX(nPosX), nY(nPosY) {}

    int nX;
    int nY;
};

#endif // D2_DEFINED_D2CoordStrc
