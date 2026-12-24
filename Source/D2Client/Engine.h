#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UIMouseMsgStrc;
struct D2UnitStrc;

namespace D2Client::Engine {

// Simple UI draw loop used by MessageGameLoop (clear, palette, popup/ok/cancel, cursor).
// Returns nonzero to exit.
uint32_t __stdcall GameLoopFunc(uint32_t dwUnused);
BOOL RequiredUserAction();
void __stdcall DrawPopupOk(int32_t bDiscPrompt);
void __stdcall LoaderCheckForInsertedDiscs();
void __stdcall DrawOkCancel(int32_t nFrameNumber);
void __stdcall LoaderDrawInsertDiscMessage();
void __fastcall LoaderDrawInsertDiscScreen(int32_t nUnused);
void __stdcall InputCharScreenOkDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputCharScreenOkUp(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputCharScreenOkForce(struct D2UIMouseMsgStrc * pMsg);
// Escape handler for the char-screen OK dialog: clears gbCharScreenOkPressed.
void __stdcall InputCharScreenOkCancel(struct D2UIMouseMsgStrc * pMsg);
void __stdcall LoaderDrawConnectionLostMessage();
void __stdcall LoaderDrawOkCancelButtons(int32_t nOkFrame, int32_t nCancelFrame);
void __stdcall DrawUIOkCancel();
void __fastcall LoaderDrawConnectionLostScreen(int32_t nUnused);
void __stdcall InputCharScreenDualButtonDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputCharScreenDualButtonUp(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputCharScreenDualButtonForce(struct D2UIMouseMsgStrc * pMsg);
// Escape handler for the char-screen dual-button dialog: sets gbCharScreenCancelPressed.
void __stdcall InputCharScreenDualButtonCancel(struct D2UIMouseMsgStrc * pMsg);
void __stdcall LoaderFreePopupImages();
void __fastcall LoaderSetConnectionLostFlag(BOOL bConnectionLost);
BOOL __stdcall LoaderRunInsertDiscPopup();
uint32_t __stdcall LoaderPopupGameLoopCallback(uint32_t nUnused);
BOOL __stdcall UIShowPopupDialog();
void __stdcall PreloadMonsterCofsInAdjacentRooms();
void __fastcall UpdateUnitLightRadius(struct D2UnitStrc * pUnit, int32_t nRadiusBonus);
void __fastcall SetUnitLightColor(struct D2UnitStrc * pUnit, int32_t dwRGB);
// 2 internal functions (defined in .cpp)

} // namespace D2Client::Engine