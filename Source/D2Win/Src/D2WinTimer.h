#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ControlMsg;
struct D2WinTimer;
#ifndef D2_DEFINED_FN_OnPress
#define D2_DEFINED_FN_OnPress
typedef BOOL (__stdcall *OnPress)(struct D2ControlMsg * pControlMsg);
#endif

namespace D2Win::Src::D2WinTimer {

void __fastcall DisableSpaceKey(::D2WinTimer * pTimer);
BOOL __fastcall DrawEx(::D2WinTimer * pTimer);
BOOL __stdcall Key(struct D2ControlMsg * pTimer);
::D2WinTimer * __fastcall D2WinTimer(int32_t nTimeoutInSeconds, OnPress pfnOnPress);
void __fastcall SetRepeating(::D2WinTimer * pTimer);
BOOL __fastcall FormsFreeD2WinTimer(::D2WinTimer * pTimer);
int __fastcall UpdateRepeating(::D2WinTimer * pTimer);

} // namespace D2Win::Src::D2WinTimer