#include "Source/Storm/Source/SEVT.h"
#include "Source/Storm/H/stpl.h"
#include "Source/Storm/Source/SMem.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Source/SEVT.data.h"
#include "Source/Storm/Source/SMem.inline.h"

#ifndef D2_DEFINED_FN_pfnSEvtHandler
#define D2_DEFINED_FN_pfnSEvtHandler
typedef void (__stdcall *pfnSEvtHandler)(void * pData);
#endif

static char gszTypeNameBREAKCMD[16] = {
    '.',
    '?',
    'A',
    'U',
    'B',
    'R',
    'E',
    'A',
    'K',
    'C',
    'M',
    'D',
    '@',
    '@',
    '\x00',
    '\x00'
};
StormLinkedListStrc gpSevtBreakCmdListHead = {
    /* .nLinkOffset = */ 0x0,
    /* .head = */ {
        /* .pPrevLink = */ (StormLinkStrc*)&gpSevtBreakCmdListHead.head.pPrevLink,
        /* .pNext = */ 0x0
    }
};
static uint32_t gnSevtSnapshotActive = 0;
static D2SevtTypeEntryStrc * * gpEventHashBuckets = 0;
static uint32_t gaEventRegistryHead = 0;
static uint32_t gnSevtRegisteredEventCount = 0;
static _RTL_CRITICAL_SECTION gSevtCritSect = {};

namespace Storm::Source::SEVT {

uint32_t __fastcall LinkedListGetCount(int * pList) {
    return pList[2] <= 0 ? 0 : pList[2];
}

void __fastcall LinkedListUnlinkSelf(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

uint32_t __fastcall LinkedListGetCount2(int * pList) {
    return pList[2] <= 0 ? 0 : pList[2];
}

uint32_t __fastcall TSListHead(int * pList) {
    return pList[2] <= 0 ? 0 : pList[2];
}

uint32_t __fastcall TSListHead2(int * pList) {
    return pList[2] <= 0 ? 0 : pList[2];
}

uint32_t __fastcall TSListHead3(int * pList) {
    return pList[2] <= 0 ? 0 : pList[2];
}

uint32_t __fastcall TSListHead4(int * pList) {
    return pList[2] <= 0 ? 0 : pList[2];
}

void __fastcall LinkedListUnlinkSelf2(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

uint32_t __fastcall LinkedListGetCount3(int * pList) {
    return pList[2] <= 0 ? 0 : pList[2];
}

uint32_t * __fastcall TSLinkConstruct(uint32_t * pData) {
    *pData = 0;
    pData[1] = 0;
    return pData;
}

void __fastcall LinkedListUnlinkSelf3(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

uint32_t __fastcall LinkedListGetCount4(int * pList) {
    return pList[2] <= 0 ? 0 : pList[2];
}

intptr_t __fastcall TSLinkNextOfHandleAt4(void * pHandle) {
    StormLinkStrc* pLink = **(StormLinkStrc***)((char*)pHandle + 4);
    return pLink->pNext <= 0 ? 0 : pLink->pNext;
}

uint32_t __fastcall LinkedListGetCount5(int * pList) {
    return pList[2] <= 0 ? 0 : pList[2];
}

uint32_t * __fastcall TSLinkConstruct2(uint32_t * pData) {
    *pData = 0;
    pData[1] = 0;
    return pData;
}

void __fastcall LinkedListUnlinkSelf4(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

// Returns the smallest power of 2 that can contain the input value times 2 plus 2.
uint32_t __fastcall NextPowerOf2(uint32_t nValue) {
    uint32_t nPowerOf2 = 1;
    while (nPowerOf2 <= nValue * 2 + 2) {
      nPowerOf2 *= 2;
    }

    return nPowerOf2;
}

void __stdcall CopyIdHashTable(D2SevtHandlerTableStrc * pDstTable, D2SevtHandlerTableStrc * pSrcTable) {
    pDstTable->nBucketCount = pSrcTable->nBucketCount;
    pDstTable->nHandlerCount = pSrcTable->nHandlerCount;
    pDstTable->pBuckets = (D2SevtHandlerNodeStrc**)SMem::SMemAlloc(pDstTable->nBucketCount * sizeof(D2SevtHandlerNodeStrc*), ".\\SOURCE\\SEVT.CPP", 0x3e, 0);
    for (uint32_t nBucket = 0; nBucket < pSrcTable->nBucketCount; ++nBucket) {
      D2SevtHandlerNodeStrc* pSrcHandler = pSrcTable->pBuckets[nBucket];
      D2SevtHandlerNodeStrc** ppDstCursor = pDstTable->pBuckets + nBucket;
      while (pSrcHandler) {
        *ppDstCursor = (D2SevtHandlerNodeStrc*)SMem::SMemAlloc(sizeof(D2SevtHandlerNodeStrc), ".\\SOURCE\\SEVT.CPP", 0x45, 0);
        SMem::SMemCopy(*ppDstCursor, pSrcHandler, sizeof(D2SevtHandlerNodeStrc));
        pSrcHandler = pSrcHandler->pNext;
        ppDstCursor = &(*ppDstCursor)->pNext;
      }
      *ppDstCursor = 0;
    }
}

static void DeleteIdHashTable(D2SevtHandlerTableStrc * pTable) {
    D2SevtHandlerNodeStrc** pBuckets;
    uint32_t nBucket = 0;
    if (pTable->nBucketCount > 0) {
      D2SevtHandlerNodeStrc* pObject;
      pBuckets = pTable->pBuckets;
      do {
        pObject = pBuckets[nBucket];
        while (pObject) {
          pBuckets[nBucket] = pObject->pNext;
          SMem::SMemFree(pObject, "delete", -1, 0);
          pBuckets = pTable->pBuckets;
          pObject = pBuckets[nBucket];
        }

        nBucket++;
      } while (nBucket < pTable->nBucketCount);
    }

    SMem::SMemFree(pTable->pBuckets, ".\\SOURCE\\SEVT.CPP", 0x58, 0);
    SMem::SMemFree(pTable, "delete", -1, 0);
}

static D2SevtTypeEntryStrc * FindTypeHashEntry(uint32_t nEventId, uintptr_t nSubId) {
    if (!(gpEventHashBuckets && gaEventRegistryHead)) {
      return nullptr;
    }

    D2SevtTypeEntryStrc* pEntry = gpEventHashBuckets[(nEventId ^ nSubId) & (gaEventRegistryHead - 1)];
    while (pEntry && (pEntry->dwType != nEventId || pEntry->dwSubType != nSubId)) {
      pEntry = pEntry->pNext;
    }
    return pEntry;
}

// Destroys all registered event handlers and cleans up the global event hash table. Iterates through all hash
// buckets, frees handler tables for each event, deallocates event structures, and resets global state.
// Thread-safe via critical section.
BOOL SEvtDestroy() {
    EnterCriticalSection(&gSevtCritSect);
    for (uint32_t i = 0; i < gaEventRegistryHead; i++) {
      for (D2SevtTypeEntryStrc* pEntry = gpEventHashBuckets[i]; pEntry; pEntry = gpEventHashBuckets[i]) {
        for (D2SevtHandlerTableStrc* pTable = pEntry->pHandlerTable; pTable; pTable = pEntry->pHandlerTable) {
          pEntry->pHandlerTable = pTable->pPrevState;
          DeleteIdHashTable(pTable);
        }

        gpEventHashBuckets[i] = pEntry->pNext;
        SMem::SMemFree(pEntry, "delete", -1, 0);
      }
    }

    if (gpEventHashBuckets) {
      SMem::SMemFree(gpEventHashBuckets, "delete", -1, 0);
    }

    gpEventHashBuckets = 0;
    gaEventRegistryHead = 0;
    gnSevtRegisteredEventCount = 0;
    gnSevtSnapshotActive = 1;
    LeaveCriticalSection(&gSevtCritSect);
    return 1;
}

// Pushes a saved copy of an event type's handler table. Finds the (eventId, subId) event, allocates a new
// 0x10-byte table, duplicates the current one into it with SEVT_CopyEventHandlerTable, links the old table as
// its predecessor at [3], and installs the copy as the event's current table.
BOOL __stdcall SEvtPushState(uint32_t nEventId, uintptr_t nSubId) {
    BOOL bSuccess = FALSE;
    EnterCriticalSection(&gSevtCritSect);
    do {
      D2SevtTypeEntryStrc* pTypeEntry;
      if (!(gpEventHashBuckets && gaEventRegistryHead)) {
        pTypeEntry = nullptr;
      } else {
        D2SevtTypeEntryStrc* pEntry = gpEventHashBuckets[(nEventId ^ nSubId) & (gaEventRegistryHead - 1)];
        while (pEntry && (pEntry->dwType != nEventId || pEntry->dwSubType != nSubId)) {
          pEntry = pEntry->pNext;
        }
        pTypeEntry = pEntry;
      }
      if (!pTypeEntry) {
        break;
      }

      D2SevtHandlerTableStrc* pNewTable = (D2SevtHandlerTableStrc*)SMem::SMemAlloc(sizeof(D2SevtHandlerTableStrc), ".\\SOURCE\\SEVT.CPP", 0x11c, 0);
      CopyIdHashTable(pNewTable, pTypeEntry->pHandlerTable);
      pNewTable->pPrevState = pTypeEntry->pHandlerTable;
      pTypeEntry->pHandlerTable = pNewTable;
      gnSevtSnapshotActive = 1;
      bSuccess = TRUE;
    } while (false);
    LeaveCriticalSection(&gSevtCritSect);
    return bSuccess;
}

// The smallest power of two above twice the current count plus one.
static inline uint32_t SEVT_ComputeNewTableSize(uint32_t nCurrent) {
    uint32_t nNewSize = 1;
    while (nNewSize <= (nCurrent + 1) << 1) {
      nNewSize <<= 1;
    }

    return nNewSize;
}

// Registers an event handler: allocates a handler node keyed by dwKey and links it into the handler table for
// (dwEventId, dwSubId); pfnHandler must be non-NULL and dwReserved zero. SEvtDispatch matches its key
// argument against the stored key.
int __stdcall SEvtRegisterHandler(uint32_t dwEventId, uintptr_t dwSubId, uint32_t dwKey, int dwReserved, pfnSEvtHandler pfnHandler) {
    int nValid = (int64_t)(uintptr_t)pfnHandler ? -1 : 0;
    nValid &= !dwReserved ? -1 : 0;
    if (!nValid) {
      SErr::SErrSetLastError(0x57);
      return 0;
    }
    EnterCriticalSection(&gSevtCritSect);
    D2SevtTypeEntryStrc* pEvent = FindTypeHashEntry(dwEventId, dwSubId);
    if (!pEvent) {
      // Grow the type hash table when it is half full.
      if (gnSevtRegisteredEventCount >= gaEventRegistryHead >> 1) {
        uint32_t nNewSize = SEVT_ComputeNewTableSize(gnSevtRegisteredEventCount);
        D2SevtTypeEntryStrc** pNewBuckets = (D2SevtTypeEntryStrc**)SMem::SMemAlloc(nNewSize * sizeof(D2SevtTypeEntryStrc*), ".\\SOURCE\\SEVT.CPP", 0x143, 8);
        if (gpEventHashBuckets && gaEventRegistryHead) {
          for (uint32_t nBucket = 0; nBucket < gaEventRegistryHead; ++nBucket) {
            D2SevtTypeEntryStrc* pNext;
            for (D2SevtTypeEntryStrc* pEntry = gpEventHashBuckets[nBucket]; pEntry; pEntry = pNext) {
              uint32_t nSlot = (pEntry->dwSubType ^ pEntry->dwType) & (nNewSize - 1);
              pNext = pEntry->pNext;
              pEntry->pNext = pNewBuckets[nSlot];
              pNewBuckets[nSlot] = pEntry;
            }
          }
        }
        if (gpEventHashBuckets) {
          SMem::SMemFree(gpEventHashBuckets, ".\\SOURCE\\SEVT.CPP", 0x154, 0);
        }

        gpEventHashBuckets = pNewBuckets;
        gaEventRegistryHead = nNewSize;
      }

      uint32_t nSlot = (dwEventId ^ dwSubId) & (gaEventRegistryHead - 1);
      pEvent = (D2SevtTypeEntryStrc*)SMem::SMemAlloc(sizeof(D2SevtTypeEntryStrc), ".\\SOURCE\\SEVT.CPP", 0x15d, 8);
      pEvent->dwType = dwEventId;
      pEvent->dwSubType = dwSubId;
      pEvent->pHandlerTable = (D2SevtHandlerTableStrc*)SMem::SMemAlloc(sizeof(D2SevtHandlerTableStrc), ".\\SOURCE\\SEVT.CPP", 0x160, 8);
      ++gnSevtRegisteredEventCount;
      pEvent->pNext = gpEventHashBuckets[nSlot];
      gpEventHashBuckets[nSlot] = pEvent;
    }

    // Grow the event's handler table when it is half full; rehashing keeps each chain's order.
    if (pEvent->pHandlerTable->nHandlerCount >= pEvent->pHandlerTable->nBucketCount >> 1) {
      uint32_t nNewSize;
      for (nNewSize = 1; nNewSize <= pEvent->pHandlerTable->nBucketCount * 2 + 2; nNewSize *= 2) {
      }
      D2SevtHandlerNodeStrc** pNewBuckets = (D2SevtHandlerNodeStrc**)SMem::SMemAlloc(nNewSize * sizeof(D2SevtHandlerNodeStrc*), ".\\SOURCE\\SEVT.CPP", 0x16e, 8);
      D2SevtHandlerNodeStrc*** pNewTails = (D2SevtHandlerNodeStrc***)SMem::SMemAlloc(nNewSize * sizeof(D2SevtHandlerNodeStrc**), ".\\SOURCE\\SEVT.CPP", 0x16f, 8);
      for (uint32_t nBucket = 0; nBucket < nNewSize; ++nBucket) {
        pNewTails[nBucket] = &pNewBuckets[nBucket];
      }
      if (pEvent->pHandlerTable->pBuckets && pEvent->pHandlerTable->nBucketCount) {
        for (uint32_t nBucket = 0; nBucket < pEvent->pHandlerTable->nBucketCount; ++nBucket) {
          D2SevtHandlerNodeStrc* pNext;
          for (D2SevtHandlerNodeStrc* pNode = pEvent->pHandlerTable->pBuckets[nBucket]; pNode; pNode = pNext) {
            uint32_t nSlot = pNode->dwKey & (nNewSize - 1);
            pNext = pNode->pNext;
            pNode->pNext = nullptr;
            *pNewTails[nSlot] = pNode;
            pNewTails[nSlot] = &pNode->pNext;
          }
        }
      }

      SMem::SMemFree(pNewTails, ".\\SOURCE\\SEVT.CPP", 0x182, 0);
      if (pEvent->pHandlerTable->pBuckets) {
        SMem::SMemFree(pEvent->pHandlerTable->pBuckets, ".\\SOURCE\\SEVT.CPP", 0x184, 0);
      }

      pEvent->pHandlerTable->pBuckets = pNewBuckets;
      pEvent->pHandlerTable->nBucketCount = nNewSize;
    }

    uint32_t nSlot = (pEvent->pHandlerTable->nBucketCount - 1) & dwKey;
    D2SevtHandlerNodeStrc* pNode = (D2SevtHandlerNodeStrc*)SMem::SMemAlloc(sizeof(D2SevtHandlerNodeStrc), ".\\SOURCE\\SEVT.CPP", 0x18d, 8);
    pNode->dwKey = dwKey;
    pNode->nPriority = ++pEvent->dwSequence;
    pNode->pfnHandler = pfnHandler;
    pNode->pNext = pEvent->pHandlerTable->pBuckets[nSlot];
    pEvent->pHandlerTable->pBuckets[nSlot] = pNode;
    ++pEvent->pHandlerTable->nHandlerCount;
    gnSevtSnapshotActive = 1;
    LeaveCriticalSection(&gSevtCritSect);
    return nValid ? 1 : 0;
}

// Removes one registered handler from an event type.
BOOL __stdcall SEvtUnregisterHandler(uint32_t nEventId, uintptr_t nSubId, uint32_t dwKey, pfnSEvtHandler pfnHandler) {
    BOOL bSuccess = FALSE;
    EnterCriticalSection(&gSevtCritSect);
    do {
      D2SevtTypeEntryStrc* pTypeEntry;
      if (!(gpEventHashBuckets && gaEventRegistryHead)) {
        pTypeEntry = nullptr;
      } else {
        D2SevtTypeEntryStrc* pEntry = gpEventHashBuckets[(nEventId ^ nSubId) & (gaEventRegistryHead - 1)];
        while (pEntry && (pEntry->dwType != nEventId || pEntry->dwSubType != nSubId)) {
          pEntry = pEntry->pNext;
        }
        pTypeEntry = pEntry;
      }
      if (!pTypeEntry) {
        break;
      }

      if (!(pTypeEntry->pHandlerTable->pBuckets && pTypeEntry->pHandlerTable->nBucketCount)) {
        break;
      }
      D2SevtHandlerNodeStrc** ppNext = pTypeEntry->pHandlerTable->pBuckets + (dwKey & (pTypeEntry->pHandlerTable->nBucketCount - 1));
      while (*ppNext) {
        if ((*ppNext)->dwKey == dwKey && (!pfnHandler || (*ppNext)->pfnHandler == pfnHandler)) {
          D2SevtHandlerNodeStrc* pCur = *ppNext;
          *ppNext = pCur->pNext;
          SMem::OperatorDeleteShim(pCur);
          gnSevtSnapshotActive = 1;
          bSuccess = TRUE;
          --pTypeEntry->pHandlerTable->nHandlerCount;
        } else {
          ppNext = &(*ppNext)->pNext;
        }
      }
    } while (false);
    LeaveCriticalSection(&gSevtCritSect);
    return bSuccess;
}

// Removes an entire event type and all of its handlers.
BOOL __stdcall SEvtUnregisterType(uint32_t nEventId, uintptr_t nSubId) {
    BOOL bSuccess = FALSE;
    EnterCriticalSection(&gSevtCritSect);
    do {
      D2SevtTypeEntryStrc* pTypeEntry;
      if (!(gpEventHashBuckets && gaEventRegistryHead)) {
        pTypeEntry = nullptr;
      } else {
        D2SevtTypeEntryStrc* pEntry = gpEventHashBuckets[(nEventId ^ nSubId) & (gaEventRegistryHead - 1)];
        while (pEntry && (pEntry->dwType != nEventId || pEntry->dwSubType != nSubId)) {
          pEntry = pEntry->pNext;
        }
        pTypeEntry = pEntry;
      }
      if (!pTypeEntry) {
        break;
      }

      D2SevtHandlerTableStrc* pCurTable;
      while ((pCurTable = pTypeEntry->pHandlerTable) != nullptr) {
        pTypeEntry->pHandlerTable = pCurTable->pPrevState;
        DeleteIdHashTable(pCurTable);
      }

      D2SevtTypeEntryStrc** ppNext = gpEventHashBuckets + ((nEventId ^ nSubId) & (gaEventRegistryHead - 1));
      while (*ppNext) {
        if (*ppNext == pTypeEntry) {
          D2SevtTypeEntryStrc* pCur = *ppNext;
          *ppNext = pCur->pNext;
          SMem::OperatorDeleteShim(pCur);
          --gnSevtRegisteredEventCount;
        } else {
          ppNext = &(*ppNext)->pNext;
        }
      }

      gnSevtSnapshotActive = 1;
      bSuccess = TRUE;
    } while (false);
    LeaveCriticalSection(&gSevtCritSect);
    return bSuccess;
}

void * __fastcall LinkGetNext(StormLinkStrc * pLink) {
    return (void*)(pLink->pNext <= 0 ? 0 : pLink->pNext);
}

uint32_t __fastcall LinkedListGetNextOffset(int * pList) {
    return pList[1];
}

void __fastcall TSLinkConstructor(StormLinkStrc * pLink) {
    pLink->pPrevLink = 0;
    pLink->pNext = 0;
}

// Calculates the offset position of a node within a linked list structure. Handles both forward and backward
// traversal using signed offset values. Returns the absolute position when given a node pointer and its
// offset metadata.
uintptr_t __thiscall LinkedListGetNodeOffset(StormLinkStrc * pListInfo, intptr_t pNode) {
    uintptr_t nOffset = pListInfo->pNext;
    if ((intptr_t)nOffset < 0) {
      return ~nOffset;
    }
    if (pNode < 0) {
      pNode = (intptr_t)pListInfo - pListInfo->pPrevLink->pNext;
    }

    return nOffset + pNode;
}

void __fastcall LinkedListUnlinkSelf5(StormLinkStrc * pNode) {
    StormLinkStrc** pPrevLink;
    StormLinkStrc* pNext = pNode->pPrevLink;
    if (!pNext) {
      return;
    }

    pPrevLink = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *pPrevLink = pNext;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

void __fastcall InitTerminator(StormLinkedListStrc * pList) {
    StormLinkStrc* pHeadLink = &pList->head;
    pHeadLink->pPrevLink = pHeadLink;
    pList->head.pNext = ~(uintptr_t)pHeadLink;
}

// Pops the handler table most recently pushed for an event type. Finds the (eventId, subId) event, frees its
// current handler table and reinstates the predecessor stored at table[3]; when there is no predecessor it
// calls SEvtUnregisterType to remove the event entirely.
BOOL __stdcall SEvtPopState(uint32_t nEventId, uintptr_t nSubId) {
    BOOL bSuccess = FALSE;
    EnterCriticalSection(&gSevtCritSect);
    do {
      D2SevtTypeEntryStrc* pTypeEntry;
      if (!(gpEventHashBuckets && gaEventRegistryHead)) {
        pTypeEntry = nullptr;
      } else {
        D2SevtTypeEntryStrc* pEntry = gpEventHashBuckets[(nEventId ^ nSubId) & (gaEventRegistryHead - 1)];
        while (pEntry && (pEntry->dwType != nEventId || pEntry->dwSubType != nSubId)) {
          pEntry = pEntry->pNext;
        }
        pTypeEntry = pEntry;
      }
      if (!pTypeEntry) {
        break;
      }

      if (!pTypeEntry->pHandlerTable->pPrevState) {
        bSuccess = SEvtUnregisterType(nEventId, nSubId);
        break;
      }

      D2SevtHandlerTableStrc* pNext = pTypeEntry->pHandlerTable->pPrevState;
      DeleteIdHashTable(pTypeEntry->pHandlerTable);
      pTypeEntry->pHandlerTable = pNext;
    } while (false);
    gnSevtSnapshotActive = 1;
    LeaveCriticalSection(&gSevtCritSect);
    return bSuccess;
}

uint32_t __fastcall LinkedListGetCount6(int * pList) {
    return pList[2] <= 0 ? 0 : pList[2];
}

uint32_t * __fastcall TSLinkConstructor2(uint32_t * pData) {
    *pData = 0;
    pData[1] = 0;
    return pData;
}

void __fastcall LinkedListUnlinkSelf6(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

// Returns the next node in the linked list, or the head node if the input is NULL. Used for iteration where
// NULL represents the start position. Adds 4-byte offset to get to the next link field.
int32_t __thiscall LinkedListGetNextOrHead(int32_t pThis, int32_t nNode) {
    if (nNode) {
      return nNode;
    }

    nNode = pThis + 4;
    return nNode;
}

void __thiscall LinkedListLinkNode(int * * pList, int * * ppNodeSlot, int32_t nInsertMode, int * * ppTargetList) {
    StormLinkStrc* pTargetNode = (StormLinkStrc*)ppNodeSlot;
    if (!ppNodeSlot) {
      pTargetNode = (StormLinkStrc*)(pList + 1);
    }

    StormLinkStrc* pPrevNode = pTargetNode->pPrevLink;
    if (pPrevNode) {
      StormLinkStrc** pLinkSlot;
      pLinkSlot = (StormLinkStrc**)D2_StormNextLink(pTargetNode, -1);
      *pLinkSlot = pPrevNode;
      pTargetNode->pPrevLink->pNext = pTargetNode->pNext;
      pTargetNode->pPrevLink = 0;
      pTargetNode->pNext = 0;
    }
    if (!ppTargetList) {
      ppTargetList = pList + 1;
    }

    switch (nInsertMode) {
      case 1:
        {
          pTargetNode->pPrevLink = (StormLinkStrc*)ppTargetList;
          pTargetNode->pNext = ((StormLinkStrc*)ppTargetList)->pNext;
          *(StormLinkStrc**)D2_StormNextLink((StormLinkStrc*)ppTargetList, (intptr_t)*pList) = (StormLinkStrc*)pTargetNode;
          ((StormLinkStrc*)ppTargetList)->pNext = (intptr_t)ppNodeSlot;
          return;
        }
      default:
        {
          pPrevNode = ((StormLinkStrc*)ppTargetList)->pPrevLink;
          pTargetNode->pPrevLink = pPrevNode;
          pTargetNode->pNext = pPrevNode->pNext;
          pPrevNode->pNext = (intptr_t)ppNodeSlot;
          ((StormLinkStrc*)ppTargetList)->pPrevLink = pTargetNode;
          return;
        }
    }
}

// Retrieves the count field from a linked list node with bitwise masking. Returns count masked with
// sign-extend logic to handle special count encodings. Used for size queries on list structures.
uintptr_t __thiscall LinkedListGetCountMasked(StormLinkedListStrc * pThis, StormLinkStrc * nNode) {
    if (!nNode) {
      nNode = &pThis->head;
    }

    return nNode->pNext <= 0 ? 0 : nNode->pNext;
}

void __fastcall LinkedListUnlinkSelf7(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

void __thiscall LinkedListGetHead(StormLinkedListStrc * pThis, StormLinkStrc * pListHead) {
    StormLinkStrc** pLinkSlot;
    if (!pListHead) {
      pListHead = &pThis->head;
    }

    StormLinkStrc* nNextNode = pListHead->pPrevLink;
    if (!nNextNode) {
      return;
    }

    pLinkSlot = (StormLinkStrc**)D2_StormNextLink(pListHead, -1);
    *pLinkSlot = nNextNode;
    pListHead->pPrevLink->pNext = pListHead->pNext;
    pListHead->pPrevLink = 0;
    pListHead->pNext = 0;
}

StormLinkedListStrc * __fastcall TSListConstructor(StormLinkedListStrc * pList) {
    TSLink_Construct(&pList->head);
    pList->head.pPrevLink = &pList->head;
    pList->nLinkOffset = 0;
    pList->head.pNext = ~(uintptr_t)&pList->head;
    return pList;
}

// Gets the value stored at a specific index within a linked list. Returns the value field at offset+4 from
// the node pointer. Handles NULL input by defaulting to the list head at this+8.
intptr_t __thiscall LinkedListGetValueAtIndex(StormLinkedListStrc * pListHead, StormLinkStrc * nNode) {
    if (nNode) {
      return nNode->pNext;
    }

    return pListHead->head.pNext;
}

StormLinkStrc * __fastcall TSLinkConstruct3(StormLinkStrc * pLink) {
    pLink->pPrevLink = 0;
    pLink->pNext = 0;
    return pLink;
}

void __fastcall LinkedListUnlinkSelf8(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

} // namespace Storm::Source::SEVT

template<> __attribute__((noinline)) inline void TSList<BREAKCMD, TSGetLink<BREAKCMD>>::UnlinkAll() {
    TSLink<BREAKCMD>** pLinkSlot;
    TSLink<BREAKCMD>* pNode;
    while (true) {
      TSLink<BREAKCMD>* nPrevLink;
      pNode = (intptr_t)(TSLink<BREAKCMD>*)this->m_terminator.m_next > 0 ? (TSLink<BREAKCMD>*)this->m_terminator.m_next : 0;
      if (!pNode) {
        break;
      }

      nPrevLink = pNode->m_prevlink;
      if (nPrevLink) {
        pLinkSlot = (TSLink<BREAKCMD>**)D2_StormNextLink(pNode, -1);
        *pLinkSlot = nPrevLink;
        pNode->m_prevlink->m_next = pNode->m_next;
        pNode->m_prevlink = 0;
        pNode->m_next = 0;
      }
    }
}

namespace Storm::Source::SEVT {

void __fastcall LinkedListInsertHead(StormLinkedListStrc * pList) {
    StormLinkStrc** pLinkSlot;
    ((TSList<BREAKCMD, TSGetLink<BREAKCMD>>*)pList)->UnlinkAll();
    StormLinkStrc* pHeadLink = &pList->head;
    StormLinkStrc* nNextNode = pHeadLink->pPrevLink;
    if (!nNextNode) {
      return;
    }

    pLinkSlot = (StormLinkStrc**)D2_StormNextLink(pHeadLink, -1);
    *pLinkSlot = nNextNode;
    pHeadLink->pPrevLink->pNext = pHeadLink->pNext;
    pHeadLink->pPrevLink = 0;
    pHeadLink->pNext = 0;
}

StormLinkStrc * __fastcall TSLinkConstructor3(StormLinkStrc * pLink) {
    pLink->pPrevLink = 0;
    pLink->pNext = 0;
    return pLink;
}

void __fastcall LinkedListUnlinkSelf9(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

// Allocates a new linked list node via SMemAlloc with 12 bytes overhead plus data size. Initializes next/prev
// pointers to NULL. Optionally links the node into an existing list via LINKEDLIST_IsEmpty call.
int * * __thiscall LinkedListAllocNode(int * * pListHead, int32_t pList, int32_t nDataSize, uint32_t dwAllocFlags) {
    int** pNewNodeNew = (int**)SMem::SMemAlloc(nDataSize + (uint32_t)sizeof(StormBreakCmdStrc), gszTypeNameBREAKCMD, -2, dwAllocFlags | 8);
    int** pNewNode;
    if (pNewNodeNew) {
      *pNewNodeNew = 0;
      pNewNodeNew[1] = 0;
      pNewNode = pNewNodeNew;
    } else {
      pNewNode = 0;
    }
    if (pList) {
      LinkedListLinkNode(pListHead, pNewNode, pList, nullptr);
    }

    return pNewNode;
}

// Unlinks a node from its doubly-linked list by updating prev/next pointers of adjacent nodes. If bit 0 of
// bFreeMemory is set, also frees the node memory via SMemFree. Returns the unlinked node pointer.
int * __thiscall LinkedListUnlinkAndFree(StormLinkStrc * pNode, uint8_t bFreeMemory) {
    StormLinkStrc* nNextNode = pNode->pPrevLink;
    if (nNextNode) {
      StormLinkStrc** pLinkSlot;
      pLinkSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
      *pLinkSlot = nNextNode;
      pNode->pPrevLink->pNext = pNode->pNext;
      pNode->pPrevLink = 0;
      pNode->pNext = 0;
    }
    if (bFreeMemory & 1) {
      SMem::SMemFree(pNode, "delete", -1, 0);
    }

    return (int*)pNode;
}

// Requests that the handler chain currently being dispatched for a given pData be abandoned. Under SEvt's
// critical section it allocates a 0xc-byte node tagged __AUBREAKCMD__, links it into the break-command list
// and stores the caller's pData at node[2].
int __stdcall SEvtBreakHandlerChain(void * pUnderMouse) {
    StormBreakCmdStrc* pNewNode;
    EnterCriticalSection(&gSevtCritSect);
    StormBreakCmdStrc* pNode = (StormBreakCmdStrc*)SMem::SMemAlloc(sizeof(StormBreakCmdStrc), gszTypeNameBREAKCMD, -2, 8);
    if (pNode) {
      pNode->link.pPrevLink = 0;
      pNode->link.pNext = 0;
      pNewNode = pNode;
    } else {
      pNewNode = 0;
      pNode = (StormBreakCmdStrc*)&gpSevtBreakCmdListHead.head;
    }

    StormLinkStrc* nNextNode = pNode->link.pPrevLink;
    if (nNextNode) {
      StormLinkStrc** pLinkSlot;
      pLinkSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
      *pLinkSlot = nNextNode;
      pNode->link.pPrevLink->pNext = pNode->link.pNext;
      pNode->link.pPrevLink = 0;
      pNode->link.pNext = 0;
    }

    pNode->link.pPrevLink = gpSevtBreakCmdListHead.head.pPrevLink;
    pNode->link.pNext = pNode->link.pPrevLink->pNext;
    pNode->link.pPrevLink->pNext = (intptr_t)pNewNode;
    gpSevtBreakCmdListHead.head.pPrevLink = &pNode->link;
    pNewNode->pData = pUnderMouse;
    LeaveCriticalSection(&gSevtCritSect);
    return 1;
}

// Unlinks a node from the list, frees its memory, and returns the masked count value. Combines unlinking
// logic with memory cleanup and count extraction. Always deallocates via SMemFree after unlinking.
BREAKCMD * __thiscall LinkedListUnlinkFreeAndGetCount(StormLinkedListStrc * pListHead, StormLinkStrc * pNode) {
    StormLinkStrc* pLink = pNode ? pNode : &pListHead->head;

    BREAKCMD* pNextCmd = (BREAKCMD*)(pLink->pNext <= 0 ? 0 : pLink->pNext);
    StormLinkStrc* pPrev = pNode->pPrevLink;
    if (pPrev) {
      StormLinkStrc** pLinkSlot;
      pLinkSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
      *pLinkSlot = pPrev;
      pNode->pPrevLink->pNext = pNode->pNext;
      pNode->pPrevLink = 0;
      pNode->pNext = 0;
    }

    SMem::SMemFree(pNode, gszTypeNameBREAKCMD, -2, 0);
    return pNextCmd;
}

// TSList<T>::Head(): the first node, or NULL when the next link is the terminator.
static inline void* STORMLIST_Head(const StormLinkedListStrc* pList) {
    return pList->head.pNext > 0 ? (void*)pList->head.pNext : nullptr;
}

// The item after a link, or 0 at the end of the list.
static D2_FORCEINLINE char* SEVT_LinkNext(const StormLinkStrc* pLink) {
    return pLink->pNext <= 0 ? nullptr : (char*)pLink->pNext;
}

// The first break command, or 0.
static D2_FORCEINLINE char* SEVT_BreakCmdHead() {
    char* pHead = SEVT_LinkNext(&gpSevtBreakCmdListHead.head);
    return pHead;
}

// Takes a break command out of the list and frees it, returning the node after it.
static D2_FORCEINLINE BREAKCMD* SEVT_DeleteBreakCmdInline(BREAKCMD* pBreakCmd) {
    StormLinkStrc* pLink = pBreakCmd ? &pBreakCmd->m_link : &gpSevtBreakCmdListHead.head;
    BREAKCMD* pNext = pLink->pNext > 0 ? (BREAKCMD*)pLink->pNext : nullptr;
    StormLinkStrc* pPrev = pBreakCmd->m_link.pPrevLink;
    if (pPrev) {
      *(StormLinkStrc**)D2_StormNextLink(pBreakCmd, -1) = pPrev;
      pBreakCmd->m_link.pPrevLink->pNext = pBreakCmd->m_link.pNext;
      pBreakCmd->m_link.pPrevLink = nullptr;
      pBreakCmd->m_link.pNext = 0;
    }
    SMem::SMemFree(pBreakCmd, gszTypeNameBREAKCMD, -2, 0);
    return pNext;
}

// Dispatches an event: looks the (eventId, subId) pair up in the hash table and invokes every handler whose
// key matches dwKey, walking the chain in descending registration-counter (priority) order. Locks SEvt's
// critical section and drains the break-command queue that SEvtBreakHandlerChain feeds.
BOOL __stdcall SEvtDispatch(uint32_t dwEventId, uintptr_t dwSubId, uint32_t dwKey, void * pData) {
    static LONG nDispatchesInProgress;

    BREAKCMD* pBreakCmd;
    D2SevtTypeEntryStrc* pEventEntry;
    pfnSEvtHandler pfnHandler;
    InterlockedIncrement(&nDispatchesInProgress);
    D2SevtHandlerNodeStrc* pHandlerNode;
    pHandlerNode = 0;
    BOOL bResult;
    bResult = 0;
    uint32_t uLastPriority;
    uLastPriority = -1;
    do {
      EnterCriticalSection(&gSevtCritSect);
      int bBreak = 0;
      {
        int nDelete = 0;
        pBreakCmd = (BREAKCMD*)SEVT_BreakCmdHead();
        while ((intptr_t)pBreakCmd > 0) {
          if (pBreakCmd->pData == pData) {
            bBreak = 1;
            nDelete = -12;
          }
          if (nDelete) {
            pBreakCmd = SEVT_DeleteBreakCmdInline(pBreakCmd);
            pBreakCmd = nDelete > 0 ? pBreakCmd : nullptr;
            nDelete = 0;
          } else {
            pBreakCmd = (BREAKCMD*)pBreakCmd->m_link.pNext;
          }
        }
      }
      if (bBreak) {
        LeaveCriticalSection(&gSevtCritSect);
        break;
      }
      if (!pHandlerNode || gnSevtSnapshotActive) {
        pHandlerNode = 0;
        pEventEntry = FindTypeHashEntry(dwEventId, dwSubId);
        if (pEventEntry && pEventEntry->pHandlerTable->pBuckets && pEventEntry->pHandlerTable->nBucketCount) {
          for (pHandlerNode = pEventEntry->pHandlerTable->pBuckets[(pEventEntry->pHandlerTable->nBucketCount - 1) & dwKey]; pHandlerNode; pHandlerNode = pHandlerNode->pNext) {
            if (pHandlerNode->dwKey == dwKey && pHandlerNode->nPriority < uLastPriority) {
              break;
            }
          }

          if (nDispatchesInProgress == 1) {
            gnSevtSnapshotActive = 0;
          }
        }
      }

      pfnHandler = 0;
      if (pHandlerNode) {
        uLastPriority = pHandlerNode->nPriority;
        pfnHandler = pHandlerNode->pfnHandler;
        do {
          pHandlerNode = pHandlerNode->pNext;
          if (!pHandlerNode) {
            break;
          }
        } while (pHandlerNode->dwKey != dwKey);
      }

      LeaveCriticalSection(&gSevtCritSect);
      if (pfnHandler) {
        bResult = 1;
        (*pfnHandler)(pData);
      }
    } while (pHandlerNode);

    InterlockedDecrement(&nDispatchesInProgress);
    if (SEVT_LinkNext(&gpSevtBreakCmdListHead.head)) {
      BREAKCMD* nNode;
      EnterCriticalSection(&gSevtCritSect);
      BREAKCMD* iterate_delete;
      for (nNode = (BREAKCMD*)STORMLIST_Head(&gpSevtBreakCmdListHead), iterate_delete = nullptr;
           (intptr_t)nNode > 0;
           iterate_delete ? (nNode = LinkedListUnlinkFreeAndGetCount(&gpSevtBreakCmdListHead, &nNode->m_link), iterate_delete = nullptr, nNode) : nNode = (BREAKCMD*)LinkedListGetValueAtIndex(&gpSevtBreakCmdListHead, &nNode->m_link)) {
        if (nNode->pData == pData) {
          iterate_delete = nNode;
        }
      }

      LeaveCriticalSection(&gSevtCritSect);
    }

    return bResult;
}

void __fastcall LinkedListUnlinkSelf10(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

void __fastcall LinkedListUnlinkSelf11(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

uint32_t __fastcall LinkedListGetCount7(int * pList) {
    return pList[2] <= 0 ? 0 : pList[2];
}

uint32_t __fastcall GetHead(int * pList) {
    return pList[2] <= 0 ? 0 : pList[2];
}

void __fastcall LinkedListUnlinkSelf12(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

void __fastcall LinkedListUnlinkSelf13(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

void __fastcall LinkedListUnlinkSelf14(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

void __fastcall LinkedListUnlinkSelf15(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

uint32_t __fastcall LinkedListGetCount8(int * pList) {
    return pList[2] <= 0 ? 0 : pList[2];
}

uint32_t * __fastcall InitLink(uint32_t * pData) {
    *pData = 0;
    pData[1] = 0;
    return pData;
}

void __fastcall LinkedListUnlinkSelf16(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

void __fastcall LinkedListUnlinkSelf17(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

uint32_t __fastcall LinkedListGetCount9(int * pList) {
    return pList[2] <= 0 ? 0 : pList[2];
}

uint32_t __fastcall GetHead2(int * pList) {
    return pList[2] <= 0 ? 0 : pList[2];
}

void __fastcall LinkedListUnlinkSelf18(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

void __fastcall LinkedListUnlinkSelf19(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

void __fastcall LinkedListUnlinkSelf20(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

StormLinkStrc * __fastcall TSLinkConstruct4(StormLinkStrc * pLink) {
    pLink->pPrevLink = 0;
    pLink->pNext = 0;
    return pLink;
}

void __fastcall LinkedListUnlinkSelf21(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

uint32_t __fastcall LinkedListGetCount10(int * pList) {
    return pList[2] <= 0 ? 0 : pList[2];
}

uint32_t __fastcall LinkedListGetCount11(int * pList) {
    return pList[2] <= 0 ? 0 : pList[2];
}

uint32_t * __fastcall Constructor(uint32_t * pData) {
    *pData = 0;
    pData[1] = 0;
    return pData;
}

void __fastcall InitTerminator2(StormLinkedListStrc * pListHead) {
    StormLinkStrc* pHeadLink = &pListHead->head;
    pHeadLink->pPrevLink = pHeadLink;
    pListHead->nLinkOffset = 0;
    pListHead->head.pNext = ~(uintptr_t)pHeadLink;
}

void __fastcall LinkedListUnlinkSelf22(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

void __fastcall LinkedListUnlinkSelf23(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

void __fastcall LinkedListUnlinkSelf24(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

void StaticInitGSevtBreakCmdList() {
    gpSevtBreakCmdListHead.head.pNext = ~(uintptr_t)&gpSevtBreakCmdListHead.head;
    atexit(StaticFiniGSevtBreakCmdList);
}

void StaticInitSEvtCriticalSection() {
    InitializeCriticalSection(&gSevtCritSect);
    atexit(StaticFiniSEvtCriticalSection);
}

void StaticFiniSEvtCriticalSection() {
    DeleteCriticalSection(&gSevtCritSect);
}

// Runs at exit: removes every element from the SEvt break command list, then unlinks the list head itself.
void StaticFiniGSevtBreakCmdList() {
    StormLinkStrc** pBackLink;
    ((TSList<BREAKCMD, TSGetLink<BREAKCMD>>*)&gpSevtBreakCmdListHead)->UnlinkAll();
    if (!gpSevtBreakCmdListHead.head.pPrevLink) {
      return;
    }

    pBackLink = (StormLinkStrc**)D2_StormNextLink(&gpSevtBreakCmdListHead.head, -1);
    *pBackLink = gpSevtBreakCmdListHead.head.pPrevLink;
    gpSevtBreakCmdListHead.head.pPrevLink->pNext = gpSevtBreakCmdListHead.head.pNext;
    gpSevtBreakCmdListHead.head.pPrevLink = 0;
    gpSevtBreakCmdListHead.head.pNext = 0;
}

} // namespace Storm::Source::SEVT
