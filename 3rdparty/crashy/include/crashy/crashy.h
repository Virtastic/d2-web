// Public interface of crashy: the functions, globals and types the other modules use.

#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include "Source/D2Headers/d2_platform.h"

// The Report class is in inspectorreport.h.
#include "3rdparty/crashy/include/crashy/inspectorreport.h"

#ifndef D2_DEFINED_FN_pfnFogExceptionFilter
#define D2_DEFINED_FN_pfnFogExceptionFilter
#endif

namespace Fog::_3rdparty::crashy {
uint32_t __stdcall IsDebuggerPresent();
void __fastcall TerminateProcess(uint32_t uExitCode);
DWORD __stdcall GetCurrentThreadId();
void __stdcall Initialize();
} // namespace Fog::_3rdparty::crashy

namespace Fog::_3rdparty::crashy {
extern uint32_t dwCurrentThreadId;
} // namespace Fog::_3rdparty::crashy
