#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/D2ControlStrc.h"

// Forward declarations
struct D2WinImageHitArea;
typedef uint32_t DRAWMODE;

D2_PACKED_BEGIN struct __attribute__((packed)) D2WinImage {
    D2ControlStrc sControl;
    int nFrame;
    DRAWMODE eDrawMode; // ctor sets 5; passed to the cell draw by Draw
    struct D2WinImageHitArea * pHitAreas; // NULL-terminated hit-area array tested by Push
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2WinImageEx {
    D2WinImage sImage; // an ImageEx is an Image (type 2, shares Push)
    int nBorderX; // Draw reads it as the horizontal border
    int nBorderY; // Draw reads it as the vertical border
}; D2_PACKED_END
