#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2CMP/Src/SpriteCache.h"

// Forward declarations
struct D2GfxDataStrc;
struct D2PoolManagerStrc;
typedef uint32_t eD2UnitType;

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
// The sprite hash table: 0x2000 bucket heads behind 0x2000 dwords, the layout of D2CelDataHashTableStrc at 16x the size.
// The original game clears all 0x10000 bytes; no GfxHash function reads the dwords.
struct D2GfxHashTableStrc {
    uint32_t adwBucketState[0x2000];
    struct D2GfxHashEntryStrc * apBuckets[0x2000];
};
namespace D2CMP::SRC::GfxHash {

// Unlinks hash entry pEntry from its
// bucket (pHashTable->apBuckets[pEntry->nHashKey] -> pEntry->pNext), frees the cache block's async frame
// buffer and the entry itself.
void __thiscall UnlinkCacheEntry(struct D2GfxHashTableStrc * pHashTable, struct D2PoolManagerStrc * pMemory, struct D2GfxHashEntryStrc * pEntry);
void __fastcall InitHashTable(struct D2GfxHashTableStrc * pHashTable);
void __fastcall UnlinkCacheEntry2(struct D2PoolManagerStrc * pMemory, struct D2GfxHashTableStrc * pHashTable, struct D2GfxHashEntryStrc * pEntry);
uint32_t __fastcall CalcDirectionIndex(struct D2GfxDataStrc * pGfxData, uint32_t * pnDirectionDivisor, struct D2CelFileCacheEntryStrc * pCelEntry);
struct D2GfxHashEntryStrc * __fastcall FindEntryByGfxData(struct D2GfxHashTableStrc * pHashTable, struct D2GfxDataStrc * pGfxData, int * pnDirIdx, uint32_t * pnFrameStep, struct D2CelFileCacheEntryStrc * pCelEntry);
struct D2GfxHashEntryStrc * __fastcall AllocCacheEntry(struct D2PoolManagerStrc * pMemory, struct D2GfxHashTableStrc * pHashTable, struct D2CelCacheBlockStrc * pCacheBlock, struct D2GfxDataStrc * pGfxData, struct D2CelFileCacheEntryStrc * pCelEntry);
// 1 internal function (defined in .cpp)

} // namespace D2CMP::SRC::GfxHash