#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
#ifndef D2_DEFINED_FN_WndProcB
#define D2_DEFINED_FN_WndProcB
typedef LRESULT (__stdcall *WndProcB)(HWND hWnd, uint32_t uMsg, WPARAM nWParam, LPARAM lParam);
#endif

namespace D2Win::D2GFX {

BOOL __stdcall CreateWindowWithChecks(BOOL bWindowed, int32_t nResolutionMode);
int __stdcall InitSetWndProcBGlobalPointer(::WndProcB pWndProcB);
BOOL __stdcall UIInit();
BOOL __stdcall ShutdownSpriteCacheAndWindow();
DWORD __stdcall BeginCutSceneAtResolutionMode0();
void __stdcall SetResolutionModeWithEndCutScene(int32_t nResolutionMode);
BOOL __stdcall SetVideoMode(int32_t nResolutionMode);

} // namespace D2Win::D2GFX