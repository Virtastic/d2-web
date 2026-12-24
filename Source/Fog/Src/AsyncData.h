#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2MPQFileStrc;
struct D2PoolManagerStrc;
struct D2AsyncDataCallbackStrc;

struct D2AsyncData_Line0x128;

#ifndef D2_DEFINED_D2AsyncDataCallbackStrc
#define D2_DEFINED_D2AsyncDataCallbackStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2AsyncDataCallbackStrc {
    uint32_t (__stdcall *pfnCallback)(void *, uint32_t, struct D2AsyncDataCallbackStrc *); // called with (pReadBuffer, nReadSize, &tCallback) when the read completes
    uint32_t aUserData[6]; // the D2CMP request keeps two pointers and two ints here (D2SpriteDecodeRequestStrc)
    void * pResultBuffer; // non-NULL after the callback: replaces the read buffer
    size_t nResultSize; // becomes nReadSize with pResultBuffer
}; D2_PACKED_END

#endif // D2_DEFINED_D2AsyncDataCallbackStrc
#ifndef D2_DEFINED_D2AsyncDataSlotStrc
#define D2_DEFINED_D2AsyncDataSlotStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2AsyncDataSlotStrc {
    HANDLE hEvent;
    BOOL bFree;
    struct D2AsyncData_Line0x128 * pRequest;
}; D2_PACKED_END

#endif // D2_DEFINED_D2AsyncDataSlotStrc
#ifndef D2_DEFINED_D2AsyncData_Line0x128
#define D2_DEFINED_D2AsyncData_Line0x128
D2_PACKED_BEGIN struct __attribute__((packed)) D2AsyncData_Line0x128 {
    struct D2MPQFileStrc * pFile; // open MPQ file handle (set by SFileOpenFileThunk, read as struct D2MPQFileStrc* for seek/read/close)
    struct D2PoolManagerStrc * pMemory;
    _OVERLAPPED tOverlapped; // Offset = file position, hEvent = slot event
    D2AsyncDataCallbackStrc tCallback; // copy of the caller's completion block
    struct D2AsyncDataSlotStrc * pSlot;
    void * pReadBuffer; // result/read buffer; GetResult returns this. Also the key SetRequestPriorityByBuffer matches against each Storm request's buffer base (IssueRequest)
    uint32_t nReadSize;
    int nPriority; // Storm read priority, always <= 0 here (SetPriority halts on > 0); WaitForCompletion passes 1 directly to SetRequestPriorityByBuffer to mark the reads urgent.
    int nFlags;
    int nPriorityBeforeDefer; // nPriority saved when SetPriority defers a change; DeferPriorityUpdates re-applies nPriority on flush only if it differs
    struct D2AsyncData_Line0x128 * pNextDeferred; // Next entry in the gpAsyncDataDeferredList list of deferred requests (nFlags & 8): pushed, unlinked by Free, walked
}; D2_PACKED_END

#endif // D2_DEFINED_D2AsyncData_Line0x128
namespace Fog::Src::AsyncData {

void __fastcall AllocAsyncData(int32_t nEnable, int32_t nReserved);
void __stdcall FreeAsyncData();
struct D2AsyncData_Line0x128 * __fastcall AllocAsyncDataLine0x128(struct D2PoolManagerStrc * pMemory, char * szText1, int32_t bAsync, uint32_t nFileOffset, uint32_t nReadSize, void * pReadBuffer, struct D2AsyncDataCallbackStrc * pCallback, int nPriority, char * szText2, int32_t nLine);
uint32_t __fastcall IsComplete(struct D2AsyncData_Line0x128 * pAsyncData);
void * __fastcall GetResult(struct D2AsyncData_Line0x128 * pAsyncData);
uint32_t __fastcall GetReadSize(struct D2AsyncData_Line0x128 * pAsyncData);
void __fastcall Free(struct D2AsyncData_Line0x128 * pAsyncData);
void __fastcall CancelAndCleanup(struct D2AsyncData_Line0x128 * pAsyncData);
struct D2AsyncDataSlotStrc * __stdcall AllocSlot();
void __fastcall SetPriority(struct D2AsyncData_Line0x128 * pAsyncData, int nPriority);
void __fastcall DeferPriorityUpdates(BOOL bDefer);
void __fastcall WaitForCompletion(struct D2AsyncData_Line0x128 * pAsyncData);
void __thiscall SetResult(struct D2AsyncData_Line0x128 * pAsyncData, void * pNewBuffer, uint32_t nNewSize);

} // namespace Fog::Src::AsyncData