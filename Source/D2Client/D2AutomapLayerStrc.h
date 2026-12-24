#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2AutomapCellStrc;

#ifndef D2_DEFINED_D2AutomapLayerStrc
#define D2_DEFINED_D2AutomapLayerStrc
struct D2AutomapLayerStrc {
    int nLayer;
    int fSaved;
    struct D2AutomapCellStrc * pFloors;
    struct D2AutomapCellStrc * pWalls;
    struct D2AutomapCellStrc * pObjects;
    struct D2AutomapCellStrc * pExtras;
    struct D2AutomapLayerStrc * pNext;
};

#endif // D2_DEFINED_D2AutomapLayerStrc