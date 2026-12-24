#include "Source/D2CMP/Src/CelDataHash.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_FREE_POOL_AT
#define D2_FREE_POOL_AT(pPool, p, szFile, nLine) Fog::Memory::FreeServerMemory((pPool), (p), (szFile), (nLine), 0)
#endif

#ifndef D2_ALLOC_POOL_AT
#define D2_ALLOC_POOL_AT(pPool, size, szFile, nLine) Fog::Memory::AllocServerMemory((pPool), (size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_POOL_AT
#define D2_NEW_POOL_AT(pPool, T, szFile, nLine) ((T*)D2_ALLOC_POOL_AT((pPool), sizeof(T), (szFile), (nLine)))
#endif

namespace D2CMP::SRC::CelDataHash {

// The cel-cache bucket of a file name: its case-folded Storm hash, folded to 9 bits.
static inline uint32_t GetBucketIndex(char * szFileName) {
    uint32_t nRawHash = Storm::Source::SSTR::SStrHash(szFileName, 1, 0);
    return ((nRawHash >> 8 ^ nRawHash) >> 0x10 ^ nRawHash >> 8 ^ nRawHash) & 0x1ff;
}

void __fastcall InitHashTable(D2CelDataHashTableStrc * pHashTable) {
    memset(pHashTable, 0, sizeof(*pHashTable));
}

D2CelDataHashEntryStrc * __fastcall FindByFilename(D2CelDataHashTableStrc * pHashTable, char * szFileName) {
    if (*szFileName == '\0') {
      return nullptr;
    }

    uint32_t nHashKey = Storm::Source::SSTR::SStrHash(szFileName, 1, 0);
    D2CelDataHashEntryStrc* pCurEntry = pHashTable->apBuckets[(((nHashKey >> 8 ^ nHashKey) >> 8 ^ nHashKey) >> 8 ^ nHashKey) & 0x1ff];
    do {
      int nStrCmpResult;
      if (!pCurEntry) {
        return nullptr;
      }

      nStrCmpResult = strcmp((char*)(uint8_t*)szFileName, pCurEntry->szFileName);
      if (!nStrCmpResult) {
        return pCurEntry;
      }

      pCurEntry = pCurEntry->pNext;
    } while (true);
}

D2CelDataHashEntryStrc * __fastcall AllocEntry(D2PoolManagerStrc * pPoolManager, D2CelDataHashTableStrc * pHashTable, void * nRefCount, char * szFileName) {
    D2CelDataHashEntryStrc* pNewEntry = D2_NEW_POOL_AT(pPoolManager, D2CelDataHashEntryStrc, ".\\SRC\\CelDataHash.cpp", 0x88);
    pNewEntry->pData = nRefCount;
    uint32_t nBucketIdx = GetBucketIndex(szFileName);
    pNewEntry->pPrev = 0;
    D2CelDataHashEntryStrc* nPrevHead = pHashTable->apBuckets[nBucketIdx];
    pNewEntry->pNext = nPrevHead;
    if (nPrevHead) {
      nPrevHead->pPrev = pNewEntry;
    }

    pNewEntry->nBucket = nBucketIdx;
    strcpy(pNewEntry->szFileName, szFileName);

    pHashTable->apBuckets[nBucketIdx] = pNewEntry;
    return pNewEntry;
}

void __fastcall GfxRemoveCacheEntry(D2PoolManagerStrc * pMemory, D2CelDataHashTableStrc * pHashTable, D2CelDataHashEntryStrc * pEntry) {
    if (!pEntry) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xb2);
      exit(-1);
    }
    if (pEntry->pPrev) {
      pEntry->pPrev->pNext = pEntry->pNext;
    }
    if (pEntry->pNext) {
      pEntry->pNext->pPrev = pEntry->pPrev;
    }
    if (pHashTable->apBuckets[pEntry->nBucket] == pEntry) {
      pHashTable->apBuckets[pEntry->nBucket] = pEntry->pNext;
    }

    D2_FREE_POOL_AT(pMemory, pEntry, ".\\SRC\\CelDataHash.cpp", 0x3a);
}

} // namespace D2CMP::SRC::CelDataHash