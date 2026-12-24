#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UIMouseMsgStrc;
struct D2UnitStrc;

#ifndef D2_DEFINED_D2NpcCashTabStrc
#define D2_DEFINED_D2NpcCashTabStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2NpcCashTabStrc {
    uint16_t nTooltipStringId;
    int nTooltipX;
    int nTooltipY;
    int nDrawX;
    int nDrawY;
    int nHitBoxX1;
    int nHitBoxX2;
    int nHitBoxY1;
    int nHitBoxY2;
    int nBaseCelFrame;
    uint8_t nHitTestState;
    uint8_t bVisible;
}; D2_PACKED_END

#endif // D2_DEFINED_D2NpcCashTabStrc
namespace D2Client::UI::UseItem {

BOOL __stdcall TextHandleMouseMove();
void __fastcall TextHandleItemUse(int32_t nMouseX, int32_t nMouseY);
void __stdcall InputUseItemClick(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputUseItemPassthrough(struct D2UIMouseMsgStrc * pMsg);
void __stdcall TextDrawCashDisplay();
void __stdcall CloseHoradricCubeWindow();
// 1 internal function (defined in .cpp)

} // namespace D2Client::UI::UseItem