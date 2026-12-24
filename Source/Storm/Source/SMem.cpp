#include "Source/Storm/Source/SMem.h"
#include "Source/D2Client/D2Hell/Src/Archive.h"
#include "Source/Storm/Source/SErr.h"
#include "Source/Storm/Source/SReg.h"
#include "Source/Storm/Source/SSTR.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Headers/D2Arch.h"
#include "Source/Storm/Source/SFile.data.h"

#ifndef D2_DEFINED_FN_pfnSMemDumpCallback
#define D2_DEFINED_FN_pfnSMemDumpCallback
typedef void (__stdcall *pfnSMemDumpCallback)(void * pUserArg, char * szLine);
#endif

static D2FogHeapDescStrc * g_SMemHeapBuckets[256] = {};
static uint32_t g_SMemPageSize = 0;
static int32_t ProtectMemory = 0;
static CRITICAL_SECTION DebugMemoryCriticalSection[256] = {};
static uint32_t g_SMemUnknownFlag = 0;
static int32_t DebugMemory = 0;
static BOOL g_SMemHeapCleanupFlags[256] = {};
static D2FogHeapDescStrc * g_SMemPendingCleanupHeap = 0;
static uint32_t g_SMemDebugFillEnabled = 0;
static BOOL g_SMemInitialized = 0;

namespace Storm::Source::SMem {

static void FatalError(uint32_t nErrorCode, char * szSourceName, int32_t nSourceLine) {
    SErr::SErrDisplayError(nErrorCode, szSourceName, nSourceLine, nullptr, 0, 1);
    ExitProcess(1);
}

static inline D2FogHeapBlockHdrStrc * BlockFromObject(void * pObject) {
    if (!pObject) {
      return 0;
    }

    D2FogHeapBlockHdrStrc* pBlock = (D2FogHeapBlockHdrStrc*)((char*)pObject - sizeof(D2FogHeapBlockHdrStrc));
    if (pBlock->byFlags & 8) {
      pBlock = ((D2FogHeapBlockHdrStrc**)pBlock)[-1];
    }

    return pBlock;
}

static inline D2FogHeapDescStrc * SMEM_HeapFromBlock(D2FogHeapBlockHdrStrc * pBlock);

static uint32_t GetHandleByCaller(char * pszName, uint32_t dwHashSeed) {
    static BOOL gbSMemReuseCachedHeapNameHash = 0x1;
    static uint32_t g_SMemCachedHeapNameHash;
    static uint32_t gdwSMemCachedHeapNamePrefix;
    static uint32_t gdwSMemCachedHeapNameSeed;
    static char * g_SMemCachedHeapNamePtr;

    uint32_t dwNamePrefix;
    uint32_t uHash = 0;
    if (pszName) {
      dwNamePrefix = *(uint32_t*)pszName;
    } else {
      dwNamePrefix = 0;
    }
    if (gbSMemReuseCachedHeapNameHash && pszName == g_SMemCachedHeapNamePtr && dwHashSeed == gdwSMemCachedHeapNameSeed) {
      if (dwNamePrefix != gdwSMemCachedHeapNamePrefix) {
        gbSMemReuseCachedHeapNameHash = 0;
      } else {
        return g_SMemCachedHeapNameHash;
      }
    }
    if (pszName) {
      uHash = SSTR::SStrHash(pszName, 1, dwHashSeed);
    }

    uHash &= 0x7fffffff;
    if (!uHash) {
      uHash = 1;
    }

    gdwSMemCachedHeapNamePrefix = dwNamePrefix;
    g_SMemCachedHeapNamePtr = pszName;
    gdwSMemCachedHeapNameSeed = dwHashSeed;
    g_SMemCachedHeapNameHash = uHash;
    return uHash;
}

#if defined(__EMSCRIPTEN__)
__attribute__((used))  // other units call it: an optimised build must still emit it
#endif
inline void * __fastcall GetPtrByBlockPtr(D2FogHeapBlockHdrStrc * pBlockHdr) {
    if (!pBlockHdr) {
      return nullptr;
    }

    D2FogHeapBlockHdrStrc* pData = pBlockHdr + 1;
    if (pBlockHdr->byFlags & 4) {
      pData = *(D2FogHeapBlockHdrStrc**)pData;
    }

    return pData;
}

uint32_t __stdcall ExtractBucketIndex(uint32_t nHeapId) {
    return nHeapId & 0xff;
}

// A block header keeps a 16-bit heap tag beside the 0x6f6d magic, and a free block
// keeps a 32-bit free-list link (D2SMemLink) in the same slot; the heap's bins hold
// links too. On x86 the tag is the heap's high 16 address bits (a reservation is
// 64 KB aligned) and a link is a block's address. A 64-bit address fits neither, so
// here the tag is the heap's index in g_SMemHeapSlots and a link is the block's byte
// offset from its heap descriptor. A heap reserves at most 4 GB (nReserved is 32-bit)
// and a free block always lies inside its heap, so the offset fits; offset 0 is the
// descriptor itself, never a block, so 0 stays the end of a list. Nothing depends on
// where the heap is mapped, and the header keeps its 8 bytes.
// A table, not an aligned reservation (base = block & ~(size - 1)): VirtualAlloc
// cannot reserve at an alignment, and a reserve-free-reserve round is racy and
// can cost twice the address space. Slot 0 stays empty, so a zero tag (a block
// released at the write cursor) never names a heap.
// Heaps are created and released under their bucket's lock only, and two buckets
// may create heaps at once, so a slot is claimed by compare-and-swap.
static D2FogHeapDescStrc * g_SMemHeapSlots[0x10000] = {};

static uint32_t SMEM_ClaimHeapSlot(D2FogHeapDescStrc * pHeap) {
    for (uint32_t nSlot = 1; nSlot < 0x10000; nSlot++) {
      if (!g_SMemHeapSlots[nSlot] && InterlockedCompareExchangePointer((PVOID volatile*)&g_SMemHeapSlots[nSlot], pHeap, nullptr) == nullptr) {
        return nSlot;
      }
    }

    return 0;
}

static inline D2FogHeapDescStrc * SMEM_HeapFromBlock(D2FogHeapBlockHdrStrc * pBlock) {
    return g_SMemHeapSlots[(uint16_t)pBlock->uLink.dwHeapSignature];
}

static inline D2SMemLink SMEM_LinkFromBlock(D2FogHeapDescStrc * pHeap, void * pBlock) {
    return (D2SMemLink)((char*)pBlock - (char*)pHeap);
}

static inline void * SMEM_BlockFromLink(D2FogHeapDescStrc * pHeap, D2SMemLink nLink) {
    return nLink ? (void*)((char*)pHeap + nLink) : nullptr;
}

static D2FogHeapDescStrc * __stdcall LockHeapByBlockPtr(uint32_t * pnOutBucket, D2FogHeapBlockHdrStrc * pBlockHdr) {
    D2FogHeapDescStrc* nHeapDescOffset = SMEM_HeapFromBlock(pBlockHdr);
    EnterCriticalSection(DebugMemoryCriticalSection + nHeapDescOffset->nBucketIndex);
    *pnOutBucket = nHeapDescOffset->nBucketIndex;
    return nHeapDescOffset;
}

static inline D2FogHeapDescStrc * __stdcall FindHeapByHash(int * pnOutBucket, int32_t nFlags, uint32_t nHash) {
    uint32_t uBucketIndex = nHash & 0xff;
    EnterCriticalSection(DebugMemoryCriticalSection + uBucketIndex);
    *pnOutBucket = uBucketIndex;
    D2FogHeapDescStrc* pHeapNode = g_SMemHeapBuckets[uBucketIndex];
    while (true) {
      if (!pHeapNode) {
        if (nFlags) {
          LeaveCriticalSection(DebugMemoryCriticalSection + uBucketIndex);
          *pnOutBucket = -1;
        }

        return nullptr;
      }
      if (pHeapNode->nHash == nHash) {
        break;
      }

      pHeapNode = pHeapNode->pNext;
    }

    return pHeapNode;
}

static void __stdcall Warning(char * szSourceName, int32_t nSourceLine, DWORD dwErrorCode) {
    SErr::SErrSetLastError(dwErrorCode);
    if (!g_SMemUnknownFlag) {
      return;
    }

    SErr::SErrDisplayError(dwErrorCode, szSourceName, nSourceLine, nullptr, 1, 1);
}

static void UnlockHeap(int * pnBucketIndex) {
    if (*pnBucketIndex == -1) {
      return;
    }

    LeaveCriticalSection(DebugMemoryCriticalSection + *pnBucketIndex);
    *pnBucketIndex = -1;
}

static D2FogHeapDescStrc * __stdcall AllocateHeap(char * szName, int32_t nSourceLine, uint32_t dwHash, int32_t nBucketIndex, uint32_t dwPageAlignMask, uint32_t nCommitSize, uint32_t nReserveSize) {
    D2FogHeapDescStrc* pHeap = (D2FogHeapDescStrc*)VirtualAlloc(nullptr, nReserveSize, MEM_RESERVE, PAGE_NOACCESS);
    if (!pHeap) {
      FatalError(8, szName, nSourceLine);
    }
    if (!VirtualAlloc(pHeap, nCommitSize, MEM_COMMIT, PAGE_READWRITE)) {
      FatalError(8, szName, nSourceLine);
    }

    // The original header declares a one-char name, padded to a 4-byte size, and the
    // name's first char lives in it: sizeof(header) - 1 + the name with its terminator.
    uint32_t nNameBytes = (szName ? SSTR::SStrLen(szName) : 0) + 1;
    uint32_t nHeaderBytes = sizeof(D2FogHeapDescStrc) - 1 + nNameBytes;
    if (nHeaderBytes & 3) {
      nHeaderBytes += 4 - (nHeaderBytes & 3);
    }
    // Block sizes are multiples of 8 and a header is 8 bytes, so a data region that
    // starts on 8 bytes keeps every block's data on a pointer boundary.
    nHeaderBytes = (nHeaderBytes + 7) & ~7;

    pHeap->nHash = dwHash;
    pHeap->pNext = g_SMemHeapBuckets[nBucketIndex];
    pHeap->nBucketIndex = nBucketIndex;
    pHeap->bActive = 1;
    pHeap->pDataStart = (char*)pHeap + nHeaderBytes;
    pHeap->pWriteCursor = (char*)pHeap + nHeaderBytes;
    pHeap->nFragCount = 0;
    pHeap->nPageAlignMask = dwPageAlignMask;
    pHeap->nCommitted = nCommitSize;
    pHeap->nReserved = nReserveSize;
    pHeap->nSourceLine = nSourceLine;
    for (int nBin = 0; nBin < (int)_countof(pHeap->aFreeBins); ++nBin) {
      pHeap->aFreeBins[nBin] = 0;
    }
    if (szName) {
      SMemCopy(pHeap->szName, szName, nNameBytes);
    } else {
      pHeap->szName[0] = '\0';
    }

    uint32_t nSlot = SMEM_ClaimHeapSlot(pHeap);
    if (!nSlot) {
      VirtualFree(pHeap, 0, MEM_RELEASE);
      FatalError(8, szName, nSourceLine);
    }

    pHeap->dwSignature = (uint32_t)0x6f6d << 16 | nSlot;
    g_SMemHeapBuckets[nBucketIndex] = pHeap;
    return pHeap;
}

static BOOL CheckValidBlock(void * pObject, int32_t bReportError, char * szSourceName, int32_t nSourceLine) {
    if (!pObject) {
      if (bReportError) {
        Warning(szSourceName, nSourceLine, 0x85100081);
      }

      return 0;
    }
    D2FogHeapBlockHdrStrc* pHdr = (D2FogHeapBlockHdrStrc*)pObject - 1;
    if (*(short int*)((intptr_t)&pHdr->uLink + 2) != 0x6f6d) {
      if (bReportError) {
        Warning(szSourceName, nSourceLine, 0x8510007c);
      }

      return 0;
    }
    if (pHdr->byFlags & 2) {
      if (bReportError) {
        Warning(szSourceName, nSourceLine, 0x8510007a);
      }

      return 0;
    }
    if (pHdr->byFlags & 1 && *(short int*)((char*)pHdr + pHdr->wBlockSize - pHdr->byPadding - 2) != 0x12b1 && bReportError) {
      Warning(szSourceName, nSourceLine, 0x8510007b);
    }

    return 1;
}

static void __stdcall CalcAllocationLayout(uint32_t nSize, int * pnOutProtected, int * pnOutTotalSize, int * pnOutPadding, int * pnOutDebug) {
    *pnOutProtected = ProtectMemory || nSize > 0xfe87;
    *pnOutDebug = DebugMemory && !*pnOutProtected;
    int nHeaderSize = 8 + (*pnOutDebug ? 2 : 0) + (*pnOutProtected ? sizeof(void*) : nSize);
    int nAlignedSize = (-nHeaderSize & 7) + nHeaderSize;
    *pnOutTotalSize = nAlignedSize;
    *pnOutPadding = nAlignedSize - nHeaderSize;
}

void __stdcall ComputePageSize() {
    _SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);
    g_SMemPageSize = 1;
    while (g_SMemPageSize < sysInfo.dwPageSize) {
      g_SMemPageSize *= 2;
    }
}

static void __stdcall FillBlockHeaderAndSignatures(D2FogHeapDescStrc * nHeap, D2FogHeapBlockHdrStrc * pwHeader, int32_t nBlockSize, int32_t nExtraBytes, uint8_t byFlags) {
    pwHeader->wBlockSize = (uint16_t)nBlockSize;
    pwHeader->byPadding = (uint8_t)nExtraBytes;
    pwHeader->byFlags = byFlags;
    pwHeader->uLink.dwHeapSignature = nHeap->dwSignature;
    if (!(byFlags & 1)) {
      return;
    }

    *(uint16_t*)((char*)pwHeader + nBlockSize + (-2 - nExtraBytes)) = 0x12b1;
}

void __fastcall FreeHeap(D2FogHeapDescStrc * * ppListHead) {
    D2FogHeapDescStrc* pRegion = *ppListHead;
    *ppListHead = pRegion->pNext;
    g_SMemHeapSlots[(uint16_t)pRegion->dwSignature] = nullptr;
    VirtualFree(pRegion, 0, 0x8000);
}

static void FreeHeapBlock(D2FogHeapBlockHdrStrc * pwBlock, D2FogHeapDescStrc * nHeap) {
    D2FogHeapBlockHdrStrc* pBlockEnd;
    int nDataSize;
    intptr_t nAllocDataPtr;
    if (pwBlock->byFlags & 4) {
      nAllocDataPtr = *(intptr_t*)(pwBlock + 1);
      if (nAllocDataPtr) {
        nDataSize = *(int*)(nAllocDataPtr - (intptr_t)sizeof(D2FogLargeBlockHdrStrc));
        nHeap->nLargeBytes -= nDataSize;
        VirtualFree((LPVOID)(~((uintptr_t)g_SMemPageSize - 1U) & nAllocDataPtr - (uintptr_t)sizeof(D2FogLargeBlockHdrStrc)), 0, 0x8000);
      } else {
        nDataSize = 0;
      }
    } else {
      nDataSize = pwBlock->wBlockSize - pwBlock->byPadding - 8;
      if (pwBlock->byFlags & 1) {
        nDataSize -= 2;
      }
    }

    nHeap->nBytesInUse -= nDataSize;
    nHeap->nAllocCount--;
    pwBlock->byFlags = pwBlock->byFlags & 0x10 | 2;
    pBlockEnd = (D2FogHeapBlockHdrStrc*)((intptr_t)&pwBlock->wBlockSize + (uint32_t)pwBlock->wBlockSize);
    pwBlock->byPadding = 0;
    if (nHeap->pWriteCursor == (void*)pBlockEnd) {
      pwBlock->uLink.dwHeapSignature = 0;
      nHeap->pWriteCursor = pwBlock;
    } else {
      uint32_t uBinIndex;
      pBlockEnd->byFlags |= 0x10;
      uBinIndex = (uint32_t)(pwBlock->wBlockSize >> 5);
      if (uBinIndex >= 8) {
        uBinIndex = 8;
      }

      pwBlock->uLink.pNextFree = nHeap->aFreeBins[uBinIndex];
      nHeap->aFreeBins[uBinIndex] = SMEM_LinkFromBlock(nHeap, pwBlock);
      if (pwBlock->byFlags & 0x10 || pBlockEnd->byFlags & 2) {
        nHeap->nFragCount++;
      }
    }
    if (nHeap->nAllocCount) {
      return;
    }

    nHeap->pWriteCursor = nHeap->pDataStart;
    D2SMemLink* ppFreeBins = nHeap->aFreeBins;
    ppFreeBins[0] = 0;
    ppFreeBins[1] = 0;
    ppFreeBins[2] = 0;
    ppFreeBins[3] = 0;
    ppFreeBins[4] = 0;
    ppFreeBins[5] = 0;
    ppFreeBins[6] = 0;
    ppFreeBins[7] = 0;
    ppFreeBins[8] = 0;
    nHeap->nFragCount = 0;
    if (nHeap->nHash >= 0x80000000) {
      return;
    }

    g_SMemHeapCleanupFlags[nHeap->nBucketIndex] = 1;
    g_SMemPendingCleanupHeap = nHeap;
}

static void GetBlockDataAndSize(D2FogHeapBlockHdrStrc * pwBlockHdr, uint8_t * nBlockAddr, int * pnOutDataSize, int * pnOutHeaderSize) {
    if (pwBlockHdr->byFlags & 4) {
      *pnOutDataSize = *reinterpret_cast<const int*>(nBlockAddr - (intptr_t)sizeof(D2FogLargeBlockHdrStrc));
      *pnOutHeaderSize = pwBlockHdr->byPadding + (int)(sizeof(D2FogHeapBlockHdrStrc) + sizeof(D2FogLargeBlockHdrStrc) + sizeof(void*));
      return;
    }

    *pnOutHeaderSize = pwBlockHdr->byPadding + sizeof(*pwBlockHdr);
    if (pwBlockHdr->byFlags & 1) {
      *pnOutHeaderSize += sizeof(uint16_t);
    }

    *pnOutDataSize = static_cast<int>(pwBlockHdr->wBlockSize) - *pnOutHeaderSize;
}

static BOOL GrowCommitSize(D2FogHeapDescStrc * pHeap, int32_t nTargetOffset) {
    uint32_t dwSize = nTargetOffset - pHeap->nCommitted;
    if (pHeap->nPageAlignMask - 1 & dwSize) {
      dwSize += pHeap->nPageAlignMask - (pHeap->nPageAlignMask - 1 & dwSize);
    }
    if (pHeap->nCommitted + dwSize > pHeap->nReserved) {
      dwSize = pHeap->nReserved - pHeap->nCommitted;
    }

    LPVOID pAlloc = VirtualAlloc((LPVOID)((char*)pHeap->aFreeBins + (pHeap->nCommitted - offsetof(D2FogHeapDescStrc, aFreeBins))), dwSize, 0x1000, 4);
    if (!pAlloc) {
      return 0;
    }

    pHeap->nCommitted += dwSize;
    return 1;
}

static void __stdcall SatisfyFreeRequest(void * pObject, D2FogHeapDescStrc * pHeap, D2FogHeapBlockHdrStrc * pBlock) {
    if (g_SMemDebugFillEnabled && !(pBlock->byFlags & 4)) {
      SMemFill(pObject, (uint32_t)pBlock->wBlockSize + (pBlock->byFlags & 1) * -2 - (uint32_t)pBlock->byPadding - sizeof(D2FogHeapBlockHdrStrc), 0xdd);
    }

    FreeHeapBlock(pBlock, pHeap);
}

static void __stdcall CoalesceFreeBlocks(int * pnFreeTotal, D2FogHeapDescStrc * pHeap, D2FogHeapBlockHdrStrc * pBlock, int * pnUsedSize) {
    int nUsedSizeSnap = *pnUsedSize;
    D2FogHeapBlockHdrStrc* nBlockEnd = (D2FogHeapBlockHdrStrc*)((intptr_t)&pBlock->wBlockSize + (uint32_t)pBlock->wBlockSize);
    uint32_t nFreeSize = (uint32_t)pBlock->wBlockSize - nUsedSizeSnap;
    if ((void*)nBlockEnd == pHeap->pWriteCursor) {
      pHeap->pWriteCursor = (void*)((intptr_t)&pBlock->wBlockSize + nUsedSizeSnap);
      return;
    }
    if (nFreeSize >= 0x10) {
      uint16_t* pFreeBlock;
      pFreeBlock = (uint16_t*)((intptr_t)&pBlock->wBlockSize + nUsedSizeSnap);
      *pFreeBlock = (short int)nFreeSize;
      nFreeSize = (uint32_t)(uint16_t)nFreeSize >> 5;
      *(uint8_t*)(pFreeBlock + 1) = 0;
      ((D2FogHeapBlockHdrStrc*)pFreeBlock)->byFlags = 2;
      if (nFreeSize >= 8) {
        nFreeSize = 8;
      }

      *(D2SMemLink*)(pFreeBlock + 2) = pHeap->aFreeBins[nFreeSize];
      pHeap->aFreeBins[nFreeSize] = SMEM_LinkFromBlock(pHeap, pFreeBlock);
      return;
    }

    nBlockEnd->byFlags &= 0xef;
    *pnUsedSize += nFreeSize;
    *pnFreeTotal += nFreeSize;
}

void __stdcall SMemInitialize() {
    if (g_SMemInitialized) {
      return;
    }

    SReg::SRegLoadValue("Internal", "Debug Memory", 0, (int32_t*)&DebugMemory);
    SReg::SRegLoadValue("Internal", "Protect Memory", 0, (int32_t*)&ProtectMemory);
    CRITICAL_SECTION* lpCriticalSection = DebugMemoryCriticalSection;
    for (int nCount = 0; nCount < 0x100; nCount++) {
      InitializeCriticalSection(lpCriticalSection);
      lpCriticalSection++;
    }

    g_SMemInitialized = 1;
}

void __stdcall SMemSetDebugFlags(uint32_t dwFlags, uint8_t byMask) {
    if (byMask & 1) {
      DebugMemory = dwFlags & 1;
    }
    if (byMask & 8) {
      g_SMemDebugFillEnabled = dwFlags >> 3 & 1;
    }
    if (byMask & 4) {
      ProtectMemory = dwFlags >> 2 & 1;
    }
    if (!(byMask & 2)) {
      return;
    }

    g_SMemUnknownFlag = dwFlags >> 1 & 1;
}

BOOL EnsureInitialized() {
    if (!g_SMemInitialized) {
      SMemInitialize();
    }

    return g_SMemInitialized;
}

static void CombineFreeBlocks(D2FogHeapDescStrc * pHeap) {
    D2SMemLink* ppBinTails[9];
    for (int i = 0; i < (int)_countof(ppBinTails); i++) {
      ppBinTails[i] = &pHeap->aFreeBins[i];
    }

    uint16_t* pPrevFree = nullptr;
    for (uint16_t* pBlock = (uint16_t*)pHeap->pDataStart; pBlock != (uint16_t*)pHeap->pWriteCursor; pBlock = (uint16_t*)((char*)pBlock + *pBlock)) {
      if (((D2FogHeapBlockHdrStrc*)pBlock)->byFlags & 2) {
        *(D2SMemLink*)(pBlock + 2) = 0;
        if (pPrevFree) {
          uint32_t nPrevSize = *pPrevFree;
          if (pBlock == (uint16_t*)((char*)pPrevFree + nPrevSize) && (uint32_t)*pBlock + nPrevSize <= 0xffff) {
            *pPrevFree += *pBlock;
            continue;
          }

          uint32_t nBinIndex = nPrevSize >> 5;
          if (nBinIndex >= 8) {
            nBinIndex = 8;
          }

          *ppBinTails[nBinIndex] = SMEM_LinkFromBlock(pHeap, pPrevFree);
          ppBinTails[nBinIndex] = (D2SMemLink*)(pPrevFree + 2);
        }

        pPrevFree = pBlock;
      }
    }

    if (pPrevFree) {
      uint32_t nBinIndex = *pPrevFree >> 5;
      if (nBinIndex >= 8) {
        nBinIndex = 8;
      }

      *ppBinTails[nBinIndex] = SMEM_LinkFromBlock(pHeap, pPrevFree);
      ppBinTails[nBinIndex] = (D2SMemLink*)(pPrevFree + 2);
    }

    for (int i = 0; i < (int)_countof(ppBinTails); i++) {
      *ppBinTails[i] = 0;
    }
    pHeap->nFragCount = 0;
}

D2FogHeapDescStrc * * __fastcall DestroyHeap(D2FogHeapDescStrc * * ppHeap) {
    char szErrorMsg[200];
    D2FogHeapDescStrc* pHeap = *ppHeap;
    uint32_t nLeakFlags = 0;
    D2FogHeapBlockHdrStrc* pBlock = (D2FogHeapBlockHdrStrc*)pHeap->pDataStart;
    while ((void*)pBlock < pHeap->pWriteCursor) {
      uint8_t byFlags = pBlock->byFlags;
      D2FogHeapBlockHdrStrc* pNextBlock = (D2FogHeapBlockHdrStrc*)((char*)pBlock + pBlock->wBlockSize);
      if (byFlags & 0x82) {
        nLeakFlags |= byFlags & 0x80;
        pBlock = pNextBlock;
        continue;
      }

      if (!(byFlags & 0x40)) {
        if (!gnSSystemOption3) {
          Warning(pHeap->szName, pHeap->nSourceLine, 0x8510007e);
        } else {
          wsprintfA(szErrorMsg, "Storm Error : memory never released -- %s, %i\n", pHeap->szName, pHeap->nSourceLine);
          OutputDebugStringA(szErrorMsg);
        }
      }

      FreeHeapBlock(pBlock, pHeap);
      pBlock = pNextBlock;
    }

    if (!nLeakFlags) {
      FreeHeap(ppHeap);
      return ppHeap;
    }

    return &pHeap->pNext;
}

void __stdcall FreeEmptyHeaps() {
    g_SMemPendingCleanupHeap = 0;
    int nBucket = 0;
    CRITICAL_SECTION* pLock = DebugMemoryCriticalSection;
    for (int nCount = 0x100; nCount; nCount--) {
      if (g_SMemHeapCleanupFlags[nBucket]) {
        EnterCriticalSection(pLock);
        g_SMemHeapCleanupFlags[nBucket] = 0;
        D2FogHeapDescStrc** ppLink = &g_SMemHeapBuckets[nBucket];
        while (*ppLink) {
          D2FogHeapDescStrc* pHeap = *ppLink;
          if (!pHeap->nAllocCount && pHeap->nHash < 0x80000000) {
            FreeHeap(ppLink);
          } else {
            ppLink = &pHeap->pNext;
          }
        }

        LeaveCriticalSection(pLock);
      }

      nBucket++;
      pLock++;
    }
}

// Grow, shrink or merge a heap block in place.
static int32_t __stdcall ReallocInPlace(D2FogHeapBlockHdrStrc * pBlock, int32_t nOldSize, uint32_t nNewSize, D2FogHeapDescStrc * pHeap) {
    int nLayoutFlag;
    int nLayoutHigh;
    uint32_t nTotalSize;
    int nUsedSize;
    CalcAllocationLayout(nNewSize, &nLayoutHigh, (int*)&nTotalSize, &nUsedSize, &nLayoutFlag);
    if (nTotalSize > 0xffff || nLayoutHigh) {
      return 0;
    }
    if (nTotalSize <= pBlock->wBlockSize) {
      uint32_t nExtra = pBlock->wBlockSize - nTotalSize;
      nTotalSize += nExtra;
      nUsedSize += nExtra;
    } else {
      uint32_t nNeeded = nTotalSize - pBlock->wBlockSize;
      D2FogHeapBlockHdrStrc* pGrowEnd = (D2FogHeapBlockHdrStrc*)((char*)pBlock + nTotalSize);
      uint32_t nFound = 0;
      D2FogHeapBlockHdrStrc* pNextBlock = (D2FogHeapBlockHdrStrc*)((char*)pBlock + pBlock->wBlockSize);
      while (nFound < nNeeded) {
        if ((void*)pNextBlock == pHeap->pWriteCursor) {
          break;
        }
        if (!(pNextBlock->byFlags & 2)) {
          return 0;
        }
        nFound += pNextBlock->wBlockSize;
        pNextBlock = (D2FogHeapBlockHdrStrc*)((char*)pNextBlock + pNextBlock->wBlockSize);
      }
      uint32_t nMergedSize = pBlock->wBlockSize + (nFound > nNeeded ? nFound : nNeeded);
      if (nMergedSize > 0xffff) {
        return 0;
      }
      if (nFound < nNeeded) {
        uint32_t nEnd = (uint32_t)((char*)pGrowEnd - (char*)pHeap);
        if (nEnd > pHeap->nCommitted) {
          if (nEnd > pHeap->nReserved) {
            return 0;
          }
          if (!GrowCommitSize(pHeap, nEnd)) {
            return 0;
          }
        }
        pHeap->pWriteCursor = pGrowEnd;
      }
      pBlock->wBlockSize = (uint16_t)nMergedSize;
      CoalesceFreeBlocks(&nUsedSize, pHeap, pBlock, (int*)&nTotalSize);
      pBlock->wBlockSize = (uint16_t)nTotalSize;
      if ((void*)pGrowEnd != pHeap->pWriteCursor) {
        pGrowEnd->byFlags &= 0xef;
        if (pGrowEnd->byFlags & 2 && pHeap->nFragCount) {
          pHeap->nFragCount--;
        }
      }
      CombineFreeBlocks(pHeap);
    }
    FillBlockHeaderAndSignatures(pHeap, pBlock, nTotalSize, nUsedSize, pBlock->byFlags & 0xfe | nLayoutFlag != 0);
    pHeap->nBytesInUse += nNewSize - nOldSize;
    return 1;
}

static void __stdcall ShrinkBlock(D2FogHeapBlockHdrStrc * pBlock, int32_t nOldSize, uint32_t nNewSize, D2FogHeapDescStrc * pHeap) {
    int nLayoutHigh;
    int nLayoutFlag;
    int32_t nTotalSize;
    int32_t nUsedSize;
    CalcAllocationLayout(nNewSize, &nLayoutHigh, &nTotalSize, &nUsedSize, &nLayoutFlag);
    uint8_t byHeaderFlags = pBlock->byFlags & 0xfe | nLayoutFlag != 0;
    CoalesceFreeBlocks(&nUsedSize, pHeap, pBlock, &nTotalSize);
    FillBlockHeaderAndSignatures(pHeap, pBlock, nTotalSize, nUsedSize, byHeaderFlags);
    pHeap->nBytesInUse += nNewSize - nOldSize;
}

BOOL __stdcall SMemDestroy() {
    if (!g_SMemInitialized) {
      return 1;
    }

    g_SMemInitialized = 0;
    int nBucket = 0;
    CRITICAL_SECTION* pLock = DebugMemoryCriticalSection;
    for (int nCount = 0x100; nCount; nCount--) {
      EnterCriticalSection(pLock);
      D2FogHeapDescStrc** ppLink = &g_SMemHeapBuckets[nBucket];
      g_SMemHeapCleanupFlags[nBucket] = 0;
      while (*ppLink) {
        D2FogHeapDescStrc* pHeap = *ppLink;
        if (pHeap->nAllocCount) {
          ppLink = DestroyHeap(ppLink);
        } else {
          if (pHeap->bActive && pHeap->nHash >= 0x80000000) {
            SErr::SErrReportResourceLeak("HSHEAP");
          }

          FreeHeap(ppLink);
        }
      }

      LeaveCriticalSection(pLock);
      DeleteCriticalSection(pLock);
      nBucket++;
      pLock++;
    }

    return 1;
}

int32_t __stdcall SMemFindNextBlock(HSHEAP nHeapId, uint8_t * pPrevBlock, uint8_t * * ppOutBlock, int * pnInfo) {
    if (!g_SMemInitialized) {
      SMemInitialize();
      if (!g_SMemInitialized) {
        Warning((char*)"SMemFindNextBlock()", -1, 0x8510007d);
        return 0;
      }
    }
    // pnInfo is the caller's SMemBlockDetailsStrc; with a pointer-sized pBlock its fields are not int slots.
    SMemBlockDetailsStrc* pInfo = (SMemBlockDetailsStrc*)pnInfo;
    if (!(nHeapId && ppOutBlock && pInfo && pInfo->dwSize == sizeof(SMemBlockDetailsStrc))) {
      SErr::SErrSetLastError(0x57);
      return 0;
    }

    SMemZero(&pInfo->pBlock, sizeof(SMemBlockDetailsStrc) - offsetof(SMemBlockDetailsStrc, pBlock));
    uint32_t nSlot = nHeapId & 0xff;
    EnterCriticalSection(DebugMemoryCriticalSection + nSlot);
    D2FogHeapBlockHdrStrc* pStopBlock = BlockFromObject(pPrevBlock);

    // Search the heap's regions last to first, so blocks allocated first tend to be listed first.
    D2FogHeapBlockHdrStrc* pPrevScan = nullptr;
    D2FogHeapBlockHdrStrc* pFoundBlock = nullptr;
    BOOL bFound = FALSE;
    D2FogHeapDescStrc* pHeap = g_SMemHeapBuckets[nSlot];
    while (pHeap && pHeap->pNext) {
      pHeap = pHeap->pNext;
    }
    while (pHeap && !bFound) {
      if (pHeap->nHash == nHeapId) {
        pFoundBlock = (D2FogHeapBlockHdrStrc*)pHeap->pDataStart;
        while (pFoundBlock != pHeap->pWriteCursor) {
          if (pPrevScan == pStopBlock) {
            bFound = TRUE;
            break;
          }

          pPrevScan = pFoundBlock;
          pFoundBlock = (D2FogHeapBlockHdrStrc*)((intptr_t)&pFoundBlock->wBlockSize + (uint32_t)pFoundBlock->wBlockSize);
        }
      }

      if (pHeap == g_SMemHeapBuckets[nSlot]) {
        break;
      }
      D2FogHeapDescStrc* pLaterHeap = pHeap;
      pHeap = g_SMemHeapBuckets[nSlot];
      while (pHeap->pNext != pLaterHeap) {
        pHeap = pHeap->pNext;
      }
    }

    if (!bFound) {
      *ppOutBlock = nullptr;
      LeaveCriticalSection(DebugMemoryCriticalSection + nSlot);
      return 0;
    }

    uint8_t* pBlockData = (uint8_t*)GetPtrByBlockPtr(pFoundBlock);

    *ppOutBlock = pBlockData;
    pInfo->pBlock = pBlockData;
    pInfo->bAllocated = ~(uint32_t)(pFoundBlock->byFlags >> 1) & 1;
    pInfo->bValid = CheckValidBlock(pBlockData, 0, nullptr, 0);
    GetBlockDataAndSize(pFoundBlock, pBlockData, (int*)&pInfo->nBlockSize, (int*)&pInfo->nOverhead);
    LeaveCriticalSection(DebugMemoryCriticalSection + nSlot);
    return 1;
}

int32_t __stdcall SMemFindNextHeap(HSHEAP nCurHeapId, HSHEAP * pnNextHeapId, SMemHeapDetailsStrc * pHeapDetails) {
    if (!g_SMemInitialized) {
      SMemInitialize();
      if (!g_SMemInitialized) {
        Warning((char*)"SMemFindNextHeap()", -1, 0x8510007d);
        return 0;
      }
    }

    D2_CHECKS_BEGIN;
    D2_CHECK(pnNextHeapId);
    D2_CHECK(pHeapDetails);
    D2_CHECK(pHeapDetails->dwSize == 0x128);
    D2_CHECKS_END(SErr::SErrSetLastError(0x57), 0);

    SMemZero(&pHeapDetails->hHeap, pHeapDetails->dwSize - offsetof(SMemHeapDetailsStrc, hHeap));

    uint32_t nBucketIndex = 0;
    if (nCurHeapId) {
      nBucketIndex = (uint8_t)nCurHeapId;
    }

    uint32_t nPrevHeapId = 0;
    D2FogHeapDescStrc* pHeap = nullptr;
    for (; nBucketIndex < _countof(g_SMemHeapBuckets); ++nBucketIndex) {
      EnterCriticalSection(DebugMemoryCriticalSection + nBucketIndex);
      for (pHeap = g_SMemHeapBuckets[nBucketIndex]; pHeap; pHeap = pHeap->pNext) {
        if (pHeap->bActive) {
          if (nPrevHeapId == nCurHeapId && pHeap->nHash != nCurHeapId) {
            break;
          }

          nPrevHeapId = pHeap->nHash;
        }
      }

      if (pHeap) {
        break;
      }

      LeaveCriticalSection(DebugMemoryCriticalSection + nBucketIndex);
    }

    if (!pHeap) {
      *pnNextHeapId = 0;
      return 0;
    }

    *pnNextHeapId = pHeap->nHash;
    pHeapDetails->hHeap = pHeap->nHash;
    pHeapDetails->nLineNumber = pHeap->nSourceLine;
    pHeapDetails->dwMaximumSize = 0x7fffffff;
    SSTR::SStrCopy(pHeapDetails->szFilename, pHeap->szName, sizeof(pHeapDetails->szFilename));
    do {
      if (pHeap->nHash == *pnNextHeapId) {
        pHeapDetails->dwCommittedBytes += pHeap->nCommitted + pHeap->nLargeBytes;
        pHeapDetails->dwReservedBytes += pHeap->nReserved + pHeap->nLargeBytes;
        pHeapDetails->nAllocatedBlocks += pHeap->nAllocCount;
        pHeapDetails->dwAllocatedBytes += pHeap->nBytesInUse;
      }

      pHeap = pHeap->pNext;
    } while (pHeap);

    LeaveCriticalSection(DebugMemoryCriticalSection + nBucketIndex);
    return 1;
}

BOOL __stdcall SMemFree(void * pObject, char * szFile, int32_t nLine, DWORD dwFlags) {
    D2FogHeapBlockHdrStrc* pBlock;
    if (!g_SMemInitialized) {
      SMemInitialize();
      if (!g_SMemInitialized) {
        Warning((char*)"SMemFree()", -1, 0x8510007d);
        return 0;
      }
    }

    BOOL bBlockValid = CheckValidBlock(pObject, 1, szFile, nLine);
    if (!bBlockValid) {
      return 0;
    }
    pBlock = BlockFromObject(pObject);

    D2FogHeapDescStrc* pHeap = SMEM_HeapFromBlock(pBlock);
    EnterCriticalSection(DebugMemoryCriticalSection + pHeap->nBucketIndex);
    int nBucketIndex = pHeap->nBucketIndex;
    SatisfyFreeRequest(pObject, pHeap, pBlock);
    if (nBucketIndex != -1) {
      LeaveCriticalSection(DebugMemoryCriticalSection + nBucketIndex);
    }

    return 1;
}

HSHEAP __stdcall SMemGetHeapByCaller(char * pszName, uint32_t dwHashSeed) {
    if (!g_SMemInitialized) {
      SMemInitialize();
      if (!g_SMemInitialized) {
        Warning((char*)"SMemGetHeapByCaller()", -1, 0x8510007d);
        return 0;
      }
    }

    uint32_t nHeapId = GetHandleByCaller(pszName, dwHashSeed);
    return nHeapId;
}

HSHEAP __stdcall SMemGetHeapByPtr(uint8_t * pObject) {
    if (!g_SMemInitialized) {
      SMemInitialize();
      if (!g_SMemInitialized) {
        Warning((char*)"SMemGetHeapByPtr()", -1, 0x8510007d);
        return 0;
      }
    }

    if (!CheckValidBlock(pObject, 0, nullptr, 0)) {
      return 0;
    }

    D2FogHeapBlockHdrStrc* pBlock;
    pBlock = BlockFromObject(pObject);

    return SMEM_HeapFromBlock(pBlock)->nHash;
}

int32_t __stdcall SMemGetSize(void * pObject, char * szSourceFile, int32_t nSourceLine) {
    D2FogHeapBlockHdrStrc* pBlock;
    if (!g_SMemInitialized) {
      SMemInitialize();
      if (!g_SMemInitialized) {
        Warning((char*)"SMemGetSize()", -1, 0x8510007d);
        return -1;
      }
    }

    BOOL nValid = CheckValidBlock(pObject, 1, szSourceFile, nSourceLine);
    if (!nValid) {
      return -1;
    }
    pBlock = BlockFromObject(pObject);

    GetBlockDataAndSize(pBlock, (uint8_t*)pObject, &nSourceLine, (int*)&szSourceFile);
    return nSourceLine;
}

HSHEAP __stdcall SMemHeapCreate(int32_t nReserved, uint32_t nMaxSize, uint32_t dwUnused) {
    static uint32_t gnSMemHeapIdCounter = -0x80000000;

    uint32_t nHeapId;
    D2FogHeapDescStrc* pHeap;
    if (!g_SMemInitialized) {
      SMemInitialize();
      if (!g_SMemInitialized) {
        Warning((char*)"SMemHeapCreate()", -1, 0x8510007d);
        return 0;
      }
    }
    if (nReserved) {
      Warning((char*)"SMemHeapCreate()", -1, 0x57);
      return 0;
    }
    if (nMaxSize & 0xfff) {
      nMaxSize += 0x1000 - (nMaxSize & 0xfff);
    }
    if (nMaxSize <= 0x1000) {
      nMaxSize = 0x1000;
    }

    do {
      // The id is taken from the shared counter in one atomic step, and the heap is made and
      // returned under that id with the bucket's lock held throughout: the Windows body
      // increments the counter unlocked and returns its value after the lock is released, so
      // two threads creating heaps at once can be handed one id.
      uint32_t nNextId = __atomic_load_n(&gnSMemHeapIdCounter, __ATOMIC_RELAXED);
      do {
        nHeapId = nNextId + 1 ? nNextId + 1 : 0x80000000;
      } while (!__atomic_compare_exchange_n(&gnSMemHeapIdCounter, &nNextId, nHeapId, false, __ATOMIC_SEQ_CST, __ATOMIC_RELAXED));
      uint32_t nBucketIndex = (uint8_t)nHeapId;
      EnterCriticalSection(DebugMemoryCriticalSection + nBucketIndex);
      for (pHeap = g_SMemHeapBuckets[nBucketIndex]; pHeap; pHeap = pHeap->pNext) {
        if (pHeap->nHash == nHeapId) {
          break;
        }
      }
      if (!pHeap) {
        AllocateHeap(nullptr, 0, nHeapId, nBucketIndex, 0x1000, nMaxSize, 0x10000);
        LeaveCriticalSection(DebugMemoryCriticalSection + nBucketIndex);
        return nHeapId;
      }
      LeaveCriticalSection(DebugMemoryCriticalSection + nBucketIndex);
    } while (true);
}

int32_t __stdcall SMemHeapDestroy(HSHEAP nHeapId) {
    if (!g_SMemInitialized) {
      SMemInitialize();
      if (!g_SMemInitialized) {
        Warning((char*)"SMemHeapDestroy()", -1, 0x8510007d);
        return 0;
      }
    }

    uint32_t nBucketIndex = nHeapId & 0xff;
    EnterCriticalSection(DebugMemoryCriticalSection + nBucketIndex);
    int32_t nDestroyed = 0;
    D2FogHeapDescStrc* pHeap = g_SMemHeapBuckets[nBucketIndex];
    if (pHeap) {
      D2FogHeapDescStrc** ppHeapLink = &g_SMemHeapBuckets[nBucketIndex];
      do {
        if (pHeap->nHash == nHeapId) {
          nDestroyed = 1;
          ppHeapLink = DestroyHeap(ppHeapLink);
        } else {
          ppHeapLink = &pHeap->pNext;
        }

        pHeap = *ppHeapLink;
      } while (pHeap);
    }

    LeaveCriticalSection(DebugMemoryCriticalSection + nBucketIndex);
    return nDestroyed;
}

BOOL __stdcall SMemHeapFree(HSHEAP nHeapId, uint32_t dwFlags, void * pObject) {
    int nObject;
    if (!g_SMemInitialized) {
      SMemInitialize();
      if (!g_SMemInitialized) {
        Warning((char*)"SMemHeapFree()", -1, 0x8510007d);
        return 0;
      }
    }

    if (!CheckValidBlock(pObject, 1, nullptr, 0)) {
      return 0;
    }

    D2FogHeapBlockHdrStrc* pBlock;
    pBlock = BlockFromObject(pObject);

    if (SMEM_HeapFromBlock(pBlock)->nHash != nHeapId) {
      return 0;
    }

    D2FogHeapDescStrc* pHeap = LockHeapByBlockPtr((uint32_t*)&nObject, pBlock);
    SatisfyFreeRequest(pObject, pHeap, pBlock);
    if (nObject != -1) {
      LeaveCriticalSection(DebugMemoryCriticalSection + nObject);
    }

    return (BOOL)(pHeap != 0);
}

int32_t __stdcall SMemHeapSize(HSHEAP nHeapId, uint32_t dwFlags, void * pObject) {
    D2FogHeapBlockHdrStrc* pBlock;
    int32_t nObject;
    if (!g_SMemInitialized) {
      SMemInitialize();
      if (!g_SMemInitialized) {
        Warning((char*)"SMemHeapSize()", -1, 0x8510007d);
        return -1;
      }
    }

    void* nBlockAddr = pObject;
    BOOL nValid = CheckValidBlock(pObject, 1, nullptr, 0);
    if (!nValid) {
      return -1;
    }
    pBlock = BlockFromObject(nBlockAddr);
    if (SMEM_HeapFromBlock(pBlock)->nHash != nHeapId) {
      return -1;
    }

    GetBlockDataAndSize(pBlock, (uint8_t*)nBlockAddr, (int*)&nObject, (int*)&nHeapId);
    return nObject;
}

static uint32_t * __stdcall AllocateHeapBlock(D2FogHeapDescStrc * pHeap, uint32_t nSize, uint8_t byFlags) {
    int nLayoutHigh;
    int nIsLargeAlloc;
    int32_t nUsedSize;
    uint32_t nTotalSize;
    CalcAllocationLayout(nSize, &nIsLargeAlloc, (int*)&nTotalSize, &nUsedSize, &nLayoutHigh);
    const uint32_t nShifted = nTotalSize >> 5;
    uint32_t nBinIndex = nShifted < 8 ? nShifted : 8;
    if ((uint32_t)pHeap->nFragCount >= 4 && !pHeap->aFreeBins[nBinIndex]) {
      CombineFreeBlocks(pHeap);
    }

    D2SMemLink* ppBestSlot = nullptr;
    D2SMemLink* ppBinSlot;
    D2FogHeapBlockHdrStrc* pFreeBlock;
    uint32_t nBestFit = 0x7fffffff;
    if (!pHeap->aFreeBins[nBinIndex]) {
      uint32_t i = nBinIndex + 1;
      ppBinSlot = &pHeap->aFreeBins[nBinIndex];
      do {
        if (i >= 9) {
          break;
        }
        ++ppBinSlot;
        ++i;
      } while (!*ppBinSlot);
      pFreeBlock = (D2FogHeapBlockHdrStrc*)SMEM_BlockFromLink(pHeap, *ppBinSlot);
    } else {
      ppBinSlot = &pHeap->aFreeBins[nBinIndex];
      pFreeBlock = (D2FogHeapBlockHdrStrc*)SMEM_BlockFromLink(pHeap, *ppBinSlot);
    }

    if (pFreeBlock) {
      uint32_t nThreshold = 0x10;
      do {
        uint32_t nRemainder = pFreeBlock->wBlockSize - nTotalSize;
        if (nRemainder < nBestFit) {
          nBestFit = nRemainder;
          ppBestSlot = ppBinSlot;
          if (nRemainder < nThreshold) {
            break;
          }
          nThreshold += 4;
        }
        ppBinSlot = &pFreeBlock->uLink.pNextFree;
        pFreeBlock = (D2FogHeapBlockHdrStrc*)SMEM_BlockFromLink(pHeap, *ppBinSlot);
      } while (pFreeBlock);
    }

    int bPrevFree = 0;
    D2FogHeapBlockHdrStrc* pAllocBlock;
    if (ppBestSlot) {
      pAllocBlock = (D2FogHeapBlockHdrStrc*)SMEM_BlockFromLink(pHeap, *ppBestSlot);
      bPrevFree = (pAllocBlock->byFlags & 0x10) != 0;
      *ppBestSlot = pAllocBlock->uLink.pNextFree;
      D2FogHeapBlockHdrStrc* pNextBlock = (D2FogHeapBlockHdrStrc*)((char*)pAllocBlock + pAllocBlock->wBlockSize);
      if (pHeap->nFragCount && (bPrevFree || ((void*)pNextBlock != pHeap->pWriteCursor && pNextBlock->byFlags & 2))) {
        pHeap->nFragCount--;
      }

      CoalesceFreeBlocks(&nUsedSize, pHeap, pAllocBlock, (int*)&nTotalSize);
    } else {
      void** ppWriteCursor = &pHeap->pWriteCursor;
      uint32_t nNeededTotal = (char*)*ppWriteCursor - (char*)pHeap + nTotalSize;
      const uint32_t nReserved = pHeap->nReserved;
      if (nNeededTotal > nReserved) {
        uint32_t nNewReserve = nReserved < 0x10000000 ? nReserved * 2 : nReserved;
        D2FogHeapDescStrc* pNewHeap = AllocateHeap(pHeap->szName, pHeap->nSourceLine, pHeap->nHash, pHeap->nBucketIndex, nNewReserve >> 3, nNewReserve >> 3, nNewReserve);
        if (!pNewHeap) {
          return nullptr;
        }

        pHeap->bActive = 0;
        pHeap = pNewHeap;
        ppWriteCursor = &pHeap->pWriteCursor;
        nNeededTotal = (char*)pHeap->pWriteCursor - (char*)pHeap + nTotalSize;
      }
      if (nNeededTotal > pHeap->nCommitted && !GrowCommitSize(pHeap, nNeededTotal)) {
        return nullptr;
      }

      pAllocBlock = (D2FogHeapBlockHdrStrc*)*ppWriteCursor;
      *ppWriteCursor = (char*)pAllocBlock + nTotalSize;
    }

    pHeap->nBytesInUse += nSize;
    pHeap->nAllocCount++;
    FillBlockHeaderAndSignatures(pHeap, pAllocBlock, nTotalSize, nUsedSize, (bPrevFree ? 0x10U : 0) | (nIsLargeAlloc ? 4U : 0) | (nLayoutHigh != 0) | byFlags);
    if (nIsLargeAlloc) {
      uint32_t nPageSize = g_SMemPageSize;
      *(D2FogLargeBlockHdrStrc**)(pAllocBlock + 1) = nullptr;
      if (!nPageSize) {
        ComputePageSize();
        nPageSize = g_SMemPageSize;
      }

      uint32_t nAllocSize = nSize + sizeof(D2FogLargeBlockHdrStrc);
      LPVOID pPage = nullptr;
      uint32_t nPageOffset = 0;
      if (DebugMemory || ProtectMemory) {
        nPageOffset = nPageSize - (nAllocSize & (nPageSize - 1));
        int bReserve;
        if (ProtectMemory) {
          nPageOffset &= nPageSize - 1;
          bReserve = 1;
        } else {
          nPageOffset &= g_SMemPageSize - 4;
          bReserve = 0;
        }
        if (bReserve) {
          pPage = VirtualAlloc(nullptr, nPageOffset + nAllocSize + 4, 0x2000, 1);
        }
      }

      // The large-block header is 20 bytes here: 4 bytes ahead of it put the data on a
      // pointer boundary. The debug layouts place the data against the page end instead.
      nPageOffset += DebugMemory || ProtectMemory ? 0 : (uint32_t)(-(int)sizeof(D2FogLargeBlockHdrStrc) & 7);
      pPage = VirtualAlloc(pPage, nPageOffset + nAllocSize, 0x1000, 4);
      if (!pPage) {
        FreeHeapBlock(pAllocBlock, pHeap);
        return nullptr;
      }

      D2FogLargeBlockHdrStrc* pLargeHeader = (D2FogLargeBlockHdrStrc*)((char*)pPage + nPageOffset);
      pLargeHeader->nSize = nSize;
      pLargeHeader->pAllocBlock = pAllocBlock;
      D2FogHeapBlockHdrStrc* pLargeBlockHdr = &pLargeHeader->tHdr;
      pLargeBlockHdr->wBlockSize = (uint16_t)((nSize + 0xffff) >> 0x10);
      pLargeBlockHdr->byPadding = 0;
      pLargeBlockHdr->byFlags = 0xc;
      pLargeBlockHdr->uLink.dwHeapSignature = pHeap->dwSignature;
      ++pLargeHeader;
      *(D2FogLargeBlockHdrStrc**)(pAllocBlock + 1) = pLargeHeader;
      pHeap->nLargeBytes += nSize;
      return (uint32_t*)pLargeHeader;
    }

    return (uint32_t*)(pAllocBlock + 1);
}

static uint32_t * __stdcall SatisfyAllocRequest(D2FogHeapDescStrc * pHeap, uint32_t nFlags, uint32_t nSize, int * pnLockIndex) {
    if (nSize > 0x7fffffff) {
      if (*pnLockIndex != -1) {
        LeaveCriticalSection(DebugMemoryCriticalSection + *pnLockIndex);
        *pnLockIndex = -1;
      }

      FatalError(8, pHeap->szName, pHeap->nSourceLine);
    }

    uint32_t* pMemory = nullptr;
    if (pHeap) {
      uint8_t byFlags = 0;
      if (nFlags & 0x4000000) {
        byFlags = 0x40;
      }
      if (nFlags & 0x8000000) {
        byFlags |= 0x80;
      }

      pMemory = AllocateHeapBlock(pHeap, nSize, byFlags);
    }

    if (!pMemory) {
      if (*pnLockIndex != -1) {
        LeaveCriticalSection(DebugMemoryCriticalSection + *pnLockIndex);
        *pnLockIndex = -1;
      }
      if (pHeap->szName[0]) {
        FatalError(8, pHeap->szName, pHeap->nSourceLine);
      }

      FatalError(8, (char*)"SMemHeapAlloc()", -1);
    }

    if (nFlags & 8) {
      SMemZero(pMemory, nSize);
      return pMemory;
    }
    if (g_SMemDebugFillEnabled) {
      SMemFill(pMemory, nSize, 0xee);
    }

    return pMemory;
}

static uint32_t * __stdcall SatisfyReAllocRequest(int * pnLockIndex, D2FogHeapDescStrc * pHeap, void * pOldObject, D2FogHeapBlockHdrStrc * pBlock, uint8_t byFlags, uint32_t nNewSize) {
    int nHeaderOffset;
    uint32_t nOldSize;
    GetBlockDataAndSize(pBlock, (uint8_t*)pOldObject, (int*)&nOldSize, &nHeaderOffset);
    void* pNewObject = nullptr;
    if (!(pBlock->byFlags & 4)) {
      if (nNewSize < nOldSize) {
        ShrinkBlock(pBlock, nOldSize, nNewSize, pHeap);
        pNewObject = pOldObject;
      } else if (nNewSize > nOldSize && ReallocInPlace(pBlock, nOldSize, nNewSize, pHeap)) {
        pNewObject = pOldObject;
      }
    }

    if (!pNewObject) {
      if (byFlags & 0x10) {
        return nullptr;
      }

      pNewObject = SatisfyAllocRequest(pHeap, 0, nNewSize, pnLockIndex);
      if (pNewObject && nOldSize && nNewSize) {
        SMemCopy(pNewObject, pOldObject, nOldSize < nNewSize ? nOldSize : nNewSize);
      }

      SatisfyFreeRequest(pOldObject, pHeap, pBlock);
      if (!pNewObject) {
        return nullptr;
      }
    }

    if (nNewSize > nOldSize) {
      if (byFlags & 8) {
        SMemZero((char*)pNewObject + nOldSize, nNewSize - nOldSize);
        return (uint32_t*)pNewObject;
      }
      if (g_SMemDebugFillEnabled) {
        SMemFill((char*)pNewObject + nOldSize, nNewSize - nOldSize, 0xee);
      }
    }

    return (uint32_t*)pNewObject;
}

void * __stdcall SMemAlloc(uint32_t nSize, char * szFile, uint32_t nLine, uint32_t nFlags) {
    D2FogHeapDescStrc* pHeap;
    uint32_t* pMemory;
    /* Fog::SMem::SMemAlloc(size,file,line,flags) — __stdcall (callee cleans 16).
                         Call as stdcall, not cdecl. */ if (!g_SMemInitialized) {
      SMemInitialize();
      if (!g_SMemInitialized) {
        FatalError(0x8510007d, (char*)"SMemAlloc()", -1);
      }
    }

    uint32_t nHeapId = GetHandleByCaller(szFile, nLine);
    int nLockedBucket;
    pHeap = FindHeapByHash(&nLockedBucket, 0, nHeapId);
    if (!pHeap) {
      pHeap = AllocateHeap(szFile, nLine, nHeapId, nHeapId & 0xff, 0x1000, 0x1000, 0x10000);
    }

    pMemory = SatisfyAllocRequest(pHeap, nFlags, nSize, &nLockedBucket);
    if (nLockedBucket != -1) {
      LeaveCriticalSection(DebugMemoryCriticalSection + nLockedBucket);
    }
    if (g_SMemPendingCleanupHeap && g_SMemPendingCleanupHeap != (void*)pHeap) {
      FreeEmptyHeaps();
    }

    return pMemory;
}

BOOL __stdcall DumpState(pfnSMemDumpCallback pfnCallback, void * pCallbackArg) {
    SMemHeapDetailsStrc heapStats;
    char szLineBuffer[256];
    if (!g_SMemInitialized) {
      SMemInitialize();
      if (!g_SMemInitialized) {
        Warning((char*)"SMemDumpState()", -1, 0x8510007d);
        return 0;
      }
    }

    D2_CHECKS_BEGIN;
    D2_CHECK(pfnCallback);
    D2_CHECKS_END(SErr::SErrSetLastError(0x57), 0);
    heapStats.dwSize = 0x128;
    uint32_t nHeapId = 0;
    int bHasNextHeap = SMemFindNextHeap(0, &nHeapId, &heapStats);
    while (bHasNextHeap) {
      wsprintfA(szLineBuffer, "%s:%d  blocks=%u  %uk/%uk/%uk", heapStats.szFilename, heapStats.nLineNumber, heapStats.nAllocatedBlocks, heapStats.dwAllocatedBytes + 0x200 >> 10, heapStats.dwCommittedBytes + 0x200 >> 10, heapStats.dwReservedBytes + 0x200 >> 10);
      (*pfnCallback)(pCallbackArg, szLineBuffer);
      bHasNextHeap = SMemFindNextHeap(nHeapId, &nHeapId, &heapStats);
    }

    return 1;
}

uint32_t * __stdcall SMemHeapAlloc(HSHEAP nHeapId, uint32_t dwAllocFlags, uint32_t nAllocSize) {
    if (!g_SMemInitialized) {
      SMemInitialize();
      if (!g_SMemInitialized) {
        FatalError(0x8510007d, (char*)"SMemHeapAlloc()", -1);
      }
    }

    int nLockedSlot;
    D2FogHeapDescStrc* pHeap;
    {
      uint32_t nSlot = (uint8_t)nHeapId;
      EnterCriticalSection(&DebugMemoryCriticalSection[nSlot]);
      nLockedSlot = nSlot;
      pHeap = g_SMemHeapBuckets[nSlot];
      while (pHeap && pHeap->nHash != nHeapId) {
        pHeap = pHeap->pNext;
      }
      if (!pHeap) {
        LeaveCriticalSection(&DebugMemoryCriticalSection[nSlot]);
        FatalError(6, (char*)"SMemHeapAlloc()", -1);
      }
    }

    uint32_t* pAllocated = SatisfyAllocRequest(pHeap, dwAllocFlags, nAllocSize, &nLockedSlot);
    if (nLockedSlot != -1) {
      LeaveCriticalSection(&DebugMemoryCriticalSection[nLockedSlot]);
    }
    if (g_SMemPendingCleanupHeap && g_SMemPendingCleanupHeap != (void*)pHeap) {
      FreeEmptyHeaps();
    }

    return pAllocated;
}

uint32_t * __stdcall SMemHeapReAlloc(uint32_t nHeapId, uint32_t dwAllocFlags, uint32_t * pBlock, uint32_t nAllocSize) {
    D2FogHeapDescStrc* pHeap;
    D2FogHeapBlockHdrStrc* pBlockHeader;
    if (!g_SMemInitialized) {
      SMemInitialize();
      if (!g_SMemInitialized) {
        FatalError(0x8510007d, (char*)"SMemHeapReAlloc()", -1);
      }
    }

    uint32_t* pResult = pBlock;
    if (pBlock) {
      BOOL bIsValid;
      bIsValid = CheckValidBlock(pBlock, 1, nullptr, 0);
      if (bIsValid) {
        pBlockHeader = BlockFromObject(pResult);
        if (SMEM_HeapFromBlock(pBlockHeader)->nHash != nHeapId) {
          return nullptr;
        }

        pHeap = LockHeapByBlockPtr(&nHeapId, pBlockHeader);
        pResult = SatisfyReAllocRequest((int*)&nHeapId, pHeap, pResult, pBlockHeader, (uint8_t)dwAllocFlags, nAllocSize);
        UnlockHeap((int*)&nHeapId);
        return pResult;
      }
    }

    pResult = SMemHeapAlloc(nHeapId, dwAllocFlags, nAllocSize);
    return pResult;
}

void * __stdcall SMemReAlloc(void * pBlock, uint32_t nSize, char * szSourceFile, int32_t nSourceLine, uint32_t dwFlags) {
    D2FogHeapDescStrc* pHeap;
    uint32_t* pResult;
    D2FogHeapBlockHdrStrc* pBlockHdr;
    int nSourceFile;
    if (!g_SMemInitialized) {
      SMemInitialize();
      if (!g_SMemInitialized) {
        FatalError(0x8510007d, (char*)"SMemReAlloc()", -1);
      }
    }

    if (pBlock) {
      BOOL bIsValid;
      bIsValid = CheckValidBlock(pBlock, 1, szSourceFile, nSourceLine);
      if (bIsValid) {
        pBlockHdr = BlockFromObject(pBlock);

        pHeap = LockHeapByBlockPtr((uint32_t*)&nSourceFile, pBlockHdr);
        pResult = SatisfyReAllocRequest((int*)&nSourceFile, pHeap, pBlock, pBlockHdr, (uint8_t)dwFlags, nSize);
        if (nSourceFile != -1) {
          LeaveCriticalSection(DebugMemoryCriticalSection + nSourceFile);
        }

        return pResult;
      }
    }

    pResult = (uint32_t*)SMemAlloc(nSize, szSourceFile, nSourceLine, dwFlags);
    return pResult;
}

} // namespace Storm::Source::SMem