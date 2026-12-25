#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ControlMsg;
struct D2UIMouseMsgStrc;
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

#ifndef D2_DEFINED_D2WinTextBoxLineStrc
#define D2_DEFINED_D2WinTextBoxLineStrc
struct D2WinTextBoxLineStrc {
    uint16_t * apwszCells[5];
    int32_t nLineStyle;
    bool bIndent;
    uint8_t field_0x19;
    uint8_t field_0x1a;
    uint8_t field_0x1b;
    struct D2WinTextBoxLineStrc * pNext;
};

#endif // D2_DEFINED_D2WinTextBoxLineStrc
namespace D2Win::Src::D2WinTextBox {

BOOL __fastcall ClearAllLines(::D2WinTextBox * pTextBox);
int __fastcall SetLinePadding(::D2WinTextBox * pnTextBox, int32_t nPadLeft, int32_t nPadding);
void __fastcall ClearLineRow(::D2WinTextBox * pTextBox, int32_t nRow);
int32_t __fastcall GetLineCount(::D2WinTextBox * pTextBox);
int32_t __fastcall GetScrollPosition(::D2WinTextBox * pTextBox);
int32_t __fastcall GetSelectedLine(::D2WinTextBox * pTextBox);
void __fastcall SetSelectedLine(::D2WinTextBox * pTextBox, int32_t nLineIndex);
BOOL __fastcall ScrollToLine(::D2WinTextBox * pTextBox, int32_t nTargetLine);
int32_t __fastcall GetVisibleLineCount(::D2WinTextBox * pTextBox);
uint16_t * __fastcall GetSelectedLineText(::D2WinTextBox * pnTextBox);
uint16_t * __fastcall GetLineCellValue(::D2WinTextBox * pTextBox, int32_t nRow, int32_t nColIndex);
void __fastcall SetColumnCount(::D2WinTextBox * pTextBox, int32_t nColumnCount);
void __fastcall SetColumnWidth(::D2WinTextBox * pTextBox, int32_t nColumnIndex, int32_t nColumnWidth);
void __fastcall SetColumnAlignment(::D2WinTextBox * pTextBox, int32_t nColumnIndex, int32_t nAlignment);
int32_t __fastcall GetLastLineIndex(::D2WinTextBox * pTextBox);
BOOL __fastcall SetLineColor(::D2WinTextBox * pTextBox, int32_t nRow, int32_t dwColor);
BOOL __fastcall Draw(::D2WinTextBox * pTextBox);
BOOL __stdcall Push(struct D2ControlMsg * pControlMsg);
BOOL __stdcall Key(struct D2ControlMsg * pControlMsg);
void __fastcall SetScrollbarMaxRange(::D2WinTextBox * pTextBox, uint32_t nMaxValue);
int __fastcall RefreshScrollbar(::D2WinTextBox * pTextBox);
void __fastcall SetScrollbarPosition(::D2WinTextBox * pTextBox, int32_t nPosition);
// Forwards its second argument verbatim to SetLinkedTextBox(D2WinScrollbar*, D2WinTextBox*), so it is a D2WinTextBox pointer, not an int.
void __fastcall SetScrollbarLinkedTextBox(::D2WinTextBox * pTextBox, ::D2WinTextBox * pLinkedTextBox);
void __fastcall SetScrollbarCallbackB(::D2WinTextBox * pTextBox, fpD2WinScrollbarOnChange fpOnChange);
void __fastcall SetScrollbarStyle(::D2WinTextBox * pTextBox, int32_t nStyle);
::D2WinTextBox * __fastcall D2WinTextBox(int32_t nPosX, int32_t nPosY, int32_t nWidth, int32_t nHeight, int32_t nFormType, int32_t pStyleDC6, struct DC6 * pDC6, OnPress pOnPress, uint32_t dwStyleFlags, int * pnScrollSize, int * pnScrollbarRect);
BOOL __fastcall SetText(::D2WinTextBox * pTextBox, uint16_t * szText, int32_t nLineStyle, bool bIndent, int nAlignment);
int __fastcall AddLines(::D2WinTextBox * pTextBox, uint16_t * wszText, int nRepeatCount, int32_t nLineStyle, bool bIndent);
void __fastcall SetLineCellTextA(::D2WinTextBox * pTextBox, char * szText, int32_t nRowIndex, int32_t nColIndex);
void __fastcall SetLineCellTextWDirect(::D2WinTextBox * pTextBox, uint16_t * wszText, int32_t nRow, int32_t nCol);
void __fastcall SetTextFromAnsiSimple(::D2WinTextBox * pTextBox, char * szText);
void __fastcall SetTextFromAnsi(::D2WinTextBox * pTextBox, char * szText, int32_t nLineStyle);
int __fastcall SetLineCellTextW(::D2WinTextBox * pnTextBox, uint16_t * wszText, int32_t nRow, int32_t nCol);
void __stdcall HaltAlways();
BOOL __fastcall FormsFreeD2WinTextBox(::D2WinTextBox * pWinTextBox);
BOOL __fastcall WordWrapAndSetText(::D2WinTextBox * pTextBox, uint16_t * wszText, int32_t nLineStyle, int32_t nAlignment);
// 3 internal functions (defined in .cpp)

} // namespace D2Win::Src::D2WinTextBox