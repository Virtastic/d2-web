#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UIMouseMsgStrc;
struct D2WinWndHandlerStrc;
typedef void (__stdcall *pfnVoidNoArgCallback)();

extern D2WinWndHandlerStrc gaUIWindowHandlers[33];
extern uint32_t gnInitialFormState;
extern pfnVoidNoArgCallback gpfnExitCallback;
