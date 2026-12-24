#include "Source/D2Win/Src/D2WinPalette.h"
#include "Source/D2CMP/D2CMP.h"
#include "Source/D2Hell/D2Hell.h"
#include "Source/D2Win/Src/D2Comp.h"
#include "Source/D2Win/Src/D2WinArchive.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Win/D2Win.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Win/D2WinScrollbar.h"
#include "Source/D2Win/Src/D2WinPalette.data.h"
#include "Source/D2Headers/D2MinMax.h"

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

static uint32_t gbPaletteGammaShiftEnabled = 0x1;
static int gnPaletteGammaShiftState = 0;
static uint8_t gnPaletteIndexCounter[39] = {};
static uint8_t gPaletteTransposeBase[3328] = {};
static uint8_t gPaletteMenuInGame[256] = {};
static uint8_t gPaletteAct1Outdoor[32768] = {};
static uint8_t gPaletteAct2[65536] = {};
uint8_t gPaletteAct1[196608] = {};
static uint8_t gPaletteUnits[256] = {};
static uint8_t gPaletteDataMenuInGame[256] = {};
static PALETTEENTRY MostLikelyCurrentPalletePtr[256] = {};
static uint8_t gPaletteDataBase[12544] = {};
static uint8_t gPaletteAct5[65536] = {};
uint8_t gPaletteActNeutral[65536] = {};
static uint32_t gbGammaShiftActive = 0;
static unsigned int gdwPaletteShiftStartTick = {};

namespace D2Win::Src::D2WinPalette {

// Builds the 72-entry palette pointer table on the stack and hands it to SetPaletteTable. The table is one
// contiguous array: [0..2] the three act1 palette planes, [3..51] the 49 gamma/data palettes, [52..64] the 13
// transpose palettes, [65..71] act2/act5/neutral/units/index-counter/menu-in-game palettes. GetPalettePointer
// indexes it.
void __stdcall LoadPalettes() {
    void* aPaletteTable[72];
    aPaletteTable[0] = gPaletteAct1;
    aPaletteTable[1] = gPaletteAct1 + 0x10000;
    aPaletteTable[2] = gPaletteAct1 + 0x20000;
    void** pPaletteTableEntry = aPaletteTable + 3;
    uint8_t* pPaletteData = gPaletteDataBase;
    do {
      *pPaletteTableEntry = pPaletteData;
      pPaletteData += 0x100;
      pPaletteTableEntry++;
    } while ((intptr_t)pPaletteData < (intptr_t)&gPaletteDataBase[12544]);

    pPaletteTableEntry = aPaletteTable + 0x34;
    pPaletteData = gPaletteTransposeBase;
    do {
      *pPaletteTableEntry = pPaletteData;
      pPaletteData += 0x100;
      pPaletteTableEntry++;
    } while ((intptr_t)pPaletteData < (intptr_t)&gPaletteTransposeBase[3328]);

    aPaletteTable[0x41] = gPaletteAct2;
    aPaletteTable[0x42] = gPaletteAct5;
    aPaletteTable[0x43] = gPaletteActNeutral;
    aPaletteTable[0x44] = gPaletteUnits;
    aPaletteTable[0x45] = gnPaletteIndexCounter;
    aPaletteTable[0x46] = gPaletteMenuInGame;
    aPaletteTable[0x47] = gPaletteDataMenuInGame;
    D2gfx::D2GFX::SetPaletteTable((BYTE**)aPaletteTable);
}

uint8_t * __fastcall GetActPalettePointer(int32_t nPaletteIndex) {
    return gPaletteAct1Outdoor + nPaletteIndex * 0x100;
}

void __stdcall DrawSetOrReloadPalleteMain() {
    if (!gbPaletteGammaShiftEnabled) {
      return;
    }
    if (gbGammaShiftActive) {
      DWORD dwTickCount;
      dwTickCount = GetTickCount();
      if (dwTickCount - gdwPaletteShiftStartTick <= 0x7d0) {
        return;
      }

      gdwPaletteShiftStartTick = GetTickCount();
      gnPaletteGammaShiftState--;
      if (gnPaletteGammaShiftState > 0) {
        goto apply_palette;
      }

      gbGammaShiftActive = 0;
    }

    gbPaletteGammaShiftEnabled = 0;
    apply_palette:
    D2gfx::D2GFX::SetPalette(MostLikelyCurrentPalletePtr);
}

void __fastcall SetPaletteIndex(int32_t bEnableGammaShift) {
    if (bEnableGammaShift) {
      gbGammaShiftActive = 1;
      gdwPaletteShiftStartTick = GetTickCount();
      gnPaletteGammaShiftState = 2;
      gbPaletteGammaShiftEnabled = 1;
    } else {
      gbGammaShiftActive = 0;
      gbPaletteGammaShiftEnabled = 0;
    }

    D2gfx::D2GFX::SetPalette(MostLikelyCurrentPalletePtr);
}

uint8_t __stdcall GetColorFromCurrentPallete(uint8_t nRed, uint8_t nGreen, uint8_t nBlue) {
    return D2CMP::Draw::FindNearestPaletteIndex(MostLikelyCurrentPalletePtr, 0x100, nRed, nGreen, nBlue);
}

void __fastcall CopyPalette(void * pDest) {
    memcpy(pDest, gPaletteDataBase, sizeof(gPaletteDataBase));
}

BOOL __stdcall LoadPaletteFiles(char * szText1, char * szText2) {
    PALETTEENTRY aPalette[256];
    uint8_t* pDatFile = (uint8_t*)D2Hell::D2FileAllocAndLoadD2File(D2WinArchive::GetMemoryPool(), szText1, 0, ".\\Src\\D2WinPalette.cpp", 99);
    uint8_t* pColor = pDatFile;
    for (uint32_t i = 0; i < _countof(aPalette); ++i) {
      aPalette[i].peRed = *pColor++;
      aPalette[i].peGreen = *pColor++;
      aPalette[i].peBlue = *pColor++;
      aPalette[i].peFlags = 0;
    }

    uint8_t* pTables = (uint8_t*)D2Hell::D2FileAllocAndLoadD2File(D2WinArchive::GetMemoryPool(), szText2, 0, ".\\Src\\D2WinPalette.cpp", 0x72);
    memcpy(MostLikelyCurrentPalletePtr, pTables, sizeof(MostLikelyCurrentPalletePtr));
    memcpy(gPaletteAct1, pTables + 0x3500, sizeof(gPaletteAct1));
    memcpy(gPaletteDataBase, pTables + 0x400, sizeof(gPaletteDataBase));
    memcpy(gPaletteAct5, pTables + 0x43500, sizeof(gPaletteAct5));
    memcpy(gPaletteAct2, pTables + 0x33500, sizeof(gPaletteAct2));
    memcpy(gPaletteDataBase + 0x2000, pTables + 0x2400, 0x1000);
    memcpy(gPaletteDataBase + 0x3000, pTables + 0x3400, 0x100);
    memcpy(gPaletteAct1Outdoor, pTables + 0x53500, sizeof(gPaletteAct1Outdoor));
    memcpy(gPaletteActNeutral, pTables + 0x5b500, sizeof(gPaletteActNeutral));
    memcpy(gPaletteUnits, pTables + 0x6b500, sizeof(gPaletteUnits));
    memcpy(gnPaletteIndexCounter, pTables + 0x6b600, sizeof(gnPaletteIndexCounter));
    memcpy(gPaletteTransposeBase, pTables + 0x6b627, sizeof(gPaletteTransposeBase));

    for (uint32_t i = 0; i < _countof(MostLikelyCurrentPalletePtr); ++i) {
      MostLikelyCurrentPalletePtr[i].peFlags = 5;
    }

    PALETTEENTRY* pEntry = MostLikelyCurrentPalletePtr;
    for (uint32_t i = 0; i < _countof(gPaletteMenuInGame); ++i) {
      int nScaledRed = 170 * pEntry->peRed / 100;
      int nRed = D2_MIN(255, nScaledRed);
      int nScaledGreen = 170 * pEntry->peGreen / 100;
      int nGreen = D2_MIN(255, nScaledGreen);
      int nBlue = D2_MIN(255, 170 * pEntry->peBlue / 100);
      gPaletteMenuInGame[i] = GetColorFromCurrentPallete(nRed, nGreen, nBlue);
      gPaletteDataMenuInGame[i] = GetColorFromCurrentPallete(pEntry->peRed, 0, 0);
      ++pEntry;
    }

    LoadPalettes();
    D2gfx::D2GFX::SetPalette(MostLikelyCurrentPalletePtr);
    D2_FREE_AT(pDatFile, ".\\Src\\D2WinPalette.cpp", 0x96);
    D2_FREE_AT(pTables, ".\\Src\\D2WinPalette.cpp", 0x99);
    return 1;
}

BOOL __fastcall LoadActPalette(uint8_t nAct) {
    char szDatPath[260];
    char szPl2Path[260];
    int32_t nActIndex = nAct + 1;
    if (nActIndex < 1 || nActIndex > 5) {
      nActIndex = 1;
    }

    sprintf(szDatPath, "%s\\palette\\act%d\\%s", "DATA\\GLOBAL", nActIndex, "pal.dat");
    sprintf(szPl2Path, "%s\\palette\\act%d\\%s", "DATA\\GLOBAL", nActIndex, "pal.pl2");
    BOOL nResult = LoadPaletteFiles(szDatPath, szPl2Path);
    D2gfx::D2GFX::SetPalette(MostLikelyCurrentPalletePtr);
    return nResult;
}

int __stdcall LoadPalette(char * szDatFile, char * szPl2File) {
    char szDatFullPath[260];
    if (!szDatFile) {
      char szPl2FullPath[260];
      wsprintfA(szPl2FullPath, "%s\\%s", "DATA\\GLOBAL", "palette\\act1\\pal.dat");
      wsprintfA(szDatFullPath, "%s\\%s", "DATA\\GLOBAL", "palette\\act1\\pal.pl2");
      LoadPaletteFiles(szPl2FullPath, szDatFullPath);
    } else {
      LoadPaletteFiles(szDatFile, szPl2File);
    }

    D2Comp::InitEmblemColorTables();
    return 1;
}

void __fastcall SetCompactLineSpacing(BOOL bCompactLineSpacingMode) {
    D2WinTextBox::gbCompactLineSpacingMode = bCompactLineSpacingMode;
}

} // namespace D2Win::Src::D2WinPalette