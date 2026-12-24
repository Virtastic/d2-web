#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UIMouseMsgStrc;
struct DC6;
struct UIWidget;
struct SpinnerImplementation;
struct SpinnerWrapper;
#ifndef D2_DEFINED_FN_fpSpinnerRepeatAction
#define D2_DEFINED_FN_fpSpinnerRepeatAction
typedef void (*fpSpinnerRepeatAction)();
#endif

struct SpinnerImplementationVtable;
struct SpinnerWrapperVtable;

#ifndef D2_DEFINED_SpinnerImplementation
#define D2_DEFINED_SpinnerImplementation
struct SpinnerImplementation {
    struct SpinnerImplementationVtable * pVtable; // virtual function table
    int (__fastcall *pfnCharFilter)(::UIWidget *, struct D2UIMouseMsgStrc *);
    uint32_t nX;
    uint32_t nY;
    int nUpButtonX; // SPINNER_IsMouseOnUpButton compares mouseX against this and this+nButtonWidth; SPINNER_Draw draws the up image at (this, nUpButtonY)
    int nUpButtonY; // bottom edge of the up button; SPINNER_IsMouseOnUpButton tests nUpButtonY-nButtonHeight < mouseY <= nUpButtonY
    int nDownButtonX; // SPINNER_IsMouseOnDownButton / SPINNER_OnMouseDown second hit-test
    int nDownButtonY;
    int bSingleStep;
    int nButtonHeight; // subtracted from nUpButtonY/nDownButtonY in both hit tests
    int nButtonWidth; // added to nUpButtonX/nDownButtonX in both hit tests
    uint32_t bHorizontal;
    int bMouseCaptured; // set by SPINNER_OnMouseDown, required and cleared by SPINNER_OnMouseUp
    int bUpPressed; // SPINNER_GetActiveButton returns 1 when set; SPINNER_Draw uses it as the up-image frame index (frame = this*2)
    int bDownPressed; // SPINNER_GetActiveButton returns 2 when set; SPINNER_Draw frame = this*2+1
    void (*pfnRepeatAction)();
    int nRepeatStep; // incremented by SPINNER_Draw before each pfnRepeatAction call; SPINNER_GetRepeatDelta scales it by the hold duration; cleared by SPINNER_OnMouseUp
    uint32_t dwPressStartTick; // GetTickCount at SPINNER_OnMouseDown; SPINNER_GetRepeatDelta measures the hold against it
    uint32_t dwLastRepeatTick; // GetTickCount of the last repeat; SPINNER_GetRepeatDelta rate-limits to 0x46 ms
    int bInRepeatAction; // reentrancy guard set around the pfnRepeatAction call in SPINNER_OnMouseDown
    struct DC6 * pDC6; // image handed to DrawImage as sGfxData.pDC6 by SPINNER_Draw
};

#endif // D2_DEFINED_SpinnerImplementation
#ifndef D2_DEFINED_SpinnerWrapper
#define D2_DEFINED_SpinnerWrapper
struct SpinnerWrapper {
    struct SpinnerWrapperVtable * pVtable; // virtual function table
    uint32_t nUnused04;
    struct SpinnerImplementation * pImplementation;
};

#endif // D2_DEFINED_SpinnerWrapper
#ifndef D2_DEFINED_SpinnerImplementationVtable
#define D2_DEFINED_SpinnerImplementationVtable
struct SpinnerImplementationVtable {
    ::SpinnerImplementation * (__thiscall *ScalarDeletingDestructor)(::SpinnerImplementation *, uint32_t);
    void (__thiscall *Draw)(::SpinnerImplementation *);
    int (__thiscall *OnMouseWheel)(::SpinnerImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseDown)(::SpinnerImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseUp)(::SpinnerImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseMove)(::SpinnerImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnChar)(::SpinnerImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnUpArrow)(::SpinnerImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnDownArrow)(::SpinnerImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnRightArrow)(::SpinnerImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnLeftArrow)(::SpinnerImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *GetValue)(::SpinnerImplementation *);
    int (__thiscall *GetRepeatDelta)(::SpinnerImplementation *);
};

#endif // D2_DEFINED_SpinnerImplementationVtable
#ifndef D2_DEFINED_SpinnerWrapperVtable
#define D2_DEFINED_SpinnerWrapperVtable
struct SpinnerWrapperVtable {
    ::SpinnerWrapper * (__thiscall *ScalarDeletingDestructor)(::SpinnerWrapper *, uint32_t);
    void (__thiscall *Draw)(::SpinnerWrapper *);
    int (__thiscall *OnMouseWheel)(::SpinnerWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseDown)(::SpinnerWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseUp)(::SpinnerWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseMove)(::SpinnerWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnChar)(::SpinnerWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnUpArrow)(::SpinnerWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnDownArrow)(::SpinnerWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnRightArrow)(::SpinnerWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnLeftArrow)(::SpinnerWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *GetValue)(::SpinnerWrapper *);
    int (__thiscall *GetRepeatDelta)(::SpinnerWrapper *, int);
};

#endif // D2_DEFINED_SpinnerWrapperVtable
namespace D2Client::UI::Spinner::SpinnerWrapper {

::SpinnerWrapper * __thiscall ScalarDeletingDestructor(::SpinnerWrapper * pThis, uint32_t nFlags);
int __thiscall OnMouseWheel(::SpinnerWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseDown(::SpinnerWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseUp(::SpinnerWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseMove(::SpinnerWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
void __thiscall Draw(::SpinnerWrapper * pThis);
int __thiscall OnChar(::SpinnerWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnDownArrow(::SpinnerWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnUpArrow(::SpinnerWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnRightArrow(::SpinnerWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnLeftArrow(::SpinnerWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall GetValue(::SpinnerWrapper * pThis);
int __thiscall GetRepeatDelta(::SpinnerWrapper * pThis, int nUnused);
void __thiscall Destructor(::SpinnerWrapper * pThis);

} // namespace D2Client::UI::Spinner::SpinnerWrapper