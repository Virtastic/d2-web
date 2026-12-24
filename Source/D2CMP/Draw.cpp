#include "Source/D2CMP/Draw.h"
#include "Source/D2CMP/Src/Tilecmp.h"
#include "Source/D2Hell/D2Hell.h"
#include "Source/Fog/Fog.h"
#include "Source/Storm/Storm.h"
#include "Source/D2Headers/d2_platform.h"

static_assert(sizeof(D2PcxHeaderStrc) == 0x80, "D2PcxHeaderStrc: the PCX file header is the 0x80 bytes on disk");
static_assert(sizeof(PcxPaletteTrailer) == 0x301, "PcxPaletteTrailer: the PCX palette trailer is the 0x301 bytes on disk");

#ifndef max
#define max(a, b) (((a) > (b)) ? (a) : (b))
#endif

#ifndef D2_DEFINED_FN_pfnRGBToPaletteIndex
#define D2_DEFINED_FN_pfnRGBToPaletteIndex
typedef uint8_t (__stdcall *pfnRGBToPaletteIndex)(uint8_t nRed, uint8_t nGreen, uint8_t nBlue);
#endif

namespace D2CMP::Draw {

// The colour conversions take the larger and smaller of two channel fractions, each evaluated once.
static inline double DRAW_MaxChannel(double a, double b) {
    return a > b ? a : b;
}

static inline double DRAW_MinChannel(double a, double b) {
    return a < b ? a : b;
}

// ConvertPaletteRGBtoHSL for BuildAllPaletteTables alone: the same conversion, RGB first.
static __attribute__((noinline)) void DRAW_ConvertPaletteRGBtoHSLLocal(uint8_t * pRGBIn, D2HSLColorStrc * pHSLOut) {
    for (uint32_t i = 256; i; --i) {
      const double dRed = pRGBIn[0] / 255.0;
      const double dGreen = pRGBIn[1] / 255.0;
      const double dBlue = pRGBIn[2] / 255.0;
      const double dMax = DRAW_MaxChannel(dRed, DRAW_MaxChannel(dGreen, dBlue));
      const double dMin = DRAW_MinChannel(dRed, DRAW_MinChannel(dGreen, dBlue));
      const double dLightness = (dMax + dMin) / 2.0;
      if (!(dLightness >= 0.0 && dLightness <= 1.0)) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x3f);
        exit(-1);
      }

      if (dMax == dMin) {
        pHSLOut->dHue = 0.0;
        pHSLOut->dSaturation = 0.0;
        pHSLOut->dLightness = dLightness;
      } else {
        const double dDelta = dMax - dMin;
        double dSaturation;
        if (dLightness <= 0.5) {
          dSaturation = dDelta / (dMax + dMin);
        } else {
          dSaturation = dDelta / (2.0 - (dMax + dMin));
        }
        if (!(dSaturation >= 0.0 && dSaturation <= 1.0)) {
          Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x4d);
          exit(-1);
        }

        double dHue;
        if (dRed == dMax) {
          dHue = (dGreen - dBlue) / dDelta;
        } else if (dGreen == dMax) {
          dHue = 2.0 + (dBlue - dRed) / dDelta;
        } else {
          dHue = 4.0 + (dRed - dGreen) / dDelta;
        }
        dHue *= 60.0;
        if (dHue < 0.0) {
          dHue += 360.0;
        }
        if (!(dHue >= 0.0 && dHue < 360.0)) {
          Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x5c);
          exit(-1);
        }
        pHSLOut->dHue = dHue;
        pHSLOut->dSaturation = dSaturation;
        pHSLOut->dLightness = dLightness;
      }

      pRGBIn += 4;
      ++pHSLOut;
    }
}

double __stdcall GetHueSector(double m1, double m2, double dHue) {
    if (dHue > 360.0) {
      dHue -= 360.0;
    }
    if (dHue < 0.0) {
      dHue += 360.0;
    }
    if (dHue < 60.0) {
      return (m2 - m1) * dHue / 60.0 + m1;
    }
    if (dHue < 180.0) {
      return m2;
    }
    if (dHue < 240.0) {
      return (m2 - m1) * (240.0 - dHue) / 60.0 + m1;
    }

    return m1;
}

static void sConvertPaletteHSLtoRGB(D2HSLColorStrc * pHSLIn, uint8_t * pRGBOut) {
    double m1;
    uint8_t byGreen;
    double dChannel;
    uint8_t byChannel;
    double dP;
    int nPaletteCount = 0x100;
    do {
      uint8_t byRed;
      if (pHSLIn->dSaturation == 0.0) {
        byRed = (uint8_t)(int)(pHSLIn->dLightness * 255.0);
        byGreen = byRed;
        byChannel = byRed;
      } else {
        if (pHSLIn->dLightness <= 0.5) {
          dP = (pHSLIn->dSaturation + 1.0) * pHSLIn->dLightness;
        } else {
          dP = pHSLIn->dLightness + pHSLIn->dSaturation - pHSLIn->dLightness * pHSLIn->dSaturation;
        }

        m1 = pHSLIn->dLightness + pHSLIn->dLightness - dP;
        dChannel = GetHueSector(m1, dP, pHSLIn->dHue + 120.0);
        byChannel = (uint8_t)(int)(dChannel * 255.0);
        byRed = byChannel;
        dChannel = GetHueSector(m1, dP, pHSLIn->dHue);
        byChannel = (uint8_t)(int)(dChannel * 255.0);
        byGreen = byChannel;
        dP = GetHueSector(m1, dP, pHSLIn->dHue - 120.0);
        byChannel = (uint8_t)(int)(dP * 255.0);
      }

      *pRGBOut = byRed;
      pRGBOut[1] = byGreen;
      pRGBOut[2] = byChannel;
      pRGBOut += 4;
      pHSLIn++;
      nPaletteCount--;
    } while (nPaletteCount);
}

uint8_t __stdcall FindNearestPaletteIndex(LPPALETTEENTRY pPallete, uint32_t nPaletteSize, int32_t nRed, int32_t nGreen, int32_t nBlue) {
    int nRedDiff;
    uint8_t byBestIndex = 0;
    uint32_t nMinDistance = -1;
    uint32_t nBestIndex = 0;
    uint32_t nCurrentIndex = 0;
    if (nPaletteSize > 0) {
      uint32_t nColorDistance;
      do {
        nRedDiff = (uint32_t)pPallete[nCurrentIndex].peRed - nRed;
        nColorDistance = ((uint32_t)pPallete[nCurrentIndex].peBlue - nBlue) * ((uint32_t)pPallete[nCurrentIndex].peBlue - nBlue) + ((uint32_t)pPallete[nCurrentIndex].peGreen - nGreen) * ((uint32_t)pPallete[nCurrentIndex].peGreen - nGreen) + nRedDiff * nRedDiff;
        if (nColorDistance < nMinDistance) {
          nBestIndex = nCurrentIndex;
          nMinDistance = nColorDistance;
        }

        nCurrentIndex++;
      } while (nCurrentIndex < nPaletteSize);

      byBestIndex = (uint8_t)nBestIndex;
    }

    return byBestIndex;
}

void __stdcall BuildAlphaBlendTables(LPPALETTEENTRY pPalette) {
    uint32_t nAlphaLevel = 0;
    if (3 > nAlphaLevel) {
      do {
        int nOuter = 0;
        int nAlphaValue;
        switch (nAlphaLevel) {
          case 0:
            nAlphaValue = 0xbf;
            break;

          case 1:
            nAlphaValue = 0x7f;
            break;

          default:
            nAlphaValue = 0x3f;
            break;
        }

        const int iAlphaFactor = 0xff - nAlphaValue;
        while (nOuter < 0x100) {
          for (int nInner = 0; 0x100 > nInner; nInner++) {
            ((uint8_t*)pPalette)[0x3500 + (nAlphaLevel << 16) + nInner * 0x100 + nOuter] = FindNearestPaletteIndex(pPalette, 0x100,
              (uint8_t)((uint32_t)(pPalette[nInner].peRed * iAlphaFactor + pPalette[nOuter].peRed * nAlphaValue) / 0xff),
              (uint8_t)((uint32_t)(pPalette[nInner].peGreen * iAlphaFactor + pPalette[nOuter].peGreen * nAlphaValue) / 0xff),
              (uint8_t)((uint32_t)(pPalette[nInner].peBlue * iAlphaFactor + pPalette[nOuter].peBlue * nAlphaValue) / 0xff));
          }

          nOuter++;
        }

        nAlphaLevel++;
      } while (nAlphaLevel < 3);
    }
}

void __stdcall BuildAdditiveBlendTable(LPPALETTEENTRY pPalette) {
    uint8_t* pTables = (uint8_t*)pPalette;
    for (int nOuter = 0; nOuter < 0x100; nOuter++) {
      for (int nInner = 0; nInner < 0x100; nInner++) {
        const uint8_t nRed = (uint8_t)((uint32_t)(pPalette[nInner].peRed + pPalette[nOuter].peRed) < 0xff ? (pPalette[nInner].peRed + pPalette[nOuter].peRed) : 0xff);
        const uint8_t nGreen = (uint8_t)((uint32_t)(pPalette[nInner].peGreen + pPalette[nOuter].peGreen) < 0xff ? (pPalette[nInner].peGreen + pPalette[nOuter].peGreen) : 0xff);
        const uint8_t nBlue = (uint8_t)((uint32_t)(pPalette[nInner].peBlue + pPalette[nOuter].peBlue) < 0xff ? (pPalette[nInner].peBlue + pPalette[nOuter].peBlue) : 0xff);
        pTables[0x33500 + nInner * 0x100 + nOuter] = FindNearestPaletteIndex(pPalette, 0x100, nRed, nGreen, nBlue);
      }
    }
}

void __stdcall BuildMultiplicativeBlendTable(LPPALETTEENTRY pPalette) {
    uint8_t* pTables = (uint8_t*)pPalette;
    for (int nOuter = 0; nOuter < 0x100; nOuter++) {
      for (int nInner = 0; nInner < 0x100; nInner++) {
        pTables[0x43500 + nInner * 0x100 + nOuter] = FindNearestPaletteIndex(pPalette, 0x100,
          (uint8_t)((uint32_t)(pPalette[nInner].peRed * pPalette[nOuter].peRed) / 0xff),
          (uint8_t)((uint32_t)(pPalette[nInner].peGreen * pPalette[nOuter].peGreen) / 0xff),
          (uint8_t)((uint32_t)(pPalette[nInner].peBlue * pPalette[nOuter].peBlue) / 0xff));
      }
    }
}

void __stdcall BuildScreenBlendAndDesatTable(LPPALETTEENTRY pPalette) {
    uint8_t* pTables = (uint8_t*)pPalette;
    for (uint32_t nColorIndex = 0; nColorIndex < 0x100; nColorIndex++) {
      uint8_t nRed = pTables[nColorIndex * 4 + 0];
      uint8_t nGreen = pTables[nColorIndex * 4 + 1];
      uint8_t nBlue = pTables[nColorIndex * 4 + 2];
      if (nRed > 0) {
        nRed += nRed / -3;
      }
      if (nBlue > 0) {
        nBlue += nBlue / -3;
      }
      if (nGreen > 0) {
        nGreen += nGreen / -3;
      }
      pTables[0x6b500 + nColorIndex] = FindNearestPaletteIndex(pPalette, 0x100, nRed, nGreen, nBlue);
    }

    for (uint32_t nOuter = 0; nOuter < 0x100; nOuter++) {
      const uint32_t nScreenWeight = max(max(pTables[nOuter * 4 + 0], pTables[nOuter * 4 + 1]), pTables[nOuter * 4 + 2]);
      const uint32_t nInverseWeight = 0xff - nScreenWeight;
      for (uint32_t nInner = 0; nInner < 0x100; nInner++) {
        pTables[0x5b500 + nInner * 0x100 + nOuter] = FindNearestPaletteIndex(pPalette, 0x100,
          (uint8_t)((pTables[nOuter * 4 + 0] * nScreenWeight + pTables[nInner * 4 + 0] * nInverseWeight) / 0xff),
          (uint8_t)((pTables[nOuter * 4 + 1] * nScreenWeight + pTables[nInner * 4 + 1] * nInverseWeight) / 0xff),
          (uint8_t)((pTables[nOuter * 4 + 2] * nScreenWeight + pTables[nInner * 4 + 2] * nInverseWeight) / 0xff));
      }
    }
}

void __stdcall BuildColorTintTable(LPPALETTEENTRY pPalette) {
    uint8_t* pTables = (uint8_t*)pPalette;
    for (int nTint = 0; nTint < 12; nTint++) {
      for (int nColorIndex = 0; nColorIndex < 0x100; nColorIndex++) {
        const int nValue = pTables[4 * nColorIndex];
        pTables[0x6b727 + 0x100 * nTint + nColorIndex] = FindNearestPaletteIndex(pPalette, 0x100,
          (uint8_t)(pTables[0x6b603 + 3 * nTint] * nValue / 0xff),
          (uint8_t)(pTables[0x6b604 + 3 * nTint] * nValue / 0xff),
          (uint8_t)(pTables[0x6b605 + 3 * nTint] * nValue / 0xff));
      }
    }
}

void __stdcall BuildDarkenTable(LPPALETTEENTRY pPalette) {
    uint8_t* pTables = (uint8_t*)pPalette;
    for (uint32_t nDarkenLevel = 0; nDarkenLevel < 0x20; nDarkenLevel++) {
      for (uint32_t nColorIndex = 0; nColorIndex < 0x100; nColorIndex++) {
        pTables[0x400 + nDarkenLevel * 0x100 + nColorIndex] = FindNearestPaletteIndex(pPalette, 0x100,
          pTables[nColorIndex * 4 + 0] * (nDarkenLevel + 1) >> 5,
          pTables[nColorIndex * 4 + 1] * (nDarkenLevel + 1) >> 5,
          pTables[nColorIndex * 4 + 2] * (nDarkenLevel + 1) >> 5);
      }
    }
}

void __stdcall BuildBrightenTable(LPPALETTEENTRY pPalette) {
    uint32_t nRow = 0;
    uint8_t (*pTables)[0x100] = (uint8_t (*)[0x100])&pPalette[0x900];
    do {
      uint32_t nColorIndex = 0;
      uint32_t nBrightenLevel = nRow + 1;
      LPPALETTEENTRY pEntry = pPalette;
      do {
        pTables[nRow][nColorIndex] = FindNearestPaletteIndex(pPalette, 0x100, ((0xff - (uint32_t)pEntry->peRed) * nBrightenLevel >> 4) + (uint32_t)pEntry->peRed, ((0xff - (uint32_t)pEntry->peGreen) * nBrightenLevel >> 4) + (uint32_t)pEntry->peGreen, ((0xff - (uint32_t)pEntry->peBlue) * nBrightenLevel >> 4) + (uint32_t)pEntry->peBlue);
        nColorIndex++;
        pEntry++;
      } while (nColorIndex < 0x100);
      nRow++;
    } while (nRow < 0x10);
}

void __stdcall BuildHSLTransformTables(LPPALETTEENTRY pPalette, D2HSLColorStrc * pHSLPalette) {
    PALETTEENTRY aRGBBuffer[256];
    D2HSLColorStrc aHSLBuffer[256];
    uint32_t nShift;
    uint32_t nColor;
    uint32_t nIndex;

    for (nShift = 0; nShift < 24; nShift++) {
      const double dHueShift = (float)nShift * 15.0;
      for (nColor = 0; nColor < _countof(aHSLBuffer); nColor++) {
        aHSLBuffer[nColor] = pHSLPalette[nColor];
        aHSLBuffer[nColor].dHue += dHueShift;
        if (aHSLBuffer[nColor].dHue > 360.0) {
          aHSLBuffer[nColor].dHue -= 360.0;
        }
      }
      sConvertPaletteHSLtoRGB(aHSLBuffer, &aRGBBuffer[0].peRed);
      for (nColor = 0; nColor < _countof(aRGBBuffer); nColor++) {
        ((uint8_t*)pPalette)[0x53500 + 0x100 * nShift + nColor] = FindNearestPaletteIndex(pPalette, 0x100, aRGBBuffer[nColor].peRed, aRGBBuffer[nColor].peGreen, aRGBBuffer[nColor].peBlue);
      }
    }

    for (nShift = 0; nShift < 24; nShift++) {
      const double dHueShift = (float)nShift * 15.0;
      for (nColor = 0; nColor < _countof(aHSLBuffer); nColor++) {
        aHSLBuffer[nColor] = pHSLPalette[nColor];
        aHSLBuffer[nColor].dHue += dHueShift;
        if (aHSLBuffer[nColor].dHue > 360.0) {
          aHSLBuffer[nColor].dHue -= 360.0;
        }
        aHSLBuffer[nColor].dSaturation = 0.5;
        aHSLBuffer[nColor].dLightness -= 0.1f;
        if (aHSLBuffer[nColor].dLightness < 0.0) {
          aHSLBuffer[nColor].dLightness = 0.0;
        }
      }
      sConvertPaletteHSLtoRGB(aHSLBuffer, &aRGBBuffer[0].peRed);
      for (nIndex = 0; nIndex < _countof(aRGBBuffer); nIndex++) {
        ((uint8_t*)pPalette)[0x54d00 + 0x100 * nShift + nIndex] = FindNearestPaletteIndex(pPalette, 0x100, aRGBBuffer[nIndex].peRed, aRGBBuffer[nIndex].peGreen, aRGBBuffer[nIndex].peBlue);
      }
    }

    for (nShift = 0; nShift < 24; nShift++) {
      const double dHueShift = (float)nShift * 15.0;
      for (nColor = 0; nColor < _countof(aHSLBuffer); nColor++) {
        aHSLBuffer[nColor] = pHSLPalette[nColor];
        aHSLBuffer[nColor].dHue += dHueShift;
        if (aHSLBuffer[nColor].dHue > 360.0) {
          aHSLBuffer[nColor].dHue -= 360.0;
        }
        aHSLBuffer[nColor].dSaturation = 0.5;
        aHSLBuffer[nColor].dLightness += 0.2f;
        if (aHSLBuffer[nColor].dLightness > 1.0) {
          aHSLBuffer[nColor].dLightness = 1.0;
        }
      }
      sConvertPaletteHSLtoRGB(aHSLBuffer, &aRGBBuffer[0].peRed);
      for (nColor = 0; nColor < _countof(aRGBBuffer); nColor++) {
        ((uint8_t*)pPalette)[0x56500 + 0x100 * nShift + nColor] = FindNearestPaletteIndex(pPalette, 0x100, aRGBBuffer[nColor].peRed, aRGBBuffer[nColor].peGreen, aRGBBuffer[nColor].peBlue);
      }
    }

    for (nColor = 0; nColor < _countof(aHSLBuffer); nColor++) {
      aHSLBuffer[nColor] = pHSLPalette[nColor];
      aHSLBuffer[nColor].dSaturation = 0.0;
      aHSLBuffer[nColor].dLightness *= 0.5;
    }
    sConvertPaletteHSLtoRGB(aHSLBuffer, &aRGBBuffer[0].peRed);
    for (nColor = 0; nColor < _countof(aRGBBuffer); nColor++) {
      ((uint8_t*)pPalette)[0x57d00 + nColor] = FindNearestPaletteIndex(pPalette, 0x100, aRGBBuffer[nColor].peRed, aRGBBuffer[nColor].peGreen, aRGBBuffer[nColor].peBlue);
    }

    for (nColor = 0; nColor < _countof(aHSLBuffer); nColor++) {
      aHSLBuffer[nColor] = pHSLPalette[nColor];
      aHSLBuffer[nColor].dSaturation = 0.0;
      aHSLBuffer[nColor].dLightness = (aHSLBuffer[nColor].dLightness + 0.2f) / 1.2f;
    }
    sConvertPaletteHSLtoRGB(aHSLBuffer, &aRGBBuffer[0].peRed);
    for (nColor = 0; nColor < _countof(aRGBBuffer); nColor++) {
      ((uint8_t*)pPalette)[0x57e00 + nColor] = FindNearestPaletteIndex(pPalette, 0x100, aRGBBuffer[nColor].peRed, aRGBBuffer[nColor].peGreen, aRGBBuffer[nColor].peBlue);
    }

    for (nShift = 0; nShift < 24; nShift++) {
      for (nColor = 0; nColor < _countof(aHSLBuffer); nColor++) {
        if (pHSLPalette[nColor].dHue > 45.0 && pHSLPalette[nColor].dHue < 315.0) {
          aHSLBuffer[nColor] = pHSLPalette[nColor];
          aHSLBuffer[nColor].dHue += (float)nShift * 15.0;
          if (aHSLBuffer[nColor].dHue > 360.0) {
            aHSLBuffer[nColor].dHue -= 360.0;
          }
        }
      }
      sConvertPaletteHSLtoRGB(aHSLBuffer, &aRGBBuffer[0].peRed);
      for (nColor = 0; nColor < _countof(aRGBBuffer); nColor++) {
        ((uint8_t*)pPalette)[0x57f00 + 0x100 * nShift + nColor] = FindNearestPaletteIndex(pPalette, 0x100, aRGBBuffer[nColor].peRed, aRGBBuffer[nColor].peGreen, aRGBBuffer[nColor].peBlue);
      }
    }

    for (nShift = 0; nShift < 12; nShift++) {
      const double dHue = (float)nShift * 30.0;
      for (nColor = 0; nColor < _countof(aHSLBuffer); nColor++) {
        aHSLBuffer[nColor] = pHSLPalette[nColor];
        aHSLBuffer[nColor].dHue = dHue;
        aHSLBuffer[nColor].dSaturation = 1.0;
      }
      sConvertPaletteHSLtoRGB(aHSLBuffer, &aRGBBuffer[0].peRed);
      for (nColor = 0; nColor < _countof(aRGBBuffer); nColor++) {
        ((uint8_t*)pPalette)[0x59800 + 0x100 * nShift + nColor] = FindNearestPaletteIndex(pPalette, 0x100, aRGBBuffer[nColor].peRed, aRGBBuffer[nColor].peGreen, aRGBBuffer[nColor].peBlue);
      }
    }

    for (nIndex = 0; nIndex < 0x100; nIndex++) {
      const uint8_t nGrey = (uint8_t)sqrt((double)(pPalette[nIndex].peGreen * pPalette[nIndex].peGreen + pPalette[nIndex].peRed * pPalette[nIndex].peRed + pPalette[nIndex].peBlue * pPalette[nIndex].peBlue));
      ((uint8_t*)pPalette)[0x5a400 + nIndex] = FindNearestPaletteIndex(pPalette, 0x100, nGrey, 0, 0);
      ((uint8_t*)pPalette)[0x5a500 + nIndex] = FindNearestPaletteIndex(pPalette, 0x100, 0, nGrey, 0);
      ((uint8_t*)pPalette)[0x5a600 + nIndex] = FindNearestPaletteIndex(pPalette, 0x100, 0, 0, nGrey);
    }
}

static void sBuildBrightenLightnessTable(LPPALETTEENTRY pPalette, D2HSLColorStrc * pHSLPalette) {
    tagRGBQUAD rgbWorkBuffer[256];
    double dOldLightness;
    double* pdHSLEntry = &pHSLPalette[0].dLightness;
    int nColorIndex = 0x100;
    do {
      if (*pdHSLEntry != 0.0) {
        dOldLightness = *pdHSLEntry;
        *pdHSLEntry = dOldLightness + 0.20000000298023224;
        if (1.0 < dOldLightness + 0.20000000298023224) {
          *pdHSLEntry = 1.0;
        }
      }

      pdHSLEntry += 3;
      nColorIndex--;
    } while (nColorIndex);

    sConvertPaletteHSLtoRGB(pHSLPalette, &rgbWorkBuffer[0].rgbBlue);
    uint32_t nOutputIndex = 0;
    do {
      uint8_t byNearestIndex;
      byNearestIndex = FindNearestPaletteIndex(pPalette, 0x100, (uint32_t)rgbWorkBuffer[nOutputIndex].rgbBlue, (uint32_t)rgbWorkBuffer[nOutputIndex].rgbGreen, (uint32_t)rgbWorkBuffer[nOutputIndex].rgbRed);
      (&pPalette[0xd00].peRed)[nOutputIndex] = byNearestIndex;
      nOutputIndex++;
    } while (nOutputIndex < 0x100);
}

LPPALETTEENTRY __stdcall BuildAllPaletteTables(tagPALETTEENTRY * pPaletteEntry) {
    static uint8_t gpPaletteArray[39] = {
    0xff, 0xff, 0xff,
    0xff, 0x4d, 0x4d,
    0x0, 0xff, 0x0,
    0x69, 0x69, 0xff,
    0xc7, 0xb3, 0x77,
    0x69, 0x69, 0x69,
    0x0, 0x0, 0x0,
    0xd0, 0xc2, 0x7d,
    0xff, 0xa8, 0x0,
    0xff, 0xff, 0x64,
    0x0, 0x80, 0x0,
    0xae, 0x0, 0xff,
    0x0, 0xc8, 0x0
};

    D2HSLColorStrc ahslColors[256];
    if (!pPaletteEntry) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x2ab);
      exit(-1);
    }

    LPPALETTEENTRY pPaletteData = (LPPALETTEENTRY)D2Hell::D2MemVirtualAlloc(0x6c327);
    memcpy(pPaletteData, pPaletteEntry, 256 * sizeof(tagPALETTEENTRY));
    DRAW_ConvertPaletteRGBtoHSLLocal(&pPaletteData->peRed, ahslColors);
    BuildAlphaBlendTables(pPaletteData);
    BuildDarkenTable(pPaletteData);
    BuildBrightenTable(pPaletteData);
    BuildAdditiveBlendTable(pPaletteData);
    BuildMultiplicativeBlendTable(pPaletteData);
    BuildHSLTransformTables(pPaletteData, ahslColors);
    sBuildBrightenLightnessTable(pPaletteData, ahslColors);
    BuildScreenBlendAndDesatTable(pPaletteData);
    memcpy(pPaletteData + 0x1ad80, gpPaletteArray, sizeof(gpPaletteArray));
    BuildColorTintTable(pPaletteData);
    return pPaletteData;
}

} // namespace D2CMP::Draw