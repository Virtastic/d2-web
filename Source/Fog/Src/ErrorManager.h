#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct EHExceptionRecord;
struct EHRegistrationNode;
namespace Fog::_3rdparty::crashy { class Report; }
typedef int _EXCEPTION_DISPOSITION;
struct _CONTEXT;
struct _EXCEPTION_POINTERS;

typedef void * PSID;

struct _OSVERSIONINFOA {
    DWORD dwOSVersionInfoSize;
    DWORD dwMajorVersion;
    DWORD dwMinorVersion;
    DWORD dwBuildNumber;
    DWORD dwPlatformId;
    CHAR szCSDVersion[128];
};

struct _SID_IDENTIFIER_AUTHORITY {
    BYTE Value[6];
};

namespace Fog::Src::ErrorManager {

void __stdcall CrashGame();
uint32_t __stdcall GetErrorState();
// Takes NO arguments: the RET (not RET 4) leaves the caller's stack untouched, and the DWORD after the call
// is the __LINE__ value the caller pushed for the assert/halt call that follows.
void * __stdcall GetInstructionPointer();
void ErrorHandler(eFOG_ErrorType eErrorType, char * szFile, int32_t nLine, char * szReasonFormat, ...);
// Tail-calls ErrorHandler(ERROR_Halt=6, "", nLine, "Unrecoverable internal error %08x", nAddress).
void UnrecoverableInternalErrorHalt(char * szMessage, void * nAddress, int32_t nLine);
#if D2_TARGET_SERVER
// For the dedicated server's host: told of a halt before its report is written and the
// process ends: the halt's line, its address (GetInstructionPointer's), the code that called the
// halt, and what the halting code knew in words (null when nothing). Null: nobody is told, as in the original game.
typedef void (* ServerHaltHook)(int32_t nLine, void * pAddress, void * pCaller, const char * szContext);
extern ServerHaltHook gpfnServerHaltHook;
#endif
// Initializes Fog error manager and debugging subsystems on first call. Sets up project metadata (ID 0x108,
// "Diablo II", version "D2 1.14d"), retrieves executable directory via GetExecutableDirectory into a
// 4096-byte buffer, initializes two critical sections for thread safety, starts the log writer thread,
// validates gadwBitMasks/gadwInvBitMasks lookup tables, and registers the exit handler. On subsequent calls
// with bLogGameStrartupInfo=TRUE, only logs startup info via LogFileStoreGameStartupInfo.
void __fastcall InitErrorManager(char * dwUnused1, char * szText, BOOL bLogGameStrartupInfo);
void __fastcall NoOpThread1(uint32_t dwThreadId, HANDLE hThread);
void __fastcall NoOpThread2(uint32_t dwThreadId, HANDLE hThread);
void __fastcall NoOpThread3(uint32_t dwThreadId, HANDLE hThread);
void __fastcall NoOpThread4(uint32_t dwThreadId, HANDLE hThread);
void __fastcall NoOpThread5(uint32_t dwThreadId, HANDLE hThread);
void __fastcall NoOpThread6(uint32_t dwThreadId, HANDLE hThread);
void __fastcall NoOpThread7(uint32_t dwThreadId, HANDLE hThread);
// Writes process metadata to crash report: application name, inspector tags, admin status via
// AllocateAndInitializeSid (SECURITY_BUILTIN_DOMAIN_RID + DOMAIN_ALIAS_RID_ADMINS),
// process/parent/grandparent paths, game/system locale from gaLocaleCodeStrings, and attaches log files (21
// slots from InitLogFilePathPointers). Locale lookup uses GetLanguageCode and GetRegistryLanguage.
void __fastcall WriteCrashReportProcessInfo(::Fog::_3rdparty::crashy::Report * pReport);
uint8_t ReturnZero();
// Registered with atexit.
void ExitAtExit();
void __fastcall RegisterThread(uint32_t dwThreadId, HANDLE hThread);
void __fastcall UnregisterThread(int32_t nReserved);
void __fastcall NoOpReserved1(int32_t nReserved);
void __fastcall NoOpReserved2(int32_t nReserved);
char * __fastcall StripPathPrefixToRelative(char * szText);
void __fastcall NoOpReserved3(int32_t nReserved);
void __fastcall NoOpReserved4(int32_t nReserved);
void __fastcall NoOpReserved5(int32_t nReserved);
void __fastcall NoOpReserved6(int32_t nReserved);
void FormatDebugOutputVariadic(int bFlags, char * szText, ...);
// Fog's implementation of Storm's Blizzard-error callback: writes Crash.txt (summary, line number,
// thread context, registers, thread list, attachments) and hands it to SubmitReport.
bool __fastcall CrashFillupCrashTxt(char * szSummary, char * szReason, char * * ppszAttachPaths, uint32_t nAttachPathCount, uint32_t nLineNumber, bool bSilentFlag);
BOOL __fastcall CheckErrorDuringError(char * szText, int32_t nLine, char * szReason);
void __fastcall NoOpReserved7(int32_t nReserved);
// 1 internal function (defined in .cpp)

} // namespace Fog::Src::ErrorManager