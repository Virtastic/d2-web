#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Storm.h"

// Forward declarations
struct D2BNetClientCallbacksStrc;
struct D2IniConfigStrc;
#ifndef D2_DEFINED_FN_fnAppModeRun
#define D2_DEFINED_FN_fnAppModeRun
typedef int32_t (__fastcall *fnAppModeRun)(struct D2IniConfigStrc * pD2IniConfig);
#endif

#ifndef D2_DEFINED_CMDPARAMS
#define D2_DEFINED_CMDPARAMS
D2_PACKED_BEGIN struct __attribute__((packed)) CMDPARAMS {
    uint32_t dwFlags; // argument flags; & 0x30000 = bool (0) / number (0x10000) / string (0x20000)
    uint32_t dwId; // argument id, 0xffffffff = none
    char * szName; // switch name without the dash; points at the node's name buffer
    void * pVariable; // caller's variable the value is stored to
    uint32_t dwSetValue; // value set for a boolean switch
    uint32_t dwSetMask; // mask applied for a boolean switch
    CMDPARAMSVALUE uValue; // parsed value
}; D2_PACKED_END

#endif // D2_DEFINED_CMDPARAMS
namespace D2Client::ClientModeInGame {

fnAppModeRun * (__fastcall AppModeClientInit)(HMODULE hModule);
// Client app mode shutdown: close server/profiler logging.
void __stdcall AppModeClientShutdown();
int32_t __fastcall AppModeClientReturnAppModeCaller(struct D2IniConfigStrc * pD2IniConfig);
void __fastcall ClientAppModeQueue(eD2ClientAppMode eAppMode);
eD2ClientAppMode __stdcall GetCurrentAppMode();
// If first time and user != "rseis", show MessageBox with available command-line options text.
BOOL __stdcall CmdLineShowHelpIfNotDeveloper(struct CMDPARAMS * pParams, char * szCmdLine);
BOOL __stdcall CmdLineStopRecordingSetFlags(struct CMDPARAMS * pParams, char * szCmdLine);
// Cmdline option handler to enable game recording (calls Game::Record::SetupRecording).
BOOL __stdcall CmdLineEnableRecording(struct CMDPARAMS * pParams, char * szCmdLine);
// Callback wrapper to show command-line help message box.
int __stdcall CmdLineShowHelpCallback(uint32_t dwUnused);
void __stdcall CmdLineCallbackShowHelp(uint32_t * pnErrorCode);
// "-set" command-line callback: saves the option's string value with SRegSaveString("Diablo II", "Default Command Line") and returns its result.
BOOL __stdcall CmdLineSaveDefaultCommandLine(struct CMDPARAMS * pParams, char * szCmdLine);
BOOL __stdcall CmdLineSetAppMode(struct CMDPARAMS * pParams, char * szCmdLine);
BOOL __stdcall LoadDataForGameAndInitServer(struct D2IniConfigStrc * D2IniData);
struct D2IniConfigStrc * __stdcall D2IniDataGetter();
struct D2BNetClientCallbacksStrc * __stdcall GetBNetClientCallbacks();
char * __stdcall GetGamePasswordPart1();
char * __stdcall GetGamePasswordPart2();
char * __stdcall GetGamePasswordPart3();
uint32_t __stdcall IsHardcoreCharacter();
void __stdcall SetCharacterDied();
void __fastcall SetExitVar1(BOOL bResult);
// Client app-mode entry. Init memory/UI, load language + string tables, init TXT tables, then run pfModes[] loop. Returns to launcher based on quit/game type.
int32_t __stdcall AppModeClientReturnAppMode(HMODULE hModule, struct D2IniConfigStrc * pIniData);
void __fastcall SetScreenResolution(DWORD RequestedScreenModeMaybe);
#if defined(__EMSCRIPTEN__)
// Ours: the page's window changed shape. Takes its width, between two frames of a game.
void ApplyWidth();
#endif
uint32_t __stdcall WaitForQServerConnection(uint32_t dwUnused);
int __stdcall FreeQServer();
int __stdcall InitCallback();
BOOL __stdcall GameLoopFuncInitGame(uint32_t dwUnused);
// pfModes_StartServer: create/init QServer, connect to server, run MessageGameLoop for required user action; sets player count and globals.
eD2ClientAppMode __stdcall QServerStartServer();
uint32_t __stdcall WaitForServerShutdown(uint32_t dwUnused);
// pfModes_ShutdownServer: run MessageGameLoop while shutting down, free QServer, send 0xB0 to clients.
eD2ClientAppMode __stdcall QServerShutdownServer();
void StaticInitGpszCmdLineCaptionStr();
void StaticInitGpszDiabloIICaptionCopy();

} // namespace D2Client::ClientModeInGame