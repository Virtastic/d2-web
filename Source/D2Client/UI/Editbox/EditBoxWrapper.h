#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UIMouseMsgStrc;
struct UIWidget;
struct EditBoxImplementation;
struct EditBoxWrapper;

struct EditBoxImplementationVtable;
struct EditBoxWrapperVtable;

#ifndef D2_DEFINED_EditBoxImplementation
#define D2_DEFINED_EditBoxImplementation
D2_PACKED_BEGIN struct __attribute__((packed)) EditBoxImplementation {
    struct EditBoxImplementationVtable * pVtable; // virtual function table
    int (__fastcall *pfnCharFilter)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int nPosX;
    int nPosY;
    int nTextX;
    int nTextY;
    int nWidth;
    int nMaxLines;
    int bNumericOnly;
    int bAllowKeyRepeat;
    uint16_t * wszString;
    uint16_t * wszScratch;
    int nMaxValue;
    uint16_t nMaxLength;
    int nCursorPos;
    int nTextLength;
    uint32_t bHasFocus;
    int (*pfnOnEnter)();
    uint32_t nBlinkTick;
    uint32_t bCursorVisible;
    int nFont;
    int * pDC6;
    int bDrawFrame;
}; D2_PACKED_END

#endif // D2_DEFINED_EditBoxImplementation
#ifndef D2_DEFINED_EditBoxWrapper
#define D2_DEFINED_EditBoxWrapper
struct EditBoxWrapper {
    struct EditBoxWrapperVtable * pVtable; // virtual function table
    uint32_t nUnused04;
    struct EditBoxImplementation * pImplementation;
};

#endif // D2_DEFINED_EditBoxWrapper
#ifndef D2_DEFINED_EditBoxImplementationVtable
#define D2_DEFINED_EditBoxImplementationVtable
struct EditBoxImplementationVtable {
    ::EditBoxImplementation * (__thiscall *ScalarDeletingDestructor)(::EditBoxImplementation *, uint32_t);
    void (__thiscall *Draw)(::EditBoxImplementation *);
    int (__thiscall *OnMouseWheel)(::EditBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseDown)(::EditBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseUp)(::EditBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseMove)(::EditBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnChar)(::EditBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnUpArrow)(::EditBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnDownArrow)(::EditBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnRightArrow)(::EditBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnLeftArrow)(::EditBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *GetValue)(::EditBoxImplementation *);
    void (__thiscall *GetText)(::EditBoxImplementation *, char *);
    int (__thiscall *GetRepeatDelta)(::EditBoxImplementation *);
    void (__thiscall *SetText)(::EditBoxImplementation *, char *);
    void (__thiscall *SetNumber)(::EditBoxImplementation *, int);
    void (__thiscall *SetWidth)(::EditBoxImplementation *, int);
    void (__thiscall *SetKeyRepeat)(::EditBoxImplementation *, BOOL);
    void (__thiscall *SetNumericOnly)(::EditBoxImplementation *, BOOL);
};

#endif // D2_DEFINED_EditBoxImplementationVtable
#ifndef D2_DEFINED_EditBoxWrapperVtable
#define D2_DEFINED_EditBoxWrapperVtable
struct EditBoxWrapperVtable {
    ::EditBoxWrapper * (__thiscall *ScalarDeletingDestructor)(::EditBoxWrapper *, uint32_t);
    void (__thiscall *Draw)(::EditBoxWrapper *);
    int (__thiscall *OnMouseWheel)(::EditBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseDown)(::EditBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseUp)(::EditBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseMove)(::EditBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnChar)(::EditBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnUpArrow)(::EditBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnDownArrow)(::EditBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnRightArrow)(::EditBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnLeftArrow)(::EditBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *GetValue)(::EditBoxWrapper *);
    int (__thiscall *GetRepeatDelta)(::EditBoxWrapper *, int);
    void (__thiscall *SetText)(::EditBoxWrapper *, char *);
    void (__thiscall *SetNumber)(::EditBoxWrapper *, int);
    void (__thiscall *GetText)(::EditBoxWrapper *, char *);
    void (__thiscall *SetWidth)(::EditBoxWrapper *, int);
    void (__thiscall *SetKeyRepeat)(::EditBoxWrapper *, BOOL);
    void (__thiscall *SetNumericOnly)(::EditBoxWrapper *, BOOL);
};

#endif // D2_DEFINED_EditBoxWrapperVtable
namespace D2Client::UI::Editbox::EditBoxWrapper {

::EditBoxWrapper * __thiscall ScalarDeletingDestructor(::EditBoxWrapper * pThis, uint32_t nFlags);
int __thiscall OnMouseWheel(::EditBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseDown(::EditBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseUp(::EditBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseMove(::EditBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
void __thiscall Draw(::EditBoxWrapper * pThis);
int __thiscall OnChar(::EditBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnDownArrow(::EditBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnUpArrow(::EditBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnRightArrow(::EditBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnLeftArrow(::EditBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall GetValue(::EditBoxWrapper * pThis);
int __thiscall GetRepeatDelta(::EditBoxWrapper * pThis, int nUnused);
// Forwards SetNumber to the wrapped EditBoxImplementation.
void __thiscall SetNumber(::EditBoxWrapper * pThis, int nNumber);
// Forwards SetText to the wrapped EditBoxImplementation.
void __thiscall SetText(::EditBoxWrapper * pThis, char * szText);
void __thiscall GetText(::EditBoxWrapper * pThis, char * szBuffer);
void __thiscall SetWidth(::EditBoxWrapper * pThis, int nWidth);
void __thiscall SetKeyRepeat(::EditBoxWrapper * pThis, BOOL bAllow);
void __thiscall SetNumericOnly(::EditBoxWrapper * pThis, BOOL bNumericOnly);
// Wrapper destructor for EditBoxWrapper; resets vtable, destroys owned implementation, then falls back to ButtonWrapper base cleanup.
void __thiscall Destructor(::EditBoxWrapper * pThis);

} // namespace D2Client::UI::Editbox::EditBoxWrapper