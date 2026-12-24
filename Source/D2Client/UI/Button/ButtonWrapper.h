#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct ButtonImplementation;
struct ButtonWrapper;
struct D2UIMouseMsgStrc;

#ifndef D2_DEFINED_ButtonImplementationVtable
#define D2_DEFINED_ButtonImplementationVtable
struct ButtonImplementationVtable {
    ::ButtonImplementation * (__thiscall *ScalarDeletingDestructor)(::ButtonImplementation *, uint32_t);
    void (__thiscall *Draw)(::ButtonImplementation *);
    int (__thiscall *OnMouseWheel)(::ButtonImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseDown)(::ButtonImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseUp)(::ButtonImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseMove)(::ButtonImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnChar)(::ButtonImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnUpArrow)(::ButtonImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnDownArrow)(::ButtonImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnRightArrow)(::ButtonImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnLeftArrow)(::ButtonImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *GetValue)(::ButtonImplementation *);
    void (__thiscall *SetAccelerator)(::ButtonImplementation *, BOOL);
};

#endif // D2_DEFINED_ButtonImplementationVtable
namespace D2Client::UI::Button::ButtonWrapper {

::ButtonWrapper * __thiscall ScalarDeletingDestructor(::ButtonWrapper * pThis, uint32_t nFlags);
int __thiscall OnMouseWheel(::ButtonWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseDown(::ButtonWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseUp(::ButtonWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseMove(::ButtonWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
void __thiscall Draw(::ButtonWrapper * pThis);
int __thiscall OnChar(::ButtonWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnDownArrow(::ButtonWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnUpArrow(::ButtonWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnRightArrow(::ButtonWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnLeftArrow(::ButtonWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall GetValue(::ButtonWrapper * pThis);
void __thiscall SetAccelerator(::ButtonWrapper * pThis, BOOL bEnable);
void __thiscall Destructor(::ButtonWrapper * pThis);

} // namespace D2Client::UI::Button::ButtonWrapper