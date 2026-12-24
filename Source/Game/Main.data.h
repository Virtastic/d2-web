#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2IniConfigStrc;
struct D2IniConfigValuesStrc;
typedef int32_t (__fastcall *fnAppModeRun)(D2IniConfigStrc * pD2IniConfig);

namespace Game::Main {
extern D2IniConfigValuesStrc D2IniConfigValues[53];
// lpServiceStatus parameter of SetServiceStatus
extern fnAppModeRun * CurrentApplication;
extern eD2ApplicationMode geModState;
extern HINSTANCE WinMain_hInstance;
extern uint32_t gnServiceRunning;
} // namespace Game::Main
