#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ControlMsg;
struct D2ControlStrc;
struct D2IniConfigStrc;
#ifndef D2_DEFINED_FN_fnAppModeRun
#define D2_DEFINED_FN_fnAppModeRun
typedef int32_t (__fastcall *fnAppModeRun)(struct D2IniConfigStrc * pD2IniConfig);
#endif

namespace D2Launch {

// App mode launcher init: stash module handle and return pointer to AppModeLauncherReturnAppModeCaller.
fnAppModeRun * (__fastcall AppModeLauncherInit)(HMODULE hModule);
// Launcher app mode shutdown (no-op).
void __stdcall AppModeLauncherShutdown();
BOOL __stdcall UIMenuToggleHardcoreMode(struct D2ControlMsg * pControlMsg);
BOOL __stdcall UIMenuDisconnectAndReturnToMainMenu(struct D2ControlMsg * pControlMsg);
BOOL __stdcall MainMenuConnectViaTCPIPAndSelectChar(struct D2ControlMsg * pControlMsg);
BOOL __stdcall MainMenuOnPressSkipEmailAddress(struct D2ControlStrc * pControl);
BOOL __stdcall UIMenuMainMenuAgainThunk(struct D2ControlStrc * pControl);

} // namespace D2Launch