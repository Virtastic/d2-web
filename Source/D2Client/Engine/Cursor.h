#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UIMouseMsgStrc;
struct D2UnitStrc;

#ifndef D2_DEFINED_D2CursorDataStrc
#define D2_DEFINED_D2CursorDataStrc
struct D2CursorDataStrc {
    int bAnimated;
    int nFrameOffset;
    int nMaxFrames;
    int nAnimStep;
    int bKeyPressSwitch;
    void (__stdcall *pFunction)();
    char * szCursorname;
};

#endif // D2_DEFINED_D2CursorDataStrc
namespace D2Client::Cursor {

void __stdcall UIHandleCursorMouseDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall UIHandleCursorMouseMove(struct D2UIMouseMsgStrc * pMsgEvent);
void __stdcall UIHandleCursorMouseUp(struct D2UIMouseMsgStrc * pMsg);
void __fastcall SetCursorItem(struct D2UnitStrc * pUnit, int32_t nAnimFrame);
void __fastcall UISetCursorToSpecialIcon(int32_t nAnimFrame, int32_t bAltIcon);
void __fastcall ItemSetItemOnHand(struct D2UnitStrc * pUnit);
struct D2UnitStrc * __stdcall GetCursorItem();
int __fastcall UIInitCursor(int32_t nCursorType);
void __stdcall UIFreeCursor();
void __stdcall UIAnimateCursorForward();
void __stdcall UIAnimateCursorBackward();
void __stdcall UIUpdateCursorAnimation();
void __stdcall MouseDrawCursorSprite();
void __stdcall UIDrawCursorIcon();
void __stdcall DrawCursor();
int __stdcall GetMouseX();
int __stdcall GetMouseY();
void __fastcall SetMouseXY(int32_t x, int32_t y);
int __stdcall GetItemType();
void __stdcall UIHandleMousePositionUpdate(struct D2UIMouseMsgStrc * pMsg);
// 3 internal functions (defined in .cpp)

} // namespace D2Client::Cursor