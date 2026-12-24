#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ControlMsg;
struct D2WinButton;
struct DC6;
#ifndef D2_DEFINED_FN_Mouse
#define D2_DEFINED_FN_Mouse
typedef BOOL (__stdcall *Mouse)(struct D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_OnPress
#define D2_DEFINED_FN_OnPress
typedef BOOL (__stdcall *OnPress)(struct D2ControlMsg * pControlMsg);
#endif

namespace D2Win::Src::D2WinButton {

// Returns TRUE when both bPressed and bPressedInside are set: the toggle
// state of a toggle button (read only for the create-game level-restriction checkbox).
BOOL __fastcall IsPressed(::D2WinButton * pButton);
void __fastcall SetPressed(::D2WinButton * pButton, BOOL bPressed);
// Sets button text (wide string), font ID (field 0x18), and text color (field 0x99).
void __fastcall SetTextWithFont(::D2WinButton * pButton, int32_t nFontId, uint16_t * wszText, int32_t nTextColor);
// Sets button bounding box: x, y, width, height (fields 3-6).
void __fastcall SetBounds(::D2WinButton * pButton, int32_t nX, int32_t nY, int32_t nWidth, int32_t nHeight);
// Sets the active image index (field 0x17) for multi-state button controls.
void __fastcall SetImageIndex(::D2WinButton * pButton, int32_t nImageIndex);
// Sets custom user data field (field 0x9c) for application-specific button state.
void __fastcall SetCustomData(::D2WinButton * pButton, int32_t nCustomData);
BOOL __fastcall Draw(::D2WinButton * pButton);
BOOL __stdcall Push(struct D2ControlMsg * pControlMsg);
BOOL __stdcall Mouse(struct D2ControlMsg * pControlMsg);
::D2WinButton * __fastcall D2WinButton(int32_t nPosX, int32_t nPosY, int32_t nSizeX, int32_t nSizeY, struct DC6 * pDC6, OnPress pfnOnPress, int32_t nHotkeyVK, int32_t nInitialImageIndex, int32_t nButtonFlags, int32_t wLabelStringId, ::Mouse pMouse);
BOOL __fastcall FormsFreeD2WinButton(::D2WinButton * pButton);
void __fastcall InvokeClickCallback(struct D2ControlMsg * ppButton);
BOOL __fastcall HandleMouseWheel(::D2WinButton * pButton, int32_t nWheelDelta);
BOOL __stdcall HandleHotkey(struct D2ControlMsg * pControlMsg);
// 2 internal functions (defined in .cpp)

} // namespace D2Win::Src::D2WinButton