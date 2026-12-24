#pragma once

#ifndef D2_DEFINED_FN_pfnSEvtHandler
#define D2_DEFINED_FN_pfnSEvtHandler
typedef void (__stdcall *pfnSEvtHandler)(void * pData);
#endif

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UIFlagInitStrc;
struct D2UIMouseMsgStrc;
#ifndef D2_DEFINED_FN_fpGameLoopFunction
#define D2_DEFINED_FN_fpGameLoopFunction
typedef uint32_t (__stdcall *fpGameLoopFunction)(uint32_t nTickIndex);
#endif

typedef struct HACCEL__ * HACCEL;

namespace D2Client::_Message {

LRESULT __stdcall WndProcB(HWND hWnd, uint32_t uMsg, WPARAM wParam, LPARAM lParam);
void __stdcall OnClose(struct D2UIMouseMsgStrc * pMsg);
// Windows message pump + optional per-tick callback. If no messages, call callback each tick; exit when callback returns nonzero or WM_QUIT.
int32_t __fastcall MessageGameLoop(::fpGameLoopFunction nfpGameLoopFunction);
// Registers a Windows event handler (message/command/keyup/keydown) based on eEventType. Filters out WM_COMMAND (0x111) from generic message handlers.
void __fastcall RegisterEventHandler(HWND hWnd, int32_t eEventType, int32_t nMessageOrKeyCode, pfnSEvtHandler pfnHandler);
// Unregisters a Windows event handler (message/command/keyup/keydown) based on eEventType. Filters out WM_COMMAND (0x111) from generic message handlers.
void __fastcall UnregisterEventHandler(HWND hWnd, int32_t eEventType, int32_t nMessageOrKeyCode, pfnSEvtHandler pfnHandler);
// Iterates D2UIFlagInitStrc array and registers nCount event handlers via RegisterEventHandler. Used during UI state initialization.
void __fastcall RegisterEventHandlerBatch(HWND hWnd, struct D2UIFlagInitStrc * pEventHandlers, int32_t nCount);
// Iterates D2UIFlagInitStrc array and unregisters nCount event handlers via UnregisterEventHandler. Used during UI state cleanup.
void __fastcall UnregisterEventHandlerBatch(HWND hWnd, struct D2UIFlagInitStrc * pEventHandlers, int32_t nCount);
// Gets the current HWND and snapshots all registered event handlers. Used for save/restore state during modal dialogs.
void __stdcall SnapshotEventHandlers();
// Gets the current HWND and undoes the last batch of event registrations. Restores previous snapshot state.
void __stdcall UndoLastEventRegistrations();

} // namespace D2Client::_Message