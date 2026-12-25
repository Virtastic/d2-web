#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UIMouseMsgStrc;

namespace D2Client::UI::MiniPanel {

void __stdcall SetGlobalAlwaysRun();
void __stdcall UpdateGlobalAlwaysRun();
BOOL __stdcall IsLeftScreenOpen();
BOOL __stdcall IsRightScreenOpen();
int __fastcall IsCheckedAndNotTrading(int bCheckTradeFlag);
void __stdcall InputMiniPanelMouseUp(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputMiniPanelMouseDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall Init();
void __stdcall Shutdown();
BOOL __fastcall IsMouseInArea(int32_t nMouseX, int32_t nMouseY);
void __stdcall InitMiniPanel();
BOOL __stdcall WaypointIsMouseInMiniPanel();
void __stdcall DrawMiniPanel();
// 5 internal functions (defined in .cpp)

} // namespace D2Client::UI::MiniPanel