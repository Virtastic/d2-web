#include "Source/Fog/Src/ErrorManager.h"
#include "Source/D2Lang/StrTable/strtable.h"
#include "3rdparty/crashy/src/Utils.h"
#include "3rdparty/crashy/include/crashy/crashy.h"
#include "Source/Fog/Debug.h"
#include "Source/Fog/File.h"
#include "Source/Fog/Memory.h"
#include "Source/Fog/SMem.h"
#include "Source/Fog/Source/SFile.h"
#include "Source/Fog/Src/AsyncData.h"
#include "Source/Fog/Src/LogManager.h"
#include "Source/Fog/Src/Safesock.h"
#include "Source/Storm/Storm.h"
#include "Source/Fog/Fog.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/Fog/Src/ErrorManager.data.h"
#include "Source/D2Headers/D2Arch.h"

// The halt report on stderr (Win32Posix/Shell.cpp).
extern "C" void D2CRASH_ReportHalt(int nLine, void * nAddress);

static char * gaErrorTypeNames[12] = {
    (char*)"No Error",
    (char*)"Unknown Error",
    (char*)"Out of Memory Error",
    (char*)"File Read Error",
    (char*)"File Write Error",
    (char*)"Assertion Failure",
    (char*)"Halt",
    (char*)"Warning",
    (char*)"Missing Dll",
    (char*)"Registry Error",
    (char*)"Deadlock",
    (char*)"\?\?\?"
};
static _RTL_CRITICAL_SECTION gtErrorManagerCritSect1 = {
    /* .DebugInfo = */ nullptr,
    /* .LockCount = */ 0x0,
    /* .RecursionCount = */ 0x0,
    /* .OwningThread = */ nullptr,
    /* .LockSemaphore = */ nullptr,
    /* .SpinCount = */ 0x0
};
static _RTL_CRITICAL_SECTION gtErrorManagerCritSect2 = {};
static uint32_t g_nProjectId = 0;
static char * g_szApplicationName = 0;
static char * g_szModuleName = 0;
static char * g_szMilestone = 0;
static char * g_szBuildNumber = 0;
static char * g_szPlatform = 0;
static char * g_szPrimaryAssignment = 0;
static char * g_szAssignments = 0;
D2SystemInfoStrc gSystemInfo = {};
static uint32_t g_dwErrorState = 0;
static uint32_t gbFogErrorManagerInitialized = 0;

namespace Fog::Src::ErrorManager {

void __fastcall NoOpThread1(uint32_t dwThreadId, HANDLE hThread) {

}

void __fastcall NoOpThread2(uint32_t dwThreadId, HANDLE hThread) {

}

void __fastcall NoOpThread3(uint32_t dwThreadId, HANDLE hThread) {

}

void __fastcall NoOpThread4(uint32_t dwThreadId, HANDLE hThread) {

}

void __fastcall NoOpThread5(uint32_t dwThreadId, HANDLE hThread) {

}

void __fastcall NoOpThread6(uint32_t dwThreadId, HANDLE hThread) {

}

void __fastcall NoOpThread7(uint32_t dwThreadId, HANDLE hThread) {

}

void __stdcall CrashGame() {
    volatile uint32_t* pNull = 0;
    *pNull = (uint32_t)(uintptr_t)pNull;
}

static char* gaMacLanguageNames[15] = {
    (char*)"English", (char*)"Spanish", (char*)"German", (char*)"French", (char*)"Portuguese",
    (char*)"Italian", (char*)"Japanese", (char*)"Korean", (char*)"Simplified Chinese",
    (char*)"Traditional Chinese", (char*)"Polish", (char*)"Russian", (char*)"English with Korean Chat",
    (char*)"Unknown", (char*)"14"
};

// The inspector project id is only written once FOG_InitErrorManager has run (g_nProjectId is set there).
void __fastcall WriteCrashReportProcessInfo(::Fog::_3rdparty::crashy::Report * pReport) {
    uint8_t* aLogFilePaths[21];
    if (!pReport->is_open()) {
      return;
    }

    pReport->printf("<Application>%s\n", g_szApplicationName);
    pReport->printf("<Inspector.ProjectId>%d\n", g_nProjectId ? 0x108 : 0);
    pReport->printf("<Inspector.Module>%s\n", g_szModuleName);
    pReport->printf("<Inspector.Milestone>%s\n", g_szMilestone);
    pReport->printf("<Inspector.BuildNumber>%s\n", g_szBuildNumber);
    pReport->printf("<Inspector.Platform>%s\n", g_szPlatform);
    pReport->printf("<Inspector.IssueType>%s\n", "Exception");
    pReport->printf("<Inspector.Priority>%s\n", "1 - Critical");
    pReport->printf("<Inspector.PrimaryAssignment>%s\n", g_szPrimaryAssignment);
    pReport->printf("<Inspector.Assignments>%s\n", g_szAssignments);
    uint32_t nLocaleIdx = D2Lang::StrTable::strtable::GetLanguageCode();
    pReport->printf("<Locale.Game> %s\n", gaMacLanguageNames[nLocaleIdx]);
    nLocaleIdx = D2Lang::StrTable::strtable::GetRegistryLanguage();
    pReport->printf("<Locale.System> %s\n", gaMacLanguageNames[nLocaleIdx]);
    pReport->printf("<Game.Type> %s\n", "Client");
    pReport->printf("<Game.Build> %s\n", "79b7ae8fe1e97d05d57ebdc4b65bf012d38c797e");
    memset(aLogFilePaths, 0, sizeof(aLogFilePaths));
    LogManager::InitLogFilePathPointers(aLogFilePaths, 0x15);
    uint32_t nLogIdx = 0;
    do {
      uint8_t* szPath = aLogFilePaths[nLogIdx];
      if (szPath && *szPath) {
        pReport->add_attachment((char*)szPath, '\x01');
      }

      nLogIdx++;
    } while (nLogIdx != 0x15);
}

uint8_t ReturnZero() {
    return '\0';
}

// Registered with atexit.
void ExitAtExit() {
    if (!gbFogErrorManagerInitialized) {
      return;
    }

    AsyncData::FreeAsyncData();
    Memory::FreeMemoryPool(nullptr);
    Debug::UnloadStackCrawlDbgHelp();
    LogManager::ExitOrCrashCleanup();
    LogManager::DeleteHighResTimerLock();
    LogManager::StopLogWriterThread();
    gbFogErrorManagerInitialized = 0;
    DeleteCriticalSection(&gtErrorManagerCritSect1);
    DeleteCriticalSection(&gtErrorManagerCritSect2);
}

void __fastcall RegisterThread(uint32_t dwThreadId, HANDLE hThread) {

}

void __fastcall UnregisterThread(int32_t nReserved) {

}

void __fastcall NoOpReserved1(int32_t nReserved) {

}

void __fastcall NoOpReserved2(int32_t nReserved) {

}

uint32_t __stdcall GetErrorState() {
    return g_dwErrorState;
}

char * __fastcall StripPathPrefixToRelative(char * szText) {
    static uint32_t g_nPathStripOffset;

    uint32_t pResult;
    if (!g_nPathStripOffset) {
      uint32_t nTextLen;
      pResult = Storm::Source::SSTR::SStrLen(".\\Src\\ErrorManager.cpp");
      nTextLen = Storm::Source::SSTR::SStrLen("Fog\\Src\\ErrorManager.cpp");
      g_nPathStripOffset = pResult - nTextLen;
      if ((int)g_nPathStripOffset < 0) {
        g_nPathStripOffset = 0;
      }
    }

    pResult = Storm::Source::SSTR::SStrLen(szText);
    char* pszResult = szText + g_nPathStripOffset;
    if (pResult > g_nPathStripOffset) {
      return pszResult;
    }

    pszResult = szText;
    return pszResult;
}

void __fastcall NoOpReserved3(int32_t nReserved) {

}

void __fastcall NoOpReserved4(int32_t nReserved) {

}

void __fastcall NoOpReserved5(int32_t nReserved) {

}

void __fastcall NoOpReserved6(int32_t nReserved) {

}

// Takes NO arguments: the RET (not RET 4) leaves the caller's stack untouched, and the DWORD after the call
// is the __LINE__ value the caller pushed for the assert/halt call that follows.
__attribute__((noinline))
void * __stdcall GetInstructionPointer() {
    return __builtin_return_address(0);
}

// Formats debug output with optional timestamp and outputs to debugger/log. Supports flags: 0x04=prepend
// timestamp (HH:MM:SS.mmm format via GetLocalTime), 0x02=skip OutputDebugStringA, 0x01=write to LOG category
// via LogManager, 0x18=check CapsLock state. Uses a 4096-byte buffer for vsnprintf formatting with varargs,
// appending formatted text after timestamp if present.
static void __stdcall sFormatDebugOutput(int bFlags, char * szText, va_list vaArgs) {
    char szOutputBuffer[4096];
    szOutputBuffer[0] = '\0';
    if (bFlags & 4) {
      SYSTEMTIME sLocalTime;
      GetLocalTime(&sLocalTime);
      snprintf(szOutputBuffer, sizeof(szOutputBuffer), "%02d:%02d:%02d.%03d    ", (uint32_t)sLocalTime.wHour, (uint32_t)sLocalTime.wMinute, (uint32_t)sLocalTime.wSecond, (uint32_t)sLocalTime.wMilliseconds);
    }

    int nLen = (int)strlen(szOutputBuffer);
    vsnprintf(szOutputBuffer + nLen, 0x1000 - nLen, szText, vaArgs);
    szOutputBuffer[0xfff] = '\0';
    if (!(bFlags & 2)) {
      OutputDebugStringA(szOutputBuffer);
    }
    if (bFlags & 1) {
      LogManager::LogWithCategoryVarArgs("LOG", "%s", szOutputBuffer);
    }
    if (bFlags & 0x18) {
      GetKeyState(0x14);
    }
}

void FormatDebugOutputVariadic(int bFlags, char * szText, ...) {
    va_list __va;
    va_start(__va, szText);
    sFormatDebugOutput(bFlags, szText, __va);
}

// Crash.txt through crashy's report file
// (3rdparty/modernstubs/crashy_posix.cpp) - the process record, the summary, the line, the
// calling thread's stack from the POSIX crash path (Win32PosixShell.h) and the attachments - and then the report's path in the log and on stderr. There are no registers and no other threads' stacks.
static void CRASH_WriteBacktraceLine(void * pReport, const char * szLine) {
    ((::Fog::_3rdparty::crashy::Report*)pReport)->printf("%s\n", szLine);
}

bool __fastcall CrashFillupCrashTxt(char * szSummary, char * szReason, char * * ppszAttachPaths, uint32_t nAttachPathCount, uint32_t nLineNumber, bool bSilentFlag) {
    static int32_t nReportsInProgress = -0x1;

    (void)szReason;
    (void)bSilentFlag;
    ::Fog::_3rdparty::crashy::Report crashFile;
    bool bWritten = false;
    if (InterlockedIncrement((LONG*)&nReportsInProgress) == 0) {
      g_dwErrorState = 1;
      if (crashFile.open((char*)"Crash.txt")) {
        WriteCrashReportProcessInfo(&crashFile);
        crashFile.printf("<Inspector.Summary:>\n%s\n<:Inspector.Summary>\n", szSummary);
        if (nLineNumber != 0) {
          crashFile.printf("<Inspector.LineNumber>%u\n", nLineNumber);
        }

        crashFile.printf("<Inspector.Assertion:>\n");
        POSIX_WriteBacktrace(CRASH_WriteBacktraceLine, &crashFile, 1);
        crashFile.printf("<:Inspector.Assertion>\n");
        for (uint32_t nAttach = 0; nAttach != nAttachPathCount; nAttach++) {
          crashFile.add_attachment(ppszAttachPaths[nAttach], '\x01');
        }

        crashFile.close();
        LogManager::LogFileWriteStringToFile((char*)"[CRASH] report written to %s", crashFile.szFilePath);
        fprintf(stderr, "Diablo II: crash report written to %s\n", crashFile.szFilePath);
        bWritten = true;
      }
    }

    g_dwErrorState = 0;
    InterlockedDecrement((LONG*)&nReportsInProgress);
    return bWritten;
}

BOOL __fastcall CheckErrorDuringError(char * szText, int32_t nLine, char * szReason) {
    if (g_dwErrorState) {
      LogManager::TraceToModuleLog("", "\n***** ENCOUNTERED ERROR DURING ERROR HANDLING!!!\n%s,%d\n%s\n*****", StripPathPrefixToRelative(szText), nLine, szReason);
      return 1;
    }

    return 0;
}

// Main error handling dispatcher for Fog subsystem. Validates error is not recursive via
// CheckErrorDuringError, logs the error category, and formats error message with file/line info. For
// assertion/halt/OOM errors, writes crash report via CrashFillupCrashTxt. Uses two 4096-byte buffers: one for
// vsnprintf formatting the reason (varargs), one for the final "[ErrorType] (reason) failed at file(line)"
// message. Sets global error state to prevent cascading errors.
void ErrorHandler(eFOG_ErrorType eErrorType, char * szFile, int32_t nLine, char * szReasonFormat, ...) {
    va_list __va;
    va_start(__va, szReasonFormat);
    char* szRelativeFile;
    char szErrorMessageBuffer[4096];
    char szFormattedReasonBuffer[4096];
    BOOL bIsFatalErrorType;
    uint32_t bDebuggerPresent;
    int32_t nLineSaved;
    if (eErrorType == ERROR_Deadlock) {
      szFile = ".\\Src\\ErrorManager.cpp";
    }

    int nResult = CheckErrorDuringError(szFile, nLine, szReasonFormat);
    if (!nResult) {
      g_dwErrorState = 1;
      if (!szReasonFormat) {
        szReasonFormat = "<no reason given>";
      }

      LogManager::LogWithCategoryVarArgs("", "%s", "---finished error callback---\n");
      LogManager::ExitOrCrashCleanUpJmp();
      bIsFatalErrorType = eErrorType == ERROR_AssertionFailure || eErrorType == ERROR_Halt || eErrorType == ERROR_OutOfMemoryError;

      bDebuggerPresent = _3rdparty::crashy::IsDebuggerPresent();
      if ((char)bDebuggerPresent == '\0') {
        Storm::Source::SSTR::SStrPrintf(szFormattedReasonBuffer, sizeof(szFormattedReasonBuffer), szReasonFormat, __va);
        nLineSaved = nLine;
        szRelativeFile = StripPathPrefixToRelative(szFile);
        Storm::Source::SSTR::SStrPrintf(szErrorMessageBuffer, sizeof(szErrorMessageBuffer), "[%s] (%s) failed at %s(%i)", gaErrorTypeNames[eErrorType], szFormattedReasonBuffer, szRelativeFile, nLineSaved);
        CrashFillupCrashTxt(szErrorMessageBuffer, szFormattedReasonBuffer, nullptr, 0, nLine, false);
      }
      if (!bIsFatalErrorType) {
        g_dwErrorState = 0;
      }
    }
}

// Tail-calls ErrorHandler(ERROR_Halt=6, "", nLine, "Unrecoverable internal error %08x", nAddress).
#if D2_TARGET_SERVER
ServerHaltHook gpfnServerHaltHook = nullptr;
#endif

void UnrecoverableInternalErrorHalt(char * szMessage, void * nAddress, int32_t nLine) {
#if D2_TARGET_SERVER
    if (gpfnServerHaltHook) {
      gpfnServerHaltHook(nLine, nAddress, __builtin_return_address(0), nullptr);
    }
#endif
    D2CRASH_ReportHalt(nLine, nAddress);
    Safesock::WSACleanup();
    ErrorHandler(ERROR_Halt, "", nLine, "Unrecoverable internal error %08x", nAddress);
    LogManager::ExitOrCrashCleanUpJmp();
}

void __fastcall NoOpReserved7(int32_t nReserved) {

}

int ERRORMANAGER_ReturnTrue() {
    return 1;
}

int ERRORMANAGER_ReturnFalse(void* pOutBuffer, uint32_t* pnBufferSize) {
    return 0;
}

static void ERRORMANAGER_OnPosixCrash(int nSignal, void* pFaultAddress) {
    char szSummary[0x80];
    LogManager::LogFileWriteStringToFile((char*)"[CRASH] signal %d at %p", nSignal, pFaultAddress);
    snprintf(szSummary, sizeof(szSummary), "Signal %d at %p", nSignal, pFaultAddress);
    CrashFillupCrashTxt(szSummary, szSummary, nullptr, 0, 0, false);
    LogManager::ExitOrCrashCleanUpJmp();
    _Exit(-1);
}

void __fastcall InitErrorManager(char * dwUnused1, char * szText, BOOL bLogGameStrartupInfo) {
    static char gszFogCrashReportCustomMessage[0x400] = {};
    static char gszFogVersionString[16] = {};
    if (gbFogErrorManagerInitialized) {
      if (bLogGameStrartupInfo) {
        Source::SFile::LogFileStoreGameStartupInfo();
      }
      return;
    }

    POSIX_SetCrashHandler(ERRORMANAGER_OnPosixCrash);
    g_nProjectId = 0x108;
    g_szApplicationName = (char*)"Diablo II";
    g_szModuleName = (char*)"Diablo II";
    snprintf(gszFogVersionString, sizeof(gszFogVersionString), "D2 %i.%i%c", 1, 14, 'd');
    g_szMilestone = gszFogVersionString;
    g_szBuildNumber = (char*)"77";
    g_szPlatform = (char*)"OSX";
    g_szPrimaryAssignment = (char*)".ClassicErrorReporter";
    g_szAssignments = (char*)".ClassicErrorReporter";
    if (szText) {
      Storm::Source::SSTR::SStrCopy(gszFogCrashReportCustomMessage, szText, sizeof(gszFogCrashReportCustomMessage));
    }

    InitializeCriticalSection(&gtErrorManagerCritSect1);
    InitializeCriticalSection(&gtErrorManagerCritSect2);
    gbFogErrorManagerInitialized = 1;
    LogManager::InitHighResTimer();
    Memory::InitPoolSystem(nullptr, (char*)"Global Pool System", 0x40000, 0x8000);
    SMem::InitPerfCounters();
    for (int nBit = 0; nBit < (int)_countof(BitBuffer::gadwBitMasks); nBit++) {
      uint32_t nMask = 1u << nBit;
      if (BitBuffer::gadwBitMasks[nBit] != nMask || BitBuffer::gadwInvBitMasks[nBit] != ~nMask) {
        return;
      }
    }

    // AdjustMemoryBudget exits on a machine under 23 MB.
    gSystemInfo.fOSVersion = POSIX_GetSystemVersion();
    MEMORYSTATUS memoryStatus;
    GlobalMemoryStatus(&memoryStatus);
    gSystemInfo.dwTotalPhysicalMemory = memoryStatus.dwTotalPhys > 0xFFFFFFFFu ? 0xFFFFFFFFu : (uint32_t)memoryStatus.dwTotalPhys;
    GetSystemInfo(&gSystemInfo.sWinSystemInfo);
    gSystemInfo.bInitialized = 1;
    LogManager::StartLogWriterThread();
    if (bLogGameStrartupInfo) {
      Source::SFile::LogFileStoreGameStartupInfo();
    }

    atexit(ExitAtExit);
}

} // namespace Fog::Src::ErrorManager

