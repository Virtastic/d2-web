#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
typedef uint32_t eD2UnitType;

#ifndef D2_DEFINED_D2LightMapStrc
#define D2_DEFINED_D2LightMapStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2LightMapStrc {
    eD2UnitType eUnitType;
    DWORD nUnitGUID;
    uint8_t bServerSideUnit;
    uint8_t field_0x9;
    uint8_t field_0xa;
    uint8_t field_0xb;
    int nLightType;
    int nGridX; // Unit X position in light cell coords: (GetPrecisionX >> 0xD) + 4
    int nGridY; // Unit Y position in light cell coords: (GetPrecisionY >> 0xD) + 4
    int nRadiusX;
    int nRadiusY;
    int bFading; // Set to 1 by ValidateAndReset; light fades out and is freed when radius reaches 0
    uint8_t nGamma;
    uint8_t nRed;
    uint8_t nGreen;
    uint8_t nBlue;
    struct D2LightMapStrc * pPrev;
    int bPixelMapReady; // 0=pixel map needs rebuild (collision occlusion); 1=pixel map cached and ready
    int * pPixelMap;
}; D2_PACKED_END

#endif // D2_DEFINED_D2LightMapStrc