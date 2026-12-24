#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct IDirectSound;

namespace D2Sound {

struct IDirectSound * __stdcall GetDirectSoundDevice();
DWORD __stdcall GetPrimaryBufferModeFlag();
DWORD __stdcall GetSound3DFlag();
DWORD __stdcall GetLanguageCode();
DWORD __stdcall GetSoundQualityFlag();
DWORD __stdcall GetEAXEnabledFlag();
DWORD __stdcall GetHardwareAccelerationFlag();
BOOL __fastcall ToggleEAXEnvironmentPreset(int nPresetType);
char * __fastcall GetDirectSoundErrorString(int hResult);

} // namespace D2Sound