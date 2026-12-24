#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2IniConfigStrc;
typedef int32_t eD2RendererMode;

typedef struct SC_HANDLE__ * SC_HANDLE;

typedef struct _SERVICE_TABLE_ENTRYA SERVICE_TABLE_ENTRYA;

namespace Game::Main {

void __stdcall GetValueFromD2Ini(struct D2IniConfigStrc * pD2IniData);
int32_t __stdcall IniFindConfigValueIndex(uint8_t * pbArgName);
int __fastcall IniParseCommandLineArg(uint8_t * pbArgName, char * szCmdLine, char * pOutValue);
void __thiscall ParseCommandLineAndPutIntoD2IniData(char * szText, struct D2IniConfigStrc * pD2IniData);
void __fastcall InitD2IniAndIgnorelist(struct D2IniConfigStrc * D2IniData, char * szCommandLine);
// Dispatch current app mode via ApplicationBootstrapArray: init -> run -> shutdown for selected mode.
int32_t __stdcall ApplicationRunCurrentMode(struct D2IniConfigStrc * pD2IniData);
void __stdcall SystemSurveyWriteProductLanugageToLocaleFile();
int __fastcall ApplicationMain(HINSTANCE hInstance, struct D2IniConfigStrc * pD2IniData, eD2RendererMode eD2ApplicationModeAndRenderer);
BOOL __stdcall AllowExpansionCallback();
void __fastcall D2InitCheckCommandLineOrLoadItFromRegistry(char * * ppszText);
// Early app bootstrap: set log path, parse cmdline/registry for app mode, init INI, then ApplicationMain.
void __fastcall PreInitApplication(int32_t argc, char * * argv);
// WinMain: decide server/service vs client, load advapi, then PreInitApplication.
int32_t __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int32_t nShowCmd);
// 4 internal functions (defined in .cpp)

} // namespace Game::Main