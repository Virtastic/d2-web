// Public interface of D2CMP: the functions, globals and types the other modules use.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2CMP/D2GfxCellNodeStrc.h"

// Forward declarations
struct D2AsyncData_Line0x128;
struct D2CelCacheBlockStrc;
struct D2CelDecodeStateStrc;
struct D2GfxDataStrc;
struct D2LRUCacheNodeStrc;
struct D2PoolManagerStrc;
struct D2SpriteCacheEntryStrc;
struct D2TileCmpTileNodeStrc;
struct D2TileLibraryEntryStrc;
struct D2TileLibraryHashNodeStrc;
struct D2TileLibraryHashRefStrc;
struct D2TileLibraryHashStrc;
struct D2TileLibraryHeaderStrc;
struct DC6;
struct DC6Block;

#ifndef D2_DEFINED_FN_pfnLruFreeEntry
#define D2_DEFINED_FN_pfnLruFreeEntry
typedef void (__fastcall *pfnLruFreeEntry)(void * pEntry);
#endif

#ifndef D2_DEFINED_D2CelDecodeStateStrc
#define D2_DEFINED_D2CelDecodeStateStrc
struct D2CelDecodeStateStrc {
    uint8_t nFlags; // bit0 header only, bit1 loaded, bit2 async decode pending
    uint8_t nDirCount; // directions in this group
    uint8_t nStartDir;
    uint8_t nDirectionsPlus1; // header[0x14] + 1
    uint8_t nFramesPerDir; // header[0x18]
    uint8_t field_0x5;
    uint8_t field_0x6;
    uint8_t field_0x7;
    int32_t bFramesBuilt; // tested 0 and set 1 by sLoadAndCacheDC6
    int32_t aDirOffsets[33]; // DecompressAllFrames writes [nStart+i]
    struct D2AsyncData_Line0x128 * pAsyncData;
    struct D2SpriteCacheEntryStrc * pCacheEntry;
};
#endif // D2_DEFINED_D2CelDecodeStateStrc
#ifndef D2_DEFINED_D2CelCacheBlockStrc
#define D2_DEFINED_D2CelCacheBlockStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2CelCacheBlockStrc {
    eD2UnitType eUnitType; // written by the DCC path only
    int32_t nMode; // copied from D2GfxDataStrc
    int32_t nClassId; // copied from D2GfxDataStrc
    int32_t nUnitToken; // copied from D2GfxDataStrc
    int32_t nCompositToken; // copied from D2GfxDataStrc
    int32_t nArmorToken; // copied from D2GfxDataStrc
    int32_t nModeToken; // copied from D2GfxDataStrc
    int32_t nWeaponClass; // copied from D2GfxDataStrc
    D2CelDecodeStateStrc tDecode;
}; D2_PACKED_END
#endif // D2_DEFINED_D2CelCacheBlockStrc
#ifndef D2_DEFINED_D2CelFileCacheEntryStrc
#define D2_DEFINED_D2CelFileCacheEntryStrc
struct D2CelFileCacheEntryStrc {
    uint8_t byCacheFlags; // bit 0: header could not be loaded (set when the file open/palette load fails); bit 1: has a palette
    uint32_t dwVersion; // DC6 header
    uint32_t dwFlags; // DC6 header
    uint32_t dwEncoding; // DC6 header
    uint32_t dwUnused10; // not written by sLoadDCC
    uint32_t nDirections; // DC6 header; at most 0x20
    uint32_t nFramesPerDirection; // DC6 header
    uint32_t adwDirectionOffsets[33]; // file offset of each direction's first frame, then the file size
    char szCelName[32]; // cel file name copied from the request
};
#endif // D2_DEFINED_D2CelFileCacheEntryStrc
#ifndef D2_DEFINED_D2CodecBitStateStrc
#define D2_DEFINED_D2CodecBitStateStrc
struct D2CodecBitStateStrc {
    uint32_t * pStreamStart; // first 32-bit word of the bit stream; the bit position is ((pCurWord - pStreamStart) << 5) + nBitOffset
    uint32_t * pCurWord; // pointer to current 32-bit word in bit stream
    uint32_t nReserved08; // field at +8 (not directly accessed by bit-reader fns)
    int nBitOffset; // bit offset within current 32-bit word (0..31)
};
#endif // D2_DEFINED_D2CodecBitStateStrc
#ifndef D2_DEFINED_D2CodecFrameComponentStrc
#define D2_DEFINED_D2CodecFrameComponentStrc
struct D2CodecFrameComponentStrc {
    uint32_t nXOffset;
    int32_t nYOffset;
    int32_t nWidth;
    uint32_t nHeight;
    uint32_t nXOffset2;
    uint32_t nDataOffset;
    uint8_t * pData; // decoded data pointer for this component (set from nDataOffset)
    uint32_t nEncSize;
    uint8_t * pSrcRow;
    int32_t nStrideValue0;
    uint32_t nStride;
};
#endif // D2_DEFINED_D2CodecFrameComponentStrc
#ifndef D2_DEFINED_D2CodecPixelBufferEntryStrc
#define D2_DEFINED_D2CodecPixelBufferEntryStrc
struct D2CodecPixelBufferEntryStrc {
    uint8_t * pPrevPixels; // previous-block pixel pointer
    uint8_t * nDstPixelAddress;
    int nPitch;
    int nWidth;
    int nHeight;
};
#endif // D2_DEFINED_D2CodecPixelBufferEntryStrc
#ifndef D2_DEFINED_D2GfxHashEntryStrc
#define D2_DEFINED_D2GfxHashEntryStrc
struct D2GfxHashEntryStrc {
    uint32_t nHashKey;
    int32_t nClassOrOverlayId;
    int32_t nUnitToken;
    int32_t nCompositToken;
    int32_t nArmorToken;
    int32_t nModeToken;
    int32_t nWeaponClass;
    int32_t nDirIndex;
    struct D2CelCacheBlockStrc * pCacheBlock;
    struct D2SpriteCacheEntryStrc * pSpriteCacheEntry;
    struct D2GfxHashEntryStrc * pPrev;
    struct D2GfxHashEntryStrc * pNext;
};
#endif // D2_DEFINED_D2GfxHashEntryStrc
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
#ifndef D2_DEFINED_D2LRUCacheNodeStrc
#define D2_DEFINED_D2LRUCacheNodeStrc
struct D2LRUCacheNodeStrc {
    void * pBuf; // allocated buffer for this entry
    int nBufSize; // size of pBuf in bytes
    void * pUserData; // caller-supplied user data
    struct D2LRUCacheNodeStrc * pNext; // next node in LRU or free list
    struct D2LRUCacheNodeStrc * pPrev; // prev node in LRU or free list
};
#endif // D2_DEFINED_D2LRUCacheNodeStrc
#ifndef D2_DEFINED_D2LRUCacheStrc
#define D2_DEFINED_D2LRUCacheStrc
struct D2LRUCacheStrc {
    void * pAllocator; // Fog memory allocator (pMemory)
    uint32_t dwBufSize; // max total bytes allowed across all live entries
    int nBytesUsed; // total bytes currently allocated across all live entries
    int nCount; // current number of live entries
    struct D2LRUCacheNodeStrc * pNodeBuffer; // pre-allocated flat array of nMaxCount nodes
    uint32_t nMaxCount; // max number of entries
    struct D2LRUCacheNodeStrc * pLRUHead; // oldest entry (evict from here)
    struct D2LRUCacheNodeStrc * pLRUTail; // newest entry (MoveToFront targets here)
    struct D2LRUCacheNodeStrc * pFreeHead; // head of free-node list
    struct D2LRUCacheNodeStrc * pFreeTail; // tail of free-node list
    void (__fastcall *pfnFreeEntry)(void *); // callback invoked when freeing an entry's data; set from Init pfnFreeEntry
    int nMissCount; // incremented by GetOrAlloc on each alloc (miss counter)
    int nHitCount; // incremented by MoveToFront on cache hit
};
#endif // D2_DEFINED_D2LRUCacheStrc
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
#ifndef D2_DEFINED_D2SpriteCacheEntryStrc
#define D2_DEFINED_D2SpriteCacheEntryStrc
struct D2SpriteCacheEntryStrc {
    void * pData; // Allocated block; released via FreeServerMemory in EvictEntry
    uint32_t nSize; // Byte count added to / subtracted from D2GfxMemoryStrc.nUsedMemory
    void * pOwner;
    uint32_t dwFlags; // bit0 = priority LRU queue, bit1 = locked/in-use
    uint32_t dwLastAccess; // GetTickCount(); 15000ms staleness test in AllocEntry2
    struct D2SpriteCacheEntryStrc * pNext; // LRU / free-list forward link
    struct D2SpriteCacheEntryStrc * pPrev; // LRU / free-list backward link
};
#endif // D2_DEFINED_D2SpriteCacheEntryStrc
#ifndef D2_DEFINED_D2SpriteDecodeRequestStrc
#define D2_DEFINED_D2SpriteDecodeRequestStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SpriteDecodeRequestStrc {
    uint32_t (__stdcall *pfnComplete)(uint32_t *, uint32_t, struct D2SpriteDecodeRequestStrc *);
    uint8_t * pCelHeader;
    struct D2CelDecodeStateStrc * pDecodeState;
    int32_t nStartFrame;
    int32_t nFrameCount;
    void * pDecodedFrames; // Fog pResultBuffer
    size_t nDecodedSize; // Fog nResultSize
}; D2_PACKED_END
#endif // D2_DEFINED_D2SpriteDecodeRequestStrc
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
#ifndef D2_DEFINED_D2TileLibraryHashNodeStrc
#define D2_DEFINED_D2TileLibraryHashNodeStrc
struct D2TileLibraryHashNodeStrc {
    int nIndex;
    int nSubIndex;
    int nOrientation;
    struct D2TileLibraryHashRefStrc * pRef;
    struct D2TileLibraryHashNodeStrc * pNext; // next node in this hash bucket; AllocHashEntry links each new node in front of the old head
};
#endif // D2_DEFINED_D2TileLibraryHashNodeStrc
#ifndef D2_DEFINED_D2TileLibraryHashRefStrc
#define D2_DEFINED_D2TileLibraryHashRefStrc
struct D2TileLibraryHashRefStrc {
    struct D2TileLibraryEntryStrc * pTile;
    struct D2TileLibraryHashRefStrc * pNext; // next tile ref of this node; AddTileToChain links each new ref in front of the old head
};
#endif // D2_DEFINED_D2TileLibraryHashRefStrc
#ifndef D2_DEFINED_D2TileLibraryHashStrc
#define D2_DEFINED_D2TileLibraryHashStrc
struct D2TileLibraryHashStrc {
    struct D2TileLibraryHashNodeStrc * pNodes[128];
};
#endif // D2_DEFINED_D2TileLibraryHashStrc
#ifndef D2_DEFINED_D2TileLibraryHeaderStrc
#define D2_DEFINED_D2TileLibraryHeaderStrc
struct D2TileLibraryHeaderStrc {
    int nVersion; // DT1 header major version
    int dwFlags; // DT1 header second dword; FreeTileCache tests 4 (single block, free only the header) and 8 (halt)
    char szLibraryName[260];
    int nTiles; // tile count; FreeTileCache walks pTiles[0..nTiles)
    struct D2TileLibraryEntryStrc * pTiles; // 0x60-byte tile records (file offset relocated to a pointer)
};
#endif // D2_DEFINED_D2TileLibraryHeaderStrc
#ifndef D2_DEFINED_D2TileProjectStrc
#define D2_DEFINED_D2TileProjectStrc
struct D2TileProjectStrc {
    char szFilename[260]; // DT1 path; sFindByFilename compares it
    struct D2TileLibraryHeaderStrc * pTileLibrary; // freed by FreeTileCache in TileProjects::Free
    struct D2TileLibraryHashStrc * pHash; // freed by FreeHashTable
    struct D2TileProjectStrc * pNext; // next loaded tile project
};
#endif // D2_DEFINED_D2TileProjectStrc

// Functions
namespace D2CMP::Draw {
uint8_t __stdcall FindNearestPaletteIndex(LPPALETTEENTRY pPallete, uint32_t nPaletteSize, int32_t nRed, int32_t nGreen, int32_t nBlue);
} // namespace D2CMP::Draw
namespace D2CMP::DUNGEON::Dungeon {
// Tail-calls TileProjects::Alloc (already int* returning) and passes its result straight through unmodified to RET.
int * __stdcall TileProjectAllocSlot(void * pTileProject, char * szFilename);
uint32_t __stdcall TileProjectFindTilesInAllProjects(void * * ppProjects, int32_t nTileType, int32_t nTileSubType, int32_t nSubIndex, struct D2TileLibraryEntryStrc * * pnFoundTiles, uint32_t nMaxTiles);
int32_t __stdcall GetOrientation(struct D2TileLibraryEntryStrc * pTileLibraryEntry);
int32_t __stdcall GetIndex(struct D2TileLibraryEntryStrc * pTileLibraryEntry);
uint32_t __stdcall TileProjectGetTileCount(struct D2TileLibraryEntryStrc * pTileEntry);
int __stdcall TileProjectGetAnimatedTileDataPtr(struct D2TileLibraryEntryStrc * pTileLibraryEntry);
int32_t __stdcall GetSubIndex(struct D2TileLibraryEntryStrc * pTileLibraryEntry);
int __stdcall TileProjectGetRoofHeightIndex(struct D2TileLibraryEntryStrc * pTileLibraryEntry);
BYTE * __stdcall TileGetTileFlags(struct D2TileLibraryEntryStrc * pTileLibraryEntry);
} // namespace D2CMP::DUNGEON::Dungeon
namespace D2CMP::Pallete {
void __stdcall PaletteInitItemPalettes();
void __stdcall PaletteSetAct(int32_t nAct);
uint8_t * __stdcall PaletteGetItemPalette(int32_t nPaletteSet, int32_t nRow);
} // namespace D2CMP::Pallete
namespace D2CMP::SRC::CelCmp {
uint32_t __stdcall GetPaletteShiftValue(uint32_t nPaletteIndex, uint32_t nBitsPerPixel, int32_t nSrcBitsPerPixel, int32_t bIsHigherPalette);
uint32_t __stdcall GetFrameDecodeHandlerReverse(uint32_t nGameDirection, uint32_t nLevelOfRotation);
void __stdcall FixupPointersAndPrepare(struct DC6 * pDC6, struct DC6 * * ppDC6Out, char * szFile, int32_t nLine, int32_t nExpectedFormat, char * szName);
void __stdcall DrawCelFrame(struct D2GfxDataStrc * pGfxData, int32_t nDrawX, int32_t nDrawY, int32_t nClipLeft, int32_t nClipRight, BYTE * pDstBits, int32_t nDstHeight, uint32_t nDstPitch, BYTE * pShadeTable, BYTE * pBlendTable, BYTE * pPalette);
void __stdcall DrawCelFrameFromGfxData(struct D2GfxDataStrc * pGfxData, int32_t nDrawX, int32_t nDrawY, int32_t nClipLeft, int32_t nClipRight, BYTE * pDstBits, int32_t nViewportHeight, uint32_t nDstPitch, uint8_t * pLookupTable1, uint8_t * pBlendTable, int32_t nClipTop, int32_t nClipBottom, uint8_t * pLookupTable2);
void __stdcall DrawCelFrameCentered(struct D2GfxDataStrc * pGfxData, int32_t nDrawX, int32_t nDrawY, int32_t nClipLeft, int32_t nClipRight, BYTE * pDstBits, int32_t nDstHeight, int32_t nDstPitch, BYTE * pBlendTable, uint8_t byBlendColor);
extern "C" struct DC6Block * __stdcall GetDC6BlockFromGfxData(struct D2GfxDataStrc * pGfxData);
extern "C" int32_t __stdcall GetDC6Width(struct DC6Block * pDC6Block);
extern "C" int32_t __stdcall GetDC6Height(struct DC6Block * pDC6Block);
int32_t __stdcall GetDC6OffsetX(struct DC6Block * pDC6Block);
int32_t __stdcall GetDC6OffsetY(struct DC6Block * pDC6Block);
int32_t __stdcall ImageGetFramesCount(struct DC6 * pDC6);
BOOL __stdcall DeleteCellFile(struct DC6 * pDC6);
uint8_t * __stdcall GetDC6BlockPixelData(struct DC6Block * pDC6Block);
} // namespace D2CMP::SRC::CelCmp
namespace D2CMP::SRC::FastCmp {
void __stdcall DrawDebugFillRect(uint8_t * nRowStart, int32_t nRowStride);
} // namespace D2CMP::SRC::FastCmp
namespace D2CMP::SRC::SpriteCache {
void __stdcall Init(BOOL bFreeAll);
BOOL __stdcall AllocEntry(struct D2TileLibraryEntryStrc * pTile, uint32_t dwFlags, uint32_t dwReserved);
void __stdcall GetStats(size_t * pnSize, int * phHandle, ULONG_PTR * pnHitCount, uint32_t * pnUsedPercent);
void __stdcall Lock();
void __stdcall Unlock();
void __stdcall GfxInitLRUCache(struct D2PoolManagerStrc * pMemory, uint32_t pPoolManager);
char * __stdcall ImageReturnImageExtension(int32_t bUseDcc);
void __stdcall SetCompressedDataGlobalAndSaveItToRegistry(BOOL bUseCompressedData);
uint32_t __stdcall GetMemUsage();
uint32_t __stdcall GetCacheSize();
int __stdcall CelDataCacheGetMemUsage();
uint32_t __stdcall CelDataCacheGetMemLimit();
uint32_t __stdcall CountPendingLoads();
BOOL __stdcall IsLoadPending(eD2UnitType eUnitType, int32_t nMode, int32_t nClassId);
void __stdcall CancelPendingLoads();
// Initialises the sprite/CEL data cache.
void __stdcall GfxInitCelDataCache(struct D2PoolManagerStrc * nFlags, uint32_t dwCacheBytes, uint32_t dwUnitCacheBytes, uint32_t dwAvailMemOverride);
void __stdcall Shutdown(int32_t bReleaseMemory);
int __stdcall GetOrLoadSprite(struct D2GfxDataStrc * pGfxData, int32_t bCheckOnly, int32_t bLoadAsCel);
BOOL __stdcall PrecacheSpriteSync(struct D2GfxDataStrc * pGfxData);
} // namespace D2CMP::SRC::SpriteCache
namespace D2CMP::SRC::TileProjects {
struct D2TileLibraryHeaderStrc * __stdcall Alloc(struct D2TileLibraryHashStrc * * ppHash, char * szFilename);
} // namespace D2CMP::SRC::TileProjects
