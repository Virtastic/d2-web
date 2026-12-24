#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2AutomapCellStrc
#define D2_DEFINED_D2AutomapCellStrc
struct D2AutomapCellStrc {
    BOOL fSaved; // 1 = loaded from save file, 0 = revealed at runtime; every store is a dword
    short nCellNo;
    short xPixel;
    short yPixel;
    short wWeight;
    struct D2AutomapCellStrc * pLess;
    struct D2AutomapCellStrc * pMore;
};

#endif // D2_DEFINED_D2AutomapCellStrc