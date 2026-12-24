#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2CMP/D2CMP.h"

// Forward declarations
struct D2PoolManagerStrc;
#ifndef D2_DEFINED_FN_fnSpriteCacheEntryRelease
#define D2_DEFINED_FN_fnSpriteCacheEntryRelease
typedef void (__fastcall *fnSpriteCacheEntryRelease)(void * pHashEntry);
#endif

struct D2SpriteCache;

#ifndef D2_DEFINED_D2GfxMemoryStrc
#define D2_DEFINED_D2GfxMemoryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GfxMemoryStrc {
    struct D2PoolManagerStrc * pMemory;
    uint32_t pMaxMemory; // Upper memory bound; AllocEntry2 checks: usedMemory+request <= pMaxMemory
    uint32_t nUsedMemory; // Current used memory in bytes; FreeMemory adjusts this under critical section
    int nCounter; // Number of allocated entries (max 0x1400); incremented by Query, decremented by EvictEntry
    struct D2SpriteCache * pSpriteCache;
    struct D2SpriteCacheEntryStrc * pLruHead; // Head of normal LRU eviction queue (least recently used first)
    struct D2SpriteCacheEntryStrc * pLruTail; // Tail of normal LRU eviction queue
    struct D2SpriteCacheEntryStrc * pPriorityLruHead; // Head of priority LRU queue for high-priority cache entries
    struct D2SpriteCacheEntryStrc * pPriorityLruTail; // Tail of priority LRU queue
    struct D2SpriteCacheEntryStrc * pFreeHead; // Head of free entry list; initialized to &pSpriteCache->aEntries[0]
    struct D2SpriteCacheEntryStrc * pFreeTail; // Tail of free entry list; initialized to &pSpriteCache->aEntries[5119]
    void (__fastcall *pfnReleaseEntry)(void *); // Validation/eviction callback function pointer; non-null = initialized
    CRITICAL_SECTION lpCriticalSection; // Win32 CRITICAL_SECTION (24 bytes); protects nUsedMemory and eviction
    uint32_t nTotalAllocs; // Total allocation count since initialization
    uint32_t nAllocations; // Current active allocation count; incremented each AllocEntry2 call
}; D2_PACKED_END

#endif // D2_DEFINED_D2GfxMemoryStrc
#ifndef D2_DEFINED_D2SpriteCache
#define D2_DEFINED_D2SpriteCache
struct D2SpriteCache {
    D2SpriteCacheEntryStrc aEntries[5120]; // 5120 entries of 0x1C bytes = 0x23000, the exact AllocServerMemory size in GfxAllocSpriteCache
};

#endif // D2_DEFINED_D2SpriteCache