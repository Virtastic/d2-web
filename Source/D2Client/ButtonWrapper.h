#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct ButtonImplementationVtable;
struct D2UIMouseMsgStrc;
struct UIWidget;
struct ButtonWrapper;

struct ButtonWrapperVtable;

#ifndef D2_DEFINED_ButtonImplementation
#define D2_DEFINED_ButtonImplementation
D2_PACKED_BEGIN struct __attribute__((packed)) ButtonImplementation {
    struct ButtonImplementationVtable * pVtable; // virtual function table
    int (__fastcall *pfnCharFilter)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int nPosX;
    int nPosY;
    uint32_t nUnused10;
    uint32_t nUnused14;
    int nHeight;
    int nWidth;
    int bPressed;
    int bAcceptEnterKey;
    int (*pfnOnActivate)();
    int nActivationState;
    uint16_t nFrameBase;
    int nButtonKind;
}; D2_PACKED_END

#endif // D2_DEFINED_ButtonImplementation
#ifndef D2_DEFINED_ButtonWrapper
#define D2_DEFINED_ButtonWrapper
struct ButtonWrapper {
    struct ButtonWrapperVtable * pVtable; // virtual function table
    uint32_t nUnused04;
    struct ButtonImplementation * pImplementation;
};

#endif // D2_DEFINED_ButtonWrapper
#ifndef D2_DEFINED_ButtonWrapperVtable
#define D2_DEFINED_ButtonWrapperVtable
struct ButtonWrapperVtable {
    ::ButtonWrapper * (__thiscall *ScalarDeletingDestructor)(::ButtonWrapper *, uint32_t);
    void (__thiscall *Draw)(::ButtonWrapper *);
    int (__thiscall *OnMouseWheel)(::ButtonWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseDown)(::ButtonWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseUp)(::ButtonWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseMove)(::ButtonWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnChar)(::ButtonWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnUpArrow)(::ButtonWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnDownArrow)(::ButtonWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnRightArrow)(::ButtonWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnLeftArrow)(::ButtonWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *GetValue)(::ButtonWrapper *);
    void (__thiscall *SetAccelerator)(::ButtonWrapper *, BOOL);
};

#endif // D2_DEFINED_ButtonWrapperVtable