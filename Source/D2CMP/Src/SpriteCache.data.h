#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2LRUCacheNodeStrc;
struct D2LRUCacheStrc;
typedef void (__fastcall *pfnLruFreeEntry)(void * pEntry);

extern char gszExtDc6[5];
extern pfnLruFreeEntry gpfnSpriteCacheFreeEntry;
extern struct D2CelDataHashTableStrc gaCelDataHashTable;
extern D2LRUCacheStrc gCelDataCacheLru;
