#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct ButtonImplementation;
struct D2UIMouseMsgStrc;

namespace D2Client::UI::Button::ButtonImplementation {

int __thiscall GetValue(::ButtonImplementation * pThis);
void __thiscall SetAccelerator(::ButtonImplementation * pThis, BOOL bEnable);
int __thiscall OnMouseDown(::ButtonImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseUp(::ButtonImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnChar(::ButtonImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseMove(::ButtonImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnUpArrow(::ButtonImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnDownArrow(::ButtonImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnRightArrow(::ButtonImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnLeftArrow(::ButtonImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseWheel(::ButtonImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
::ButtonImplementation * __thiscall ScalarDeletingDestructor(::ButtonImplementation * pThis, uint32_t nFlags);
void __thiscall Draw(::ButtonImplementation * pThis);

} // namespace D2Client::UI::Button::ButtonImplementation