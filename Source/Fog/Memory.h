#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2PoolManagerStrc;
#ifndef D2_DEFINED_FN_pfnBlizzardError
#define D2_DEFINED_FN_pfnBlizzardError
typedef void (__fastcall *pfnBlizzardError)(char * szMessage, char * szTitle, char * * ppszButtonText, uint32_t dwFlags, uint32_t dwErrorCode, bool bIsFatal);
#endif

struct D2PoolStrc;

#ifndef D2_DEFINED_D2PoolBlockStrc
#define D2_DEFINED_D2PoolBlockStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2PoolBlockStrc {
    BYTE * pCommit;
    DWORD * pUsage;
    uint32_t nBlocks;
    struct D2PoolBlockStrc * pPrev;
    struct D2PoolBlockStrc * pNext;
    struct D2PoolStrc * pPool;
}; D2_PACKED_END

#endif // D2_DEFINED_D2PoolBlockStrc
#ifndef D2_DEFINED_D2PoolStrc
#define D2_DEFINED_D2PoolStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2PoolStrc {
    CRITICAL_SECTION pSync;
    uint32_t nBlockSize;
    int32_t nBlocks;
    uint32_t nSize;
    size_t nAllocBlock;
    struct D2PoolBlockStrc * pBlocks;
    struct D2PoolBlockStrc * pTail;
}; D2_PACKED_END

#endif // D2_DEFINED_D2PoolStrc
union ReAlloc_Slotm10 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct D2PoolBlockStrc * pFoundBlock;
    int nOldBlockSize;
};

namespace Fog::Memory {

void InitMemoryManagers(struct D2PoolManagerStrc * pMemory);
void FreeMemoryPool(struct D2PoolManagerStrc * pMemory);
int InitPoolSystem(struct D2PoolManagerStrc * * pPoolManager, char * szName, int32_t nMaxBlockSize, int nUnused);
void SetPoolIdForMemoryManager(struct D2PoolManagerStrc * pMemory, int32_t nPoolId);
DWORD GetMemory(struct D2PoolManagerStrc * pMemory);
void * __fastcall AllocClientMemory(size_t nAllocSize, char * szFile, int32_t nLine, int32_t nNull);
BOOL __fastcall FreeClientMemory(void * pMemoryToFree, char * szFile, int32_t nLine, int32_t nNull);
// Allocates server-side memory from the pool manager. Returns void* to allocated memory. Calls ErrorHandler on allocation failure.
void * __fastcall AllocServerMemory(struct D2PoolManagerStrc * pPoolManagerStrc, size_t nSize, char * szFile, int32_t nLine, int32_t nNull);
BOOL __fastcall FreeServerMemory(struct D2PoolManagerStrc * pPoolManagerStrc, void * pMemoryToFree, char * szFile, int32_t nLine, int32_t nNull);
// Reallocates server-side memory to a new size. Returns void* to reallocated memory block. Calls ErrorHandler on reallocation failure.
void * __fastcall ReAllocServerMemory(struct D2PoolManagerStrc * pPoolManagerStrc, void * pMemory, size_t nNewSize, char * szFile, int nLine, int nUnused);
int32_t __fastcall FindFirstFreeBit(uint32_t dwBits);
void * __fastcall PoolAllocOverflowBlock(struct D2PoolManagerStrc * pMemory, int32_t nSize, char * szFile, int32_t nFileLine);
void __fastcall FreeTrackedAllocation(struct D2PoolManagerStrc * nManager, void * nUserPtr, char * szFile, int32_t nLine);
void * __fastcall ReallocTrackedAllocation(struct D2PoolManagerStrc * pManager, void * pUserPtr, int32_t nNewSize, char * szFile, int32_t nLine);
void __fastcall Free(struct D2PoolManagerStrc * pMemory, void * * pStruct, char * szFile, int32_t Line0);
void * __fastcall Alloc(struct D2PoolManagerStrc * pMemory, size_t MemSize, char * szFile, int32_t Line);
void * __fastcall ReAlloc(struct D2PoolManagerStrc * pMemory, void * pMemoryToRealloc, size_t nAllocSize, char * szFile, int32_t nLine);
void __fastcall SetServerMemHeap(pfnBlizzardError pfnFunc);
void * __fastcall ReAllocClientMemory(void * pMemory, size_t nSize, char * szFile, int32_t nLine, uint32_t nUnused);
// 8 internal functions (defined in .cpp)

} // namespace Fog::Memory