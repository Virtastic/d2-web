// Storm: the functions, globals and types the other modules use.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"
#ifndef D2_DEFINED_HSHEAP
#define D2_DEFINED_HSHEAP
// A Storm heap handle: the heap record's 32-bit hash (SMemHeapCreate counts up from 0x80000000), not a pointer.
typedef uint32_t HSHEAP;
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
struct ARGLIST;
struct BigData;
struct CMDPARAMS;
union CMDPARAMSVALUE;
struct D2ArchiveStrc;
struct D2CompressEncoderStrc;
struct D2CompressHuffNodeStrc;
struct D2FogHeapBlockHdrStrc;
union D2FogHeapBlockLinkUnion;
struct D2MPQBlockEntryStrc;
struct D2MPQFileStrc;
struct D2MPQHashEntryStrc;
struct D2MPQHeaderStrc;
struct D2SevtHandlerNodeStrc;
struct D2SevtHandlerTableStrc;
struct D2Sha1ContextStrc;
struct D2StormAsyncCompletionStrc;
struct D2StormAudioStreamRec;
struct IDirectSound;
struct IDirectSoundBuffer;
struct IDirectSoundBufferVtbl;
struct SMemHeapDetailsStrc;
struct StormLinkStrc;
struct TCmpStruct;
struct TDcmpStruct;
struct ct_data;
struct gz_header;
struct static_tree_desc;
struct tree_desc;
struct z_stream;

#ifndef D2_DEFINED_FN_SCMDCALLBACK
#define D2_DEFINED_FN_SCMDCALLBACK
typedef BOOL (__stdcall *SCMDCALLBACK)(struct CMDPARAMS * pParams, char * szCmdLine);
#endif
#ifndef D2_DEFINED_FN_pfnBlizzardError
#define D2_DEFINED_FN_pfnBlizzardError
typedef void (__fastcall *pfnBlizzardError)(char * szMessage, char * szTitle, char * * ppszButtonText, uint32_t dwFlags, uint32_t dwErrorCode, bool bIsFatal);
#endif
#ifndef D2_DEFINED_FN_pfnPkwareRead
#define D2_DEFINED_FN_pfnPkwareRead
typedef uint32_t (*pfnPkwareRead)(void * pBuf, uint32_t * pnSize, void * pContext);
#endif
#ifndef D2_DEFINED_FN_pfnPkwareWrite
#define D2_DEFINED_FN_pfnPkwareWrite
typedef void (*pfnPkwareWrite)(void * pBuf, uint32_t * pnSize, void * pContext);
#endif
#ifndef D2_DEFINED_FN_pfnSCmdErrorCallback
#define D2_DEFINED_FN_pfnSCmdErrorCallback
typedef int32_t (__stdcall *pfnSCmdErrorCallback)(uint32_t * pErrorInfo);
#endif
#ifndef D2_DEFINED_FN_pfnSCmdUnknownArgCallback
#define D2_DEFINED_FN_pfnSCmdUnknownArgCallback
typedef int (__stdcall *pfnSCmdUnknownArgCallback)(char * szArg);
#endif
#ifndef D2_DEFINED_FN_pfnSFileReadError
#define D2_DEFINED_FN_pfnSFileReadError
typedef int (__stdcall *pfnSFileReadError)(void * pnBytesRead, uint32_t dwLastError, int32_t nRetryCount);
#endif

#ifndef D2_DEFINED_ARGLIST
#define D2_DEFINED_ARGLIST
struct ARGLIST {
    uint32_t dwFlags;
    uint32_t dwId; // 0xffffffff = no id
    char * szName; // switch name without the leading dash
    BOOL (__stdcall *pfnCallback)(struct CMDPARAMS *, char *);
};
#endif // D2_DEFINED_ARGLIST
#ifndef D2_DEFINED_BigBuffer
#define D2_DEFINED_BigBuffer
struct BigBuffer {
    uint32_t nCapacity; // m_alloc - allocated element count
    uint32_t nCount; // m_count - used element count
    uint32_t * pData; // m_data - element array
    uint32_t nGrowStep; // m_chunk - chunk granularity, capped at 256/sizeof(element); written by TSGrowableArray_*_CalcChunkSize
    uint32_t nStartWord;

    BigBuffer();
    ~BigBuffer();
};
#endif // D2_DEFINED_BigBuffer
#ifndef D2_DEFINED_StormLinkStrc
#define D2_DEFINED_StormLinkStrc
struct StormLinkStrc {
    struct StormLinkStrc * pPrevLink; // points at the previous node's link, or at the list head's own link
    intptr_t pNext; // pointer to the NEXT ITEM (not its link); end of list is ~(int)&headLink, i.e. negative
};
#endif // D2_DEFINED_StormLinkStrc
#ifndef D2_DEFINED_BREAKCMD
#define D2_DEFINED_BREAKCMD
D2_PACKED_BEGIN struct __attribute__((packed)) BREAKCMD {
    StormLinkStrc m_link;
    void * pData;
}; D2_PACKED_END
#endif // D2_DEFINED_BREAKCMD
#ifndef D2_DEFINED_CCritSect
#define D2_DEFINED_CCritSect
class CCritSect {
public:
    CRITICAL_SECTION m_critsect;
};
#endif // D2_DEFINED_CCritSect
#ifndef D2_DEFINED_CMDPARAMSVALUE
#define D2_DEFINED_CMDPARAMSVALUE
union CMDPARAMSVALUE {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    BOOL bValue; // boolean argument
    int32_t nSignedValue; // numeric argument, signed
    uint32_t dwUnsignedValue; // numeric argument, unsigned
    char * szStringValue; // string argument
};
#endif // D2_DEFINED_CMDPARAMSVALUE
#ifndef D2_DEFINED_CMDDEF
#define D2_DEFINED_CMDDEF
D2_PACKED_BEGIN struct __attribute__((packed)) CMDDEF {
    struct CMDDEF * pPrev; // list link; SCmdRegisterArgument writes *pNewNode and pNewNode[1] as the two link words
    struct CMDDEF * pNext; // walked by SCMD_ParseArgument off gpStormCmdListHeadSlash / gpStormCmdListHeadBackslash
    uint32_t nArgTypeFlags; // &0x30000 selects bool (0) / int (0x10000) / string (0x20000)
    int nCmdGroupId; // command/group id used to match sibling records
    char szName[16]; // switch name, at most 15 chars. SCmdRegisterArgument: SStrCopy of 0x10; PerformConversion passes its address as CMDPARAMS.szName
    uint32_t nTextLen; // SCmdRegisterArgument: nTextLen = SStrLen(szText); stored as pPrevLink[8] on the fresh 64-byte node
    uint32_t dwSetValue; // value a boolean switch sets. SCmdRegisterArgument stores dwSetValue here (pPrevLink[9])
    uint32_t dwSetMask; // mask a boolean switch applies. SCmdRegisterArgument stores dwSetMask here (pPrevLink[10])
    void * pVariable; // caller's variable the parsed value is written to. SCmdRegisterArgument stores pVariable here (pPrevLink[0xb])
    uint32_t dwVariableBytes; // size of pVariable in bytes; a boolean switch requires 4. SCmdRegisterArgument stores dwVariableBytes here (pPrevLink[0xc])
    BOOL (__stdcall *pfnCallback)(struct CMDPARAMS *, char *); // SCMDCALLBACK called with a CMDPARAMS view; returning 0 aborts parsing. SCmdRegisterArgument stores pfnCallback here; called
    int bSupplied; // set to 1 once the argument has been supplied
    CMDPARAMSVALUE uValue; // current value: dwSetValue default for a boolean, the number, or an SMemAlloc'd string (SCMD.CPP line 0x121)
}; D2_PACKED_END
#endif // D2_DEFINED_CMDDEF
#ifndef D2_DEFINED_ct_data
#define D2_DEFINED_ct_data
struct ct_data {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint16_t fc; // freq (tree building) / code (bit string)
    uint16_t dl; // dad (tree building) / len (bit length)
};
#endif // D2_DEFINED_ct_data
#ifndef D2_DEFINED_D2ArchiveStrc
#define D2_DEFINED_D2ArchiveStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ArchiveStrc {
    struct D2ArchiveStrc * pPrevLink;
    struct D2ArchiveStrc * pNext;
    char szArchivePath[260];
    HANDLE hFile;
    int nArchiveType;
    int nFlags;
    int nArchivePriority; // SFileOpenArchive's priority; the archive list is kept sorted on it, highest first
    struct D2MPQFileStrc * pLastReadFile; // MPQ file whose aligned run is cached in pSectorBuffer: set by InternalReadAlignedSector, cleared by FreeFileRecord
    uint32_t nLastReadOffset; // Sector-aligned byte offset of the cached run (stored, compared)
    uint32_t nSectorSize;
    void * pSectorBuffer;
    uint32_t nLastReadResult; // InternalReadAligned result for the cached run (stored); returned on a cache hit
    uint32_t nArchiveOffset;
    uint32_t nArchiveFileSize;
    struct D2MPQHeaderStrc * pMpqHeader; // MPQ header, SMemAlloc'd copy
    struct D2MPQBlockEntryStrc * pBlockTable; // block table, dwBlockTableSize entries of 0x2c bytes
    struct D2MPQHashEntryStrc * pHashTable; // hash table, dwHashTableSize entries of 16 bytes
    uint32_t nFilePos; // end of the last checked read (ReadFileChecked position out-parameter)
    int nRefCount;
    struct D2MPQFileStrc * bDontCloseHandle;
    struct D2ArchiveStrc * pBaseArchive;
    char szInternalPrefix[260];
    int nPriority;
}; D2_PACKED_END
#endif // D2_DEFINED_D2ArchiveStrc
#ifndef D2_DEFINED_D2CompressHuffNodeStrc
#define D2_DEFINED_D2CompressHuffNodeStrc
struct D2CompressHuffNodeStrc {
    struct D2CompressHuffNodeStrc * pNext; // next sibling in sorted list (or 0)
    struct D2CompressHuffNodeStrc * nPrevOffset; // encoded back-link: if negative, ~value is absolute ptr; else relative offset from pNext to prev->pNext
    int nSymbol; // symbol value (0..0x101)
    uint32_t nWeight; // Huffman frequency/weight
    struct D2CompressHuffNodeStrc * pParent; // parent node in Huffman tree
    struct D2CompressHuffNodeStrc * pSibling; // sibling node in Huffman tree
};
#endif // D2_DEFINED_D2CompressHuffNodeStrc
#ifndef D2_DEFINED_StormLinkedListStrc
#define D2_DEFINED_StormLinkedListStrc
struct StormLinkedListStrc {
    int32_t nLinkOffset; // byte offset from an item pointer to its StormLinkStrc
    StormLinkStrc head; // sentinel link; empty list = {&head, ~(int)&head}
};
#endif // D2_DEFINED_StormLinkedListStrc
#ifndef D2_DEFINED_D2CompressEncoderStrc
#define D2_DEFINED_D2CompressEncoderStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2CompressEncoderStrc {
    uint32_t nReserved00; // field at +0
    uint32_t nRootWeight; // set to 1 after init (root weight or ready flag)
    D2CompressHuffNodeStrc aNodePool[515]; // Huffman node pool: 515*24=12360 bytes
    StormLinkedListStrc sFreeList; // nodes free for reuse; CompressInitEncoderContext moves every node of sSortedList here, then takes from here before the pool
    StormLinkedListStrc sSortedList; // Huffman nodes in weight order, lowest first (STORMLIST_GetHead)
    int nNodeCount; // nodes allocated from pool so far
    struct D2CompressHuffNodeStrc * apSymbolNodes[258]; // symbol-to-node lookup table (0x102 entries)
}; D2_PACKED_END
#endif // D2_DEFINED_D2CompressEncoderStrc
#ifndef D2_DEFINED_D2FogHeapBlockLinkUnion
#define D2_DEFINED_D2FogHeapBlockLinkUnion
union D2FogHeapBlockLinkUnion {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint32_t dwHeapSignature;
    struct { uint16_t wHeapAddr; uint16_t wSignature; } tSignatureWords; // dwHeapSignature as AllocateHeap builds it: two word stores, then one dword read
    D2SMemLink pNextFree;
};
#endif // D2_DEFINED_D2FogHeapBlockLinkUnion
#ifndef D2_DEFINED_D2FogHeapBlockHdrStrc
#define D2_DEFINED_D2FogHeapBlockHdrStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2FogHeapBlockHdrStrc {
    uint16_t wBlockSize; // total block size in bytes (includes header)
    uint8_t byPadding; // extra padding bytes between header and user data
    uint8_t byFlags; // flags: bit0=debug-tail,bit1=free,bit2=large(VirtualAlloc),bit4=prev-free-adjacent,bit6=temp,bit7=leak-protected
    D2FogHeapBlockLinkUnion uLink; // lo16=upper16(heap ptr),hi16=0x6f6d magic
}; D2_PACKED_END
#endif // D2_DEFINED_D2FogHeapBlockHdrStrc
#ifndef D2_DEFINED_D2MPQBlockEntryStrc
#define D2_DEFINED_D2MPQBlockEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2MPQBlockEntryStrc {
    uint32_t dwFilePos; // offset of the file data in the archive
    uint32_t dwCompressedSize;
    uint32_t dwFileSize;
    uint32_t dwFlags; // 0xff00 compressed/imploded mask, 0x10000 encrypted
    FILETIME ftFileTime; // (attributes) bit 2
    uint32_t dwCRC32; // (attributes) bit 1
    uint8_t abMD5[16]; // (attributes) bit 4
}; D2_PACKED_END
#endif // D2_DEFINED_D2MPQBlockEntryStrc
#ifndef D2_DEFINED_D2MPQFileStrc
#define D2_DEFINED_D2MPQFileStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2MPQFileStrc {
    struct D2MPQFileStrc * pPrevLink;
    struct D2MPQFileStrc * pNext;
    char szFileName[260];
    char * szFilePath;
    HANDLE hFile;
    struct D2ArchiveStrc * pArchive;
    struct D2MPQBlockEntryStrc * pBlockEntry; // This file's block-table entry
    uint32_t nDecryptKey;
    uint32_t nFilePos;
    uint32_t nLastFilePos;
    uint32_t nSectorCount;
    uint32_t * pSectorTable;
    BOOL bSectorsLoaded;
    BOOL bStreamActive;
    void * pReadBuffer;
    uint32_t nBytesRead;
    uint32_t nBufferSize;
    uint32_t nRefCount;
    uint32_t dwComputedCRC;
    BOOL bChecksumEnabled;
    uint32_t nChecksumState;
    uint32_t nExpectedFileSize;
}; D2_PACKED_END
#endif // D2_DEFINED_D2MPQFileStrc
#ifndef D2_DEFINED_D2MPQHashEntryStrc
#define D2_DEFINED_D2MPQHashEntryStrc
struct D2MPQHashEntryStrc {
    uint32_t dwHashA;
    uint32_t dwHashB;
    uint16_t wLocale;
    uint16_t wPlatform;
    uint32_t dwBlockIndex; // index into the block table; read by GetBlockTableEntry
};
#endif // D2_DEFINED_D2MPQHashEntryStrc
#ifndef D2_DEFINED_D2MPQHeaderStrc
#define D2_DEFINED_D2MPQHeaderStrc
struct D2MPQHeaderStrc {
    uint32_t dwMagic; // 'MPQ\x1a' (0x1a51504d), checked by OpenArchive
    uint32_t dwHeaderSize; // at least 0x20
    uint32_t dwArchiveSize;
    uint16_t wFormatVersion;
    uint16_t wSectorSizeShift; // sector size = 0x200 << (this & 0x1f)
    uint32_t dwHashTablePos;
    uint32_t dwBlockTablePos;
    uint32_t dwHashTableSize; // entries; also the hash mask base (size - 1)
    uint32_t dwBlockTableSize; // entries
};
#endif // D2_DEFINED_D2MPQHeaderStrc
#include "Source/Storm/Source/SBMPPcx.h"
#ifndef D2_DEFINED_D2SErrMessageSourceStrc
#define D2_DEFINED_D2SErrMessageSourceStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SErrMessageSourceStrc {
    uint16_t wModuleId;
    uint8_t field_0x2;
    uint8_t field_0x3;
    HMODULE hModule;
    struct D2SErrMessageSourceStrc * pNext;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SErrMessageSourceStrc
#ifndef D2_DEFINED_D2SevtHandlerNodeStrc
#define D2_DEFINED_D2SevtHandlerNodeStrc
struct D2SevtHandlerNodeStrc {
    uint32_t dwKey; // handler key matched against SEvtDispatch dwKey
    uint32_t nPriority; // registration counter; chain is walked in descending order
    void (__stdcall *pfnHandler)(void *); // callback invoked with SEvtDispatch pData
    struct D2SevtHandlerNodeStrc * pNext; // next node in the hash bucket chain
};
#endif // D2_DEFINED_D2SevtHandlerNodeStrc
#ifndef D2_DEFINED_D2SevtHandlerTableStrc
#define D2_DEFINED_D2SevtHandlerTableStrc
struct D2SevtHandlerTableStrc {
    struct D2SevtHandlerNodeStrc * * pBuckets; // bucket heads, nBucketCount entries
    uint32_t nBucketCount; // power of two; bucket = key & (nBucketCount - 1)
    uint32_t nHandlerCount; // decremented by SEvtUnregisterHandler
    struct D2SevtHandlerTableStrc * pPrevState; // table saved by SEvtPushState, restored by SEvtPopState
};
#endif // D2_DEFINED_D2SevtHandlerTableStrc
#ifndef D2_DEFINED_D2SevtTypeEntryStrc
#define D2_DEFINED_D2SevtTypeEntryStrc
struct D2SevtTypeEntryStrc {
    uint32_t dwType;
    uintptr_t dwSubType;
    uint32_t dwSequence;
    struct D2SevtHandlerTableStrc * pHandlerTable;
    struct D2SevtTypeEntryStrc * pNext;
};
#endif // D2_DEFINED_D2SevtTypeEntryStrc
#ifndef D2_DEFINED_D2Sha1ContextStrc
#define D2_DEFINED_D2Sha1ContextStrc
struct D2Sha1ContextStrc {
    uint64_t qwBitCount; // message length in bits; Sha1Append adds to it with add/adc
    uint32_t aState[5]; // H0..H4; Sha1Init stores 0x67452301..0xc3d2e1f0
    uint8_t aBuffer[64]; // partial 64-byte block, filled by Sha1Append
    uint32_t dwUnknown5C;
};
#endif // D2_DEFINED_D2Sha1ContextStrc
#ifndef D2_DEFINED_D2SLogStrc
#define D2_DEFINED_D2SLogStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SLogStrc {
    uint32_t nHandle; // the HSLOG this entry belongs to (slot = nHandle & 3)
    struct D2SLogStrc * pNext; // next log in the slot's list
    HANDLE hFile; // WriteFile/FlushFileBuffers target (FlushLog); 0xffffffff until opened
    uint32_t nUsed; // bytes in acBuffer; flushed at >= 0xc000
    uint32_t nLineStart; // start of the current entry (OutputDebugString from here when gbCompressionDebugOutput)
    int32_t nIndent; // spaces written by OutputIndent (capped at 0x80)
    BOOL bTimestamps; // OutputTime writes the time prefix only when set
    char acBuffer[65536];
}; D2_PACKED_END
#endif // D2_DEFINED_D2SLogStrc
#ifndef D2_DEFINED_D2SMemTablesStrc
#define D2_DEFINED_D2SMemTablesStrc
struct D2SMemTablesStrc {
    uint32_t aLowestSetBitIndex[256]; // size class per 16-byte request granule (SMemSizeClassBucketLookup)
    uint8_t aUppercaseTable[256]; // case-fold table SMemStringToUppercase indexes with a SIGNED char: bytes 0x80-0xff read the last 128 bytes of aSizeClassTable
};
#endif // D2_DEFINED_D2SMemTablesStrc
#ifndef D2_DEFINED_D2Srp
#define D2_DEFINED_D2Srp
struct D2Srp {
    int bInitialized; // 1 once N/g set
    struct BigData * pGenerator; // SRP generator g bignum (47; built from SetParameters p1/p2, PowMod base)
    struct BigData * pModulusN; // SRP modulus N bignum (32 bytes; PowMod/MulMod modulus, B reduced by it)
    uint8_t aRandomPoolA[20]; // SHA1 random pool seed/A
    uint8_t aRandomPoolB[20]; // SHA1 random pool counter/B
    uint8_t aOutputBuffer[20]; // SHA1 output block for session-key bytes
    uint32_t nBytesAvailable; // bytes left in output buffer
};
#endif // D2_DEFINED_D2Srp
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
#ifndef D2_DEFINED_D2StormAudioStreamRec
#define D2_DEFINED_D2StormAudioStreamRec
struct D2StormAudioStreamRec {
    struct D2StormAudioStreamRec * pPrevLink;
    struct D2StormAudioStreamRec * pNext;
    struct D2MPQFileStrc * pMpqFile; // source MPQ file record (compared as HSFILE)
    uint32_t nWritePos; // write cursor into the circular DirectSound buffer; passed to IDirectSoundBuffer::Lock, advanced by bytes written and wrapped by nBufferSize
    uint32_t dwAvgBytesPerSec; // WAVEFORMATEX.nAvgBytesPerSec parsed from the 'fmt ' chunk in SFileDdaBeginEx
    uint32_t nNoCleanupFlag; // nFlags>>0x12 & 1
    int nStreamType;
    uint32_t nBytesPastEnd;
    uint32_t nDataChunkOffset;
    uint32_t nDataChunkSize;
    uint32_t nInitialPos;
    uint32_t nCurrentPos;
    uint32_t nBytePos;
    int lVolume; // DSB SetVolume/GetVolume; 0x7fffffff = leave unchanged
    int lPan; // DSB SetPan/GetPan; 0x7fffffff = leave unchanged
    struct IDirectSoundBuffer * pStream; // IDirectSoundBuffer created by IDirectSound::CreateSoundBuffer
    uint32_t nBufferSize;
    uint32_t bAllocatedStream;
    uint8_t bIs16Bit;
    uint8_t field_0x49[3];
    uint32_t nRefCount; // SFileDdaBeginEx sets 1
};
#endif // D2_DEFINED_D2StormAudioStreamRec
#ifndef D2_DEFINED_tree_desc
#define D2_DEFINED_tree_desc
struct tree_desc {
    ct_data * dyn_tree; // the dynamic tree
    int32_t max_code; // largest code with non zero frequency
    static_tree_desc * stat_desc; // the corresponding static tree
};
#endif // D2_DEFINED_tree_desc
#ifndef D2_DEFINED_deflate_state
#define D2_DEFINED_deflate_state
D2_PACKED_BEGIN struct __attribute__((packed)) deflate_state {
    z_stream * strm; // pointer back to this zlib stream
    int32_t status; // deflate state machine status
    uint8_t * pending_buf; // output still pending
    uint32_t pending_buf_size; // size of pending_buf
    uint8_t * pending_out; // next pending byte to output to strm->next_out
    uint32_t pending; // nb of bytes in the pending buffer
    int32_t wrap; // bit 0 true for zlib, bit 1 true for gzip
    gz_header * gzhead; // gzip header information to write
    int32_t gzindex; // where in extra, name, or comment
    uint8_t method; // STORED (0) or DEFLATED (8)
    uint8_t _pad_25[3]; // padding for method field
    int32_t last_flush; // value of flush param for previous deflate call
    uint32_t w_size; // LZ77 window size (32K by default)
    uint32_t w_bits; // log2(w_size) (8..15)
    uint32_t w_mask; // w_size - 1
    uint8_t * window; // sliding window buffer
    uint32_t window_size; // actual size of window: 2*w_size
    uint16_t * prev; // link to older string with same hash index
    uint16_t * head; // heads of the hash chains or NIL
    uint32_t ins_h; // hash index of string to be inserted
    uint32_t hash_size; // number of elements in hash table
    uint32_t hash_bits; // log2(hash_size)
    uint32_t hash_mask; // hash_size - 1
    uint32_t hash_shift; // number of bits by which ins_h must be shifted at each input step
    int32_t block_start; // window position at beginning of current output block
    uint32_t match_length; // length of best match
    uint32_t prev_match; // previous match
    int32_t match_available; // set if previous match exists
    uint32_t strstart; // start of string to insert
    uint32_t match_start; // start of matching string
    uint32_t lookahead; // number of valid bytes ahead in window
    uint32_t prev_length; // length of best match at previous step; MIN_MATCH-1 when no previous match
    uint32_t max_chain_length; // maximum hash chain length for deflate
    uint32_t max_lazy_match; // attempt to find a better match when current match is < this value
    int32_t level; // compression level (1..9)
    int32_t strategy; // compression strategy
    uint32_t good_match; // use a lazy match when best match is <= this
    int32_t nice_match; // stop searching when current match exceeds this
    ct_data dyn_ltree[573]; // literal and length tree
    ct_data dyn_dtree[61]; // distance tree
    ct_data bl_tree[39]; // Huffman tree for bit lengths
    tree_desc l_desc; // desc. for literal tree
    tree_desc d_desc; // desc. for distance tree
    tree_desc bl_desc; // desc. for bit length tree
    uint16_t bl_count[16]; // number of codes at each bit length for an optimal tree
    int32_t heap[573]; // heap used to build the Huffman trees
    int32_t heap_len; // number of elements in the heap
    int32_t heap_max; // element of largest frequency
    uint8_t depth[573]; // depth of each subtree used as tie breaker for trees of equal frequency
    uint8_t field_0x1695;
    uint8_t field_0x1696;
    uint8_t field_0x1697;
    uint8_t * l_buf; // buffer for literals or lengths
    uint32_t lit_bufsize; // Size of match buffer for literals/lengths; there are 4 reasons for limiting lit_bufsize to 64K
    uint32_t last_lit; // running index in l_buf
    uint16_t * d_buf; // buffer for distances, parallel to l_buf
    uint32_t opt_len; // bit length of current block with optimal trees
    uint32_t static_len; // bit length of current block with static trees
    uint32_t matches; // number of string matches in current block
    uint32_t insert; // bytes at end of window left to insert
    uint16_t bi_buf; // output buffer; bits are inserted starting at the bottom
    uint8_t field_0x16ba;
    uint8_t field_0x16bb;
    int32_t bi_valid; // number of valid bits in bi_buf
    uint32_t high_water; // high water mark offset in window for initialized bytes
}; D2_PACKED_END
#endif // D2_DEFINED_deflate_state
#ifndef D2_DEFINED_gz_header
#define D2_DEFINED_gz_header
struct gz_header {
    int text;
    uint32_t time;
    int xflags;
    int os;
    uint8_t * extra;
    uint32_t extra_len;
    uint32_t extra_max;
    uint8_t * name;
    uint32_t name_max;
    uint8_t * comment;
    uint32_t comm_max;
    int hcrc;
    int done;
};
#endif // D2_DEFINED_gz_header
#ifndef D2_DEFINED_HANDLER
#define D2_DEFINED_HANDLER
D2_PACKED_BEGIN struct __attribute__((packed)) HANDLER {
    StormLinkStrc m_link;
    BOOL (__stdcall *pfnHandler)(uint32_t, char *, void *, int32_t, char *);
}; D2_PACKED_END
#endif // D2_DEFINED_HANDLER
#ifndef D2_DEFINED_IDirectSoundBuffer
#define D2_DEFINED_IDirectSoundBuffer
struct IDirectSoundBuffer {
    struct IDirectSoundBufferVtbl * lpVtbl;
};
#endif // D2_DEFINED_IDirectSoundBuffer
#ifndef D2_DEFINED_IDirectSoundBufferVtbl
#define D2_DEFINED_IDirectSoundBufferVtbl
struct IDirectSoundBufferVtbl {
    HRESULT (__stdcall *QueryInterface)(void *, GUID *, void * *);
    ULONG (__stdcall *AddRef)(void *);
    ULONG (__stdcall *Release)(void *);
    HRESULT (__stdcall *GetCaps)(void *, void *);
    HRESULT (__stdcall *GetCurrentPosition)(void *, DWORD *, DWORD *);
    void * GetFormat;
    HRESULT (__stdcall *GetVolume)(void *, LONG *);
    HRESULT (__stdcall *GetPan)(void *, LONG *);
    void * GetFrequency;
    HRESULT (__stdcall *GetStatus)(void *, DWORD *);
    void * Initialize;
    HRESULT (__stdcall *Lock)(void *, DWORD, DWORD, void * *, DWORD *, void * *, DWORD *, DWORD);
    HRESULT (__stdcall *Play)(void *, DWORD, DWORD, DWORD);
    HRESULT (__stdcall *SetCurrentPosition)(void *, DWORD);
    HRESULT (__stdcall *SetFormat)(void *, void *);
    HRESULT (__stdcall *SetVolume)(void *, LONG);
    HRESULT (__stdcall *SetPan)(void *, LONG);
    void * SetFrequency;
    HRESULT (__stdcall *Stop)(void *);
    HRESULT (__stdcall *Unlock)(void *, void *, DWORD, void *, DWORD);
    HRESULT (__stdcall *Restore)(void *);
};
#endif // D2_DEFINED_IDirectSoundBufferVtbl
#ifndef D2_DEFINED_inflate_code
#define D2_DEFINED_inflate_code
struct inflate_code {
    inflate_code() = default;
    inflate_code(uint32_t v) { *reinterpret_cast<uint32_t*>(this) = v; }
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }
    inflate_code(uint8_t byOp, uint8_t byBits, uint16_t wVal) : op(byOp), bits(byBits), val(wVal) {}

    uint8_t op; // operation, extra bits, table bits
    uint8_t bits; // bits in this part of the code
    uint16_t val; // offset in table or code value
};
#endif // D2_DEFINED_inflate_code
#ifndef D2_DEFINED_MessageStrc
#define D2_DEFINED_MessageStrc
D2_PACKED_BEGIN struct __attribute__((packed)) MessageStrc {
    uint8_t packetId;
    uint8_t messageType;
    uint8_t language;
    uint8_t entityType;
    int id;
    uint8_t messageColor;
    uint8_t nameColor;
    char name[16];
    char message[256];
}; D2_PACKED_END
#endif // D2_DEFINED_MessageStrc
#ifndef D2_DEFINED_SCompCodecEntryStrc
#define D2_DEFINED_SCompCodecEntryStrc
struct SCompCodecEntryStrc {
    uint32_t dwMethodMask;
    void (__fastcall *pfnCodec)(void *, uint32_t *, void *, uint32_t, void *);
};
#endif // D2_DEFINED_SCompCodecEntryStrc
#ifndef D2_DEFINED_SCompEncodeCodecEntryStrc
#define D2_DEFINED_SCompEncodeCodecEntryStrc
struct SCompEncodeCodecEntryStrc {
    uint32_t dwMethodMask;
    void (__fastcall *pfnCodec)(short *, uint32_t *, short *, uint32_t, void *, uint32_t);
};
#endif // D2_DEFINED_SCompEncodeCodecEntryStrc
#ifndef D2_DEFINED_SErrAppFatalContextStrc
#define D2_DEFINED_SErrAppFatalContextStrc
struct SErrAppFatalContextStrc {
    char * pszContext; // SErrPrepareAppFatal arg 1
    int32_t nTraceFlags; // SErrPrepareAppFatal arg 2
    DWORD dwThreadId; // GetCurrentThreadId of the preparer
};
#endif // D2_DEFINED_SErrAppFatalContextStrc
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
#ifndef D2_DEFINED_static_tree_desc
#define D2_DEFINED_static_tree_desc
struct static_tree_desc {
    ct_data * static_tree; // static tree or NULL
    int32_t * extra_bits; // extra bits for each code or NULL
    int32_t extra_base; // base index for extra_bits
    int32_t elems; // max number of elements in the tree
    int32_t max_length; // max bit length for the codes
};
#endif // D2_DEFINED_static_tree_desc
#ifndef D2_DEFINED_TCmpStruct
#define D2_DEFINED_TCmpStruct
struct TCmpStruct {
    uint32_t distance;
    uint32_t out_bytes;
    uint32_t out_bits;
    uint32_t dsize_bits;
    uint32_t dsize_mask;
    uint32_t ctype;
    uint32_t dsize_bytes;
    uint8_t dist_bits[64];
    uint8_t dist_codes[64];
    uint8_t nChBits[774];
    uint16_t nChCodes[774];
    uint16_t offs09AE;
    void * param;
    uint32_t (*read_buf)(void *, uint32_t *, void *);
    void (*write_buf)(void *, uint32_t *, void *);
    uint16_t offs09BC[516];
    uint32_t offs0DC4;
    uint16_t phash_to_index[2304];
    uint16_t phash_to_index_end;
    uint8_t out_buff[2050];
    uint8_t work_buff[8708];
    uint16_t phash_offs[8708];
};
#endif // D2_DEFINED_TCmpStruct
#ifndef D2_DEFINED_TDcmpStruct
#define D2_DEFINED_TDcmpStruct
struct TDcmpStruct {
    uint32_t offs0000;
    uint32_t ctype;
    uint32_t outputPos;
    uint32_t dsize_bits;
    uint32_t dsize_mask;
    uint32_t bit_buff;
    uint32_t extra_bits;
    uint32_t in_pos;
    uint32_t in_bytes;
    void * param;
    uint32_t (*read_buf)(void *, uint32_t *, void *);
    void (*write_buf)(void *, uint32_t *, void *);
    uint8_t out_buff[8708];
    uint8_t in_buff[2048];
    uint8_t DistPosCodes[256];
    uint8_t LengthCodes[256];
    uint8_t offs2C34[256];
    uint8_t offs2D34[256];
    uint8_t offs2E34[128];
    uint8_t offs2EB4[256];
    uint8_t ChBitsAsc[256];
    uint8_t DistBits[64];
    uint8_t LenBits[16];
    uint8_t ExLenBits[16];
    uint16_t LenBase[16];
};
#endif // D2_DEFINED_TDcmpStruct
#ifndef D2_DEFINED_z_stream
#define D2_DEFINED_z_stream
struct z_stream {
    uint8_t * next_in; // next input byte
    uint32_t avail_in; // number of bytes available at next_in
    uint32_t total_in; // total number of input bytes read so far
    uint8_t * next_out; // next output byte will go here
    uint32_t avail_out; // remaining free space at next_out
    uint32_t total_out; // total number of bytes output so far
    char * msg; // last error message, NULL if no error
    void * state; // internal state (deflate_state* or inflate_state*)
    void * (__fastcall *zalloc)(void *, uint32_t, uint32_t);
    void (__fastcall *zfree)(void *, void *);
    void * opaque; // private data object passed to zalloc and zfree
    int32_t data_type;
    uint32_t adler; // Adler-32 or CRC-32 value of the uncompressed data
    uint32_t reserved; // reserved for future use
};
#endif // D2_DEFINED_z_stream

// Functions
namespace Storm {
int __stdcall SMsgBreakHandlerChain(void * pUnderMouse);
} // namespace Storm
namespace Storm::_3rdparty::PKWARE::explode {
// PKWARE Data Compression Library explode(): callback-driven decompressor.
uint8_t explode(pfnPkwareRead pfnRead, pfnPkwareWrite pfnWrite, struct TDcmpStruct * pWorkBuf, void * pUserData);
} // namespace Storm::_3rdparty::PKWARE::explode
namespace Storm::_3rdparty::PKWARE::implode {
uint32_t implode(pfnPkwareRead pfnRead, pfnPkwareWrite pfnWrite, struct TCmpStruct * pWorkBuf, void * pUserData, uint32_t * pnType, uint32_t * pnDictSize);
} // namespace Storm::_3rdparty::PKWARE::implode
namespace Storm::_3rdparty::zlib::adler32 {
uint32_t __fastcall adler32(uint32_t adler, uint8_t * buf, uint32_t len);
} // namespace Storm::_3rdparty::zlib::adler32
namespace Storm::_3rdparty::zlib::crc32 {
uint32_t __fastcall crc32(uint32_t crc, uint8_t * buf, uint32_t len);
} // namespace Storm::_3rdparty::zlib::crc32
namespace Storm::_3rdparty::zlib::deflate {
#ifndef D2_ZLIB_DEFLATE_UNIT
uint32_t __fastcall read_buf(z_stream * strm, uint8_t * buf, uint32_t size);
#endif
uint32_t __fastcall deflate(z_stream * strm, int32_t flush);
} // namespace Storm::_3rdparty::zlib::deflate
namespace Storm::_3rdparty::zlib::inflate {
int32_t __fastcall inflate(z_stream * strm, int32_t flush);
} // namespace Storm::_3rdparty::zlib::inflate
namespace Storm::_3rdparty::zlib::uncompr {
int32_t __fastcall uncompress(uint8_t * dest, int * destLen, uint8_t * source, int sourceLen);
} // namespace Storm::_3rdparty::zlib::uncompr
namespace Storm::Source {
// Registers one command-line argument definition into Storm's command list.
BOOL __stdcall SCmdRegisterArgument(uint32_t dwFlags, uint32_t dwId, char * szText, void * pVariable, uint32_t dwVariableBytes, uint32_t dwSetValue, uint32_t dwSetMask, SCMDCALLBACK pfnCallback);
BOOL __stdcall SCmdRegisterArgList(struct ARGLIST * pArgList, uint32_t nCount);
int __stdcall SCmdProcess(char * szCommandLine, int bSkipFirstToken, pfnSCmdUnknownArgCallback pfnUnknownCallback, pfnSCmdErrorCallback pfnErrorCallback);
} // namespace Storm::Source
namespace Storm::Source::SBig {
int32_t __stdcall CompareBigBuffersForSha1(struct BigData * pBigA, struct BigData * pBigB);
void __stdcall SBigAdd(struct BigData * pResult, struct BigData * pBigA, struct BigData * pBigB);
void __stdcall SBigFromBinary(struct BigData * pDstBignum, void * pSrcBytes, uint32_t nByteCount);
void __stdcall SBigFromUnsigned(struct BigData * pDstBignum, uint32_t dwValue);
void __stdcall SBigNew(struct BigData * * ppBigData);
void __stdcall SBigShl(struct BigData * pnDst, struct BigData * pnSrc, uint32_t nShift);
void __stdcall SBigSub(struct BigData * pResult, struct BigData * pBigA, struct BigData * pBigB);
void __stdcall SBigToBinaryBuffer(struct BigData * pBigData, void * pDest, uint32_t nMaxBytes, uint32_t * pnSize);
void __stdcall SBigDel(struct BigData * pBigData);
void __stdcall SBigDiv(struct BigData * pResult, struct BigData * pBigA, struct BigData * pBigB);
void __stdcall SBigMod(struct BigData * pResult, struct BigData * pBigA, struct BigData * pBigB);
void __stdcall SBigMul(struct BigData * pResult, struct BigData * pBigA, struct BigData * pBigB);
void __stdcall SBigPowMod(struct BigData * pResult, struct BigData * pBase, struct BigData * pExponent, struct BigData * pModulus);
BOOL __stdcall SBigIsPrime(struct BigData * pBigNum);
} // namespace Storm::Source::SBig
namespace Storm::Source::SBMP {
BOOL __stdcall SBmpDecodeImage(int nFormat, void * pData, uint32_t nDataSize, void * pPalette, uint8_t * pbPixels, int nPixelBufSize, uint32_t * pnWidth, uint32_t * pnHeight, uint32_t * pnBpp);
} // namespace Storm::Source::SBMP
namespace Storm::Source::SComp {
void __fastcall CompressDestroyEncoderContext(struct D2CompressEncoderStrc * pEncoder);
} // namespace Storm::Source::SComp
namespace Storm::Source::SErr {
void __fastcall SErrSetBlizzardErrorFunction(pfnBlizzardError pfnFunc);
int __stdcall SErrRegisterMessageSource(uint16_t wModuleId, HMODULE dwModuleBase, uint32_t dwUnused);
// Stores dwErrCode into Storm's own dwLastErrorCode global and then forwards it to the Win32 SetLastError.
void __stdcall SErrSetLastError(DWORD dwErrCode);
uint32_t __stdcall SErrGetErrorStr(DWORD dwMessageId, LPSTR szText, DWORD nBufferSize);
} // namespace Storm::Source::SErr
namespace Storm::Source::SFile {
// Installs the process-wide IDirectSound device used by the Storm DDA (Direct Digital Audio) streaming
// service: rejects NULL with SetLastError(ERROR_INVALID_PARAMETER) and otherwise stores it in g_pDirectSound.
// Counterpart of SFileDdaDestroy, which clears the same global.
BOOL __stdcall SFileDdaInitialize(struct IDirectSound * lpDS);
int32_t __stdcall SFileEnableDirectAccess(BOOL D2Ini_bUseDirect);
// Enables seek-distance-ordered selection in the async request scheduler.
void __stdcall SFileEnableSeekOptimization(BOOL bEnable);
// Copies an open file's record name (+8) into the caller's buffer, bounded by size.
int __stdcall SFileGetFileName(struct D2MPQFileStrc * pFile, char * szText, int32_t nBufferSize);
DWORD __stdcall SFileGetFileSize(struct D2MPQFileStrc * pMPQFile, LPDWORD pdwFileSizeHigh);
void __stdcall SFileSetAsyncBudget(uint32_t nBudgetBytesPerSec);
int32_t __stdcall SFileSetBasePath(char * szText);
void __stdcall SFileSetDataChunkSize(uint32_t nChunkSize);
DWORD __stdcall SFileSetFilePointer(struct D2MPQFileStrc * pMPQFile, int32_t nDistanceToMove, int * pnDistanceToMoveHigh, DWORD dwMoveMethod);
BOOL __stdcall SFileSetIoErrorMode(int32_t nErrorMode, pfnSFileReadError pfnErrorHandler);
int32_t __stdcall SFileUnloadFile(void * pFile);
int __stdcall SFileAuthenticateArchive(struct D2ArchiveStrc * pArchive, uint32_t * pdwAuthResult);
BOOL __stdcall SFileDdaGetPos(struct D2MPQFileStrc * pFile, uint32_t * pdwCurrentPos, uint32_t * pdwEndPos);
int __stdcall SFileOpenFileEx(struct D2ArchiveStrc * pArchive, char * szFileName, uint32_t dwFlags, void * * phFile);
int __stdcall SFileCloseFile(struct D2MPQFileStrc * pMPQFile);
int32_t __stdcall SFileOpenFile(char * szFilename, struct D2MPQFileStrc * * ppFile);
int __stdcall SFileCloseArchive(struct D2ArchiveStrc * pArchive);
BOOL __stdcall SFileDdaDestroy();
// Cancels async request without returning status. Validates handle (sets ERROR_INVALID_PARAMETER if zero),
// then calls SFILE_CancelAsyncRequest(nAsyncHandle, 0). Called by Free to silently cancel pending I/O during
// cleanup.
void __stdcall CancelAsyncRequestNoReturn(void * nAsyncHandle);
BOOL __stdcall SFileDdaEnd(struct D2MPQFileStrc * hFile);
void __stdcall SetRequestPriorityByBuffer(void * pReadBuffer, int nPriority);
// Synchronous or async file read from Storm archive - handles large files with chunked I/O
int __stdcall SFileReadFileEx2(struct D2MPQFileStrc * pFileHandle, void * pOutputBuffer, uint32_t nBytesToRead, uint32_t * pBytesRead, LPOVERLAPPED lpOverlapped, int dwReadFlags, struct D2StormAsyncCompletionStrc * pCompletion);
int __stdcall SFileReadFile(struct D2MPQFileStrc * pMPQFile, void * pOutputBuffer, uint32_t nBytesToRead, uint32_t * pnSize, LPOVERLAPPED pAsyncReadCtx);
// Open wave file as audio stream from MPQ archive. Parses RIFF/WAVE headers, allocates audio buffer,
// initializes DirectSound stream with frequency/channels settings. Starts async IO thread. Returns 1 on
// success, 0 on failure.
BOOL __stdcall SFileDdaBeginEx(struct D2MPQFileStrc * hFile, uint32_t dwBufferBytes, uint32_t dwFlags, uint32_t dwInitialPos, int32_t lVolume, int32_t lPan, struct IDirectSoundBuffer * lpDSB);
uint32_t __stdcall SFileLoadFile(char * pArchive, void * * ppOutBuffer, DWORD * pdwOutSize, uint32_t nSize, LPOVERLAPPED nReadCtx);
uint32_t __stdcall SFileLoadFileEx(struct D2ArchiveStrc * pArchive, char * pFileHandle, void * * ppOutBuffer, DWORD * pdwOutSize, uint32_t nExtraPadBytes, uint32_t nSearchScope, LPOVERLAPPED nReadCtx);
int __stdcall SFileOpenArchive(char * szArchiveName, uint32_t nPriority, uint32_t nFlags, struct D2ArchiveStrc * * ppArchive);
} // namespace Storm::Source::SFile
namespace Storm::Source::SLog {
void __stdcall SLogClose(uint32_t nHandle);
BOOL __stdcall SLogCreate(LPCSTR szFileName, uint32_t dwUnused, int * pnHandleOut);
int32_t __stdcall SLogSetIndent(uint32_t nHandle, int32_t nDelta);
void SLogWrite(uint32_t nHandle, char * szFormat, ...);
} // namespace Storm::Source::SLog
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
} // namespace Storm::Source::SMem
namespace Storm::Source::SReg {
BOOL __stdcall SRegDeleteValue(char * pszSubKey, LPCSTR szValueName, DWORD byFlags);
int32_t __stdcall SRegLoadData(char * pszSubKey, char * szValueName, int32_t nFlags, LPBYTE pbData, DWORD dwBufSize, LPDWORD pdwDataLen);
BOOL __stdcall SRegLoadString(char * szSubKey, char * szValueName, int32_t nFlags, LPSTR szOutBuf, DWORD dwOutBufSize);
BOOL __stdcall SRegLoadValue(char * pTree, char * pKey, uint8_t byFlags, int32_t * pnOut);
BOOL __stdcall SRegSaveData(char * pszSubKey, LPCSTR szValueName, uint32_t nFlags, BYTE * pbData, DWORD dwDataLen);
BOOL __stdcall SRegSaveString(char * pszSubKey, LPCSTR szValueName, int32_t nFlags, char * pszValue);
BOOL __stdcall SRegSaveValue(char * szRegistry, LPCSTR szRegistryKey, int32_t nFlags, int32_t nValue);
} // namespace Storm::Source::SReg
namespace Storm::Source::SSignature {
void __fastcall Sha1Init(struct D2Sha1ContextStrc * pCtx);
// Storm SBig SHA-1 implementation - init, update, and finalize functions
void __thiscall Sha1Append(struct D2Sha1ContextStrc * pCtx, uint8_t * pData, uint32_t nLen);
// Storm SBig SHA-1 implementation - init, update, and finalize functions
void __thiscall Sha1Finalize(struct D2Sha1ContextStrc * pCtx, uint8_t * pDigest);
} // namespace Storm::Source::SSignature
namespace Storm::Source::SSTR {
char * __stdcall SStrChr(char * szText, char cTarget);
char * __stdcall SStrChrR(char * szText, char cTarget);
int32_t __stdcall SStrCmp(char * str_1, char * str_2, uint32_t nMaxCount);
int32_t __stdcall SStrCmpI(char * str_1, char * str_2, uint32_t nMaxCount);
uint32_t __stdcall SStrCopy(char * szBufferOutput, char * szBufferInput, int32_t nBufferOutputLength);
uint32_t __stdcall SStrLen(char * szText);
uint32_t __stdcall SStrPack(LPSTR szText, char * szSource, uint32_t nBufferLength);
uint32_t SStrPrintf(char * szOutput, uint32_t nSize, char * Format, ...);
uint32_t SStrVPrintf(char * szOutput, uint32_t nSize, char * szFormatString, va_list vaArgs);
void __stdcall SStrTokenize(char * * ppszCursor, char * szTokenOut, uint32_t nMaxLen, char * szDelimiters, uint32_t * pbWasQuoted);
uint32_t __stdcall SStrHash(char * pszText, uint8_t bCaseSensitive, uint32_t nSeed);
int __stdcall SStrHashHT(uint8_t * pszText);
void __stdcall SStrUpper(char * szText);
void __stdcall SStrLower(char * szText);
char * __stdcall SStrDup(char * szText);
int __stdcall SUniConvertUTF16to8(uint8_t * pbUTF8, int nOutMaxChars, uint16_t * pszUTF16Out, int nInBytes, int * pnCharsWritten, int * pnBytesRead);
int __stdcall Utf8ToUTF16(WCHAR * pszUTF16Out, int nOutMaxCodeUnits, uint8_t * pbUTF8In, int nInBytes, int * pnCodeUnitsWritten, int * pnBytesRead);
int __stdcall TransTblLatin1ToUnicode(uint16_t * dest, uint8_t * src, int count);
} // namespace Storm::Source::SSTR
namespace Storm::Source::SSystem {
BOOL __stdcall SetSystemOption(uint32_t nOptionId, uint32_t * pValue, int32_t nValueSize);
} // namespace Storm::Source::SSystem
#ifndef D2_DEFINED_FN_pfnSEvtHandler
#define D2_DEFINED_FN_pfnSEvtHandler
typedef void (__stdcall *pfnSEvtHandler)(void * pData);
#endif
namespace Storm::WindowHandle {
int __stdcall SMsgPopRegisterState(HWND hWnd);
uint32_t __stdcall SMsgPushRegisterState(HWND nSubId);
BOOL __stdcall SMsgDispatchMessage(HWND handle, UINT uMsg, WPARAM nWParam, LPARAM dwLParam, BOOL * pbHandled, LRESULT * plResult);
void __stdcall SMsgRegisterCommand(HWND hWnd, uint32_t dwContext, pfnSEvtHandler pCallback);
void __stdcall SMsgRegisterKeyDown(HWND hWnd, uint32_t dwContext, pfnSEvtHandler pCallback);
void __stdcall SMsgRegisterKeyUp(HWND hWnd, uint32_t dwContext, pfnSEvtHandler pCallback);
void __stdcall SMsgRegisterMessage(HWND hWnd, uint32_t dwContext, pfnSEvtHandler pCallback);
void __stdcall SMsgUnregisterCommand(HWND hWnd, uint32_t dwKey, pfnSEvtHandler pfnHandler);
void __stdcall SMsgUnregisterKeyDown(HWND hWnd, uint32_t dwKey, pfnSEvtHandler pfnHandler);
void __stdcall SMsgUnregisterKeyUp(HWND hWnd, uint32_t dwKey, pfnSEvtHandler pfnHandler);
void __stdcall SMsgUnregisterMessage(HWND hWnd, uint32_t dwKey, pfnSEvtHandler pfnHandler);
} // namespace Storm::WindowHandle

extern int extra_dbits[30];
extern uint16_t gnSFileSearchLocale;

namespace Storm::Source::SMem {
#ifndef D2_DEFINED_INLINE_OperatorDeleteShim
#define D2_DEFINED_INLINE_OperatorDeleteShim
// Global operator delete: frees p through Storm SMemFree with the delete source tag, and ignores null. Counterpart of OperatorNewShim.
// The CRT and std scalar deleting destructors call it, so it is the linked global operator delete.
__attribute__((noinline)) inline void OperatorDeleteShim(void * p) {
    if (!p) {
      return;
    }

    SMemFree(p, "delete", -1, 0);
}
#endif
} // namespace Storm::Source::SMem

// Storm's shared-exit macros. TRY { ... LEAVE; ... } FINALLY { ... } gives a function one shared
// exit: LEAVE jumps to the FINALLY block, which the TRY block also falls into when it does not
// return. The labels are function-scope, so a function has at most one TRY.
#define TRY goto trylabel; trylabel:
#define LEAVE goto finallylabel
#define FINALLY goto finallylabel; finallylabel:
