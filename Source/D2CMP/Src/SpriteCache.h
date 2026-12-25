#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2AsyncData_Line0x128;
struct D2CelCacheBlockStrc;
struct D2GfxDataStrc;
struct D2GfxHashEntryStrc;
struct D2GfxMemoryStrc;
struct D2PoolManagerStrc;
struct D2TileLibraryEntryStrc;
struct D2TileLibraryHeaderStrc;
struct DC6Block;
typedef uint32_t eD2UnitType;
struct D2SpriteDecodeRequestStrc;
#ifndef D2_DEFINED_FN_fnSpriteCacheEntryRelease
#define D2_DEFINED_FN_fnSpriteCacheEntryRelease
typedef void (__fastcall *fnSpriteCacheEntryRelease)(void * pHashEntry);
#endif
#ifndef D2_DEFINED_FN_pfnLruFreeEntry
#define D2_DEFINED_FN_pfnLruFreeEntry
typedef void (__fastcall *pfnLruFreeEntry)(void * pEntry);
#endif

struct D2SpriteCacheEntryStrc;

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
void __stdcall FreeEntry(struct D2TileLibraryEntryStrc * pTile);
int __fastcall LoadFromFile(char * szFilename);
void __fastcall TouchEntry(struct D2TileLibraryHeaderStrc * pTileLibrary);
void __fastcall ReleaseHashEntry(struct D2GfxHashEntryStrc * pHashEntry);
int __fastcall IsDwordAt0x2CSet(void * pEntry);
void __fastcall GfxAllocSpriteCache(struct D2GfxMemoryStrc * pGfxMemory, struct D2PoolManagerStrc * pMemory, uint32_t pMaxMemory, fnSpriteCacheEntryRelease pfnReleaseEntry);
struct D2SpriteCacheEntryStrc * __fastcall EvictEntry(struct D2GfxMemoryStrc * pGfxMemory, struct D2SpriteCacheEntryStrc * pCandidate, uint32_t bPreferOld);
void __fastcall SpriteCacheAllocMemory(struct D2GfxMemoryStrc * pCache, struct D2SpriteCacheEntryStrc * pEntry);
void __fastcall SpriteCacheFreeMemory(struct D2GfxMemoryStrc * pGfxMemory, struct D2SpriteCacheEntryStrc * pCacheEntry, int32_t nFreedSize, uint32_t bEvictPriority);
uint32_t __stdcall DecodeFrameByIndex(uint32_t * pReadBuffer, uint32_t nReadSize, struct D2SpriteDecodeRequestStrc * pRequest);
void __fastcall FreeMemory2(struct D2GfxMemoryStrc * pGfxMemory);
void * * __fastcall AllocEntry2(struct D2GfxMemoryStrc * pGfxMemory, uint32_t nSize, void * pInitData, int32_t bPriority);
// 15 internal functions (defined in .cpp)

} // namespace D2CMP::SRC::SpriteCache