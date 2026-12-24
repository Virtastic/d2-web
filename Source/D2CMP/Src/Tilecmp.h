#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2GroundSubTileStrc;
struct D2TileLibraryEntryStrc;
struct D2TileLibraryHashStrc;
struct D2TileLibraryHeaderStrc;
#ifndef D2_DEFINED_FN_pfnRGBToPaletteIndex
#define D2_DEFINED_FN_pfnRGBToPaletteIndex
typedef uint8_t (__stdcall *pfnRGBToPaletteIndex)(uint8_t nRed, uint8_t nGreen, uint8_t nBlue);
#endif
#ifndef D2_DEFINED_FN_pfnTilecmpPixelCallback
#define D2_DEFINED_FN_pfnTilecmpPixelCallback
typedef void (__stdcall *pfnTilecmpPixelCallback)(uint32_t dwPixel);
#endif

struct D2TileCmpTileSetStrc;

#ifndef D2_DEFINED_D2PaletteEntryStrc
#define D2_DEFINED_D2PaletteEntryStrc
struct D2PaletteEntryStrc {
    D2PaletteEntryStrc() = default;
    D2PaletteEntryStrc(uint32_t v) { *reinterpret_cast<uint32_t*>(this) = v; }
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }
    D2PaletteEntryStrc(uint8_t byRed, uint8_t byGreen, uint8_t byBlue, uint8_t byAlpha) : r(byRed), g(byGreen), b(byBlue), a(byAlpha) {}

    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
};

#endif // D2_DEFINED_D2PaletteEntryStrc
#ifndef D2_DEFINED_D2TileCmpTileNodeStrc
#define D2_DEFINED_D2TileCmpTileNodeStrc
struct D2TileCmpTileNodeStrc {
    short wOffsetX; // Sub-tile X offset in isometric space
    short wOffsetY; // Sub-tile Y offset in isometric space
    uint8_t nSubIdxLo; // subtile column in the 5x5 grid
    uint8_t nSubIdxHi; // subtile row in the 5x5 grid
    uint16_t wFlags; // Flags: bit0=transparent, bit13=valid (|=0x2001 in ExtractIsometricSubTile)
    uint16_t wPixelSize; // Size of pixel buffer in bytes (0x600 for full 32x32 sub-tile)
    uint16_t wUnk_0A;
    uint8_t * pPixelBuf; // Pixel data buffer (0x600 bytes, freed by FreeTileNode)
    struct D2TileCmpTileNodeStrc * pNext; // Next node in linked list (chain walked by FreeTileSet)
};

#endif // D2_DEFINED_D2TileCmpTileNodeStrc
struct D2TileCmpTileSetListStrc {
    uint32_t dwFlags; // nonzero makes sExportCacheToBuffer set header +4 = 1
    uint32_t dwColorKey; // copied into each new node's dwColorKey by AddTileToSet
    int nTileSetCount; // incremented by AddTileToSet; sExportCacheToBuffer sizes its 0x60-byte entry array from it
    struct D2TileCmpTileSetStrc * pTileSetHead; // head of the node chain (pTileSetChain); FreeTileSetChain frees each node
};

#ifndef D2_DEFINED_D2TileCmpTileSetStrc
#define D2_DEFINED_D2TileCmpTileSetStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TileCmpTileSetStrc {
    int nMinX; // Bounding min X; serialized: width = nMaxX - nMinX
    int nMinY; // Bounding min Y; serialized: height = nMaxY - nMinY
    int nMaxX; // bounding max X; InitTileSetFromDT1 sets 0xa0, sSerializeTileSet writes width = nMaxX - nMinX
    int nMaxY; // bounding max Y; InitTileSetFromDT1 sets -0x80, sSerializeTileSet writes height = nMaxY - nMinY
    int32_t nDirection; // DT1 direction; sSerializeTileSet copies it to the entry's nDirection
    short wRoofHeight; // serialized to the entry's nRoofHeight
    short wFlags; // serialized to the entry's nFlags
    int nTileSetCount; // Child tile set count (incremented by AddTileToSet)
    uint32_t pTileSetNext; // Next child tile set (linked list head)
    uint8_t field_0x20;
    uint8_t field_0x21;
    uint8_t field_0x22;
    uint8_t field_0x23;
    int32_t nOrientation; // serialized to the entry's nOrientation
    int32_t nMainIndex; // serialized to the entry's nIndex
    int32_t nSubIndex; // serialized to the entry's nSubIndex
    int32_t nRarity; // serialized to the entry's nFrame_Rarity
    D2PaletteEntryStrc sTransparentColor; // copied from the list's colour key by AddTileToSet; serialized to the entry's transparent colour; Generate25SubTiles keys on it
    BYTE abSubTileFlags[25]; // the 25 subtile flag bytes (5x5); sSerializeTileSet copies them (6 dwords + 1 byte) to the DT1 entry's subtile flags. The byte after them is set to 2 by AddTileToSet.
    uint8_t nPixelFormatFlags;
    uint8_t field_0x52;
    uint8_t field_0x53;
    int nNodeCount; // Number of cached sub-tile nodes (incremented by Generate25SubTiles)
    struct D2TileCmpTileNodeStrc * pNodeHead; // Head of sub-tile node linked list
    struct D2TileCmpTileSetStrc * pTileSetChain; // Next in tile-set chain (set by AddTileToSet)
}; D2_PACKED_END

#endif // D2_DEFINED_D2TileCmpTileSetStrc
namespace D2CMP::SRC::Tilecmp {

struct D2TileCmpTileNodeStrc * __stdcall AllocTileNode();
struct D2TileCmpTileSetStrc * __stdcall AllocTileSet();
void __stdcall FreeTileSetChain(struct D2TileCmpTileSetListStrc * pTileSetList);
void __stdcall AddTileToSet(struct D2TileCmpTileSetListStrc * pTileSetList, uint16_t wFlags, uint16_t wRoofHeight, uint32_t nOrientation, uint32_t nMainIndex, uint32_t nSubIndex, uint32_t nRarity, uint32_t nDirection, uint32_t * pSubTileFlags);
void __stdcall CacheTileData(struct D2TileCmpTileSetStrc * pTileMeasures, uint32_t * pTilePixels, int32_t nPitch, int32_t nOffsetX, int32_t nOffsetY);
void __stdcall InitTileSetFromDT1(struct D2TileCmpTileSetStrc * pTileSet, void * nDT1Data);
void __stdcall FreeTileCache(struct D2TileLibraryHeaderStrc * pTileLibrary, int32_t nUnused);
void __thiscall DeserializeAndFixup(int32_t pThis, struct D2TileLibraryHeaderStrc * pTileSetData, void * * ppDstBuffer, size_t * pSizeOut);
void __stdcall FixupPointersInPlace(struct D2TileLibraryHeaderStrc * pTileCmpHdr, struct D2TileLibraryHeaderStrc * * ppTileCmpHdrOut, char * szText);
void __stdcall FixupMinimalPointers(struct D2TileLibraryHeaderStrc * pTileCmpHdr, struct D2TileLibraryHeaderStrc * * ppTileCmpHdrOut, char * szText);
// Returns the table, which TileProjects Alloc stores as the project node's pHash.
struct D2TileLibraryHashStrc * __fastcall RegisterTilesForLookup(struct D2TileLibraryHeaderStrc * pTileCmpHdr);
void __stdcall RelocateSubTilePixelData(struct D2TileLibraryEntryStrc * pTile);
// The 64-bit sprite cache entry of a tile: native subtile records, then the tile's 32-bit DT1 block.
uint32_t __stdcall TILECMP_GetSubTileCacheSize(struct D2TileLibraryEntryStrc * pTile);
void * __stdcall TILECMP_GetSubTileBlock(struct D2TileLibraryEntryStrc * pTile);
// Do not retype either half without solving both roles.
void __stdcall ProcessAllTilePixels(struct D2TileLibraryHeaderStrc * pTileCmpHdr, void * pNodeByteIter);
void __stdcall DeepCopyWithRecompression(struct D2TileLibraryHeaderStrc * pSrcTileCmpHdr, struct D2TileLibraryHeaderStrc * * ppDstTileCmpHdr, void * pPaletteContext);
void __stdcall ShallowCopyZeroPointers(struct D2TileLibraryHeaderStrc * pSrcDt1, void * * ppDt1Copy, size_t * pnSize);
// 12 internal functions (defined in .cpp)

} // namespace D2CMP::SRC::Tilecmp