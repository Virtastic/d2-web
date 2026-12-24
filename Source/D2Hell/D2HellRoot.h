#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Storm.h"

// Forward declarations
struct D2ArchiveStrc;
struct D2FogArchiveStrc;
struct D2MPQFileStrc;
struct D2PoolManagerStrc;
struct StormLinkedListStrc;
#ifndef D2_DEFINED_FN_fpRequiredUserAction
#define D2_DEFINED_FN_fpRequiredUserAction
typedef BOOL (*fpRequiredUserAction)();
#endif
#ifndef D2_DEFINED_FN_pfnFaultError
#define D2_DEFINED_FN_pfnFaultError
typedef void (__stdcall *pfnFaultError)(LPCSTR szFile, int nLine, LPCSTR szExpression);
#endif
#ifndef D2_DEFINED_FN_pfnStormErrorHandler
#define D2_DEFINED_FN_pfnStormErrorHandler
typedef BOOL (__stdcall *pfnStormErrorHandler)(DWORD dwErrorCode, char * szBuffer, DWORD dwBufferSize);
#endif

union D2FILE_GetSignerOrganization_Slotm24 {
    int nWideCharLen;
    LPWSTR wszOrgName;
};

union D2FILE_GetSignerOrganization_Slotm38 {
    LPWSTR pWideStr;
    DWORD nOrgNameChars;
};

struct D2WinTrustData {
    uint32_t cbStruct;
    void * pPolicyCallbackData;
    void * pSIPClientData;
    uint32_t dwUIChoice;
    uint32_t fdwRevocationChecks;
    uint32_t dwUnionChoice;
    void * pUnion;
    uint32_t dwStateAction;
    void * hWVTStateData;
    void * pwszURLReference;
    uint32_t dwProvFlags;
    uint32_t dwUIContext;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2WinTrustFileInfo {
    DWORD cbStruct;
    LPCWSTR pcwszFilePath;
    HANDLE hFile;
    GUID * pgKnownSubject;
}; D2_PACKED_END

struct StormFaultHandlerNode {
    void * pPrevLink; // TSLink prev (Storm list: may hold ~&link)
    struct StormFaultHandlerNode * pNext; // TSLink next; <=0 ends the walk next handler; the walk stops at a non-positive link (Storm list tag)
    BOOL (__stdcall *pfnHandler)(DWORD, char *, DWORD);
};

D2_PACKED_BEGIN struct __attribute__((packed)) StormFaultHandlerNodeStrc {
    StormLinkStrc link;
    BOOL (__stdcall *pfnHandler)(DWORD, char *, DWORD);
}; D2_PACKED_END

namespace D2Hell {

bool __fastcall D2FileCreateProcess(LPCSTR szText);
char __fastcall D2FileVerifyFileSignature(LPCSTR szText);
BOOL __fastcall CheckIfFileExists(struct D2PoolManagerStrc * pMemory, char * szFilename, struct D2MPQFileStrc * * ppFile, BOOL bDontLogError);
void __fastcall D2FileCloseFile(struct D2PoolManagerStrc * pMemory, struct D2MPQFileStrc * pFile);
DWORD __fastcall D2FileSeekFile(struct D2PoolManagerStrc * pMemory, struct D2MPQFileStrc * pFile, int32_t nDistanceToMove, int * pnNewPos, DWORD dwMoveMethod);
void __fastcall D2FileReadFile(struct D2PoolManagerStrc * pMemory, struct D2MPQFileStrc * pFile, void * pBuffer, uint32_t nBytesToRead);
void * __fastcall D2FileAllocAndLoadD2File(struct D2PoolManagerStrc * pMemory, char * szFilename, uint32_t * pSize, char * szFile, int32_t nLine);
struct D2FogArchiveStrc * __fastcall ArchiveLoadMPQ(char * szMpqFileName, int32_t nZero, ::fpRequiredUserAction nfpRequiredUserAction, int32_t nTimeTBC);
void __fastcall ArchiveFreeMpqFile(struct D2FogArchiveStrc * pFogArchive);
pfnFaultError __fastcall RegisterExitFunc(pfnFaultError pfnNewCallback);
int __fastcall FaultShowErrorMessageBox(LPCSTR szText);
void __fastcall FaultRegisterErrorHandler(pfnStormErrorHandler pfnHandler);
void FaultShowFormattedErrorWithArgs(uint32_t nErrorCode, ...);
LPVOID __fastcall D2MemVirtualAlloc(SIZE_T nSize);
void __fastcall D2MemVirtualFree(LPVOID pAddress);
void __fastcall D2MemCopyRows(char * pCharSelComp, uint8_t * pSrc, int32_t nDstStride, int32_t nSrcStride, int32_t nRows, uint32_t nBytesPerRow);
int32_t D2MemFindLowestSetBit(uint32_t dwMask);
uint32_t __fastcall CRC32Calc(uint8_t * pbData, int nLen);
int __fastcall StringLength(char * szText);
// Gets a file size from a Storm handle.
DWORD __fastcall D2FileGetFileSize(struct D2PoolManagerStrc * pMemory, struct D2MPQFileStrc * pFile, LPDWORD pFileSizeOut);
uint32_t __fastcall D2FileOpenAndReadFile(struct D2PoolManagerStrc * pMemory, char * szText, void * pBuffer, uint32_t nBufSize);
struct StormLinkStrc * __thiscall LinkedListGetNodePointer(struct StormLinkStrc * pLink, intptr_t nLinkOffset);
void __fastcall TSLinkTMessageSourceUnlink(struct StormLinkStrc * pLink);
struct StormLinkStrc * __thiscall LinkedListGetOffset(struct StormLinkedListStrc * pList, void * pItem);
void __thiscall LinkedListSetNodeValue(struct StormLinkedListStrc * pNode, int32_t dwValue);
void __thiscall LinkedListInsertNode(struct StormLinkedListStrc * pList, void * pNewItem, int32_t nInsertMode, void * pRefItem);
intptr_t __thiscall LinkedListGetNodeAt(int * pList, void * nOffset);
void __thiscall LinkedListRemoveNode(int * pList, struct StormFaultHandlerNodeStrc * pItem);
// It counts nothing.
intptr_t __thiscall LinkedListGetNodeLinkAtOffset(int * pList, void * nOffset);
void __fastcall TSListTMessageSourceUnlinkAll(struct StormLinkedListStrc * pList);
void __fastcall TSListTMessageSourceDestructor(struct StormLinkedListStrc * pList);
void * __thiscall LinkedListAllocAndInsertNode(struct StormLinkedListStrc * pList, int32_t nInsertMode, int32_t nExtraSize, uint32_t dwFlags);
FILE * __thiscall LinkedListDetachNode(FILE * pFile, uint8_t bFree);
void __fastcall TSListTMessageSourceDestructor2(struct StormLinkedListStrc * pList);
void __fastcall TSListTMessageSourceClear(struct StormLinkedListStrc * pListHead);
intptr_t __thiscall LinkedListFindNode(int * pList, void * pNode);
void AtexitCleanupFreeLinkedListAndCritSec();
void __fastcall FaultFindErrorString(uint32_t nErrorCode, char * szText, int32_t nMaxLen);
BOOL __fastcall D2MemCompareBytes(uint8_t * pBuf1, uint8_t * pBuf2, uint32_t nByteCount);
uint32_t __fastcall FogParseFieldValue(char * szText, char * * ppszCursor, int * pnOut);
char * __fastcall FogFindCharInString(char * szText, char cSearchChar);
void StaticInitGFaultHandlerList();
void StaticFiniGFaultHandlerList();
// 2 internal functions (defined in .cpp)

} // namespace D2Hell