#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

namespace Fog::_3rdparty::crashy { class Report; }
struct _EXCEPTION_POINTERS;
#ifndef D2_DEFINED_FN_CONTAINER_TypeInitialValue
#define D2_DEFINED_FN_CONTAINER_TypeInitialValue
typedef void (__fastcall *CONTAINER_TypeInitialValue)(void * pBuffer);
#endif

struct _PROCESS_INFORMATION {
    HANDLE hProcess;
    HANDLE hThread;
    DWORD dwProcessId;
    DWORD dwThreadId;
};

struct _STARTUPINFOW {
    DWORD cb;
    LPWSTR lpReserved;
    LPWSTR lpDesktop;
    LPWSTR lpTitle;
    DWORD dwX;
    DWORD dwY;
    DWORD dwXSize;
    DWORD dwYSize;
    DWORD dwXCountChars;
    DWORD dwYCountChars;
    DWORD dwFillAttribute;
    DWORD dwFlags;
    WORD wShowWindow;
    WORD cbReserved2;
    LPBYTE lpReserved2;
    HANDLE hStdInput;
    HANDLE hStdOutput;
    HANDLE hStdError;
};

struct _WIN32_FIND_DATAW {
    DWORD dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD nFileSizeHigh;
    DWORD nFileSizeLow;
    DWORD dwReserved0;
    DWORD dwReserved1;
    uint16_t cFileName[260];
    uint16_t cAlternateFileName[14];
};

union CRASH_DumpRegisters_Slotm6e0 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint32_t nFpuErrOffset;
    BYTE * pXmmLane2;
};

namespace Fog::File {

void __stdcall CONTAINER_InitializeBuffer(void * pBuffer, int32_t nTypeSize, int32_t nBufferSize, CONTAINER_TypeInitialValue fpInitValueCallback);
// 5 internal functions (defined in .cpp)

} // namespace Fog::File