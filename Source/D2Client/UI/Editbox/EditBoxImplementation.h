#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UIMouseMsgStrc;
struct EditBoxImplementation;
struct UIWidget;

namespace D2Client::UI::Editbox::EditBoxImplementation {

void __thiscall SetNumericOnly(::EditBoxImplementation * pThis, BOOL bNumericOnly);
void __thiscall Draw(::EditBoxImplementation * pThis);
void __thiscall SetNumber(::EditBoxImplementation * pThis, int nNumber);
void __thiscall SetText(::EditBoxImplementation * pThis, char * szText);
int __thiscall GetValue(::EditBoxImplementation * pThis);
void __thiscall GetText(::EditBoxImplementation * pThis, char * szBuffer);
int __thiscall GetRepeatDelta(::EditBoxImplementation * pThis);
int __thiscall OnMouseDown(::EditBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseWheel(::EditBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseUp(::EditBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnChar(::EditBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseMove(::EditBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnUpArrow(::EditBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnDownArrow(::EditBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
void __thiscall SetWidth(::EditBoxImplementation * pThis, int nWidth);
void __thiscall SetKeyRepeat(::EditBoxImplementation * pThis, BOOL bAllow);
int __thiscall OnRightArrow(::EditBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnLeftArrow(::EditBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
::EditBoxImplementation * __thiscall ScalarDeletingDestructor(::EditBoxImplementation * pThis, uint32_t nFlags);
void __thiscall Destructor(::EditBoxImplementation * pThis);

} // namespace D2Client::UI::Editbox::EditBoxImplementation