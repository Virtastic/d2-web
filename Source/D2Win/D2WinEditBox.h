#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/D2ControlStrc.h"

// Forward declarations
struct D2WinEditBox;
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

D2_PACKED_BEGIN struct __attribute__((packed)) D2WinEditBox {
    D2ControlStrc sControl;
    int32_t nInsetX;
    int32_t nInsetY; // vertical text inset in pixels: Draw / DrawFlag0x8 use it against the Y extent
    int32_t nMaxLength; // Max input character count; default 0x100 (256)
    int32_t nScrollStart; // index in wszText of the first visible character; UpdateCursorPosition slides it with the cursor and DrawFlag0x8 copies wszText+nScrollStart
    int32_t nScrollEnd; // index in wszText of the last visible character; DrawFlag0x8 draws nScrollEnd-nScrollStart+1 characters
    int32_t nSelAnchor; // Selection anchor position; 0xFFFFFFFF = no selection active
    int32_t nSelCursor; // moving end of the selection (anchor is nSelAnchor); dword at every access: HasText compares it with the anchor, HandleKeyRelease sets both to nCursorIndex
    uint16_t wszText[254]; // Input text buffer (508 bytes = 254 wide chars)
    uint8_t field_0x258;
    uint8_t field_0x259;
    uint8_t field_0x25a;
    uint8_t field_0x25b;
    int32_t nCursorIndex; // cursor index in wszText; HandleKeyPress sets it to the insertion point, SetTextWide to the end, UpdateCursorPosition keeps it inside the scroll window
    uint32_t nFlags; // Flags controlling draw/push variant (bit3=flag0x8)
    void (__stdcall *pfnSubmit)(uint16_t *); // called with wszText on Enter and NULL on Escape; set from the ctor's 8th argument
    int (__stdcall *fpFilterCallback)(::D2WinEditBox *, int, char *); // Key filter, args (pEditBox, nPos, char *pKey); 0 rejects the key. Set by SetFilterCallback.
    int (__stdcall *fpChangeCallback)(void *); // Set by SetChangeCallback.
    uint32_t nFontId; // Font id selected via D2WinFont::SetAndReturnLastFont before measuring text; from pFontIds[0] on create, 1 if pFontIds is null
    uint32_t nMaxValue; // Max value from pFontIds[1]; 0 if pFontIds is null
    struct D2WinEditBox * pNextTabEditBox; // next edit box in tab order: Tab walks this chain (HandleKeyRelease); set by LinkTabOrder
    struct D2WinEditBox * pPrevTabEditBox; // previous edit box in tab order: Shift+Tab walks this chain (HandleKeyRelease); set by LinkTabOrder
    uint32_t bPendingPush; // Non-zero triggers Push() from Draw(); cleared when not focused
}; D2_PACKED_END
