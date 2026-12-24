// Public interface of D2Hell: the functions, globals and types the other modules use.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2FogArchiveStrc;
struct D2MPQFileStrc;
struct D2PoolManagerStrc;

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

// Functions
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
} // namespace D2Hell
