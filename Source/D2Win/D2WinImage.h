#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ControlMsg;

#ifndef D2_DEFINED_D2WinImageHitArea
#define D2_DEFINED_D2WinImageHitArea
struct D2WinImageHitArea {
    int nX; // left edge
    int nY; // bottom edge: hit when nY-nHeight <= y < nY
    int nWidth;
    int nHeight;
    BOOL (__stdcall *pfnOnHit)(struct D2ControlMsg *); // NULL terminates the array
};

#endif // D2_DEFINED_D2WinImageHitArea