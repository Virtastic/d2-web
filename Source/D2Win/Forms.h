#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_FN_pfnSEvtHandler
#define D2_DEFINED_FN_pfnSEvtHandler
typedef void (__stdcall *pfnSEvtHandler)(void * pData);
#endif

// Forward declarations
struct D2ControlMsg;
struct D2UIMouseMsgStrc;
struct D2WinList;
struct D2WinProgressBar;
#ifndef D2_DEFINED_FN_fpListEntryCallback
#define D2_DEFINED_FN_fpListEntryCallback
typedef BOOL (__stdcall *fpListEntryCallback)(struct D2ControlMsg * pControlMsg);
#endif

#ifndef D2_DEFINED_D2WinWndHandlerStrc
#define D2_DEFINED_D2WinWndHandlerStrc
struct D2WinWndHandlerStrc {
    int32_t nType; // Handler kind, selecting the branch in RegisterWindowHandler: 0 message, 1 command, 2 key down, 3 key up.
    int32_t nMessage; // Windows message id the handler is registered for, e.g. 0x200 WM_MOUSEMOVE.
    void (__stdcall *pfnCallback)(struct D2UIMouseMsgStrc *); // Handler.
};

#endif // D2_DEFINED_D2WinWndHandlerStrc
namespace D2Win::Forms {

// Registers window message/command/key
// handler based on type. Type 0 = message handler (rejects 0x111/0x101/0x100), type 1 = command, type 2 = key
// up, type 3 = key down. Forwards to appropriate WND_Register* function.
void __fastcall RegisterWindowHandler(HWND hHandle, int32_t nHandlerType, int32_t nMessage, pfnSEvtHandler pCallback);
void __fastcall UnregisterWindowHandler(HWND hHandle, int32_t nHandlerType, uint32_t nMessage, pfnSEvtHandler pCallback);
void __fastcall RegisterWindowHandlerArray(HWND hHandle, struct D2WinWndHandlerStrc * pHandlerArray, int32_t nHandlerCount);
// Unregisters multiple window handlers from array. Iterates array and calls UnregisterWindowHandler for each {type, message, callback} triplet.
void __fastcall UnregisterWindowHandlerArray(HWND hHandle, struct D2WinWndHandlerStrc * pHandlerArray, int32_t nHandlerCount);

} // namespace D2Win::Forms