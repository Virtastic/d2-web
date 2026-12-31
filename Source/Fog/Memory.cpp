#include "Source/Fog/Memory.h"
#include "Source/Fog/Memory.inline.h"
#include "Source/Fog/D2MemoryManagerStrc.h"
#include "Source/Fog/Src/ErrorManager.h"
#include "Source/Fog/Src/LogManager.h"
#include "Source/Fog/Src/String/FogString.h"
#include "Source/Fog/Fog.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/Fog/Memory.data.h"
#include "Source/D2Headers/D2Arch.h"

// The out-of-memory report prints the memory status as 64-bit values split into DWORD halves.
// 32-bit: GlobalMemoryStatus, DWORD-sized fields, high half 0.
// 64-bit: SIZE_T fields would truncate, so GlobalMemoryStatusEx and each DWORDLONG whole.

#ifndef D2_DEFINED_FN_pfnBlizzardError
#define D2_DEFINED_FN_pfnBlizzardError
typedef void (__fastcall *pfnBlizzardError)(char * szMessage, char * szTitle, char * * ppszButtonText, uint32_t dwFlags, uint32_t dwErrorCode, bool bIsFatal);
#endif

// Whether an address that FindBlockContainingAddress placed in a pool block is one of its slots. A malloc'd
// overflow block can lie far above the last pool block on x64, where the slot quotient does not fit the
// 32-bit index, so the x64 test compares it at full width.
#define D2_POOL_SLOT_IN_RANGE(nSlot, pAddr, pCommit, pPool) (((intptr_t)(pAddr) - (intptr_t)(pCommit)) / (int)(pPool)->nBlockSize < (intptr_t)(pPool)->nBlocks)

namespace Fog::Memory {
pfnBlizzardError gpServerMemHeap = (pfnBlizzardError)0x1;
D2MemoryManagerStrc pGlobalPoolSystem = {};

static int32_t sCalcSizeClassIndex(int32_t nSize) {
    if (nSize <= 0x10) {
      return 0;
    }

    uint32_t nBits = nSize < 3 ? 1 : BitLength(nSize - 1);
    return nBits - 4;
}

int32_t __fastcall FindFirstFreeBit(uint32_t dwBits) {
    int nBitIndex = 0;
    if (~dwBits) {
      for (; !(~dwBits >> nBitIndex & 1); nBitIndex++) {}
    }

    return nBitIndex;
}

static int32_t sFindFreeSlotInBitmap(uint32_t * pnBitmap, uint32_t nTotalBits) {
    static uint32_t gdwFogMemoryAllocFlags[33] = {
    0x0,
    0x1,
    0x3,
    0x7,
    0xf,
    0x1f,
    0x3f,
    0x7f,
    0xff,
    0x1ff,
    0x3ff,
    0x7ff,
    0xfff,
    0x1fff,
    0x3fff,
    0x7fff,
    0xffff,
    0x1ffff,
    0x3ffff,
    0x7ffff,
    0xfffff,
    0x1fffff,
    0x3fffff,
    0x7fffff,
    0xffffff,
    0x1ffffff,
    0x3ffffff,
    0x7ffffff,
    0xfffffff,
    0x1fffffff,
    0x3fffffff,
    0x7fffffff,
    0xffffffff
};

    int nWordCount = (int)nTotalBits >> 5;
    int nBaseOffset = 0;
    while (true) {
      switch (nWordCount) {
        default:
          if (pnBitmap[7] != 0xffffffff) {
            return FindFirstFreeBit(pnBitmap[7]) + nBaseOffset + 0xe0;
          }
        case 7:
          if (pnBitmap[6] != 0xffffffff) {
            return FindFirstFreeBit(pnBitmap[6]) + nBaseOffset + 0xc0;
          }
        case 6:
          if (pnBitmap[5] != 0xffffffff) {
            return FindFirstFreeBit(pnBitmap[5]) + nBaseOffset + 0xa0;
          }
        case 5:
          if (pnBitmap[4] != 0xffffffff) {
            return FindFirstFreeBit(pnBitmap[4]) + nBaseOffset + 0x80;
          }
        case 4:
          if (pnBitmap[3] != 0xffffffff) {
            return FindFirstFreeBit(pnBitmap[3]) + nBaseOffset + 0x60;
          }
        case 3:
          if (pnBitmap[2] != 0xffffffff) {
            return FindFirstFreeBit(pnBitmap[2]) + nBaseOffset + 0x40;
          }
        case 2:
          if (pnBitmap[1] != 0xffffffff) {
            return FindFirstFreeBit(pnBitmap[1]) + nBaseOffset + 0x20;
          }
        case 1:
          if (*pnBitmap != 0xffffffff) {
            return FindFirstFreeBit(*pnBitmap) + nBaseOffset;
          }
        case 0:
          break;
      }

      if (nWordCount <= 8) {
        break;
      }
      nWordCount -= 8;
      pnBitmap += 8;
      nBaseOffset += 0x100;
    }

    if (nTotalBits & 0x1f && pnBitmap[nWordCount] != gdwFogMemoryAllocFlags[nTotalBits & 0x1f]) {
      return FindFirstFreeBit(pnBitmap[nWordCount]) + nBaseOffset + nWordCount * 0x20;
    }

    return -1;
}

static void __stdcall sInsertBlockIntoSortedArray(D2PoolBlockStrc * pBlock, D2PoolManagerStrc * nManager) {
    D2PoolBlockEntryStrc* pSortedArray;
    uint32_t nMidIdx;
    uint32_t nHi;
    EnterCriticalSection(&nManager->pSync);
    if ((int)nManager->nBlocks >= (int)nManager->nTotalBlocks) {
      nHi = nManager->nTotalBlocks + 0x20;
      nManager->nTotalBlocks = nHi;
      pSortedArray = (D2PoolBlockEntryStrc*)realloc(nManager->pBlocks, nHi * sizeof(D2PoolBlockEntryStrc));
      nManager->pBlocks = pSortedArray;
      if (!pSortedArray) {
        Src::ErrorManager::UnrecoverableInternalErrorHalt("", Src::ErrorManager::GetInstructionPointer(), 0x261);
        exit(-1);
      }
    }

    nManager->dwMemory = nManager->dwMemory + pBlock->pPool->nSize + sizeof(D2PoolBlockStrc) + ((pBlock->pPool->nBlocks + 0x1f) >> 5) * 4;
    nHi = nManager->nBlocks;
    pSortedArray = nManager->pBlocks;
    BYTE* pCommit = pBlock->pCommit;
    int nLow = 0;
    while (nLow < (int)nHi) {
      nMidIdx = ((int)(nHi - nLow) >> 1) + nLow;
      if (pCommit > (unsigned char*)pSortedArray[nMidIdx].pCommit) {
        nLow = nMidIdx + 1;
      } else {
        nHi = nMidIdx;
      }
    }

    if (nLow < (int)nManager->nBlocks) {
      memmove(pSortedArray + nLow + 1, pSortedArray + nLow, (nManager->nBlocks - nLow) * sizeof(D2PoolBlockEntryStrc));
    }

    pSortedArray[nLow].pBlock = pBlock;
    pSortedArray[nLow].pCommit = pBlock->pCommit;
    nManager->nBlocks++;
    LeaveCriticalSection(&nManager->pSync);
}

static void __stdcall sRemoveBlockFromSortedArray(D2PoolBlockStrc * pBlock, D2PoolManagerStrc * nManager) {
    D2PoolBlockEntryStrc* pSortedArray = nManager->pBlocks;
    CRITICAL_SECTION* pSync = &nManager->pSync;
    EnterCriticalSection(pSync);
    int nLow = 0;
    int nHigh = nManager->nBlocks;
    BYTE* pCommit = pBlock->pCommit;
    int nMid;
    while (nLow < nHigh) {
      nMid = nLow + ((nHigh - nLow) >> 1);
      if (pCommit > (BYTE*)pSortedArray[nMid].pCommit) {
        nLow = nMid + 1;
      } else if (pCommit < (BYTE*)pSortedArray[nMid].pCommit) {
        nHigh = nMid;
      } else {
        goto found;
      }
    }

    LeaveCriticalSection(pSync);
    Src::ErrorManager::UnrecoverableInternalErrorHalt("", Src::ErrorManager::GetInstructionPointer(), 0x2bf);
    exit(-1);

found:
    if (nMid < (int)nManager->nBlocks - 1) {
      memmove(pSortedArray + nMid, pSortedArray + nMid + 1, (nManager->nBlocks - nMid - 1) * sizeof(D2PoolBlockEntryStrc));
    }

    nManager->nBlocks--;
    D2PoolStrc* pPool = pBlock->pPool;
    *(int*)&nManager->dwMemory = (int)nManager->dwMemory - (int)pPool->nSize - (((pPool->nBlocks + 0x1f) >> 5) * 4 + sizeof(D2PoolBlockStrc));
    if ((int)nManager->nBlocks + 0x40 < (int)nManager->nTotalBlocks) {
      nManager->nTotalBlocks -= 0x20;
      nManager->pBlocks = (D2PoolBlockEntryStrc*)realloc(nManager->pBlocks, nManager->nTotalBlocks * sizeof(D2PoolBlockEntryStrc));
      if (!nManager->pBlocks) {
        Src::ErrorManager::UnrecoverableInternalErrorHalt("", Src::ErrorManager::GetInstructionPointer(), 0x2b4);
        exit(-1);
      }
    }

    LeaveCriticalSection(pSync);
}

static LPVOID * __stdcall sAllocPoolBlock(D2PoolStrc * pPool, D2PoolManagerStrc * nManager) {
    uint32_t nNewCapacity;
    if ((int)nManager->nBlocks >= (int)nManager->nTotalBlocks) {
      D2PoolBlockEntryStrc* pReallocResult;
      nNewCapacity = nManager->nTotalBlocks + 0x20;
      nManager->nTotalBlocks = nNewCapacity;
      pReallocResult = (D2PoolBlockEntryStrc*)realloc(nManager->pBlocks, nNewCapacity * sizeof(D2PoolBlockEntryStrc));
      nManager->pBlocks = pReallocResult;
      if (!pReallocResult) {
        Src::ErrorManager::UnrecoverableInternalErrorHalt("", Src::ErrorManager::GetInstructionPointer(), 0x2ff);
        exit(-1);
      }
    }

    nNewCapacity = ((pPool->nBlocks + 0x1f) >> 5) * 4;
    D2PoolBlockStrc* pBlockHeader = (D2PoolBlockStrc*)malloc(nNewCapacity + sizeof(D2PoolBlockStrc));
    uint8_t* pRegion = (uint8_t*)VirtualAlloc((LPVOID)0x0, pPool->nSize, 0x1000, 4);
    if (pBlockHeader && pRegion) {
      memset(&pBlockHeader->nBlocks, 0, sizeof(pBlockHeader->nBlocks) + sizeof(pBlockHeader->pPrev) + sizeof(pBlockHeader->pNext));
      pBlockHeader->pUsage = (DWORD*)(pBlockHeader + 1);
      memset(pBlockHeader->pUsage, 0, nNewCapacity);
      pBlockHeader->pCommit = pRegion;
      pBlockHeader->pPool = pPool;
      pPool->nAllocBlock++;
      sInsertBlockIntoSortedArray(pBlockHeader, nManager);
      return (LPVOID*)&pBlockHeader->pCommit;
    }

    Src::ErrorManager::UnrecoverableInternalErrorHalt("", Src::ErrorManager::GetInstructionPointer(), 800);
    exit(-1);
}

static int32_t __stdcall sFindOrCreateBlockWithFreeSlots(D2PoolBlockStrc * * ppOutBlock, D2PoolManagerStrc * nManager, D2PoolStrc * pPool) {
    D2PoolBlockStrc* pBlock = pPool->pBlocks;
    if (!pBlock) {
      pBlock = (D2PoolBlockStrc*)sAllocPoolBlock(pPool, nManager);
      if (pBlock) {
        pPool->pTail = pBlock;
        pPool->pBlocks = pBlock;
      }
      *ppOutBlock = pBlock;
      return 0;
    }

    if ((int)pBlock->nBlocks < pPool->nBlocks) {
      int32_t nSlotIndex = sFindFreeSlotInBitmap((uint32_t*)pBlock->pUsage, pPool->nBlocks);
      if (nSlotIndex >= 0) {
        *ppOutBlock = pBlock;
        return nSlotIndex;
      }
    }

    pBlock = (D2PoolBlockStrc*)sAllocPoolBlock(pPool, nManager);
    if (pBlock) {
      pBlock->pNext = pPool->pBlocks;
      pPool->pBlocks->pPrev = pBlock;
      pPool->pBlocks = pBlock;
    }

    *ppOutBlock = pBlock;
    return 0;
}

// Link word in front of an overflow allocation, chaining it into its pOverflow hash bucket.
// x64 pads it to 16 bytes so the user block keeps malloc's 16-byte alignment.
union D2PoolOverflowHeader {
    uint8_t* pNext;
    alignas(16) uint8_t aAlign[16];
};

void * __fastcall PoolAllocOverflowBlock(D2PoolManagerStrc * pMemory, int32_t nSize, char * szFile, int32_t nFileLine) {
    uint8_t* pNode = (uint8_t*)malloc(nSize + sizeof(D2PoolOverflowHeader));
    if (!pNode) {
      Src::ErrorManager::UnrecoverableInternalErrorHalt("", Src::ErrorManager::GetInstructionPointer(), 0x388);
      exit(-1);
    }

    int nBucket = (intptr_t)pNode % 0x3ff;
    EnterCriticalSection(&pMemory->pSync);
    ((D2PoolOverflowHeader*)pNode)->pNext = pMemory->pOverflow[nBucket];
    pMemory->pOverflow[nBucket] = pNode;
    LeaveCriticalSection(&pMemory->pSync);
    return pNode + sizeof(D2PoolOverflowHeader);
}

void __fastcall FreeTrackedAllocation(D2PoolManagerStrc * nManager, void * nUserPtr, char * szFile, int32_t nLine) {
    nUserPtr = (D2PoolOverflowHeader*)nUserPtr - 1;
    int nBucket = (intptr_t)nUserPtr % 0x3ff;
    D2PoolOverflowHeader* pPrev = nullptr;
    EnterCriticalSection(&nManager->pSync);
    for (D2PoolOverflowHeader* pEntry = (D2PoolOverflowHeader*)nManager->pOverflow[nBucket]; pEntry; pEntry = (D2PoolOverflowHeader*)pEntry->pNext) {
      if (pEntry == nUserPtr) {
        if (!pPrev) {
          nManager->pOverflow[nBucket] = pEntry->pNext;
        } else {
          pPrev->pNext = pEntry->pNext;
        }

        LeaveCriticalSection(&nManager->pSync);
        free(nUserPtr);
        return;
      }

      pPrev = pEntry;
    }

    LeaveCriticalSection(&nManager->pSync);
    free(nUserPtr);
}

void * __fastcall ReallocTrackedAllocation(D2PoolManagerStrc * pManager, void * pUserPtr, int32_t nNewSize, char * szFile, int32_t nLine) {
    pUserPtr = (D2PoolOverflowHeader*)pUserPtr - 1;
    int nBucket = (intptr_t)pUserPtr % 0x3ff;
    D2PoolOverflowHeader* pPrev = nullptr;
    EnterCriticalSection(&pManager->pSync);
    D2PoolOverflowHeader* pEntry = (D2PoolOverflowHeader*)pManager->pOverflow[nBucket];
    while (pEntry) {
      if (pEntry == pUserPtr) {
        if (!pPrev) {
          pManager->pOverflow[nBucket] = pEntry->pNext;
        } else {
          pPrev->pNext = pEntry->pNext;
        }

        D2PoolOverflowHeader* pNewAlloc = (D2PoolOverflowHeader*)realloc(pUserPtr, nNewSize + sizeof(D2PoolOverflowHeader));
        if (!pNewAlloc) {
          Src::ErrorManager::UnrecoverableInternalErrorHalt("", Src::ErrorManager::GetInstructionPointer(), 0x421);
          exit(-1);
        }

        int nNewBucket = (intptr_t)pNewAlloc % 0x3ff;
        pNewAlloc->pNext = pManager->pOverflow[nNewBucket];
        pManager->pOverflow[nNewBucket] = (uint8_t*)pNewAlloc;
        LeaveCriticalSection(&pManager->pSync);
        return pNewAlloc + 1;
      }

      pPrev = pEntry;
      pEntry = (D2PoolOverflowHeader*)pEntry->pNext;
    }

    LeaveCriticalSection(&pManager->pSync);
    return nullptr;
}

static D2PoolBlockStrc * __stdcall sFindBlockContainingAddress(void * nAddress, D2PoolManagerStrc * nManager) {
    D2PoolBlockEntryStrc* pEntries = nManager->pBlocks;
    EnterCriticalSection(&nManager->pSync);
    int nLow = 0;
    int nHigh = nManager->nBlocks;
    while (nLow < nHigh) {
      int nMid = nLow + ((nHigh - nLow) >> 1);
      if (nAddress >= pEntries[nMid].pCommit) {
        nLow = nMid + 1;
      } else {
        nHigh = nMid;
      }
    }

    int nIndex = nLow - 1;
    D2PoolBlockStrc* pBlock = (nIndex >= 0 && nIndex < (int)nManager->nBlocks) ? pEntries[nIndex].pBlock : nullptr;
    LeaveCriticalSection(&nManager->pSync);
    return pBlock;
}

static void sPromoteBlockToFreeListHead(D2PoolStrc * pPool, D2PoolBlockStrc * pBlock) {
    D2PoolBlockStrc* nPrevBlock = pBlock->pPrev;
    if (!(nPrevBlock && (int)nPrevBlock->nBlocks >= pPool->nBlocks)) {
      return;
    }

    nPrevBlock->pNext = pBlock->pNext;
    if (pBlock->pNext) {
      pBlock->pNext->pPrev = pBlock->pPrev;
    } else {
      pPool->pTail = pBlock->pPrev;
    }

    pBlock->pNext = pPool->pBlocks;
    pPool->pBlocks->pPrev = pBlock;
    pPool->pBlocks = pBlock;
    pBlock->pPrev = 0;
}

void __fastcall Free(D2PoolManagerStrc * pMemory, void * * pStruct, char * szFile, int32_t Line0) {
    uint32_t nSlotIndex;
    uint32_t* pBitmapWord;
    uint8_t* pUserPtr;
    D2PoolManagerStrc* pManager = pMemory;
    if (!pMemory) {
      pManager = pGlobalPoolSystem.pManagers;
    }
    if (!*pStruct) {
      return;
    }

    D2PoolBlockStrc* pBlock = sFindBlockContainingAddress(*pStruct, pManager);
    if (pBlock) {
      D2PoolStrc* pPool;
      pUserPtr = (uint8_t*)*pStruct;
      if (pUserPtr >= pBlock->pCommit) {
        pPool = pBlock->pPool;
        nSlotIndex = (uint32_t)(((intptr_t)pUserPtr - (intptr_t)pBlock->pCommit) / (int)pPool->nBlockSize);
        if (!(D2_POOL_SLOT_IN_RANGE(nSlotIndex, pUserPtr, pBlock->pCommit, pPool))) {
          FreeTrackedAllocation(pManager, pUserPtr, szFile, Line0);
          return;
        }

        EnterCriticalSection(&pPool->pSync);
        pBitmapWord = (uint32_t*)(pBlock->pUsage + ((int)nSlotIndex >> 5));
        if (pBlock->pUsage[(int)nSlotIndex >> 5] & BitBuffer::gadwBitMasks[nSlotIndex & 0x1f]) {
          *pBitmapWord &= BitBuffer::gadwInvBitMasks[nSlotIndex & 0x1f];
          pBlock->nBlocks--;
          sPromoteBlockToFreeListHead(pPool, pBlock);
        }

        LeaveCriticalSection(&pPool->pSync);
        return;
      }
    }

    FreeTrackedAllocation(pManager, *pStruct, szFile, Line0);
}

void InitMemoryManagers(D2PoolManagerStrc * pMemory) {
    D2PoolBlockStrc* _Memory;
    D2PoolBlockStrc* pNextBlock;
    D2PoolManagerStrc* pManager = pMemory;
    if (!pMemory) {
      pManager = pGlobalPoolSystem.pManagers;
    }
    if (!pManager->nPools) {
      return;
    }

    EnterCriticalSection(&pManager->pSync);
    int nMemory = 0x0;
    if ((int)pManager->nPools > 0) {
      D2PoolStrc* pPool;
      pPool = pManager->pPools;
      do {
        EnterCriticalSection(&pPool->pSync);
        pNextBlock = pPool->pBlocks;
        while (_Memory = pNextBlock) {
          pNextBlock = _Memory->pNext;
          if (!_Memory->nBlocks) {
            if (_Memory->pPrev) {
              _Memory->pPrev->pNext = pNextBlock;
            }
            if (_Memory->pNext) {
              _Memory->pNext->pPrev = _Memory->pPrev;
            }
            if (pPool->pBlocks == _Memory) {
              pPool->pBlocks = _Memory->pNext;
            }
            if (pPool->pTail == _Memory) {
              pPool->pTail = _Memory->pPrev;
            }

            pPool->nAllocBlock--;
            sRemoveBlockFromSortedArray(_Memory, pManager);
            VirtualFree(_Memory->pCommit, 0, 0x8000);
            free(_Memory);
          }
        }

        LeaveCriticalSection(&pPool->pSync);
        nMemory++;
        pPool++;
      } while (nMemory < (int)pManager->nPools);
    }

    LeaveCriticalSection(&pManager->pSync);
}

void FreeMemoryPool(D2PoolManagerStrc * pMemory) {
    D2PoolBlockStrc* pNextBlock;
    D2PoolBlockStrc* pCurrentBlock;
    uint8_t* pNextOverflow;
    uint8_t* pOverflowNode;
    if (!pGlobalPoolSystem.bInit) {
      return;
    }
    if (!pMemory) {
      pMemory = pGlobalPoolSystem.pManagers;
    }
    if (!pMemory->nPools) {
      return;
    }

    int nPoolIndex = 0;
    if (0 < (int)pMemory->nPools) {
      D2PoolStrc* pPool;
      pPool = pMemory->pPools;
      do {
        pCurrentBlock = pPool->pBlocks;
        while (pCurrentBlock) {
          pNextBlock = pCurrentBlock->pNext;
          VirtualFree(pCurrentBlock->pCommit, 0, 0x8000);
          free(pCurrentBlock);
          pCurrentBlock = pNextBlock;
        }

        DeleteCriticalSection(&pPool->pSync);
        nPoolIndex++;
        pPool++;
      } while (nPoolIndex < (int)pMemory->nPools);
    }

    free(pMemory->pBlocks);
    uint8_t** ppOverflowBucket = pMemory->pOverflow;
    int nBucketsLeft = 0x3ff;
    do {
      pOverflowNode = *ppOverflowBucket;
      while (pOverflowNode) {
        pNextOverflow = *(uint8_t**)pOverflowNode;
        free(pOverflowNode);
        pOverflowNode = pNextOverflow;
      }

      ppOverflowBucket++;
      nBucketsLeft--;
    } while (nBucketsLeft);

    DeleteCriticalSection(&pMemory->pSync);
    memset(pMemory, 0, sizeof(D2PoolManagerStrc));
    EnterCriticalSection(&pGlobalPoolSystem.pSync);
    pGlobalPoolSystem.nManagerIndex[pGlobalPoolSystem.nFreeManagerIndex] = (uint32_t)((intptr_t)pMemory - (intptr_t)pGlobalPoolSystem.pManagers) / sizeof(D2PoolManagerStrc);
    pGlobalPoolSystem.nFreeManagerIndex++;
    LeaveCriticalSection(&pGlobalPoolSystem.pSync);
    if (pMemory != pGlobalPoolSystem.pManagers) {
      return;
    }

    pGlobalPoolSystem.bInit = 0;
    DeleteCriticalSection(&pGlobalPoolSystem.pSync);
}

int InitPoolSystem(D2PoolManagerStrc * * pPoolManager, char * szName, int32_t nMaxBlockSize, int nUnused) {
    if (!pPoolManager) {
      memset(&pGlobalPoolSystem, 0, sizeof(pGlobalPoolSystem));
      InitializeCriticalSection(&pGlobalPoolSystem.pSync);
      pGlobalPoolSystem.bInit = 1;
    }

    EnterCriticalSection(&pGlobalPoolSystem.pSync);
    D2PoolManagerStrc* pNewManager;
    if (pGlobalPoolSystem.nFreeManagerIndex) {
      --pGlobalPoolSystem.nFreeManagerIndex;
      pNewManager = &pGlobalPoolSystem.pManagers[pGlobalPoolSystem.nManagerIndex[pGlobalPoolSystem.nFreeManagerIndex]];
    } else {
      if (pGlobalPoolSystem.nManagers >= OD2_ENGINE_MAX_GAMES + 1) {
        LeaveCriticalSection(&pGlobalPoolSystem.pSync);
        return 0;
      }

      pNewManager = &pGlobalPoolSystem.pManagers[pGlobalPoolSystem.nManagers];
      ++pGlobalPoolSystem.nManagers;
    }
    LeaveCriticalSection(&pGlobalPoolSystem.pSync);

    memset(pNewManager, 0, sizeof(*pNewManager));
    if (pPoolManager) {
      *pPoolManager = pNewManager;
    }

    CRITICAL_SECTION* lpCriticalSection = &pNewManager->pSync;
    InitializeCriticalSection(lpCriticalSection);
    EnterCriticalSection(lpCriticalSection);
    if (szName) {
      Storm::Source::SSTR::SStrCopy(pNewManager->szName, szName, sizeof(pNewManager->szName));
      pNewManager->szName[sizeof(pNewManager->szName) - 1] = '\0';
    }

    int nValue = sCalcSizeClassIndex(nMaxBlockSize);
    const int nPoolCount = nValue + 1;
    if (nPoolCount > (int)_countof(pNewManager->pPools)) {
      Src::ErrorManager::UnrecoverableInternalErrorHalt("", Src::ErrorManager::GetInstructionPointer(), 0x866);
      exit(-1);
    }

    pNewManager->nPools = nPoolCount;
    pNewManager->pBlocks = nullptr;
    for (int nPoolIndex = 0; nPoolIndex < nPoolCount; ++nPoolIndex) {
      InitializeCriticalSection(&pNewManager->pPools[nPoolIndex].pSync);
      int nBlockSize;
      if (nPoolIndex == 0) {
        nBlockSize = 0x10;
      } else {
        nBlockSize = 1 << (nPoolIndex + 4);
      }
      pNewManager->pPools[nPoolIndex].nBlockSize = nBlockSize;
      if (nBlockSize > 1000000 || (nBlockSize << 8) >= 0x40000) {
        nValue = 0x80000 / nBlockSize;
      } else {
        nValue = 0x100;
        if ((nBlockSize << 8) < 0x10000) {
          nValue = 0x10000 / nBlockSize;
        }
      }
      pNewManager->pPools[nPoolIndex].nBlocks = nValue;
      pNewManager->pPools[nPoolIndex].nSize = nBlockSize * nValue;
    }

    memset(pNewManager->pOverflow, 0, sizeof(pNewManager->pOverflow));
    LeaveCriticalSection(lpCriticalSection);
    return 0;
}

void SetPoolIdForMemoryManager(D2PoolManagerStrc * pMemory, int32_t nPoolId) {
    if (!pMemory) {
      pMemory = pGlobalPoolSystem.pManagers;
    }
    if (!pMemory->nPools) {
      return;
    }

    EnterCriticalSection(&pMemory->pSync);
    pMemory->nPoolId = nPoolId;
    LeaveCriticalSection(&pMemory->pSync);
}

DWORD GetMemory(D2PoolManagerStrc * pMemory) {
    if (!pMemory) {
      pMemory = pGlobalPoolSystem.pManagers;
    }

    EnterCriticalSection(&pMemory->pSync);
    DWORD dwMemoryUsed = pMemory->dwMemory;
    LeaveCriticalSection(&pMemory->pSync);
    return dwMemoryUsed;
}

void * __fastcall Alloc(D2PoolManagerStrc * pMemory, size_t MemSize, char * szFile, int32_t Line) {
    if (!pMemory) {
      pMemory = pGlobalPoolSystem.pManagers;
    }
    if (!pGlobalPoolSystem.bInit) {
      InitPoolSystem(nullptr, "Global Pool System", 0x40000, 0x8000);
    }
    if (pMemory->nPoolId) {
      return PoolAllocOverflowBlock(pMemory, (int32_t)MemSize, szFile, Line);
    }
#if OPEND2_SANITIZE_MALLOC
    // A sanitizer build: every block its own malloc, as a manager with a pool id gets, so
    // AddressSanitizer sees its bounds. Free and ReAlloc find no pool block and take it back.
    return PoolAllocOverflowBlock(pMemory, (int32_t)MemSize, szFile, Line);
#endif

    int32_t nSizeClass = sCalcSizeClassIndex((int32_t)MemSize);
    if (nSizeClass >= (int)pMemory->nPools) {
      return PoolAllocOverflowBlock(pMemory, (int32_t)MemSize, szFile, Line);
    }

    D2PoolStrc* pPool = &pMemory->pPools[nSizeClass];
    EnterCriticalSection(&pPool->pSync);
    D2PoolBlockStrc* pPoolBlock;
    int nSlotIndex = sFindOrCreateBlockWithFreeSlots(&pPoolBlock, pMemory, pPool);
    if (nSlotIndex >= pPool->nBlocks) {
      Src::ErrorManager::UnrecoverableInternalErrorHalt("", Src::ErrorManager::GetInstructionPointer(), 0x4f3);
      exit(-1);
    }
    if (!pPoolBlock) {
      LeaveCriticalSection(&pPool->pSync);
      Src::ErrorManager::UnrecoverableInternalErrorHalt("", Src::ErrorManager::GetInstructionPointer(), 0x4f8);
      exit(-1);
    }

    pPoolBlock->nBlocks++;
    if (pPoolBlock->pUsage[nSlotIndex >> 5] & BitBuffer::gadwBitMasks[nSlotIndex & 0x1f]) {
      Src::ErrorManager::UnrecoverableInternalErrorHalt("", Src::ErrorManager::GetInstructionPointer(), 0x4ff);
      exit(-1);
    }

    pPoolBlock->pUsage[nSlotIndex >> 5] |= BitBuffer::gadwBitMasks[nSlotIndex & 0x1f];
    if ((int)pPoolBlock->nBlocks >= pPool->nBlocks && pPoolBlock->pNext && (int)pPoolBlock->pNext->nBlocks < pPool->nBlocks) {
      if (!pPoolBlock->pPrev) {
        pPool->pBlocks = pPoolBlock->pNext;
      } else {
        pPoolBlock->pPrev->pNext = pPoolBlock->pNext;
      }
      if (pPoolBlock->pNext) {
        pPoolBlock->pNext->pPrev = pPoolBlock->pPrev;
      }
      if (!pPool->pTail) {
        Src::ErrorManager::UnrecoverableInternalErrorHalt("", Src::ErrorManager::GetInstructionPointer(), 0x50d);
        exit(-1);
      }

      pPool->pTail->pNext = pPoolBlock;
      pPoolBlock->pPrev = pPool->pTail;
      pPool->pTail = pPoolBlock;
      pPoolBlock->pNext = nullptr;
    }

    void* pResult = pPoolBlock->pCommit + pPool->nBlockSize * nSlotIndex;
    LeaveCriticalSection(&pPool->pSync);
    return pResult;
}

void * __fastcall ReAlloc(D2PoolManagerStrc * pMemory, void * pMemoryToRealloc, size_t nAllocSize, char * szFile, int32_t nLine) {
    D2PoolManagerStrc* pManager = pMemory;
    if (!pManager) {
      pManager = pGlobalPoolSystem.pManagers;
    }
    if (!pMemoryToRealloc) {
      void* pNew = Memory::Alloc(pMemory, nAllocSize, szFile, nLine);
      if (!pNew) {
        Src::ErrorManager::UnrecoverableInternalErrorHalt("", Src::ErrorManager::GetInstructionPointer(), 0x62d);
        exit(-1);
      }

      return pNew;
    }

    D2PoolBlockStrc* pBlock = sFindBlockContainingAddress(pMemoryToRealloc, pManager);
    if (!pBlock) {
      void* pNew = ReallocTrackedAllocation(pManager, pMemoryToRealloc, (int32_t)nAllocSize, szFile, nLine);
      if (!pNew) {
        Src::ErrorManager::UnrecoverableInternalErrorHalt("", Src::ErrorManager::GetInstructionPointer(), 0x635);
        exit(-1);
      }

      return pNew;
    }
    if (pMemoryToRealloc < (void*)pBlock->pCommit) {
      void* pNew = ReallocTrackedAllocation(pManager, pMemoryToRealloc, (int32_t)nAllocSize, szFile, nLine);
      if (!pNew) {
        Src::ErrorManager::UnrecoverableInternalErrorHalt("", Src::ErrorManager::GetInstructionPointer(), 0x63c);
        exit(-1);
      }

      return pNew;
    }

    D2PoolStrc* pPool = pBlock->pPool;
    int nSlotIndex = (int)(((char*)pMemoryToRealloc - (char*)pBlock->pCommit) / (int)pPool->nBlockSize);
    if (!(D2_POOL_SLOT_IN_RANGE(nSlotIndex, pMemoryToRealloc, pBlock->pCommit, pPool))) {
      void* pNew = ReallocTrackedAllocation(pManager, pMemoryToRealloc, (int32_t)nAllocSize, szFile, nLine);
      if (!pNew) {
        Src::ErrorManager::UnrecoverableInternalErrorHalt("", Src::ErrorManager::GetInstructionPointer(), 0x648);
        exit(-1);
      }

      return pNew;
    }

    EnterCriticalSection(&pPool->pSync);
    if (pBlock->pUsage[nSlotIndex >> 5] & BitBuffer::gadwBitMasks[nSlotIndex & 0x1f]) {
      void* pResult;
      int nBlockSize = pPool->nBlockSize;
      if (nBlockSize >= (int)nAllocSize) {
        pResult = pMemoryToRealloc;
        LeaveCriticalSection(&pPool->pSync);
      } else {
        LeaveCriticalSection(&pPool->pSync);
        pResult = Memory::Alloc(pMemory, nAllocSize, szFile, nLine);
        if (!pResult) {
          Src::ErrorManager::UnrecoverableInternalErrorHalt("", Src::ErrorManager::GetInstructionPointer(), 0x68b);
          exit(-1);
        }

        memcpy(pResult, pMemoryToRealloc, nBlockSize);
        Memory::Free(pMemory, &pMemoryToRealloc, szFile, nLine);
      }

      return pResult;
    }

    LeaveCriticalSection(&pPool->pSync);
    Src::ErrorManager::UnrecoverableInternalErrorHalt("", Src::ErrorManager::GetInstructionPointer(), 0x6a0);
    exit(-1);
}

void __fastcall SetServerMemHeap(pfnBlizzardError pfnFunc) {
    gpServerMemHeap = pfnFunc;
}

void * __fastcall AllocClientMemory(size_t nAllocSize, char * szFile, int32_t nLine, int32_t nNull) {
    void* pMemory = Memory::Alloc(nullptr, nAllocSize, szFile, nLine);
    if (!pMemory) {
      Src::ErrorManager::ErrorHandler(ERROR_OutOfMemoryError, szFile, nLine, "");
    }

    return pMemory;
}

BOOL __fastcall FreeClientMemory(void * pMemoryToFree, char * szFile, int32_t nLine, int32_t nNull) {
    void* pMemPtr = pMemoryToFree;
    Memory::Free(nullptr, &pMemPtr, szFile, nLine);
    return 1;
}

void * __fastcall ReAllocClientMemory(void * pMemory, size_t nSize, char * szFile, int32_t nLine, uint32_t nUnused) {
    void* pNewMemory = ReAlloc(nullptr, pMemory, nSize, szFile, nLine);
    if (!pNewMemory) {
      Src::ErrorManager::ErrorHandler(ERROR_OutOfMemoryError, szFile, nLine, "");
    }

    return pNewMemory;
}

// Allocates server-side memory from the pool manager. Returns void* to allocated memory. Calls ErrorHandler on allocation failure.
void * __fastcall AllocServerMemory(D2PoolManagerStrc * pPoolManagerStrc, size_t nSize, char * szFile, int32_t nLine, int32_t nNull) {
    void* pMemory = Memory::Alloc(gpServerMemHeap ? (D2PoolManagerStrc*)pPoolManagerStrc : nullptr, nSize, szFile, nLine);
    if (!pMemory) {
      Src::ErrorManager::ErrorHandler(ERROR_OutOfMemoryError, szFile, nLine, "");
    }

    return pMemory;
}

BOOL __fastcall FreeServerMemory(D2PoolManagerStrc * pPoolManagerStrc, void * pMemoryToFree, char * szFile, int32_t nLine, int32_t nNull) {
    void* pMemPtr = pMemoryToFree;
    Memory::Free(gpServerMemHeap ? (D2PoolManagerStrc*)pPoolManagerStrc : nullptr, &pMemPtr, szFile, nLine);
    return 1;
}

// Reallocates server-side memory to a new size. Returns void* to reallocated memory block. Calls ErrorHandler on reallocation failure.
void * __fastcall ReAllocServerMemory(D2PoolManagerStrc * pPoolManagerStrc, void * pMemory, size_t nNewSize, char * szFile, int nLine, int nUnused) {
    void* pResult = ReAlloc(gpServerMemHeap ? (D2PoolManagerStrc*)pPoolManagerStrc : nullptr, pMemory, nNewSize, szFile, nLine);
    if (!pResult) {
      Src::ErrorManager::ErrorHandler(ERROR_OutOfMemoryError, szFile, nLine, "");
    }

    return pResult;
}

} // namespace Fog::Memory