#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ControlMsg;
struct D2UIMouseMsgStrc;
struct D2WinScrollbar;
struct D2WinTextBox;
struct DC6;
#ifndef D2_DEFINED_FN_OnPress
#define D2_DEFINED_FN_OnPress
typedef BOOL (__stdcall *OnPress)(struct D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_fpD2WinScrollbarOnChange
#define D2_DEFINED_FN_fpD2WinScrollbarOnChange
typedef void (__stdcall *fpD2WinScrollbarOnChange)(struct D2UIMouseMsgStrc * pUnderMouse);
#endif

namespace D2Win::Src::D2WinScrollbar {

BOOL __stdcall Push(struct D2ControlMsg * pScrollbar);
BOOL __stdcall Mouse(struct D2ControlMsg * pScrollbar);
BOOL __fastcall Draw(::D2WinScrollbar * pScrollbar);
::D2WinScrollbar * __fastcall D2WinScrollbar(int32_t nPosX, int32_t nPosY, int32_t nSizeX, int32_t nSizeY, struct DC6 * pDC6, OnPress pfnOnPress);
BOOL __fastcall FormsFreeD2WinScrollbar(::D2WinScrollbar * pScrollbar);
// Returns scrollbar maximum value (field 0x12). Validates form type FORM_Scrollbar (5).
int32_t __fastcall GetMaxValue(::D2WinScrollbar * pScrollbar);
// Sets scrollbar maximum value (field 0x12). Clamps to non-negative. Validates form type FORM_Scrollbar (5).
BOOL __fastcall SetMaxValue(::D2WinScrollbar * pScrollbar, uint32_t nMaxValue);
// Sets scrollbar position (field 0x13). Clamps to [0, maxValue]. Validates form type FORM_Scrollbar (5).
BOOL __fastcall SetPosition(::D2WinScrollbar * pScrollbar, int32_t nPosition);
// Returns scrollbar current position (field 0x13). Validates form type FORM_Scrollbar (5).
int32_t __fastcall GetPosition(::D2WinScrollbar * pScrollbar);
// Links scrollbar to text box control (field 0x15). Scrollbar changes auto-update linked text box. Validates form type FORM_Scrollbar (5).
BOOL __fastcall SetLinkedTextBox(::D2WinScrollbar * pScrollbar, ::D2WinTextBox * pTextBox);
// Sets scrollbar change callback (field 0x17). Invoked when scrollbar value changes. Validates form type FORM_Scrollbar (5).
BOOL __fastcall SetChangeCallback(::D2WinScrollbar * pScrollbar, fpD2WinScrollbarOnChange pCallback);
BOOL __fastcall HandleMouseWheel(struct D2UIMouseMsgStrc * pMsg, ::D2WinScrollbar * pScrollbar, int nWheelDelta);
// Sets scrollbar style flags (field 0x14). Validates form type FORM_Scrollbar (5).
void __fastcall SetStyle(::D2WinScrollbar * pScrollbar, int32_t nStyle);

} // namespace D2Win::Src::D2WinScrollbar