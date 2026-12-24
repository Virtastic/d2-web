// Public interface of D2Win: the functions, globals and types the other modules use.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2CharSelCompStrc;
struct D2CompCofCacheEntryStrc;
struct D2ControlMsg;
struct D2ControlStrc;
struct D2FontGlyphStrc;
struct D2FontTableHeaderStrc;
struct D2IniConfigStrc;
struct D2PoolManagerStrc;
struct D2TextLineStrc;
struct D2UIMouseMsgStrc;
struct D2WinAccountList;
struct D2WinAnimImage;
struct D2WinButton;
struct D2WinEditBox;
struct D2WinImage;
struct D2WinImageEx;
struct D2WinImageHitArea;
struct D2WinList;
struct D2WinListEntry;
struct D2WinPopup;
struct D2WinProgressBar;
struct D2WinScrollbar;
struct D2WinSmack;
struct D2WinTextBox;
struct D2WinTextBoxLineStrc;
struct D2WinTimer;
struct DC6;
struct DC6Block;
struct FORMS_AnimFrameStrc;
struct FORMS_PredefinedFormStrc;

#ifndef D2_DEFINED_FN_Draw
#define D2_DEFINED_FN_Draw
typedef BOOL (__fastcall *Draw)(struct D2ControlStrc * pControl);
#endif
#ifndef D2_DEFINED_FN_DrawEx
#define D2_DEFINED_FN_DrawEx
typedef BOOL (__fastcall *DrawEx)(struct D2ControlStrc * pControl);
#endif
#ifndef D2_DEFINED_FN_Key
#define D2_DEFINED_FN_Key
typedef BOOL (__stdcall *Key)(struct D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_ListCheck
#define D2_DEFINED_FN_ListCheck
typedef BOOL (__stdcall *ListCheck)(struct D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_Mouse
#define D2_DEFINED_FN_Mouse
typedef BOOL (__stdcall *Mouse)(struct D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_OnPress
#define D2_DEFINED_FN_OnPress
typedef BOOL (__stdcall *OnPress)(struct D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_Push
#define D2_DEFINED_FN_Push
typedef BOOL (__stdcall *Push)(struct D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_WndProcB
#define D2_DEFINED_FN_WndProcB
typedef LRESULT (__stdcall *WndProcB)(HWND hWnd, uint32_t uMsg, WPARAM nWParam, LPARAM lParam);
#endif
#ifndef D2_DEFINED_FN_fpD2WinAnimImageNotify
#define D2_DEFINED_FN_fpD2WinAnimImageNotify
typedef void (__stdcall *fpD2WinAnimImageNotify)(void * pNotify);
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
#ifndef D2_DEFINED_FN_fpD2WinScrollbarOnChange
#define D2_DEFINED_FN_fpD2WinScrollbarOnChange
typedef void (__stdcall *fpD2WinScrollbarOnChange)(struct D2UIMouseMsgStrc * pUnderMouse);
#endif
#ifndef D2_DEFINED_FN_fpRequiredUserAction
#define D2_DEFINED_FN_fpRequiredUserAction
typedef BOOL (*fpRequiredUserAction)();
#endif
#ifndef D2_DEFINED_FN_pfnFramePump
#define D2_DEFINED_FN_pfnFramePump
typedef int (__stdcall *pfnFramePump)(int nFrameIndex);
#endif
#ifndef D2_DEFINED_FN_pfnVoidNoArgCallback
#define D2_DEFINED_FN_pfnVoidNoArgCallback
typedef void (__stdcall *pfnVoidNoArgCallback)();
#endif

#ifndef D2_DEFINED_D2CompCharacterCompositeItemStrc
#define D2_DEFINED_D2CompCharacterCompositeItemStrc
struct D2CompCharacterCompositeItemStrc {
    int nItemCode;
    int nWeaponClass; // Items.txt wclass mapped through gaCompWeaponClassByCodeIndex (stored).
    int nItemTypeIndex;
};
#endif // D2_DEFINED_D2CompCharacterCompositeItemStrc
#ifndef D2_DEFINED_D2CompCofCacheEntryStrc
#define D2_DEFINED_D2CompCofCacheEntryStrc
struct D2CompCofCacheEntryStrc {
    int nRefCount;
    int32_t nAnimMode;
    int32_t nPlayerClassId;
    uint32_t dwWeaponClassToken;
    uint32_t nCofFileSize;
    uint8_t * pCofData;
    struct D2CompCofCacheEntryStrc * pNext;
    struct D2CompCofCacheEntryStrc * pPrev;
};
#endif // D2_DEFINED_D2CompCofCacheEntryStrc
#ifndef D2_DEFINED_D2CompCofListNodeStrc
#define D2_DEFINED_D2CompCofListNodeStrc
struct D2CompCofListNodeStrc {
    struct D2CompCofCacheEntryStrc * pCacheEntry;
    struct D2CompCofListNodeStrc * pNext;
};
#endif // D2_DEFINED_D2CompCofListNodeStrc
#ifndef D2_DEFINED_D2FontCacheEntryStrc
#define D2_DEFINED_D2FontCacheEntryStrc
struct D2FontCacheEntryStrc {
    struct DC6 * pFontDC6; // struct DC6* font sprite image, freed by ImageFreeImage
    void * pFontTable; // Allocated font table/cache data, freed by FreeClientMemory
    struct D2FontTableHeaderStrc * pFontTableHeader; // The loaded font .tbl (same buffer as pFontTable): +8 glyph count, +0xa line height
    struct D2FontGlyphStrc * pGlyphs; // Glyph array of the loaded .tbl, pFontTableHeader + 0xc
    uint32_t dwLRUTimestamp; // GetTickCount >> 10, used for LRU eviction
};
#endif // D2_DEFINED_D2FontCacheEntryStrc
#ifndef D2_DEFINED_D2FontGlyphStrc
#define D2_DEFINED_D2FontGlyphStrc
struct D2FontGlyphStrc {
    uint16_t wCharCode; // sorted key for the binary search
    uint8_t abUnverified[12];
};
#endif // D2_DEFINED_D2FontGlyphStrc
#ifndef D2_DEFINED_D2FontTableHeaderStrc
#define D2_DEFINED_D2FontTableHeaderStrc
struct D2FontTableHeaderStrc {
    uint8_t abUnverified[8]; // signature and version bytes, unread
    uint16_t nGlyphCount; // glyph entries after the header (binary search bound in FindGlyphEntry)
    uint8_t nLineHeight; // read by every line-height computation in D2WinFont
    uint8_t nUnverified0b;
};
#endif // D2_DEFINED_D2FontTableHeaderStrc
#ifndef D2_DEFINED_D2GfxTileRectStrc
#define D2_DEFINED_D2GfxTileRectStrc
struct D2GfxTileRectStrc {
    int nX0; // Left screen X
    int nX1; // Right screen X
    int nY0; // Top screen Y
    int nY1; // Bottom screen Y
};
#endif // D2_DEFINED_D2GfxTileRectStrc
#ifndef D2_DEFINED_D2TooltipTextStrc
#define D2_DEFINED_D2TooltipTextStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TooltipTextStrc {
    uint16_t wszString[1024];
    int nX;
    int nY;
    int nColor;
    int nCenterFlag;
    int nLoadProgress;
}; D2_PACKED_END
#endif // D2_DEFINED_D2TooltipTextStrc
#ifndef D2_DEFINED_D2WinAccountListEntry
#define D2_DEFINED_D2WinAccountListEntry
struct D2WinAccountListEntry {
    char szAccountName[52]; // strncpy 0x32 chars (AddAccount)
    struct D2WinAccountListEntry * pNext; // next entry, new entries are pushed at the head
};
#endif // D2_DEFINED_D2WinAccountListEntry
#ifndef D2_DEFINED_D2WinImageHitArea
#define D2_DEFINED_D2WinImageHitArea
struct D2WinImageHitArea {
    int nX; // left edge
    int nY; // bottom edge: hit when nY-nHeight <= y < nY
    int nWidth;
    int nHeight;
    BOOL (__stdcall *pfnOnHit)(struct D2ControlMsg *); // NULL terminates the array
};
#endif // D2_DEFINED_D2WinImageHitArea
#ifndef D2_DEFINED_D2WinListEntries
#define D2_DEFINED_D2WinListEntries
struct D2WinListEntries {
    int32_t nFontId; // font for the entries: SetAndReturnLastFont(nFontId) in Draw/AddListItem; set from *pnFontType in the ctor; was neD2FormType
    int nFontHeight; // anFontHeights[nFontId] (8/16/30/42); row pitch is nFontHeight + 2 * nRowPadding (Draw, ctor); was pDC6
    int nRowPadding; // nFontHeight >> 2 (ctor); was dwState
    int nTopIndex; // index of the first visible entry: Draw skips this many, Key scrolls it to keep nSelectedIndex in view; was dwPosX
    int nItemCount; // entry count, incremented per added entry (ctor, AddListItem); GetItemCount returns it; was dwPosY
    int nSelectedIndex; // index of pSelectedEntry; -1 after the ctor, recomputed by Key, count - 1 when AddListItem selects the new entry; was dwSizeX
    int nMaxVisibleIndex; // visible rows - 1: nSizeY / row pitch - 1 (ctor); Key keeps nSelectedIndex - nTopIndex <= this; was dwSizeY
    int nCursorFrame; // frame of the pentagram spin cursor drawn beside the selection, cycles 0..7 (Draw); was fpDraw
    int32_t nMaxTextWidth; // widest entry, updated by AddListItem
    struct D2WinListEntry * pFirstEntry; // head of the D2WinListEntry chain
    struct D2WinListEntry * pSelectedEntry;
};
#endif // D2_DEFINED_D2WinListEntries
#ifndef D2_DEFINED_D2WinListEntry
#define D2_DEFINED_D2WinListEntry
D2_PACKED_BEGIN struct __attribute__((packed)) D2WinListEntry {
    uint16_t wszText[256]; // copied by AddListItem, max 255 chars
    int32_t nTextWidth; // text width + 8 (AddListItem)
    BOOL (__stdcall *pfnOnActivate)(struct D2ControlMsg *); // called by Push (double click, with the D2ControlMsg), ListCheck and Key (hotkey match)
    int32_t nLeft;
    int32_t nRight;
    int32_t nTop;
    int32_t nBottom; // hit rect: Push tests nLeft<x<nRight, nTop<y<nBottom
    BYTE bItemFlags;
    BYTE _pad219[3];
    int32_t nUserData; // Key compares the low word with the key code
    struct D2WinListEntry * pNext;
}; D2_PACKED_END
#endif // D2_DEFINED_D2WinListEntry
#ifndef D2_DEFINED_D2WinPopupEntry
#define D2_DEFINED_D2WinPopupEntry
D2_PACKED_BEGIN struct __attribute__((packed)) D2WinPopupEntry {
    uint16_t wszText[64];
    void (__stdcall *pfnOnClick)(); // called with no arguments by HandleClick
}; D2_PACKED_END
#endif // D2_DEFINED_D2WinPopupEntry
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
#ifndef D2_DEFINED_D2WinWndHandlerStrc
#define D2_DEFINED_D2WinWndHandlerStrc
struct D2WinWndHandlerStrc {
    int32_t nType; // Handler kind, selecting the branch in RegisterWindowHandler: 0 message, 1 command, 2 key down, 3 key up.
    int32_t nMessage; // Windows message id the handler is registered for, e.g. 0x200 WM_MOUSEMOVE.
    void (__stdcall *pfnCallback)(struct D2UIMouseMsgStrc *); // Handler.
};
#endif // D2_DEFINED_D2WinWndHandlerStrc
#ifndef D2_DEFINED_DC6
#define D2_DEFINED_DC6
D2_PACKED_BEGIN struct __attribute__((packed)) DC6 {
    int nVersion;
    int nFlags;
    int nFormat;
    union {
        char nTerm[4]; // frame terminator bytes of the file header
        void * pRawData; // raw-data cel file (flags & 4): the source pixel data it was built from
    };
    int nDirections;
    int nFrames;
    struct DC6Block * pBlocks[0];
}; D2_PACKED_END
#endif // D2_DEFINED_DC6
#ifndef D2_DEFINED_DC6Block
#define D2_DEFINED_DC6Block
D2_PACKED_BEGIN struct __attribute__((packed)) DC6Block {
    int nFlip;
    int nWidth;
    int nHeight;
    int nOffsetX;
    int nOffsetY;
    int nAllocSize;
    intptr_t nNextBlock; // on disk a 32-bit field; after load the frame's 0x2c-byte renderer record (GetDC6BlockPixelData), so pointer-sized in memory
    int nLength;
    char data[0];
}; D2_PACKED_END
#endif // D2_DEFINED_DC6Block
#ifndef D2_DEFINED_FORMS_AnimFrameStrc
#define D2_DEFINED_FORMS_AnimFrameStrc
struct FORMS_AnimFrameStrc {
    struct DC6 * * ppBaseImage; // Address of a struct DC6* global (so the table sees the image once it loads). Semantically struct DC6**, but declared void* because the initializer emitter renders a double-pointer slot as (struct DC6*)&global - a hard 'cannot convert struct DC6* to struct DC6**'. Readers cast explicitly: D2WinAnimImage::Draw, DrawAnim.
    struct DC6 * * ppOverlayImage; // Second image drawn over the base, 0 when unused. void* for the same emitter reason as ppBaseImage.
    int32_t nDrawMode; // DRAWMODE passed to DrawImage for the overlay (row[2])
    int32_t nFrameDelay; // Frame interval scale: (row[3] * 1000) / 25 milliseconds
};
#endif // D2_DEFINED_FORMS_AnimFrameStrc

// Functions
namespace D2Win {
// Returns the current animation state (field 0x14) from D2WinAnimImage. Validates form type is FORM_Image (2).
int32_t __fastcall GetCurrentState(::D2WinAnimImage * pAnimImage);
BOOL __fastcall TryAdvanceToPlaying(::D2WinAnimImage * pAnimImage);
BOOL __fastcall Draw(::D2WinAnimImage * pAnimImage);
BOOL __stdcall Push(struct D2ControlMsg * pControlMsg);
BOOL __stdcall SetAnimate(::D2WinAnimImage * pAnimImage, BOOL bAnimate);
::D2WinAnimImage * __fastcall D2WinAnimImage(int32_t nPosX, int32_t nPosY, int32_t nSizeX, int32_t nSizeY, struct DC6 * pDC6, int32_t nStaticFrameDelay, OnPress pfnOnPress, struct FORMS_AnimFrameStrc * pAnimFrames, DRAWMODE eDrawMode, fpD2WinAnimImageNotify pfnOnStateChange);
} // namespace D2Win
namespace D2Win::D2GFX {
BOOL __stdcall CreateWindowWithChecks(BOOL bWindowed, int32_t nResolutionMode);
int __stdcall InitSetWndProcBGlobalPointer(::WndProcB pWndProcB);
BOOL __stdcall UIInit();
BOOL __stdcall ShutdownSpriteCacheAndWindow();
DWORD __stdcall BeginCutSceneAtResolutionMode0();
void __stdcall SetResolutionModeWithEndCutScene(int32_t nResolutionMode);
BOOL __stdcall SetVideoMode(int32_t nResolutionMode);
} // namespace D2Win::D2GFX
namespace D2Win::Src::D2Comp {
void __stdcall DestroyCompositeUnit(struct D2CharSelCompStrc * pCharSel, int32_t bUnlink);
void __stdcall SetUnitDisplayStrings(struct D2CharSelCompStrc * pCompUnit, uint16_t * wszText1, uint16_t * wszText2, uint16_t * wszText3, uint16_t * wszText4, int32_t nDisplayFlags, int32_t nExtraData);
BOOL __fastcall SetAnimationMode(struct D2CharSelCompStrc * pCompUnit, int32_t nAnimMode);
void __stdcall SetSelectionAndAuraImages(struct DC6 * pDC6, struct DC6 * pDC62);
void __stdcall CreateCompositeUnit(struct D2CharSelCompStrc * pCompUnit, uint32_t nPlayerClassId, uint32_t nAnimMode, uint8_t * pbyEquipSlots, char * szText);
void __stdcall FreeAllCompositeUnits();
void __stdcall SetAnimationSpeed(struct D2CharSelCompStrc * pCompUnit, uint8_t bySpeed);
int __stdcall GetNumFrames(struct D2CharSelCompStrc * pCompUnit);
void __stdcall SetCurrentFrame(struct D2CharSelCompStrc * pCompUnit, uint32_t nTargetFrame);
void __stdcall SetScreenX(struct D2CharSelCompStrc * pCompUnit, int32_t nScreenX);
void __stdcall SetScreenY(struct D2CharSelCompStrc * pCompUnit, int32_t nScreenY);
uint32_t __stdcall GetFlags(struct D2CharSelCompStrc * pCompUnit);
void __stdcall SetFlags(struct D2CharSelCompStrc * pCharSel, uint32_t dwFlags);
char * __stdcall GetTitlePrefix(uint32_t nCharClass, uint32_t nTitleRank, int32_t bExpansion);
struct D2CharSelCompStrc * __stdcall AllocCharSelectComponent(uint32_t nPlayerClassId, int32_t nAnimMode, uint8_t * pbyEquipSlots, char * szText);
} // namespace D2Win::Src::D2Comp
namespace D2Win::Src::D2WinAccountList {
BOOL __stdcall Push(struct D2ControlMsg * pControlMsg);
BOOL __fastcall Draw(::D2WinAccountList * pAccountList);
::D2WinAccountList * __fastcall D2WinAccountList(int32_t nPosX, int32_t nPosY, int32_t nSizeX, int32_t nSizeY, int32_t nUserData, uint32_t * pdwFontData);
} // namespace D2Win::Src::D2WinAccountList
namespace D2Win::Src::D2WinArchive {
struct DC6 * __fastcall ImageLoadDC6(char * szFilename, BOOL bUseDccExtension);
void __fastcall ImageFreeImage(struct DC6 * pDC6);
BOOL MessageBoxAInsertExpansionDisc();
BOOL __stdcall MessageBoxAInsertPlayDisc();
BOOL __stdcall MPQLoadAllDataMpqFiles();
struct D2PoolManagerStrc * __stdcall GetMemoryPool();
uint32_t __stdcall GetArchiveHandle();
BOOL __fastcall MPQLoadVideoMpqFiles(::fpRequiredUserAction nfpRequiredUserAction, int32_t nZero, BOOL bExpansion);
void __stdcall MPQUnloadAllMediaMpqFiles();
void __stdcall MPQUnloadAllDataMpqFiles();
BOOL __fastcall MPQLoadAllMediaMpqFiles(::fpRequiredUserAction fpInsertPlayCd, ::fpRequiredUserAction fpInsertExpansionCd, int32_t nZero, struct D2IniConfigStrc * D2IniData);
} // namespace D2Win::Src::D2WinArchive
namespace D2Win::Src::D2WinButton {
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
} // namespace D2Win::Src::D2WinButton
namespace D2Win::Src::D2WinEditBox {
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
} // namespace D2Win::Src::D2WinEditBox
namespace D2Win::Src::D2WinFont {
void __stdcall FreeFontCache();
int32_t __fastcall GetStringPixelWidthN(uint16_t * pwszString, int32_t nMaxChars);
int32_t __fastcall DrawText0(uint16_t * wszText);
uint32_t __stdcall GetCurrentFontHeight();
void __fastcall DrawVerticalCroppedText(uint16_t * wszText, int32_t nX, uint32_t nY, int32_t nUnused, int32_t nCropStartY, int32_t nCropHeight);
void __fastcall TextTooltipSetAttributes(uint16_t * wszBuffer, int32_t nTooltipX, int32_t nTooltipY, int32_t nTooltipColor, int32_t nCenterFlag);
// Sets tooltip attributes (text, position, size, alignment) and custom field 0x810. Wrapper around TextTooltipSetAttributes.
void __fastcall SetTooltipAttributesWithCustomField(uint16_t * wszText, int32_t nX, int32_t nY, int32_t nColor, int32_t nAlignment, int32_t nBarFill);
void __fastcall D2WinFontDrawText(uint16_t * wMessage, int32_t nX, int32_t nY, int32_t dwColor, BOOL bMultiLineCenter);
void __fastcall DrawTextWithBackgroundRect(uint16_t * wszText, uint32_t nX, int32_t nY, DWORD dwBackgroundColor, DRAWMODE eDrawMode, GLOBALPALLETE eGlobalPalette);
void __fastcall TextCalcTextDimensions(uint16_t * szBuffer, int * nSizeX, int * nSizeY);
BOOL __fastcall IsFontCharacterValid(char nCharCode);
void __fastcall ImageDrawDC6ImageOnScreen(struct DC6 * pDC6, int32_t nPosX, int32_t nPoxY, int32_t nAlignment, DRAWMODE eDrawMode, GLOBALPALLETE nGlobalPaletteShift);
void __fastcall FreeWordWrapList(void * * ppNodeList);
struct D2TextLineStrc * __fastcall WordWrapString(uint16_t * wszText, int * pnLineCount, int32_t nMaxWidth);
int32_t __fastcall SetAndReturnLastFont(int32_t nFontId);
void __stdcall DrawUnitNameUnderCursor();
} // namespace D2Win::Src::D2WinFont
namespace D2Win::Src::D2WinImage {
void __fastcall SetTextW(::D2WinTextBox * pTextBox, uint16_t * wszText);
BOOL __stdcall SetPosition(::D2WinImage * pImage, int32_t nPosX, int32_t nPosY);
BOOL __stdcall SetFrame(::D2WinImage * pImage, int32_t nFrame);
BOOL __stdcall SetDrawModeSolid(::D2WinImage * pImage, DRAWMODE eDrawModeIgnored);
int __stdcall GetFrameCount(::D2WinImage * pImage);
BOOL __fastcall Draw(::D2WinImage * pImage);
BOOL __fastcall Draw(struct D2WinImageEx * pImageEx);
BOOL __stdcall Push(struct D2ControlMsg * pControlMsg);
::D2WinImage * __fastcall D2WinImage(int32_t nPosX, int32_t nPosY, int32_t nSizeX, int32_t nSizeY, struct DC6 * pDC6, OnPress pfnOnPress, struct D2WinImageHitArea * pHitAreas, ::Key pKey);
} // namespace D2Win::Src::D2WinImage
namespace D2Win::Src::D2WinList {
BOOL __fastcall Draw(::D2WinList * pList);
BOOL __stdcall Push(struct D2ControlMsg * pControlMsg);
BOOL __stdcall ListCheck(struct D2ControlMsg * pList);
BOOL __stdcall Key(struct D2ControlMsg * pControlMsg);
::D2WinList * __fastcall D2WinList(int32_t nPosX, int32_t nPosY, int32_t nSizeX, int32_t nSizeY, int * pnItemArray, int * pnFontType);
} // namespace D2Win::Src::D2WinList
namespace D2Win::Src::D2WinMain {
// Sets gnWindowInitState background DC6 pointer, returns 1
BOOL __stdcall SetBackgroundDC6(struct DC6 * pBackgroundDC6);
// Sets gpCursorDC6 cursor DC6 pointer, returns 1
BOOL __stdcall SetCursorDC6(struct DC6 * pCursorDC6);
// Sets gpfnExitCallback exit callback function pointer
void __stdcall SetExitCallback(pfnVoidNoArgCallback pfnExitCallback);
// Clears gbMessageLoopActive message loop flag to 0, returns 1
BOOL __stdcall ClearMessageLoopFlag();
// Sets control field at offset +4 to specified value, returns 1
BOOL __stdcall SetControlField4(struct D2ControlStrc * pControl, struct DC6 * dwValue);
// Sets pFormSecond to the specified control, defocusing previous control if different
BOOL __stdcall SetFocusedControl(struct D2ControlStrc * pControl);
struct D2ControlStrc * __stdcall FormsCreateAnyForm(struct FORMS_PredefinedFormStrc * pForm);
BOOL __stdcall FormsFreeAnyForm(struct D2ControlStrc * * pForm);
// Sets or clears bit 0 of control flags (offset +8), controlling visibility/enabled state
void __fastcall SetControlVisible(struct D2ControlStrc * pControl, BOOL bVisible);
// Returns bit 0 of control flags (offset +8), checking visibility/enabled state. Halts on null pointer.
BOOL __fastcall GetControlVisible(struct D2ControlStrc * pControl);
void __fastcall SetControlActive(struct D2ControlStrc * pControl, BOOL bActive);
// Tests if the current mouse position (gptMouse) is inside the specified RECT using PtInRect
BOOL __stdcall TestMouseInRect(RECT * pRect);
void __stdcall RendererDrawOutOfGameScene();
// Sets gbCursorVisible cursor visibility flag
void __stdcall SetCursorVisible(BOOL bVisible);
void __stdcall SetUnsetFlag0x08(struct D2ControlStrc * pControl, int32_t bSet);
// Sets pFormFourth global to the specified control
void __stdcall ControlSetEscapeButton(struct D2ControlStrc * pButton);
BOOL __stdcall FormsSetGlobalFormImage(struct D2ControlStrc * pControl, int32_t nInitialFormState);
// Returns first element from linked list (dereferences pointer if non-null)
eD2FormType __stdcall ControlGetType(struct D2ControlStrc * pControl);
BOOL __stdcall PreSetupBeforeCreatingWindow(HINSTANCE hInstance, eD2RendererMode eRenderedMode, BOOL bWindowed, BOOL bDontUseCompression);
BOOL __stdcall FreeInGameGFX();
BOOL __stdcall MessagePump(pfnFramePump pfnFrameCallback);
void __stdcall TakeScreenshot();
} // namespace D2Win::Src::D2WinMain
namespace D2Win::Src::D2WinPalette {
uint8_t * __fastcall GetActPalettePointer(int32_t nPaletteIndex);
void __stdcall DrawSetOrReloadPalleteMain();
void __fastcall SetPaletteIndex(int32_t bEnableGammaShift);
uint8_t __stdcall GetColorFromCurrentPallete(uint8_t nRed, uint8_t nGreen, uint8_t nBlue);
void __fastcall CopyPalette(void * pDest);
BOOL __fastcall LoadActPalette(uint8_t nAct);
int __stdcall LoadPalette(char * szDatFile, char * szPl2File);
void __fastcall SetCompactLineSpacing(BOOL bCompactLineSpacingMode);
} // namespace D2Win::Src::D2WinPalette
namespace D2Win::Src::D2WinPopup {
BOOL __fastcall DrawEx(::D2WinPopup * pPopup);
BOOL __fastcall Draw(::D2WinPopup * pPopup);
void __stdcall D2WinPopup();
} // namespace D2Win::Src::D2WinPopup
namespace D2Win::Src::D2WinProgressBar {
BOOL __fastcall Draw(::D2WinProgressBar * pProgressBar);
::D2WinProgressBar * __fastcall D2WinProgressBar(int32_t dwPosX, int32_t dwPosY, int32_t dwSizeX, int32_t dwSizeY);
} // namespace D2Win::Src::D2WinProgressBar
namespace D2Win::Src::D2WinScrollbar {
BOOL __stdcall Push(struct D2ControlMsg * pScrollbar);
BOOL __stdcall Mouse(struct D2ControlMsg * pScrollbar);
BOOL __fastcall Draw(::D2WinScrollbar * pScrollbar);
::D2WinScrollbar * __fastcall D2WinScrollbar(int32_t nPosX, int32_t nPosY, int32_t nSizeX, int32_t nSizeY, struct DC6 * pDC6, OnPress pfnOnPress);
} // namespace D2Win::Src::D2WinScrollbar
namespace D2Win::Src::D2WinSmack {
char * __stdcall D2CompGetTitleFromProgress(int nCharClass, int32_t nActsCompleted, int32_t bHardcore, int32_t bIsExpansion);
BOOL __stdcall LoadAndDecodeSmacker(::D2WinSmack * pSmack, char * szFilePath, int32_t nFlags);
BOOL __stdcall CloseAndDeleteFile(::D2WinSmack * pSmack);
BOOL __fastcall Draw(::D2WinSmack * pSmack);
BOOL __stdcall Push(struct D2ControlMsg * pControlMsg);
::D2WinSmack * __fastcall D2WinSmack(int32_t nPosX, int32_t nPosY, int32_t nWidth, int32_t nHeight, OnPress pfnOnPress);
} // namespace D2Win::Src::D2WinSmack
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
} // namespace D2Win::Src::D2WinTextBox
namespace D2Win::Src::D2WinTimer {
void __fastcall DisableSpaceKey(::D2WinTimer * pTimer);
BOOL __fastcall DrawEx(::D2WinTimer * pTimer);
BOOL __stdcall Key(struct D2ControlMsg * pTimer);
::D2WinTimer * __fastcall D2WinTimer(int32_t nTimeoutInSeconds, OnPress pfnOnPress);
void __fastcall SetRepeating(::D2WinTimer * pTimer);
} // namespace D2Win::Src::D2WinTimer

namespace D2Win::Src::D2WinMain {
extern POINT gptMouse;
} // namespace D2Win::Src::D2WinMain
