#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DialogSubStrc;
struct DC6;
#ifndef D2_DEFINED_FN_fpDialogFunc
#define D2_DEFINED_FN_fpDialogFunc
typedef int (__stdcall *fpDialogFunc)();
#endif

#ifndef D2_DEFINED_D2DialogStringData
#define D2_DEFINED_D2DialogStringData
D2_PACKED_BEGIN struct __attribute__((packed)) D2DialogStringData {
    uint16_t szString[120];
    int32_t nYPos; // Y draw position (set by RecalculateLayout)
    int32_t nXOffset; // X center offset from dialog left (0 when text wider than background)
    int32_t nTextWidth; // Pixel width of rendered string
    int32_t nColor; // Draw color index passed to SetAndReturnLastFont (nColor from AddStringData)
    int32_t nFont; // Font index (nFont from AddStringData); used with SetAndReturnLastFont
    int32_t nLineType; // Line type/style flag (nLineType from AddStringData); 3=highlighted
    int (__stdcall *fpOnClick)(); // Click callback fn pointer (pfnOnClick); called on mouse confirm
    int32_t nCallbackParam; // Parameter passed to click handler; nonzero increments nClickableCount
}; D2_PACKED_END

#endif // D2_DEFINED_D2DialogStringData
#ifndef D2_DEFINED_D2DialogStrc
#define D2_DEFINED_D2DialogStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DialogStrc {
    int32_t nTickcount;
    int32_t field_0x04_padding; // Padding/unused after nTickcount
    struct DC6 * pBackgroundDC6;
    BOOL bHasBackground;
    int32_t nDrawMode; // Draw/render mode flag
    int32_t nLayoutMode; // Layout behavior: controls AddStringData recalc
    int32_t bBlockKeys; // Set: a key message the dialog did not use is still marked handled
    int32_t bIgnoreEscape; // Set: Escape is consumed without calling fpDialogFunc1
    int32_t bEscapeOverChat; // Clear: Escape is left alone while the chat box is open
    POINT pCoords;
    POINT pCoords2;
    int32_t nBackgroundWidth;
    int32_t nBackgroundHeight;
    uint8_t field_0x3c;
    uint8_t field_0x3d;
    uint8_t field_0x3e;
    uint8_t field_0x3f;
    uint8_t field_0x40;
    uint8_t field_0x41;
    uint8_t field_0x42;
    uint8_t field_0x43;
    int32_t nSelectedLine; // Currently selected string line index; -1 = none
    int32_t nHighlightFrame; // Animated highlight frame; -1 = none
    int32_t nClickableCount; // Count of clickable (callback) string lines
    int32_t nSubCounter; // Already named - number of string data entries
    int32_t nDrawFrameCount; // Incremented each draw call
    int32_t nAutoLayout; // 0 = center strings, nonzero = auto recalculate layout
    int32_t nHighlightStyle; // 1 = text highlight color, 2 = animated cursor icons
    int (__stdcall *fpDialogFunc1)();
    int (__stdcall *fpDialogFunc2)();
    D2DialogStringData aStringData[10];
    struct D2DialogSubStrc * pDialogSub;
    struct D2DialogStrc * pPrev;
}; D2_PACKED_END

#endif // D2_DEFINED_D2DialogStrc