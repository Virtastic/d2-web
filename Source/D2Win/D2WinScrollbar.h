#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/D2ControlStrc.h"

// Forward declarations
struct D2UIMouseMsgStrc;
struct D2WinTextBoxLineStrc;
#ifndef D2_DEFINED_FN_fpD2WinScrollbarOnChange
#define D2_DEFINED_FN_fpD2WinScrollbarOnChange
typedef void (__stdcall *fpD2WinScrollbarOnChange)(struct D2UIMouseMsgStrc * pUnderMouse);
#endif

struct D2WinTextBox;

D2_PACKED_BEGIN struct __attribute__((packed)) D2WinScrollbar {
    D2ControlStrc sControl;
    int32_t bUpArrowPressed; // 0x40 (dword idx 0x10). Set to 1 on wheel-up in HandleMouseWheel; zeroed in ctor.
    int32_t bDownArrowPressed; // 0x44 (dword idx 0x11). Set to 1 on wheel-down in HandleMouseWheel; zeroed in ctor.
    int32_t nMaxValue; // 0x48 (dword idx 0x12). Returned by GetMaxValue, written by SetMaxValue, upper clamp bound in HandleMouseWheel.
    int32_t nPosition; // 0x4c (dword idx 0x13). Get/SetPosition; incremented/decremented by wheel and clamped to [0, nMaxValue].
    int32_t nStyle; // 0x50 (dword idx 0x14). Get/SetStyle.
    struct D2WinTextBox * pLinkedTextBox; // 0x54 (dword idx 0x15). SetLinkedTextBox; passed to ScrollToLine when non-NULL.
    int32_t nWheelLockFlag; // 0x58 (dword idx 0x16). Not zeroed by the ctor. Exact meaning unconfirmed.
    void (__stdcall *pfnOnChange)(struct D2UIMouseMsgStrc *); // Called with one argument (the D2UnderMouseStrc) from HandleMouseWheel; return unused.
}; D2_PACKED_END

#ifndef D2_DEFINED_D2WinTextBoxListStateStrc
#define D2_DEFINED_D2WinTextBoxListStateStrc
struct D2WinTextBoxListStateStrc {
    int nTextOffsetX;
    int nTextOffsetY;
    struct D2WinTextBoxLineStrc * pLineHead;
    struct D2WinTextBoxLineStrc * pLineTail;
    struct D2WinTextBoxLineStrc * pTopLine;
    int nLineCount;
    int nTopLineIndex;
    uint32_t dwStyleFlags;
    int nSelectedLine;
    int nColumnCount;
    int anColumnX[5];
    uint32_t adwColumnFlags[5];
};

#endif // D2_DEFINED_D2WinTextBoxListStateStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2WinTextBox {
    D2ControlStrc sControl;
    D2WinTextBoxListStateStrc sListState;
    struct D2WinScrollbar * pScrollbar; // Linked scrollbar (struct D2WinScrollbar*, stored in dwPosY slot of partial [2])
    int nScrollWidth; // Adjusted width for scrollable area (dwSizeX slot of [2])
    int nScrollHeight; // Scrollable height (dwSizeY slot of [2])
    int nExtraLineSpacingA; // Per-line extra spacing added when line flag byte[6]=0
    int nExtraLineSpacingB; // Per-line extra spacing added when line flag byte[6]!=0
    int nExtraLineSpacingC; // Second per-line extra spacing used in same branch as 0xa4
    int pLineSpacingGlobal; // Ref to gnTextBoxLineSpacing global (fpMouse slot of [2])
}; D2_PACKED_END
