#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2TileLibraryEntryStrc;
#ifndef D2_DEFINED_FN_pfnRGBToPaletteIndex
#define D2_DEFINED_FN_pfnRGBToPaletteIndex
typedef uint8_t (__stdcall *pfnRGBToPaletteIndex)(uint8_t nRed, uint8_t nGreen, uint8_t nBlue);
#endif

#ifndef D2_DEFINED_D2GroundSubTileStrc
#define D2_DEFINED_D2GroundSubTileStrc
struct D2GroundSubTileStrc {
    short nOffsetX; // Sub-tile screen X offset
    short nOffsetY; // Sub-tile screen Y offset
    short nTextureCacheIndex; // 1-based index of this subtile's texture-cache node, 0 = not cached; read/written as a signed word
    uint8_t nSubIdxLo; // Sub-tile index low byte (pSubTile[3])
    uint8_t nSubIdxHi; // Sub-tile index high byte
    uint16_t wFormat; // DT1 sub-block format word; renderers read it as a word (DrawTileSubBlocks, DrawTileComponentsToPixelBuffer) and test bit 0 and bit 2 (bit 2 clear = isometric block)
    uint16_t wDataLength; // Unknown (no reader found)
    uint8_t field_0xc;
    uint8_t field_0xd;
    uint16_t wField0E; // Unknown (no reader found)
    uint8_t * pPixelData; // Pointer to tile pixel/palette data
};

#endif // D2_DEFINED_D2GroundSubTileStrc
namespace D2CMP::SRC::SubTile {

int __fastcall CountRunLength(char byRunValue, char * pCur, char * pEnd, int32_t nMaxRunLen, BOOL * pbAtEnd, uint32_t * pbExactMatch);
char * __fastcall CompressToRLE(char * pDataStart, uint32_t * ppCompressedEnd);
void __fastcall ConvertToIndexed(struct D2GroundSubTileStrc * pDstFrame, struct D2GroundSubTileStrc * pSrcFrame, uint32_t dwColorKey, pfnRGBToPaletteIndex pfnGetPaletteIndex);
int __fastcall IsBlockEmpty(uint8_t * pData);
void __stdcall ExtractIsometricPixels(struct D2GroundSubTileStrc * pSubTileEntry, uint8_t * pSrcPixelData);
void __fastcall RecompressExisting(struct D2GroundSubTileStrc * pSubTileEntry);
void __fastcall CelCmpCompressAllFramesWithColorKey(struct D2TileLibraryEntryStrc * pSrcCelFile, struct D2TileLibraryEntryStrc * pDstCelFile, uint32_t dwColorKey, uint8_t * pfnGetPaletteIndex);
// 4 internal functions (defined in .cpp)

} // namespace D2CMP::SRC::SubTile