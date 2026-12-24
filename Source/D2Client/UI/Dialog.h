#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DialogStrc;
struct D2DialogStringData;
struct D2UIMouseMsgStrc;
struct UIWidget;
#ifndef D2_DEFINED_FN_fpDialogFunc
#define D2_DEFINED_FN_fpDialogFunc
typedef int (__stdcall *fpDialogFunc)();
#endif

struct UIWidget;
struct UIWidgetVtable;

#ifndef D2_DEFINED_D2DialogSubStrc
#define D2_DEFINED_D2DialogSubStrc
struct D2DialogSubStrc {
    struct UIWidget * pWidget;
    struct D2DialogSubStrc * pNext;
};

#endif // D2_DEFINED_D2DialogSubStrc
#ifndef D2_DEFINED_UIWidget
#define D2_DEFINED_UIWidget
struct UIWidget {
    struct UIWidgetVtable * pVtable;
    int (__fastcall *pfnCharFilter)(::UIWidget *, struct D2UIMouseMsgStrc *);
};

#endif // D2_DEFINED_UIWidget
#ifndef D2_DEFINED_UIWidgetVtable
#define D2_DEFINED_UIWidgetVtable
struct UIWidgetVtable {
    ::UIWidget * (__thiscall *ScalarDeletingDestructor)(::UIWidget *, uint32_t);
    void (__thiscall *Draw)(::UIWidget *);
    int (__thiscall *OnMouseWheel)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseDown)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseUp)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseMove)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnChar)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnUpArrow)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnDownArrow)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnRightArrow)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnLeftArrow)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int (__thiscall *GetValue)(::UIWidget *);
};

#endif // D2_DEFINED_UIWidgetVtable
namespace D2Client::UI::Dialog {

struct D2DialogStrc * __stdcall GetActualDialog();
void __stdcall InputDialogClickHandler(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputDialogMouseUp(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputDialogMouseDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputDialogEscapeKey(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputDialogMouseWheel(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputDialogConfirm(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputDialogNavigateUp(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputDialogNavigateDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputDialogPageUp(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputDialogPageDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputDialogEnterKey(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputDialogKeyHandler(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InitSystem();
void __stdcall ShutdownSystem();
void __fastcall AllocDialogSub(struct D2DialogStrc * pDialog, void * pVtable, int32_t nUnused, int32_t nUnused2);
void __stdcall RegisterHandler();
struct D2DialogStrc * __fastcall AllocDialogStrcWithBackground(int32_t nX, int32_t nY, fpDialogFunc nfpDialogFunc, fpDialogFunc fpDialogFunc2, int32_t nBackgroundId, int32_t bBlockKeys);
struct D2DialogStrc * __fastcall AllocDialogStrc(int32_t nX, int32_t nY, fpDialogFunc fpDialogFunc1, fpDialogFunc fpDialogFunc2, int32_t bBlockKeys, int32_t nLayoutMode, int32_t nAutoLayout, int32_t nWidth, int32_t nHeight, int32_t bIgnoreEscape, int32_t bEscapeOverChat);
void __fastcall FreeDialogStrc(struct D2DialogStrc * pDialog);
void __fastcall DrawBackground(struct D2DialogStrc * pDialog);
void __fastcall SetSelectedLine(struct D2DialogStrc * pDialog, int32_t nSubIndex);
// Sets D2DialogStrc::nHighlightStyle (0x5C): 1=text highlight color, 2=animated cursor icons flanking selected line
void __fastcall SetHighlightStyle(struct D2DialogStrc * pDialog, int32_t nStyle);
void __fastcall RecalculateLayout(struct D2DialogStrc * pDialog);
int32_t __fastcall GetSelectedIndex(struct D2DialogStrc * pDialog);
int __stdcall GetDialogCounter();
void __fastcall AddStringData(struct D2DialogStrc * pDialog, uint16_t * szString, uint32_t nYPos, uint32_t nColor, int32_t nLineType, uint32_t nFont, fpDialogFunc pfnOnClick, int32_t nCallbackParam);
// 7 internal functions (defined in .cpp)

} // namespace D2Client::UI::Dialog