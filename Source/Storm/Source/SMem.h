#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#ifndef D2_DEFINED_HSHEAP
#define D2_DEFINED_HSHEAP
typedef uint32_t HSHEAP; // a Storm heap handle: the heap record's 32-bit hash (Storm.h)
#endif // D2_DEFINED_HSHEAP
#if !defined(D2_DEFINED_D2SMemLink)
#define D2_DEFINED_D2SMemLink
// A free-list link of the Storm heap on a 64-bit target: the next free block's
// byte offset from its heap descriptor, so it fits the header's 32-bit link slot
// wherever the heap is mapped, and the header keeps its 8-byte layout
// (SMEM_LinkFromBlock in SMem.cpp).
typedef uint32_t D2SMemLink;
#endif

// Forward declarations
struct SMemHeapDetailsStrc;
#ifndef D2_DEFINED_FN_pfnSMemDumpCallback
#define D2_DEFINED_FN_pfnSMemDumpCallback
typedef void (__stdcall *pfnSMemDumpCallback)(void * pUserArg, char * szLine);
#endif

struct D2FogHeapBlockHdrStrc;

#ifndef D2_DEFINED_D2FogHeapBlockLinkUnion
#define D2_DEFINED_D2FogHeapBlockLinkUnion
union D2FogHeapBlockLinkUnion {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint32_t dwHeapSignature;
    struct { uint16_t wHeapAddr; uint16_t wSignature; } tSignatureWords; // dwHeapSignature as AllocateHeap builds it: two word stores, then one dword read
    D2SMemLink pNextFree;
};

#endif // D2_DEFINED_D2FogHeapBlockLinkUnion
struct D2FogHeapDescStrc {
    struct D2FogHeapDescStrc * pNext; // next heap in bucket chain
    uint32_t nHash; // heap name hash (SMemHashHeapName)
    int nBucketIndex; // index into DebugMemoryCriticalSection / g_SMemHeapBuckets
    uint32_t dwSignature; // lo16=upper16(this),hi16=0x6f6d — embedded in block headers
    int bActive; // 1 = heap is current active arena
    int nAllocCount; // live allocation count
    int nBytesInUse; // sum of live user-allocation sizes
    void * pDataStart; // first block in the data region (region base)
    void * pWriteCursor; // high-watermark / next-free pointer
    int nFragCount; // fragmentation counter (dirty free pairs)
    uint32_t nPageAlignMask; // page size used for alignment (g_SMemPageSize)
    uint32_t nCommitted; // committed bytes (VirtualAlloc MEM_COMMIT)
    uint32_t nReserved; // reserved bytes (VirtualAlloc MEM_RESERVE)
    int nLargeBytes; // total bytes in large (VirtualAlloc) allocations
    D2SMemLink aFreeBins[9];
    int nSourceLine; // source line passed to SMemCreateHeapMetadata
    char szName[1]; // heap name, variable length: AllocateHeap allocates sizeof(header) + strlen(szName) = name bytes + 0x63, rounded up to 4
};

#ifndef D2_DEFINED_D2SMemTablesStrc
#define D2_DEFINED_D2SMemTablesStrc
struct D2SMemTablesStrc {
    uint32_t aLowestSetBitIndex[256]; // size class per 16-byte request granule (SMemSizeClassBucketLookup)
    uint8_t aUppercaseTable[256]; // case-fold table SMemStringToUppercase indexes with a SIGNED char: bytes 0x80-0xff read the last 128 bytes of aSizeClassTable
};

#endif // D2_DEFINED_D2SMemTablesStrc
#ifndef D2_DEFINED_SMemHeapStatsStrc
#define D2_DEFINED_SMemHeapStatsStrc
struct SMemHeapStatsStrc {
    int field_0x0;
    int field_0x4;
    int nIntervalStat0; // cleared every interval by ResetHeapStats
    int nIntervalStat1; // cleared every interval by ResetHeapStats
    int field_0x10;
    int field_0x14;
};

#endif // D2_DEFINED_SMemHeapStatsStrc
union SMemReallocInPlace_Slotm10 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    int32_t nLayoutHigh;
    struct D2FogHeapBlockHdrStrc * pGrowEndBlock;
};

#ifndef D2_DEFINED_D2FogHeapBlockHdrStrc
#define D2_DEFINED_D2FogHeapBlockHdrStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2FogHeapBlockHdrStrc {
    uint16_t wBlockSize; // total block size in bytes (includes header)
    uint8_t byPadding; // extra padding bytes between header and user data
    uint8_t byFlags; // flags: bit0=debug-tail,bit1=free,bit2=large(VirtualAlloc),bit4=prev-free-adjacent,bit6=temp,bit7=leak-protected
    D2FogHeapBlockLinkUnion uLink; // lo16=upper16(heap ptr),hi16=0x6f6d magic
}; D2_PACKED_END

#endif // D2_DEFINED_D2FogHeapBlockHdrStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2FogLargeBlockHdrStrc {
    uint32_t nSize;
    struct D2FogHeapBlockHdrStrc * pAllocBlock;
    D2FogHeapBlockHdrStrc tHdr;
}; D2_PACKED_END

namespace Storm::Source::SMem {

// Global operator delete: frees p through Storm SMemFree with the delete source tag, and ignores null. Counterpart of OperatorNewShim.
// The CRT and std scalar deleting destructors call it, so it is the linked global operator delete.
__attribute__((noinline)) inline void OperatorDeleteShim(void * p);
int32_t __stdcall SMemFindNextBlock(HSHEAP nHeapId, uint8_t * pPrevBlock, uint8_t * * ppOutBlock, int * pnInfo);
int32_t __stdcall SMemFindNextHeap(HSHEAP nCurHeapId, HSHEAP * pnNextHeapId, struct SMemHeapDetailsStrc * pHeapDetails);
extern "C" BOOL __stdcall SMemFree(void * pObject, char * szFile, int32_t nLine, DWORD dwFlags);
HSHEAP __stdcall SMemGetHeapByCaller(char * pszName, uint32_t dwHashSeed);
extern "C" void * __stdcall SMemAlloc(uint32_t nSize, char * szFile, uint32_t nLine, uint32_t nFlags);
extern "C" void * __stdcall SMemReAlloc(void * pBlock, uint32_t nSize, char * szSourceFile, int32_t nSourceLine, uint32_t dwFlags);
// Compares two memory blocks (Storm's memcmp).
int __stdcall SMemCmp(uint8_t * pLeft, uint8_t * pRight, uint32_t nLength);
void __stdcall SMemCopy(void * _Dst, void * _Src, size_t _Size);
void __stdcall SMemFill(void * pMemory, size_t nSize, uint8_t bValue);
void __stdcall SMemZero(void * pMemory, size_t nSize);
void * __fastcall GetPtrByBlockPtr(struct D2FogHeapBlockHdrStrc * pBlockHdr);
uint32_t __stdcall ExtractBucketIndex(uint32_t nHeapId);
void __stdcall ComputePageSize();
void __fastcall FreeHeap(struct D2FogHeapDescStrc * * ppListHead);
void __stdcall SMemInitialize();
void __stdcall SMemSetDebugFlags(uint32_t dwFlags, uint8_t byMask);
BOOL EnsureInitialized();
struct D2FogHeapDescStrc * * __fastcall DestroyHeap(struct D2FogHeapDescStrc * * ppHeap);
void __stdcall FreeEmptyHeaps();
BOOL __stdcall SMemDestroy();
HSHEAP __stdcall SMemGetHeapByPtr(uint8_t * pObject);
int32_t __stdcall SMemGetSize(void * pObject, char * szSourceFile, int32_t nSourceLine);
HSHEAP __stdcall SMemHeapCreate(int32_t nReserved, uint32_t nMaxSize, uint32_t dwUnused);
int32_t __stdcall SMemHeapDestroy(HSHEAP nHeapId);
BOOL __stdcall SMemHeapFree(HSHEAP nHeapId, uint32_t dwFlags, void * pObject);
int32_t __stdcall SMemHeapSize(HSHEAP nHeapId, uint32_t dwFlags, void * pObject);
BOOL __stdcall DumpState(pfnSMemDumpCallback pfnCallback, void * pCallbackArg);
uint32_t * __stdcall SMemHeapAlloc(HSHEAP nHeapId, uint32_t dwAllocFlags, uint32_t nAllocSize);
uint32_t * __stdcall SMemHeapReAlloc(uint32_t nHeapId, uint32_t dwAllocFlags, uint32_t * pBlock, uint32_t nAllocSize);
void __stdcall SMemMove(void * pDest, void * pSrc, size_t nSize);
// 21 internal functions (defined in .cpp)

} // namespace Storm::Source::SMem