#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2MPQFileStrc;
struct D2StormAsyncCompletionStrc;

#ifndef D2_DEFINED_D2SFileSignatureKeyStrc
#define D2_DEFINED_D2SFileSignatureKeyStrc
struct D2SFileSignatureKeyStrc {
    char * szKeyResourceName; // resource name of the public key blob passed to FindResourceA ("BLIZZARDKEY")
    uint32_t dwAuthResult; // value written to *pdwAuthResult when the signature verifies with this key (5)
};

#endif // D2_DEFINED_D2SFileSignatureKeyStrc
#ifndef D2_DEFINED_D2SystemInfoStrc
#define D2_DEFINED_D2SystemInfoStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SystemInfoStrc {
    int bInitialized; // set to 1 at the end of InitializeSystemInfo; GetGlobalPointer hands out the struct only when set
    float fOSVersion; // major + minor/100 from GetVersionExA
    uint32_t dwTotalPhysicalMemory; // MEMORYSTATUS.dwTotalPhys
    uint32_t dwLogicalMemorySize;
    _SYSTEM_INFO sWinSystemInfo; // GetSystemInfo result
}; D2_PACKED_END

#endif // D2_DEFINED_D2SystemInfoStrc
namespace Fog::Source::SFile {

void __fastcall InitFileSystem(BOOL bResult, BOOL bSeekOptimization);
int32_t __fastcall SFileOpenFileThunk(char * szFilename, struct D2MPQFileStrc * * ppFile);
void __fastcall ErrorManagerFCloseFile(struct D2MPQFileStrc * pMPQFile);
int __fastcall ErrorManagerFReadFile(struct D2MPQFileStrc * pFileHandle, void * pOutputBuffer, uint32_t nBytesToRead, uint32_t * pBytesRead, LPOVERLAPPED lpOverlapped, struct D2StormAsyncCompletionStrc * pCompletion, int dwReadFlags);
// Thunk to Storm's SFILE_GetFileSize.
DWORD __fastcall ErrorManagerFGetFileSize(struct D2MPQFileStrc * pFileHandle, LPDWORD pdwFileSize);
DWORD __fastcall SetFilePointerThunk(struct D2MPQFileStrc * pFileHandle, int32_t nOffset, int * pnOffsetHigh, uint32_t dwMoveMethod);
HANDLE __fastcall CreateFileAThunk(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
void __fastcall DeleteFileAThunk(LPCSTR szText);
BOOL __fastcall Win32CloseHandle(HANDLE hObject);
BOOL __fastcall ReadFileThunk(HANDLE hFile, LPVOID lpBuffer, DWORD nNumberOfBytesToRead, LPDWORD lpNumberOfBytesRead, LPOVERLAPPED lpOverlapped);
BOOL __fastcall WriteFileThunk(HANDLE hFile, LPCVOID lpBuffer, DWORD nNumberOfBytesToWrite, LPDWORD lpNumberOfBytesWritten, LPOVERLAPPED lpOverlapped);
DWORD __fastcall Win32SetFilePointer(HANDLE hFile, LONG lDistanceToMove, PLONG lpDistanceToMoveHigh, DWORD dwMoveMethod);
int __fastcall SafeCreateDirectoryTree(char * szPath);
int __fastcall GetExecutableDirectory(char * szText, DWORD nSize);
int __fastcall GetInstallPath(LPSTR lpFilename, DWORD nSize);
int __fastcall GetBlizzardAppDataPath(char * szOutPath, uint32_t nMaxLen);
BOOL __stdcall GetUseDirectCommand();
// FOG_GetInstallPath and FOG_AppendBackslash are its helpers.
BOOL FOG_GetInstallPath(char * szPath, size_t nSize);
BOOL FOG_AppendBackslash(char * szPath, size_t nSize);
int FOG_GetSavePath(char * szPath, size_t nSize);
#define GetAndCreateSavePath FOG_GetSavePath
struct D2SystemInfoStrc * __stdcall GetGlobalPointer();
void __fastcall FileToolsSetLogFilePathWithoutDateAndExtension2(char * szSuffix);
int __fastcall EnsurePathEndsWithBackslash(char * szText1, uint32_t nMaxLen);
uint32_t * __fastcall ClearFourDwords(uint32_t * pData);
char * __fastcall AddEightBytes(char * pPathStorage);
int __fastcall Add0x408(int nBase);
int __fastcall ReadDwordAt0x808(intptr_t pBase);
int32_t __thiscall CalcBufferOffset(int32_t pThis, int32_t nBufferOffset);
char * ErrorManagerSprintfToBuffer(char * szText1, char * szText2, ...);
char * ErrorManagerSnprintfTerminated(char * szText1, size_t nSize, char * szText2, ...);
int32_t __fastcall JulianDayNumber(int32_t nYear, int32_t nMonth, int32_t nDay);
void __fastcall GregorianCalendarFromJulian(int32_t nJulianDay, int * pYear, int * pMonth, int * pDay);
void __fastcall DeleteOldLogFiles(char * szLogPrefix);
void __stdcall LogFileStoreGameStartupInfo();
// 1 internal function (defined in .cpp)

} // namespace Fog::Source::SFile