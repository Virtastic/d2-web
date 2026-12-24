#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UIMouseMsgStrc;
typedef uint32_t eD2UIvars;
typedef uint32_t eD2UIvarsSetType;

namespace D2Client::UI::Help {

int32_t __stdcall GetSeenHelpMenuValue();
void __stdcall LoadBorder();
void __stdcall DrawBorderClassic();
void __stdcall DrawBorderXpac();
void __stdcall DrawYellowBullet();
void __stdcall DrawWhiteBulletClassic();
void __stdcall DrawWhiteBulletXpac();
void __stdcall DrawSellBtn();
void __stdcall DrawDarkOverlay();
void __stdcall FreeHelpBorder();
void __stdcall InputHelpCloseButtonDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall MiniPanelKey(struct D2UIMouseMsgStrc * pMsg);
void __stdcall HideMiniPanel();
void __stdcall DrawHelpButtonTooltip();
void __stdcall DrawHelpButton();
void __stdcall InputHelpScrollButtonDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputHelpScrollButtonUp(struct D2UIMouseMsgStrc * pMsg);
void __stdcall DrawHelpXpac();
void __stdcall DrawHelpClassic();
void __stdcall DrawBackgroundHelpMenu();
void __stdcall InputHelpCloseButtonUp(struct D2UIMouseMsgStrc * pMsg);
void __stdcall OnEscapeOrSpace(struct D2UIMouseMsgStrc * pMsg);
// 2 internal functions (defined in .cpp)

} // namespace D2Client::UI::Help