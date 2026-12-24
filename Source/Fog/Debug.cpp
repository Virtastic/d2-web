#include "Source/Fog/Debug.h"
#include "3rdparty/crashy/src/Utils.h"
#include "Source/Fog/Engine/Application.h"
#include "Source/Fog/Memory.h"
#include "Source/Fog/Src/ErrorManager.h"
#include "Source/Fog/Src/LogManager.h"
#include "Source/Fog/Src/String/FogString.h"
#include "Source/globals/globals.h"
#include "Source/D2Common/D2Common.h"
#include "3rdparty/crashy/crashy.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/Fog/Debug.data.h"
#include "Source/D2Headers/D2Arch.h"

// Hex address field of the crash-dump lines: 8 digits on x86, the full pointer on x64.

#ifndef min
#define min(a, b) (((a) < (b)) ? (a) : (b))
#endif
#ifndef max
#define max(a, b) (((a) > (b)) ? (a) : (b))
#endif

// DbgHelp's 64-bit address arguments. The original game passes each DWORD64 as two DWORDs, low then high; a 64-bit build
// passes the DWORD64 itself. 64-bit dbghelp exports only the *64 entry points, so the unsuffixed names
// resolve to those, with the AMD64 machine type.

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_AT
#define D2_NEW_AT(T, szFile, nLine) ((T*)D2_ALLOC_AT(sizeof(T), (szFile), (nLine)))
#endif

static _RTL_CRITICAL_SECTION gStackCrawlDbgHelpCritSect = {};
namespace Fog::Debug {
HMODULE pDbgHelpOrImageHlp = 0;
BOOL bBetterStackCrawls = 0;
} // namespace Fog::Debug
// The crash-dump request thread NDebugHelp::Initialize starts and NDebugHelp::Terminate joins.

namespace Fog::Debug {

int __stdcall UnloadStackCrawlDbgHelp() {
    bBetterStackCrawls = 0;
    if (pDbgHelpOrImageHlp) {
      FreeLibrary(pDbgHelpOrImageHlp);
      pDbgHelpOrImageHlp = (HMODULE)0x0;
    }

    DeleteCriticalSection(&gStackCrawlDbgHelpCritSect);
    return 1;
}

// Frees a D2FogModuleNodeStrc list; both callers pass the module list from LoadSymbolsForAllModules/EnumerateModulesPsapi.
void __fastcall FreeModuleList(D2FogModuleNodeStrc * pModuleList) {
    while (pModuleList) {
      D2FogModuleNodeStrc* pNextException;
      pNextException = pModuleList->pNext;
      D2_FREE_AT(pModuleList, ".\\Src\\Exceptions.cpp", 0x1f7);
      pModuleList = pNextException;
    }
}

// The module walk and the symbol load read the Windows module list; only the Windows crash
// path (below) calls them, and their static guard bytes would keep them in a POSIX link.

BOOL __fastcall FileToolsGetExecutableFolderPath(LPSTR lpFilename, DWORD nSize) {
    int32_t nScanIndex;
    *lpFilename = '\0';
    if (!GetModuleFileNameA((HMODULE)0x0, lpFilename, nSize)) {
      return 0;
    }

    for (nScanIndex = (int32_t)strlen(lpFilename) - 1; nScanIndex > 0; nScanIndex--) {
      char chCur = lpFilename[nScanIndex];
      if (chCur == '\\' || chCur == '/' || chCur == ':') {
        break;
      }
    }

    if (nScanIndex <= 0) {
      return 0;
    }
    if (lpFilename[nScanIndex] == ':') {
      nScanIndex++;
    }

    lpFilename[nScanIndex] = '\0';
    return 1;
}

} // namespace Fog::Debug
