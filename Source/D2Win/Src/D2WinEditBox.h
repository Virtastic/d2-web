#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ControlMsg;
struct D2ControlStrc;
struct D2WinEditBox;
struct DC6;
#ifndef D2_DEFINED_FN_OnPress
#define D2_DEFINED_FN_OnPress
typedef BOOL (__stdcall *OnPress)(struct D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_fpD2WinEditBoxChange
#define D2_DEFINED_FN_fpD2WinEditBoxChange
typedef int (__stdcall *fpD2WinEditBoxChange)(void * pUnknown);
#endif
#ifndef D2_DEFINED_FN_fpD2WinEditBoxFilter
#define D2_DEFINED_FN_fpD2WinEditBoxFilter
typedef int (__stdcall *fpD2WinEditBoxFilter)(::D2WinEditBox * pEditBox, int nTextLen, char * pKeyChar);
#endif
#ifndef D2_DEFINED_FN_fpD2WinEditBoxSubmit
#define D2_DEFINED_FN_fpD2WinEditBoxSubmit
typedef void (__stdcall *fpD2WinEditBoxSubmit)(uint16_t * wszText);
#endif

namespace D2Win::Src::D2WinEditBox {

// Sets pEditBox->fpFilterCallback, the per-key filter HandleKeyPress calls with
// (pEditBox, nCursorIndex, pointer to the key char) and whose 0 rejects the key. Halts on NULL or a
// non-edit-box control. It sets a callback.
void __fastcall SetFilterCallback(::D2WinEditBox * pEditBox, fpD2WinEditBoxFilter fpFilterCallback);
void __fastcall SetChangeCallback(::D2WinEditBox * pEditBox, fpD2WinEditBoxChange fpChangeCallback);
void __fastcall SelectAll(::D2WinEditBox * pEditBox);
// Callers pass character counts (0xd, 0x10, 0x20).
void __fastcall SetMaxLength(::D2WinEditBox * pEditBox, int32_t nMaxLength);
uint16_t * __fastcall FormsTextInputGetValue(struct D2ControlStrc * pControl);
void __fastcall LinkTabOrder(::D2WinEditBox * pEditBox, ::D2WinEditBox * pNextEditBox);
BOOL __stdcall Mouse(struct D2ControlMsg * pEditBox);
BOOL __stdcall Push(struct D2ControlMsg * pControlMsg);
int __stdcall FilterDigitChar(struct D2WinEditBox * pEditBox, int nTextLen, char * szText);
int __fastcall SetTextWide(::D2WinEditBox * pEditBox, uint16_t * wszText);
BOOL __fastcall Draw(::D2WinEditBox * pEditBox);
void __fastcall SetTextFromAnsi(::D2WinEditBox * pEditBox, char * szText);
::D2WinEditBox * __fastcall D2WinEditBox(int32_t nPosX, int32_t nPosY, int32_t nSizeX, int32_t nSizeY, int32_t nInsetX, int32_t nInsetY, struct DC6 * pDC6, fpD2WinEditBoxSubmit pfnSubmit, OnPress pfnOnPress, uint32_t nFlags, uint32_t * pFontIds);
uint32_t __fastcall GetTextLength(uint16_t * pwChar);
BOOL __fastcall FormsFreeD2WinEditBox(::D2WinEditBox * pWinEditBox);
char * __stdcall GetClipboardText();
BOOL __fastcall SetClipboardText(char * szText);
void __fastcall ClearSelection(::D2WinEditBox * pEditBox);
BOOL __stdcall PlaceCaretAtPoint(struct D2ControlMsg * pMsg, int nX, int nY);
BOOL __fastcall HandleKeyPress(::D2WinEditBox * pEditBox, signed char byKeyChar);
BOOL __fastcall HandleKeyDown(::D2WinEditBox * pEditBox, char nVirtualKey);
BOOL __stdcall PushFlag0x8(struct D2ControlMsg * pControlMsg);
BOOL __fastcall DrawFlag0x8(::D2WinEditBox * pEditBox);
// 5 internal functions (defined in .cpp)

} // namespace D2Win::Src::D2WinEditBox