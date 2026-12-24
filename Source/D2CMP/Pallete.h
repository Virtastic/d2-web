#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2TileLibraryEntryStrc;
struct D2TileLibraryHeaderStrc;
#ifndef D2_DEFINED_FN_pfnTileEntryEnum
#define D2_DEFINED_FN_pfnTileEntryEnum
typedef void (__fastcall *pfnTileEntryEnum)(struct D2TileLibraryEntryStrc * pTileEntry, void * pContext);
#endif

namespace D2CMP::Pallete {

void __stdcall PaletteInitItemPalettes();
void __stdcall PaletteSetAct(int32_t nAct);
uint8_t * __stdcall PaletteGetItemPalette(int32_t nPaletteSet, int32_t nRow);
// Calls pfnCallback(pTileEntry, pContext) for every tile entry of every loaded tile project (gpTileProjectListHead); returns the call count.
int32_t __stdcall TileProjectForEachTileEntry(pfnTileEntryEnum pfnCallback, void * pContext);
// Returns the tile library whose pTiles array holds pTargetEntry, or NULL.
struct D2TileLibraryHeaderStrc * __stdcall TileProjectFindLibraryOfTile(struct D2TileLibraryEntryStrc * pTargetEntry);
void __fastcall PaletteLoadFromFile(char * szPaletteName, int32_t nPaletteSet);
int __fastcall FindLowestSetBitThunk(int dwMask);
uint32_t __stdcall PaletteGetColorShiftIndex(int32_t nIndex, uint32_t dwMask);

} // namespace D2CMP::Pallete