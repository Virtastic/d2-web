#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

namespace D2Win::Src::D2WinPalette {

uint8_t * __fastcall GetActPalettePointer(int32_t nPaletteIndex);
void __stdcall DrawSetOrReloadPalleteMain();
void __fastcall SetPaletteIndex(int32_t bEnableGammaShift);
uint8_t __stdcall GetColorFromCurrentPallete(uint8_t nRed, uint8_t nGreen, uint8_t nBlue);
void __fastcall CopyPalette(void * pDest);
BOOL __fastcall LoadActPalette(uint8_t nAct);
int __stdcall LoadPalette(char * szDatFile, char * szPl2File);
void __fastcall SetCompactLineSpacing(BOOL bCompactLineSpacingMode);
// Builds the 72-entry palette pointer table on the stack and
// hands it to SetPaletteTable. The table is one contiguous array: [0..2] the three act1 palette planes,
// [3..51] the 49 gamma/data palettes, [52..64] the 13 transpose palettes, [65..71]
// act2/act5/neutral/units/index-counter/menu-in-game palettes. GetPalettePointer indexes it.
void __stdcall LoadPalettes();
BOOL __stdcall LoadPaletteFiles(char * szText1, char * szText2);

} // namespace D2Win::Src::D2WinPalette