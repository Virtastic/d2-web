#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ArchiveStrc;
struct D2MPQFileStrc;
struct D2StormAsyncCompletionStrc;
struct D2StormAsyncOpStrc;
struct EHExceptionRecord;
struct EHRegistrationNode;
struct IDirectSound;
struct StormLinkedListStrc;
typedef int _EXCEPTION_DISPOSITION;
struct _CONTEXT;
#ifndef D2_DEFINED_FN_pfnCryptAcquireContextA
#define D2_DEFINED_FN_pfnCryptAcquireContextA
typedef BOOL (__stdcall *pfnCryptAcquireContextA)(ULONG_PTR * phProv, LPCSTR szContainer, LPCSTR szProvider, uint32_t dwProvType, uint32_t dwFlags);
#endif
#ifndef D2_DEFINED_FN_pfnCryptCreateHash
#define D2_DEFINED_FN_pfnCryptCreateHash
typedef BOOL (__stdcall *pfnCryptCreateHash)(ULONG_PTR hProv, uint32_t nAlgId, ULONG_PTR hKey, uint32_t dwFlags, ULONG_PTR * phHash);
#endif
#ifndef D2_DEFINED_FN_pfnCryptDestroyHash
#define D2_DEFINED_FN_pfnCryptDestroyHash
typedef BOOL (__stdcall *pfnCryptDestroyHash)(ULONG_PTR hHash);
#endif
#ifndef D2_DEFINED_FN_pfnCryptDestroyKey
#define D2_DEFINED_FN_pfnCryptDestroyKey
typedef BOOL (__stdcall *pfnCryptDestroyKey)(ULONG_PTR hKey);
#endif
#ifndef D2_DEFINED_FN_pfnCryptHashData
#define D2_DEFINED_FN_pfnCryptHashData
typedef BOOL (__stdcall *pfnCryptHashData)(ULONG_PTR hHash, void * pbData, uint32_t dwDataLen, uint32_t dwFlags);
#endif
#ifndef D2_DEFINED_FN_pfnCryptImportKey
#define D2_DEFINED_FN_pfnCryptImportKey
typedef BOOL (__stdcall *pfnCryptImportKey)(ULONG_PTR hProv, void * pbData, uint32_t dwDataLen, ULONG_PTR hPubKey, uint32_t dwFlags, ULONG_PTR * phKey);
#endif
#ifndef D2_DEFINED_FN_pfnCryptReleaseContext
#define D2_DEFINED_FN_pfnCryptReleaseContext
typedef BOOL (__stdcall *pfnCryptReleaseContext)(ULONG_PTR hProv, uint32_t dwFlags);
#endif
#ifndef D2_DEFINED_FN_pfnCryptSignHashA
#define D2_DEFINED_FN_pfnCryptSignHashA
typedef BOOL (__stdcall *pfnCryptSignHashA)(ULONG_PTR hHash, uint32_t dwKeySpec, LPCSTR szDescription, uint32_t dwFlags, void * pbSignature, uint32_t * pdwSigLen);
#endif
#ifndef D2_DEFINED_FN_pfnCryptVerifySignatureA
#define D2_DEFINED_FN_pfnCryptVerifySignatureA
typedef BOOL (__stdcall *pfnCryptVerifySignatureA)(ULONG_PTR hHash, void * pbSignature, uint32_t dwSigLen, ULONG_PTR hPubKey, LPCSTR szDescription, uint32_t dwFlags);
#endif
#ifndef D2_DEFINED_FN_pfnSFileOpenCallback
#define D2_DEFINED_FN_pfnSFileOpenCallback
typedef void (__stdcall *pfnSFileOpenCallback)(char * szFileName, void * pUserParam);
#endif
#ifndef D2_DEFINED_FN_pfnSFileReadError
#define D2_DEFINED_FN_pfnSFileReadError
typedef int (__stdcall *pfnSFileReadError)(void * pnBytesRead, uint32_t dwLastError, int32_t nRetryCount);
#endif

struct IDirectSoundBuffer;
struct IDirectSoundBufferVtbl;

struct D2FileChunkHeaderStrc {
    D2FileChunkHeaderStrc() = default;
    D2FileChunkHeaderStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2FileChunkHeaderStrc(int32_t nId, int32_t nSize) : nChunkId(nId), nChunkSize(nSize) {}

    int32_t nChunkId;
    int32_t nChunkSize; // SetFilePointer distance
};

struct D2LzwBufferStateStrc {
    uint8_t * pSrc;
    uint32_t nSrcPos;
    uint8_t * pDst;
    uint32_t nDstPos;
    uint32_t nSrcSize;
};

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
struct D2StormCryptApiStrc {
    pfnCryptAcquireContextA pfnAcquireContext;
    pfnCryptCreateHash pfnCreateHash;
    pfnCryptDestroyHash pfnDestroyHash;
    pfnCryptDestroyKey pfnDestroyKey;
    pfnCryptHashData pfnHashData;
    pfnCryptImportKey pfnImportKey;
    pfnCryptReleaseContext pfnReleaseContext;
    pfnCryptSignHashA pfnSignHash;
    pfnCryptVerifySignatureA pfnVerifySignature;
};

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
union SFILE_CheckAudioStreams_Slotmc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    void * pChunkBuffer;
    int32_t nRequestOrdinal;
};

union SFILE_s_OpenArchive_Slotm8 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    DWORD nBytesReadOut;
    int32_t * pnHashTableSize;
};

union SFILE_s_OpenArchive_Slotmc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    DWORD nBufferedBytes;
    char * pszArchivePath;
};

#ifndef D2_DEFINED_StormLinkStrc
#define D2_DEFINED_StormLinkStrc
struct StormLinkStrc {
    struct StormLinkStrc * pPrevLink; // points at the previous node's link, or at the list head's own link
    intptr_t pNext; // pointer to the NEXT ITEM (not its link); end of list is ~(int)&headLink, i.e. negative
};

#endif // D2_DEFINED_StormLinkStrc

// TSLink's constructor: a new link belongs to no list.
static inline void TSLink_Construct(StormLinkStrc* pLink) {
    pLink->pPrevLink = 0;
    pLink->pNext = 0;
}
D2_PACKED_BEGIN struct __attribute__((packed)) StormEventRecStrc {
    StormLinkStrc link;
    HANDLE hEvent;
}; D2_PACKED_END

namespace Storm::Source::SFile {

// Installs the process-wide IDirectSound device used by the Storm DDA (Direct Digital
// Audio) streaming service: rejects NULL with SetLastError(ERROR_INVALID_PARAMETER) and otherwise stores it
// in g_pDirectSound. Counterpart of SFileDdaDestroy, which clears the same global.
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
// Initializes a 4-element stream buffer structure by copying
// 4 sequential parameters into consecutive fields (dwFirst→field[0], dwSecond→field[1],
// dwThird→field[2], dwFourth→field[3]).
uint32_t * __thiscall SetStreamBuffer4(uint32_t * pdwValues, uint32_t dwFirst, uint32_t dwSecond, uint32_t dwThird, uint32_t dwFourth);
uint32_t * __thiscall CopyStreamBuffer4(uint32_t * pDest, uint32_t * pSrc);
int __fastcall CheckArchiveDontCloseHandle(intptr_t pArchive);
int __fastcall CheckArchiveHasBaseArchive(intptr_t pArchive);
uint32_t DecompressLzw_BufferRead(void * pDstBuf, uint32_t * pnBytesRequested, struct D2LzwBufferStateStrc * pReadState);
void DecompressLzw_BufferWrite(void * pSrc, uint32_t * pnBytes, struct D2LzwBufferStateStrc * pBufState);
int32_t __stdcall DecompressLzw(uint8_t * pDstData, uint8_t * pSrcData, int32_t nSrcSize);
void __thiscall ShiftSectorTable(struct D2MPQBlockEntryStrc * pSectorTable, uint32_t nSectorCount);
void __fastcall AddRefArchiveRecord(struct D2ArchiveStrc * pArchive);
void __stdcall BuildDefaultBasePath();
BOOL __stdcall CheckForCdRom(char * szText);
void __stdcall Initialize();
uint32_t __stdcall AuthenticateArchiveEx(struct D2ArchiveStrc * pArchive, uint32_t * pdwAuthResult, void * pModulusBytes, uint32_t nModulusLen, void * pExponentBytes, uint32_t nExponentLen);
uint32_t __stdcall SFileCalcFileCrc(LPCSTR szFileName);
void __stdcall SFileRegisterLoadNotifyProc(pfnSFileOpenCallback pfnCallback, void * pUserParam);
int __stdcall SetArchivePriority(struct D2ArchiveStrc * pArchive, int32_t bDecrement);
int __stdcall SFileGetArchiveInfo(struct D2ArchiveStrc * pArchive, int * pnArchiveType, uint32_t * pnIsPriority);
// Copies an open archive's name into the caller's buffer, bounded by nBufferSize.
int __stdcall SFileGetArchiveName(struct D2ArchiveStrc * pArchive, char * szOutBuffer, int32_t nBufferSize);
int32_t __stdcall SFileGetBasePath(char * szText, int32_t nMaxLength);
int32_t __stdcall SFileGetFileTime(struct D2MPQFileStrc * pArchive, void * pFileTime);
// Returns the open MPQ file's (attributes) CRC32 (block entry dwCRC32), not a locale.
int32_t __stdcall GetFileCrc(struct D2MPQFileStrc * hFile);
// Copies the open MPQ file's 16-byte (attributes) MD5 (block entry abMD5), not a platform.
int __stdcall GetFileMD5(struct D2MPQFileStrc * hFile, uint32_t * pMD5Out);
// Copies an open file's name into the caller's buffer, preferring the alternate name.
int __stdcall CopyFileRecordNameOrAlias(struct D2MPQFileStrc * pArchive, char * szOutName, int32_t nBufferOutputLength);
// Returns the stored (compressed) size of a file that lives in an archive, else 0; writes 0 to the high-dword out parameter.
int __stdcall SFileGetFileCompressedSize(struct D2MPQFileStrc * pArchive, void * pdwSizeHigh);
int __stdcall GetFileTimestamp(struct D2MPQFileStrc * pArchive, LPFILETIME pFileTime);
void __stdcall SFileSetLocale(uint16_t nLocale);
void __stdcall SFileSetPlatform(uint8_t byPlatform);
uintptr_t __thiscall CompareFileTime1(struct StormLinkStrc * pLink, intptr_t pLeft);
intptr_t __fastcall TSLinkNext(struct StormLinkStrc * pLink);
void __fastcall LinkedListUnlinkSelf(struct StormLinkStrc * pNode);
intptr_t __fastcall TSLinkNext2(struct StormLinkStrc * pLink);
uintptr_t __fastcall TSLinkRawNext(struct StormLinkStrc * pLink);
intptr_t __fastcall TSLinkNext3(struct StormLinkStrc * pLink);
void * __fastcall TSLinkNext4(struct StormLinkStrc * pLink);
uintptr_t __fastcall TSLinkRawNext2(struct StormLinkStrc * pLink);
intptr_t __fastcall TSLinkNext5(struct StormLinkStrc * pLink);
intptr_t __fastcall Unknown3(void * pHandle);
uintptr_t __thiscall CompareFileTime2(struct StormLinkStrc * pLink, intptr_t pLeft);
void __fastcall CloseAllOpenFiles1(struct D2ArchiveStrc * pArchive);
uintptr_t __thiscall CompareFileSize1(struct StormLinkStrc * pLink, intptr_t pLeft);
uintptr_t __thiscall CompareFileSize2(struct StormLinkStrc * pLink, intptr_t pLeft);
uintptr_t __thiscall CompareFileName(struct StormLinkStrc * pLink, intptr_t pLeft);
void __fastcall TSListInitTerminator(struct StormLinkedListStrc * pList);
void __fastcall TSListInitTerminator2(struct StormLinkedListStrc * pList);
intptr_t __fastcall TSListInitTerminator3(struct StormLinkedListStrc * pList);
intptr_t __fastcall TSListInitTerminator4(struct StormLinkedListStrc * pList);
void __fastcall TSListInitTerminator5(struct StormLinkedListStrc * pList);
int __fastcall Unknown4(int nValue);
int __fastcall Unknown5(intptr_t pValue);
uint32_t __stdcall InternalReadAligned(struct D2MPQFileStrc * pMPQFile, uint32_t nFileOffset, uint32_t * pDstBuf, uint32_t nReadLen);
void * __fastcall TSLinkNext6(struct StormLinkStrc * pLink);
uint32_t * __fastcall TSLinkConstruct(uint32_t * pData);
void * __fastcall TSLinkNext7(struct StormLinkStrc * pLink);
intptr_t __fastcall Unknown6(void * pHandle);
struct StormLinkStrc * __fastcall TSLinkConstruct2(struct StormLinkStrc * pLink);
void __fastcall LinkedListUnlinkSelf2(struct StormLinkStrc * pNode);
intptr_t __fastcall TSLinkNext8(struct StormLinkStrc * pLink);
uint32_t * __fastcall TSLinkConstruct3(uint32_t * pData);
void __fastcall LinkedListUnlinkSelf3(struct StormLinkStrc * pNode);
void __fastcall CloseAllOpenFiles1B(struct D2ArchiveStrc * pArchive);
struct StormLinkStrc * __fastcall TSLinkConstruct4(struct StormLinkStrc * pLink);
void __fastcall LinkedListUnlinkSelf4(struct StormLinkStrc * pNode);
struct StormLinkStrc * __fastcall TSLinkConstruct5(struct StormLinkStrc * pLink);
void * __fastcall TSLinkNext9(struct StormLinkStrc * pLink);
void __fastcall LinkedListUnlinkSelf5(struct StormLinkStrc * pNode);
int __thiscall AllocFileRecord1(int32_t pThis, int32_t pLink);
int __thiscall FreeFileRecord1(int32_t pThis, int32_t pLink);
void __thiscall LinkNode(int * * ppListContainer, int * * pNode, int32_t nInsertMode, int * * ppListHead);
uintptr_t __thiscall CompareFileRecord1(struct StormLinkedListStrc * pThis, struct StormLinkStrc * pLink);
void __fastcall TSListConstruct(struct StormLinkedListStrc * pListHead);
int __thiscall FreeFileRecord2(int32_t pThis, int32_t pLink);
void __thiscall InsertFileRecordIntoList2(struct StormLinkedListStrc * ppListContainer, int * * pNode, int32_t nInsertMode, int * * ppListHead);
int __thiscall FreeFileRecord3(int32_t pThis, int32_t pLink);
void __thiscall InsertFileRecordIntoList3(int * * ppListContainer, int * * pNode, int32_t nInsertMode, int * * ppListHead);
uintptr_t __thiscall CompareFileRecord2(struct StormLinkedListStrc * pThis, struct StormLinkStrc * pLink);
void __fastcall TSListConstruct2(struct StormLinkedListStrc * pListHead);
int __thiscall FreeFileRecord4(int32_t pThis, int32_t pLink);
void __thiscall InsertFileRecordIntoList4(int * * ppListContainer, int * * pNode, int32_t nInsertMode, int * * ppListHead);
uintptr_t __thiscall CompareFileRecord3(struct StormLinkedListStrc * pThis, struct StormLinkStrc * pLink);
void __fastcall LinkedListUnlinkSelf6(struct StormLinkStrc * pNode);
void __thiscall TSListUnlinkNode(struct StormLinkedListStrc * pThis, struct StormLinkStrc * pLink);
BOOL __stdcall SFileDdaGetVolume(struct D2MPQFileStrc * hFile, int32_t * plVolume, int32_t * plPan);
BOOL __stdcall SFileDdaSetVolume(struct D2MPQFileStrc * hFile, int32_t lVolume, int32_t lPan);
int __stdcall SFileFileExistsEx(struct D2ArchiveStrc * pArchive, char * szFileName, uint32_t dwSearchFlags);
void __fastcall CloseAllOpenFiles1C(struct D2ArchiveStrc * pArchive);
void __fastcall CloseAllOpenFiles1D(struct D2ArchiveStrc * pArchive);
struct StormLinkedListStrc * __fastcall TSListConstruct3(struct StormLinkedListStrc * pList);
int __fastcall TSListIsEmpty(struct StormLinkedListStrc * pList);
void __thiscall InsertFileRecordIntoList5(int * * ppListContainer, int * * pNode, int32_t nInsertMode, int * * ppListHead);
void __thiscall TSListUnlinkNode2(struct StormLinkedListStrc * pThis, struct StormLinkStrc * pLink);
int __fastcall TSListIsEmpty2(struct StormLinkedListStrc * pList);
intptr_t __thiscall TSListRawNext(struct StormLinkedListStrc * pThis, struct StormLinkStrc * pLink);
void __thiscall TSListUnlinkNode3(struct StormLinkedListStrc * pThis, struct StormLinkStrc * pLink);
void __thiscall TSListUnlinkNode4(struct StormLinkedListStrc * pThis, struct StormLinkStrc * pLink);
intptr_t __thiscall TSListRawNext2(struct StormLinkedListStrc * pThis, struct StormLinkStrc * pLink);
intptr_t __thiscall TSListRawNext3(struct StormLinkedListStrc * pThis, struct StormLinkStrc * pRecord);
void __thiscall TSListUnlinkNode5(struct StormLinkedListStrc * pThis, struct StormLinkStrc * pNode);
uint32_t * __fastcall TSLinkConstruct7(uint32_t * pData);
void __fastcall LinkedListUnlinkSelf7(struct StormLinkStrc * pNode);
void __fastcall CloseAllOpenFiles1E(struct D2ArchiveStrc * pArchive);
void __fastcall CloseAllOpenFiles1F(struct D2ArchiveStrc * pArchive);
void __fastcall CloseAllOpenFiles1G(struct D2ArchiveStrc * pArchive);
void __fastcall CloseAllOpenFiles1H(struct D2ArchiveStrc * pArchive);
void __fastcall CloseAllOpenFiles1I(struct D2ArchiveStrc * pArchive);
struct StormLinkStrc * __fastcall TSLinkConstruct8(struct StormLinkStrc * pLink);
void __fastcall FreeArchiveRecord(struct D2ArchiveStrc * pArchive);
struct D2ArchiveStrc * __thiscall FreeArchiveRecord1(struct D2ArchiveStrc * pArchive, uint8_t byFlags);
uint32_t __stdcall BuildDefaultOpenFlags();
void __stdcall CloseArchiveByName(char * szText);
void __fastcall CloseAllOpenFiles1J(struct D2ArchiveStrc * pArchive);
void __fastcall CloseStream1(struct StormLinkedListStrc * pListHead);
void __fastcall CloseStream2(struct StormLinkedListStrc * pListHead);
void __fastcall CloseStream3(struct StormLinkedListStrc * pListHead);
void __fastcall CloseStream4(struct StormLinkedListStrc * pListHead);
struct StormLinkedListStrc * __fastcall TSListConstruct7(struct StormLinkedListStrc * pList);
void __fastcall CloseStream5(struct StormLinkedListStrc * pListHead);
struct StormLinkStrc * __fastcall TSLinkConstruct9(struct StormLinkStrc * pLink);
uint32_t * __fastcall TSLinkConstruct10(uint32_t * pData);
uint32_t * __fastcall TSLinkConstruct11(uint32_t * pData);
void __fastcall LinkedListUnlinkSelf8(struct StormLinkStrc * pNode);
struct StormLinkStrc * __fastcall TSLinkConstruct12(struct StormLinkStrc * pLink);
struct D2MPQFileStrc * __fastcall InitFileRecord(struct D2MPQFileStrc * pFile);
void __fastcall DestroyFileRecord(struct D2MPQFileStrc * pMPQFile);
struct D2MPQFileStrc * * __thiscall AllocFileRecord1B(int * * ppArchive, int32_t nInsertMode, int32_t nExtraSize, uint32_t nFlags);
struct D2MPQFileStrc * __thiscall AllocFileRecord(int * * ppArchive, int32_t nInsertMode, int32_t nExtraSize, uint32_t nFlags);
struct D2MPQFileStrc * * __thiscall AllocFileRecord2(int * * ppArchive, int32_t nInsertMode, int32_t nExtraSize, uint32_t nFlags);
struct StormLinkStrc * __fastcall TSLinkConstruct13(struct StormLinkStrc * pLink);
struct D2ArchiveStrc * __thiscall FreeArchiveRecord2(struct D2ArchiveStrc * pArchive, uint8_t byFlags);
struct StormLinkStrc * __fastcall TSLinkConstruct14(struct StormLinkStrc * pLink);
void __fastcall FreeFileRecord(struct D2MPQFileStrc * pMPQFile);
int __stdcall EnumFilesInternal(struct D2ArchiveStrc * pArchive, char * szText, int nPriority, int nUnused, struct D2ArchiveStrc * * ppArchive);
struct D2MPQFileStrc * * __thiscall AllocFileRecord3(int * * ppArchive, int32_t nInsertMode, int32_t nExtraSize, uint32_t nFlags);
struct StormEventRecStrc * __thiscall RemoveAsyncRequestFromQueue(void * pListContext, struct StormEventRecStrc * pNode);
struct D2MPQFileStrc * * __thiscall AllocFileRecord4(int * * ppArchive, int32_t nInsertMode, int32_t nExtraSize, uint32_t nFlags);
// CD-thread pass that issues refill requests for playing audio streams from their buffer position.
void __stdcall CheckAudioStreams();
int __stdcall CancelRequest(void * hFileHandle, struct D2MPQFileStrc * pMPQFile);
void __stdcall CheckRequests(struct D2ArchiveStrc * nFileHandle, uint32_t nCurrentFilePos, struct D2StormAsyncOpStrc * * ppReadyRequest, struct D2StormAsyncOpStrc * * ppTimeoutRequest, int32_t * ppMinTimeout);
DWORD __stdcall CdThreadProc(void * lpThreadParam);
void __stdcall CreateCdThread();
// Cancels async request and returns status. Validates handle (returns 0 + ERROR_INVALID_PARAMETER if zero),
// then calls SFILE_CancelAsyncRequest(nRequestHandle, 0) and returns its result (1=success, 0=failure).
int __stdcall CancelAsyncRequestWithStatus(void * nRequestHandle);
uint32_t __stdcall SFileLoadFileEx2(struct D2ArchiveStrc * pArchive, char * pFileHandle, void * * ppOutBuffer, DWORD * pdwOutSize, uint32_t nExtraPadBytes, uint32_t nSearchScope, LPOVERLAPPED nReadCtx, int nReadFlags);
// Load MPQ attributes from (attributes) file in archive
int __fastcall OpenArchive(struct D2ArchiveStrc * ppArchive, uint32_t nFlags, int32_t bAllowEmpty, struct D2ArchiveStrc * * ppArchiveOut);
// Opens an MPQ that is stored as a file inside another archive.
int __stdcall SFileOpenFileAsArchive(struct D2ArchiveStrc * pParentArchive, char * szFileName, uint32_t nPriority, uint32_t nFlags, struct D2ArchiveStrc * * ppArchive);
// CRC-32 over a buffer, chained through a running value.
void __fastcall CrcBuffer(uint8_t * pbData, int32_t nLength, uint32_t * pdwCrc, uint8_t byFlags);
void StaticInitGMpqArchiveList();
void StaticInitGSFileAsyncReqQueue();
void StaticInitSFileCriticalSection();
void StaticInitGSFileOpenFileList();
void StaticInitGSFileAudioStreamList();
void StaticInitGSFileStreamRecordList();
void StaticInitLzwCriticalSection();
void StaticFiniSFileCriticalSection();
void StaticFiniLzwCriticalSection();
// Runs at exit: removes every element from the open MPQ archive list gMpqArchiveList, then unlinks the list head itself.
void StaticFiniGMpqArchiveList();
// Runs at exit: removes every element from the async file request queue gSFileAsyncReqQueue, then unlinks the list head itself.
void StaticFiniGSFileAsyncReqQueue();
// Runs at exit: removes every element from the open file list gSFileOpenFileList, then unlinks the list head itself.
void StaticFiniGSFileOpenFileList();
// Runs at exit: removes every element from the audio stream list gSFileAudioStreamList, then unlinks the list head itself.
void StaticFiniGSFileAudioStreamList();
// Runs at exit: removes every element from the stream record list gSFileStreamRecordList, then unlinks the list head itself.
void StaticFiniGSFileStreamRecordList();
// 20 internal functions (defined in .cpp)

} // namespace Storm::Source::SFile