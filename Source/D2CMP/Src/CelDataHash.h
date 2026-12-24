#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2PoolManagerStrc;

struct D2CelDataHashEntryStrc {
    uint32_t nBucket;
    char szFileName[32];
    void * pData;
    struct D2CelDataHashEntryStrc * pPrev;
    struct D2CelDataHashEntryStrc * pNext;
};

struct D2CelDataHashTableStrc {
    uint32_t adwBucketState[512];
    struct D2CelDataHashEntryStrc * apBuckets[512];
};

namespace D2CMP::SRC::CelDataHash {

void __fastcall InitHashTable(struct D2CelDataHashTableStrc * pHashTable);
struct D2CelDataHashEntryStrc * __fastcall FindByFilename(struct D2CelDataHashTableStrc * pHashTable, char * szFileName);
struct D2CelDataHashEntryStrc * __fastcall AllocEntry(struct D2PoolManagerStrc * pPoolManager, struct D2CelDataHashTableStrc * pHashTable, void * nRefCount, char * szFileName);
void __fastcall GfxRemoveCacheEntry(struct D2PoolManagerStrc * pMemory, struct D2CelDataHashTableStrc * pHashTable, struct D2CelDataHashEntryStrc * pEntry);

} // namespace D2CMP::SRC::CelDataHash