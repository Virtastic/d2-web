#pragma once

#include <cstdint>
#include "Source/D2Headers/d2_platform.h"

// The PCX file header, as Storm writes it (EncodePcx256File) and D2CMP reads it (Draw.cpp).
#ifndef D2_DEFINED_D2PcxHeaderStrc
#define D2_DEFINED_D2PcxHeaderStrc
struct D2PcxHeaderStrc {
    // Storm writes the first two bytes with one word store (0x050a); D2CMP reads them one by one.
    union {
        uint16_t wSignature;
        struct {
            uint8_t byManufacturer;
            uint8_t byVersion;
        };
    };
    uint8_t byEncoding;
    uint8_t byBitsPerPixel;
    uint16_t wXMin;
    uint16_t wYMin;
    uint16_t wXMax;
    uint16_t wYMax;
    uint16_t wHDpi;
    uint16_t wVDpi;
    uint8_t abColorMap[48];
    uint8_t byReserved;
    uint8_t byPlanes;
    uint16_t wBytesPerLine;
    uint16_t wPaletteInfo;
    uint16_t wHScreenSize;
    uint16_t wVScreenSize;
    uint8_t abFiller[54];
};
#endif // D2_DEFINED_D2PcxHeaderStrc
