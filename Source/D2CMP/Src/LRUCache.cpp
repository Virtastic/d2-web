#include "Source/D2CMP/Src/LRUCache.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_ALLOC_POOL_AT
#define D2_ALLOC_POOL_AT(pPool, size, szFile, nLine) Fog::Memory::AllocServerMemory((pPool), (size), (szFile), (nLine), 0)
#endif

#ifndef D2_FREE_POOL_AT
#define D2_FREE_POOL_AT(pPool, p, szFile, nLine) Fog::Memory::FreeServerMemory((pPool), (p), (szFile), (nLine), 0)
#endif

#ifndef D2_DEFINED_FN_pfnLruFreeEntry
#define D2_DEFINED_FN_pfnLruFreeEntry
typedef void (__fastcall *pfnLruFreeEntry)(void * pEntry);
#endif
#ifndef D2_DEFINED_FN_fpLRUCacheForEachFn
#define D2_DEFINED_FN_fpLRUCacheForEachFn
typedef BOOL (__fastcall *fpLRUCacheForEachFn)(D2LRUCacheNodeStrc * pEntry, uint32_t dwCallbackData);
#endif

namespace D2CMP::SRC::LRUCache {

void __fastcall Init(D2LRUCacheStrc * pCache, D2PoolManagerStrc * pMemory, uint32_t dwBufSize, pfnLruFreeEntry pfnFreeEntry, uint32_t nMaxCount) {
    pCache->pAllocator = pMemory;
    pCache->dwBufSize = dwBufSize;
    pCache->nBytesUsed = 0;
    pCache->pfnFreeEntry = pfnFreeEntry;
    pCache->nMaxCount = nMaxCount;
    uint32_t nBufferSize = pCache->nMaxCount * sizeof(D2LRUCacheNodeStrc);
    pCache->pNodeBuffer = (D2LRUCacheNodeStrc*)D2_ALLOC_POOL_AT((D2PoolManagerStrc*)pCache->pAllocator, nBufferSize, ".\\SRC\\LRUCache.cpp", 0x30);
    memset(pCache->pNodeBuffer, 0, nBufferSize);
    for (uint32_t nEntryIdx = 0; nEntryIdx < pCache->nMaxCount; ++nEntryIdx) {
      D2LRUCacheNodeStrc* pNode = &pCache->pNodeBuffer[nEntryIdx];
      if (nEntryIdx < pCache->nMaxCount - 1U) {
        pNode->pNext = &pCache->pNodeBuffer[nEntryIdx + 1];
      }
      if (nEntryIdx > 0) {
        pNode->pPrev = &pCache->pNodeBuffer[nEntryIdx - 1];
      }
      pNode->pBuf = 0;
      pNode->nBufSize = 0;
      pNode->pUserData = 0;
    }

    pCache->nCount = 0;
    pCache->pLRUHead = 0;
    pCache->pLRUTail = 0;
    pCache->nMissCount = 0;
    pCache->nHitCount = 0;
    pCache->pFreeHead = pCache->pNodeBuffer;
    pCache->pFreeTail = &pCache->pNodeBuffer[pCache->nMaxCount - 1];
}

static D2LRUCacheNodeStrc * PopOldest(D2LRUCacheStrc * pCache) {
    D2LRUCacheNodeStrc* pOldestEntry = pCache->pLRUHead;
    if (!pOldestEntry) {
      return nullptr;
    }

    D2LRUCacheNodeStrc* pNextEntry = pOldestEntry->pNext;
    pCache->pLRUHead = pNextEntry;
    if (pNextEntry) {
      pNextEntry->pPrev = 0;
    } else {
      pCache->pLRUTail = 0;
    }

    pOldestEntry->pNext = 0;
    pOldestEntry->pPrev = 0;
    return pOldestEntry;
}

static void sUnlink(D2LRUCacheStrc * pCache, D2LRUCacheNodeStrc * pNode) {
    if (!pCache->pLRUHead) {
      return;
    }
    if (!pNode) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x172);
      exit(-1);
    }
    if (pNode == pCache->pLRUHead) {
      PopOldest(pCache);
      return;
    }
    if (pNode == pCache->pLRUTail) {
      D2LRUCacheNodeStrc* pNewTail;
      pNewTail = pCache->pLRUTail->pPrev;
      pCache->pLRUTail = pNewTail;
      pNewTail->pNext = 0;
    } else {
      pNode->pPrev->pNext = pNode->pNext;
      pNode->pNext->pPrev = pNode->pPrev;
    }

    pNode->pNext = 0;
    pNode->pPrev = 0;
}

void __fastcall ForEach(D2LRUCacheStrc * pCache, fpLRUCacheForEachFn pfnCallback, uint32_t dwCallbackData) {
    if (!pCache) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x19c);
      exit(-1);
    }

    D2LRUCacheNodeStrc* pEntry = pCache->pLRUHead;
    while (pEntry) {
      D2LRUCacheNodeStrc* pNext = pEntry->pNext;
      if (!(*pfnCallback)(pEntry, dwCallbackData)) {
        break;
      }

      pEntry = pNext;
    }
}

static D2LRUCacheNodeStrc * sAllocEntry(D2LRUCacheStrc * pCache, int32_t nEntrySize) {
    if (pCache->nCount == pCache->nMaxCount) {
      return nullptr;
    }
    if ((uint32_t)(pCache->nBytesUsed + nEntrySize) > pCache->dwBufSize) {
      return nullptr;
    }

    D2LRUCacheNodeStrc* pEntry = pCache->pFreeHead;
    if (!pEntry) {
      pEntry = 0;
    } else {
      D2LRUCacheNodeStrc* pNextEntry;
      pNextEntry = pEntry->pNext;
      pCache->pFreeHead = pNextEntry;
      if (pNextEntry) {
        pNextEntry->pPrev = 0;
      } else {
        pCache->pFreeTail = 0;
      }

      pEntry->pNext = 0;
      pEntry->pPrev = 0;
    }
    if (!pCache->pLRUTail) {
      pCache->pLRUHead = pEntry;
    } else {
      pCache->pLRUTail->pNext = pEntry;
      pEntry->pPrev = pCache->pLRUTail;
    }

    pCache->pLRUTail = pEntry;
    if (!pEntry) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x9f);
      exit(-1);
    }

    pCache->nCount++;
    pCache->nBytesUsed += nEntrySize;
    return pEntry;
}

void __fastcall FreeEntry(D2LRUCacheStrc * pCache, D2LRUCacheNodeStrc * pNode) {
    if (!pCache->nCount) {
      return;
    }
    if (!pNode) {
      pNode = PopOldest(pCache);
    } else {
      sUnlink(pCache, pNode);
    }
    if (pNode) {
      pCache->nBytesUsed -= pNode->nBufSize;
      if (pNode->pUserData) {
        pCache->pfnFreeEntry(pNode);
      }
      if (pNode->pBuf) {
        D2_FREE_POOL_AT((D2PoolManagerStrc*)pCache->pAllocator, pNode->pBuf, ".\\SRC\\LRUCache.cpp", 200);
        pNode->pBuf = 0;
        pNode->nBufSize = 0;
        pNode->pUserData = 0;
      }
      if (!pCache->pFreeTail) {
        pCache->pFreeHead = pNode;
      } else {
        pCache->pFreeTail->pNext = pNode;
        pNode->pPrev = pCache->pFreeTail;
      }

      pCache->pFreeTail = pNode;
    }

    pCache->nCount--;
}

void __fastcall MoveToFront(D2LRUCacheStrc * pCache, D2LRUCacheNodeStrc * pNode) {
    if (!pCache->nCount) {
      return;
    }

    pCache->nHitCount++;
    if (!pNode) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xe9);
      exit(-1);
    }

    sUnlink(pCache, pNode);
    if (!pCache->pLRUTail) {
      pCache->pLRUHead = pNode;
    } else {
      pCache->pLRUTail->pNext = pNode;
      pNode->pPrev = pCache->pLRUTail;
    }

    pCache->pLRUTail = pNode;
}

void __fastcall FreeAll(D2LRUCacheStrc * pCache) {
    int nRemaining = pCache->nCount;
    while (nRemaining) {
      FreeEntry(pCache, nullptr);
      nRemaining = pCache->nCount;
    }

    if (!pCache->pNodeBuffer) {
      return;
    }

    D2_FREE_POOL_AT((D2PoolManagerStrc*)pCache->pAllocator, pCache->pNodeBuffer, ".\\SRC\\LRUCache.cpp", 99);
    pCache->pNodeBuffer = 0;
}

D2LRUCacheNodeStrc * __fastcall GetOrAlloc(D2LRUCacheStrc * pCache, uint32_t nEntrySize, void * pUserData) {
    void* nAddress;
    if (!(nEntrySize < pCache->dwBufSize)) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x76);
      exit(-1);
    }

    {
      D2LRUCacheNodeStrc* ppAllocEntry;
      pCache->nMissCount++;
      pCache->nHitCount++;
      ppAllocEntry = sAllocEntry(pCache, nEntrySize);
      while (!ppAllocEntry) {
        FreeEntry(pCache, nullptr);
        ppAllocEntry = sAllocEntry(pCache, nEntrySize);
      }

      nAddress = D2_ALLOC_POOL_AT((D2PoolManagerStrc*)pCache->pAllocator, nEntrySize, ".\\SRC\\LRUCache.cpp", 0x84);
      ppAllocEntry->pBuf = nAddress;
      if (!nAddress) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x85);
        exit(-1);
      }

      ppAllocEntry->nBufSize = nEntrySize;
      ppAllocEntry->pUserData = pUserData;
      return ppAllocEntry;
    }
}

} // namespace D2CMP::SRC::LRUCache