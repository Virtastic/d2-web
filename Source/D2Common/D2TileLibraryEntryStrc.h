#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2GroundSubTileStrc;
struct D2LRUCacheNodeStrc;

#ifndef D2_DEFINED_D2TileLibraryEntryStrc
#define D2_DEFINED_D2TileLibraryEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TileLibraryEntryStrc {
    int nDirection;
    uint16_t nRoofHeight;
    short nFlags;
    int nHeight;
    int nWidth;
    int nHeightToBottom;
    int nOrientation;
    int nIndex;
    int nSubIndex;
    int nFrame_Rarity;
    int transparentColorRGB24; // Transparent colour, RGB24
    BYTE abSubTileFlags[25]; // 25 subtile flag bytes (5x5); sSerializeTileSet copies them as 6 dwords + 1 byte from D2TileCmpTileSetStrc.abSubTileFlags; TileGetTileFlags returns this array.
    uint8_t field_0x41;
    short nTextureCacheIndex; // 1-based floor-texture cache slot, 0 = not cached.
    int field14_0x44;
    int dwBlockDataOffset; // Archive byte offset of tile block data; passed to D2FileSeekFile in AllocEntry
    int nBlockDataSize;
    int nSubTiles; // subtile record count; every tile renderer loops 0..nSubTiles over pSubTiles
    struct D2GroundSubTileStrc * pSubTiles; // subtile records (D2GroundSubTileStrc; the renderers index them by byte offset)
    char * szFilePath; // DT1 file path; AllocEntry passes it to CheckIfFileExists and reads nBlockDataSize bytes from it into pSubTiles
    struct D2LRUCacheNodeStrc * pLruNode; // sprite-cache LRU node; AllocEntry moves it to front, FreeEntry frees it
}; D2_PACKED_END

#endif // D2_DEFINED_D2TileLibraryEntryStrc