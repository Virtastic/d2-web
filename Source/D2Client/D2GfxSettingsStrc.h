#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2GfxSettingsStrc
#define D2_DEFINED_D2GfxSettingsStrc
struct D2GfxSettingsStrc {
    BOOL bPerspectiveEnabled;
    BOOL bPerspectiveCapable;
    BOOL bLowQuality;
    int nGamma;
    BOOL bVSync;
    BOOL bBlendedShadows;
};

#endif // D2_DEFINED_D2GfxSettingsStrc