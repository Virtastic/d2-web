#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2PoolManagerStrc;
struct D2LRUCacheNodeStrc;
#ifndef D2_DEFINED_FN_fpLRUCacheForEachFn
#define D2_DEFINED_FN_fpLRUCacheForEachFn
typedef BOOL (__fastcall *fpLRUCacheForEachFn)(struct D2LRUCacheNodeStrc * pEntry, uint32_t dwCallbackData);
#endif
#ifndef D2_DEFINED_FN_pfnLruFreeEntry
#define D2_DEFINED_FN_pfnLruFreeEntry
typedef void (__fastcall *pfnLruFreeEntry)(void * pEntry);
#endif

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
namespace D2CMP::SRC::LRUCache {

void __fastcall Init(struct D2LRUCacheStrc * pCache, struct D2PoolManagerStrc * pMemory, uint32_t dwBufSize, pfnLruFreeEntry pfnFreeEntry, uint32_t nMaxCount);
void __fastcall ForEach(struct D2LRUCacheStrc * pCache, fpLRUCacheForEachFn pfnCallback, uint32_t dwCallbackData);
void __fastcall FreeEntry(struct D2LRUCacheStrc * pCache, struct D2LRUCacheNodeStrc * pNode);
void __fastcall MoveToFront(struct D2LRUCacheStrc * pCache, struct D2LRUCacheNodeStrc * pNode);
void __fastcall FreeAll(struct D2LRUCacheStrc * pCache);
struct D2LRUCacheNodeStrc * __fastcall GetOrAlloc(struct D2LRUCacheStrc * pCache, uint32_t nEntrySize, void * pUserData);
// 2 internal functions (defined in .cpp)

} // namespace D2CMP::SRC::LRUCache