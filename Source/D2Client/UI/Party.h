#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2RosterStrc;
struct D2UIMouseMsgStrc;
struct D2UiPartyStrc;
struct DC6;

namespace D2Client::UI::Party {

void __stdcall SetPartyColors();
void __stdcall SetRedToBlack();
void __stdcall DrawPartyPanelBackground();
void __stdcall FreeAllUiParty();
void __thiscall DrawPartyButtonLabelText(int32_t eButtonType, int32_t nBaseY, int32_t bHostileMode, uint16_t nPartyId);
void __stdcall DrawPartyLeaveButton();
void __stdcall DrawPlayerNameInParty();
void __stdcall ResetPartyUi();
void __stdcall DrawPartyButtons(struct D2UiPartyStrc * pUiParty);
void __stdcall DrawPartyAcceptButton();
void __stdcall SetEachPlayerRosterGlobalPartyId();
BOOL __stdcall CheckMouseInRectangle(int32_t nX, int32_t nY, int32_t nWidth, int32_t nHeight);
int32_t __fastcall CalcCenteredTextXPosition(uint16_t nLocaleId, int32_t nCenterX);
void __stdcall DrawPartyWindowII();
void __stdcall HandlePartyButtonTooltips();
void __stdcall InputPartyScreenLeftClick(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputPartyScreenMouseUp(struct D2UIMouseMsgStrc * pMsg);
void __stdcall LoadPartyDC6();
void __stdcall FreePartyDC6();
void __stdcall DrawPartyMembers();
void __stdcall DrawPartyWindow();
// 13 internal functions (defined in .cpp)

} // namespace D2Client::UI::Party