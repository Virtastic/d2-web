#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct tagPALETTEENTRY;
#ifndef D2_DEFINED_FN_pfnRGBToPaletteIndex
#define D2_DEFINED_FN_pfnRGBToPaletteIndex
typedef uint8_t (__stdcall *pfnRGBToPaletteIndex)(uint8_t nRed, uint8_t nGreen, uint8_t nBlue);
#endif

struct D2HSLColorStrc {
    double dHue; // degrees, wrapped at 360
    double dSaturation; // 0..1
    double dLightness; // 0..1
};

struct D2PcxRgbStrc {
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

D2_PACKED_BEGIN struct __attribute__((packed)) PcxPaletteTrailer {
    uint8_t nMarker; // 0x0c
    D2PcxRgbStrc rgb[256]; // 256 R,G,B triplets
}; D2_PACKED_END

namespace D2CMP::Draw {

uint8_t __stdcall FindNearestPaletteIndex(LPPALETTEENTRY pPallete, uint32_t nPaletteSize, int32_t nRed, int32_t nGreen, int32_t nBlue);
double __stdcall GetHueSector(double m1, double m2, double dHue);
void __stdcall BuildAlphaBlendTables(LPPALETTEENTRY pPalette);
void __stdcall BuildAdditiveBlendTable(LPPALETTEENTRY pPalette);
void __stdcall BuildMultiplicativeBlendTable(LPPALETTEENTRY pPalette);
void __stdcall BuildScreenBlendAndDesatTable(LPPALETTEENTRY pPalette);
void __stdcall BuildColorTintTable(LPPALETTEENTRY pPalette);
void __stdcall BuildDarkenTable(LPPALETTEENTRY pPalette);
void __stdcall BuildBrightenTable(LPPALETTEENTRY pPalette);
void __stdcall BuildHSLTransformTables(LPPALETTEENTRY pPalette, struct D2HSLColorStrc * pHSLPalette);
LPPALETTEENTRY __stdcall BuildAllPaletteTables(tagPALETTEENTRY * pPaletteEntry);
// 2 internal functions (defined in .cpp)

} // namespace D2CMP::Draw