#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UIMouseMsgStrc;
struct UIWidget;
struct ListBoxImplementation;
struct ListBoxWrapper;
#ifndef D2_DEFINED_FN_fpListBoxItemActivated
#define D2_DEFINED_FN_fpListBoxItemActivated
typedef void (*fpListBoxItemActivated)();
#endif

struct ListBoxWrapperVtable;
struct ListBoxImplementation;

#ifndef D2_DEFINED_D2ListBoxItemStrc
#define D2_DEFINED_D2ListBoxItemStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ListBoxItemStrc {
    uint16_t wszText[6][1024]; // 6 columns of 0x400 WCHAR. strncpy(row, src, 0x3ff) then a NUL word at index 0x3ff (LISTBOX_AddItem).
    uint16_t field_0x3000; // not observed in any access
    uint32_t dwItemData;
    uint32_t dwValue;
    uint32_t dwAuxData;
}; D2_PACKED_END

#endif // D2_DEFINED_D2ListBoxItemStrc
#ifndef D2_DEFINED_ListBoxWrapper
#define D2_DEFINED_ListBoxWrapper
struct ListBoxWrapper {
    struct ListBoxWrapperVtable * pVtable; // virtual function table
    uint32_t nUnused04;
    struct ListBoxImplementation * pImplementation;
};

#endif // D2_DEFINED_ListBoxWrapper
#ifndef D2_DEFINED_ListBoxImplementationVtable
#define D2_DEFINED_ListBoxImplementationVtable
struct ListBoxImplementationVtable {
    ::ListBoxImplementation * (__thiscall *ScalarDeletingDestructor)(::ListBoxImplementation *, uint32_t);
    void (__thiscall *Draw)(::ListBoxImplementation *);
    int (__thiscall *OnMouseWheel)(::ListBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseDown)(::ListBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseUp)(::ListBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseMove)(::ListBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnChar)(::ListBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnUpArrow)(::ListBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnDownArrow)(::ListBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnRightArrow)(::ListBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnLeftArrow)(::ListBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *GetValue)(::ListBoxImplementation *);
    void (__thiscall *DrawScrollbar)(::ListBoxImplementation *);
    int (__thiscall *GetItemCount)(::ListBoxImplementation *);
    void (__thiscall *Clear)(::ListBoxImplementation *);
    void (__thiscall *AddItem)(::ListBoxImplementation *, uint16_t *, uint16_t *, uint16_t *, uint16_t *, uint16_t *, uint16_t *, uint32_t, int, BOOL, int);
};

#endif // D2_DEFINED_ListBoxImplementationVtable
#ifndef D2_DEFINED_ListBoxWrapperVtable
#define D2_DEFINED_ListBoxWrapperVtable
struct ListBoxWrapperVtable {
    ::ListBoxWrapper * (__thiscall *ScalarDeletingDestructor)(::ListBoxWrapper *, uint32_t);
    void (__thiscall *Draw)(::ListBoxWrapper *);
    int (__thiscall *OnMouseWheel)(::ListBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseDown)(::ListBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseUp)(::ListBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseMove)(::ListBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnChar)(::ListBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnUpArrow)(::ListBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnDownArrow)(::ListBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnRightArrow)(::ListBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnLeftArrow)(::ListBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *GetValue)(::ListBoxWrapper *);
    void (__thiscall *AddItem)(::ListBoxWrapper *, uint16_t *, uint16_t *, uint16_t *, uint16_t *, uint16_t *, uint16_t *, uint32_t, int, BOOL, int);
    uint32_t (__thiscall *GetItemUserData)(::ListBoxWrapper *, int);
    int (__thiscall *GetItemCount)(::ListBoxWrapper *);
    void (__thiscall *Clear)(::ListBoxWrapper *);
};

#endif // D2_DEFINED_ListBoxWrapperVtable
#ifndef D2_DEFINED_ListBoxImplementation
#define D2_DEFINED_ListBoxImplementation
D2_PACKED_BEGIN struct __attribute__((packed)) ListBoxImplementation {
    struct ListBoxImplementationVtable * pVtable;
    int (__fastcall *pfnCharFilter)(::UIWidget *, struct D2UIMouseMsgStrc *);
    D2ListBoxItemStrc aItems[128];
    int nPosX;
    int nPosY;
    int nWidth;
    int nHeight;
    int32_t nScrollTrackSegments; // LISTBOX_DrawScrollbar
    uint32_t bMouseDown; // LISTBOX_OnMouseDown
    uint32_t bScrollUpPressed; // LISTBOX_Draw
    uint32_t bScrollDownPressed; // LISTBOX_Draw / OnMouseDown - scroll-down pending flag
    uint32_t bScrollTrackPressed; // LISTBOX_OnMouseDown - scroll-track pending flag
    uint32_t nTrackPressMouseY; // LISTBOX_OnMouseDown
    int32_t nFirstVisibleIndex; // LISTBOX_DrawScrollbar
    int nPressedItemIndex; // OnMouseDown stores the hit-tested index; OnMouseUp compares it and resets it to -1
    int nSelectedIndex; // LISTBOX_GetSelectedIndex returns it; compared against -1 in AddItem/OnMouseClick
    uint32_t nTotalLineCount; // LISTBOX_AddItem increments it once per non-null column
    uint32_t nDefaultTextColor; // LISTBOX_AddItem - default value used when bUseDefaultValue
    uint32_t nDefaultFont; // LISTBOX_Draw
    uint16_t nItemCount;
    void (*pfnOnItemActivated)();
    int nVisibleRows;
    int32_t nThumbStartSegment; // LISTBOX_DrawScrollbar
    int32_t nThumbEndSegment; // LISTBOX_DrawScrollbar
    int nScrollBarX; // DrawScrollbar; hit-test left/x origin in IsMouseOnScrollUp/Down/Track, HitTestItem, Draw
    int nScrollBarY; // DrawScrollbar; hit-test top/y origin in IsMouseOnScrollUp/Down/Track, Draw
    uint32_t nScrollBarTileCount; // IsMouseOnScrollDown / Draw
    int nLineHeight;
    int nItemSpacing;
    uint32_t nScrollRepeatCount; // LISTBOX_Draw
    uint32_t nDrawCount;
}; D2_PACKED_END

#endif // D2_DEFINED_ListBoxImplementation
namespace D2Client::UI::ListBox::ListBoxWrapper {

::ListBoxWrapper * __thiscall ScalarDeletingDestructor(::ListBoxWrapper * pThis, uint32_t nFlags);
int __thiscall OnDownArrow(::ListBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnUpArrow(::ListBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnRightArrow(::ListBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnLeftArrow(::ListBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseDown(::ListBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseUp(::ListBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseMove(::ListBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnChar(::ListBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall GetValue(::ListBoxWrapper * pThis);
void __thiscall Draw(::ListBoxWrapper * pThis);
void __thiscall AddItem(::ListBoxWrapper * pThis, uint16_t * wszLine0, uint16_t * wszLine1, uint16_t * wszLine2, uint16_t * wszLine3, uint16_t * wszLine4, uint16_t * wszLine5, uint32_t dwItemData, int nColor, BOOL bUseDefaultColor, int nFont);
uint32_t __thiscall GetItemUserData(::ListBoxWrapper * pThis, int nIndex);
int __thiscall GetItemCount(::ListBoxWrapper * pThis);
void __thiscall Clear(::ListBoxWrapper * pThis);
int __thiscall OnMouseWheel(::ListBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
void __thiscall Destructor(::ListBoxWrapper * pThis);
::ListBoxWrapper * __thiscall Constructor(::ListBoxWrapper * pThis, int nPosX, int nPosY, int nWidth, int nHeight, int nItemSpacing, int nDefaultColor, int nDefaultFont, fpListBoxItemActivated pfnOnItemActivated, bool bTallRows);

} // namespace D2Client::UI::ListBox::ListBoxWrapper