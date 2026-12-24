#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Source/SFile.h"

// Forward declarations
struct D2MPQFileStrc;
struct D2StormAsyncCompletionStrc;

#ifndef D2_DEFINED_D2StormAsyncCompletionStrc
#define D2_DEFINED_D2StormAsyncCompletionStrc
struct D2StormAsyncCompletionStrc {
    uint32_t (__stdcall *pfnComplete)(void *, uint32_t, struct D2StormAsyncCompletionStrc *); // called from CdThreadProc, callee pops 12 bytes
};

#endif // D2_DEFINED_D2StormAsyncCompletionStrc
#ifndef D2_DEFINED_D2StormAsyncOpStrc
#define D2_DEFINED_D2StormAsyncOpStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2StormAsyncOpStrc {
    struct StormLinkStrc * pPrevLink; // TSLink m_prevlink; the terminator's own address when empty
    struct D2StormAsyncOpStrc * pNext; // TSLink m_next; negative = ~&terminator, end of list
    HANDLE hCompletionEvent; // caller's completion event HANDLE; SetEvent on completion or cancellation
    struct D2MPQFileStrc * pFile; // file record the request reads; SFILE_ReleaseFileHandle drops its nRefCount and frees it at 0
    int nFilePos; // base file position / chunk start offset
    uint32_t nSeekFilePos; // absolute file byte position used for seek-order scheduling (CheckRequests)
    int dwDueTick; // GetTickCount + caller timeout; CheckRequests ranks by due tick minus now
    int bUrgent; // nonzero caps the scheduler's time-to-due at 1000 ms; set by IssueRequest and SetRequestUrgentByBuffer
    void * pChunkWritePtr; // write position of the current chunk
    void * pReadBufferBase; // start of the caller's buffer (IssueRequest)
    struct IDirectSoundBuffer * pStream; // IDirectSoundBuffer
    uint32_t nStreamPos; // stream read position param
    struct D2StormAudioStreamRec * pParentStream; // owning audio stream record; index 0xf = its pStream, 0x12 byte = bIs16Bit
    int nBytesToRead; // requested byte count
    uint32_t bAutoFree; // nonzero: CdThreadProc releases and SMemFrees the request after completion
    uint32_t nChunkBytesRead; // bytes read for the current chunk (CdThreadProc)
    struct D2StormAsyncCompletionStrc * pCompletion; // optional completion object; IssueRequest stores its last argument here
}; D2_PACKED_END

#endif // D2_DEFINED_D2StormAsyncOpStrc
#ifndef D2_DEFINED_StormLinkedListStrc
#define D2_DEFINED_StormLinkedListStrc
struct StormLinkedListStrc {
    int32_t nLinkOffset; // byte offset from an item pointer to its StormLinkStrc
    StormLinkStrc head; // sentinel link; empty list = {&head, ~(int)&head}
};

#endif // D2_DEFINED_StormLinkedListStrc
namespace Storm {

int __stdcall SMsgBreakHandlerChain(void * pUnderMouse);

} // namespace Storm