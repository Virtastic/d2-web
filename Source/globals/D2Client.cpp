/**
 * Auto-generated global data definitions
 */

#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Client/UI/Panel.h"
#include "Source/D2Client/UI/UseItem.h"
#include "Source/D2Client/UI/ui.h"
#include "Source/D2Common/D2Common.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/D2ClientRoot.h"
#include "Source/D2Client/UI/Button/ButtonImplementation.h"
#include "Source/D2Client/UI/Button/ButtonWrapper.h"
#include "Source/D2Client/UI/Editbox/EditBoxImplementation.h"
#include "Source/D2Client/UI/Editbox/EditBoxWrapper.h"
#include "Source/D2Client/UI/ListBox/ListBoxImplementation.h"
#include "Source/D2Client/UI/ListBox/ListBoxWrapper.h"
#include "Source/D2Client/UI/Spinner/SpinnerImplementation.h"
#include "Source/D2Client/UI/Spinner/SpinnerWrapper.h"

// =============================================================================
// Initialized scalars
// =============================================================================

namespace D2Client::ClientModeInGame {

// =============================================================================
// Initialized scalars
// =============================================================================

} // namespace D2Client::ClientModeInGame

namespace D2Client::UI::Draw {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

D2UIFlagInitStrc g_UIFlagInitDrawMouseDown[4] = {
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x201,
        /* .pfHandler = */ &D2Client::UI::Panel::InputPanelLeftClickDown
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x202,
        /* .pfHandler = */ &D2Client::UI::Panel::InputPanelLeftClickUp
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x200,
        /* .pfHandler = */ &D2Client::UI::Panel::UpdatePanelFromMode
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x204,
        /* .pfHandler = */ &D2Client::UI::Panel::InputPanelRightClick
    }
};

D2UIFlagStrc GFX_bShowUIFlag = {};

D2UIFlagDescStrc gaUIFlagDescsClient[3] = {};

} // namespace D2Client::UI::Draw

namespace D2Client::UI::Inv {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

// =============================================================================
// Initialized scalars
// =============================================================================

int ScreenSizeY = 0x1e0;
int gnPanelOffsetX = 0;
int gnPanelOffsetY = 0;
uint32_t nScreenMode = 0;

} // namespace D2Client::UI::Inv

namespace D2Client::UI {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

void * vftable[12] = {
    (void*)&_purecall,
    (void*)&_purecall,
    (void*)&_purecall,
    (void*)&_purecall,
    (void*)&_purecall,
    (void*)&_purecall,
    (void*)&_purecall,
    (void*)&_purecall,
    (void*)&_purecall,
    (void*)&_purecall,
    (void*)&_purecall,
    (void*)&_purecall
};

} // namespace D2Client::UI

namespace D2Client::UI::Button::ButtonImplementation {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

void * vftable[13] = {
    (void*)&D2Client::UI::Button::ButtonImplementation::ScalarDeletingDestructor,
    (void*)&D2Client::UI::Button::ButtonImplementation::Draw,
    (void*)&D2Client::UI::Button::ButtonImplementation::OnMouseWheel,
    (void*)&D2Client::UI::Button::ButtonImplementation::OnMouseDown,
    (void*)&D2Client::UI::Button::ButtonImplementation::OnMouseUp,
    (void*)&D2Client::UI::Button::ButtonImplementation::OnMouseMove,
    (void*)&D2Client::UI::Button::ButtonImplementation::OnChar,
    (void*)&D2Client::UI::Button::ButtonImplementation::OnUpArrow,
    (void*)&D2Client::UI::Button::ButtonImplementation::OnDownArrow,
    (void*)&D2Client::UI::Button::ButtonImplementation::OnRightArrow,
    (void*)&D2Client::UI::Button::ButtonImplementation::OnLeftArrow,
    (void*)&D2Client::UI::Button::ButtonImplementation::GetValue,
    (void*)&D2Client::UI::Button::ButtonImplementation::SetAccelerator
};

} // namespace D2Client::UI::Button::ButtonImplementation

namespace D2Client::UI::Button::ButtonWrapper {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

void * vftable[13] = {
    (void*)&D2Client::UI::Button::ButtonWrapper::ScalarDeletingDestructor,
    (void*)&D2Client::UI::Button::ButtonWrapper::Draw,
    (void*)&D2Client::UI::Button::ButtonWrapper::OnMouseWheel,
    (void*)&D2Client::UI::Button::ButtonWrapper::OnMouseDown,
    (void*)&D2Client::UI::Button::ButtonWrapper::OnMouseUp,
    (void*)&D2Client::UI::Button::ButtonWrapper::OnMouseMove,
    (void*)&D2Client::UI::Button::ButtonWrapper::OnChar,
    (void*)&D2Client::UI::Button::ButtonWrapper::OnUpArrow,
    (void*)&D2Client::UI::Button::ButtonWrapper::OnDownArrow,
    (void*)&D2Client::UI::Button::ButtonWrapper::OnRightArrow,
    (void*)&D2Client::UI::Button::ButtonWrapper::OnLeftArrow,
    (void*)&D2Client::UI::Button::ButtonWrapper::GetValue,
    (void*)&D2Client::UI::Button::ButtonWrapper::SetAccelerator
};

} // namespace D2Client::UI::Button::ButtonWrapper

namespace D2Client::UI::Editbox::EditBoxImplementation {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

void * vftable[19] = {
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::ScalarDeletingDestructor,
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::Draw,
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::OnMouseWheel,
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::OnMouseDown,
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::OnMouseUp,
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::OnMouseMove,
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::OnChar,
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::OnUpArrow,
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::OnDownArrow,
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::OnRightArrow,
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::OnLeftArrow,
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::GetValue,
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::GetText,
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::GetRepeatDelta,
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::SetText,
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::SetNumber,
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::SetWidth,
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::SetKeyRepeat,
    (void*)&D2Client::UI::Editbox::EditBoxImplementation::SetNumericOnly
};

} // namespace D2Client::UI::Editbox::EditBoxImplementation

namespace D2Client::UI::Editbox::EditBoxWrapper {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

void * vftable[19] = {
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::ScalarDeletingDestructor,
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::Draw,
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::OnMouseWheel,
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::OnMouseDown,
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::OnMouseUp,
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::OnMouseMove,
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::OnChar,
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::OnUpArrow,
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::OnDownArrow,
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::OnRightArrow,
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::OnLeftArrow,
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::GetValue,
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::GetRepeatDelta,
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::SetText,
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::SetNumber,
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::GetText,
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::SetWidth,
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::SetKeyRepeat,
    (void*)&D2Client::UI::Editbox::EditBoxWrapper::SetNumericOnly
};

} // namespace D2Client::UI::Editbox::EditBoxWrapper

namespace D2Client::UI::Spinner::SpinnerImplementation {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

void * vftable[13] = {
    (void*)&D2Client::UI::Spinner::SpinnerImplementation::ScalarDeletingDestructor,
    (void*)&D2Client::UI::Spinner::SpinnerImplementation::Draw,
    (void*)&D2Client::UI::Spinner::SpinnerImplementation::OnMouseWheel,
    (void*)&D2Client::UI::Spinner::SpinnerImplementation::OnMouseDown,
    (void*)&D2Client::UI::Spinner::SpinnerImplementation::OnMouseUp,
    (void*)&D2Client::UI::Spinner::SpinnerImplementation::OnMouseMove,
    (void*)&D2Client::UI::Spinner::SpinnerImplementation::OnChar,
    (void*)&D2Client::UI::Spinner::SpinnerImplementation::OnUpArrow,
    (void*)&D2Client::UI::Spinner::SpinnerImplementation::OnDownArrow,
    (void*)&D2Client::UI::Spinner::SpinnerImplementation::OnRightArrow,
    (void*)&D2Client::UI::Spinner::SpinnerImplementation::OnLeftArrow,
    (void*)&D2Client::UI::Spinner::SpinnerImplementation::GetValue,
    (void*)&D2Client::UI::Spinner::SpinnerImplementation::GetRepeatDelta
};

} // namespace D2Client::UI::Spinner::SpinnerImplementation

namespace D2Client::UI::Spinner::SpinnerWrapper {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

void * vftable[13] = {
    (void*)&D2Client::UI::Spinner::SpinnerWrapper::ScalarDeletingDestructor,
    (void*)&D2Client::UI::Spinner::SpinnerWrapper::Draw,
    (void*)&D2Client::UI::Spinner::SpinnerWrapper::OnMouseWheel,
    (void*)&D2Client::UI::Spinner::SpinnerWrapper::OnMouseDown,
    (void*)&D2Client::UI::Spinner::SpinnerWrapper::OnMouseUp,
    (void*)&D2Client::UI::Spinner::SpinnerWrapper::OnMouseMove,
    (void*)&D2Client::UI::Spinner::SpinnerWrapper::OnChar,
    (void*)&D2Client::UI::Spinner::SpinnerWrapper::OnUpArrow,
    (void*)&D2Client::UI::Spinner::SpinnerWrapper::OnDownArrow,
    (void*)&D2Client::UI::Spinner::SpinnerWrapper::OnRightArrow,
    (void*)&D2Client::UI::Spinner::SpinnerWrapper::OnLeftArrow,
    (void*)&D2Client::UI::Spinner::SpinnerWrapper::GetValue,
    (void*)&D2Client::UI::Spinner::SpinnerWrapper::GetRepeatDelta
};

} // namespace D2Client::UI::Spinner::SpinnerWrapper

namespace D2Client::UI::ListBox::ListBoxWrapper {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

void * vftable[16] = {
    (void*)&D2Client::UI::ListBox::ListBoxWrapper::ScalarDeletingDestructor,
    (void*)&D2Client::UI::ListBox::ListBoxWrapper::Draw,
    (void*)&D2Client::UI::ListBox::ListBoxWrapper::OnMouseWheel,
    (void*)&D2Client::UI::ListBox::ListBoxWrapper::OnMouseDown,
    (void*)&D2Client::UI::ListBox::ListBoxWrapper::OnMouseUp,
    (void*)&D2Client::UI::ListBox::ListBoxWrapper::OnMouseMove,
    (void*)&D2Client::UI::ListBox::ListBoxWrapper::OnChar,
    (void*)&D2Client::UI::ListBox::ListBoxWrapper::OnUpArrow,
    (void*)&D2Client::UI::ListBox::ListBoxWrapper::OnDownArrow,
    (void*)&D2Client::UI::ListBox::ListBoxWrapper::OnRightArrow,
    (void*)&D2Client::UI::ListBox::ListBoxWrapper::OnLeftArrow,
    (void*)&D2Client::UI::ListBox::ListBoxWrapper::GetValue,
    (void*)&D2Client::UI::ListBox::ListBoxWrapper::AddItem,
    (void*)&D2Client::UI::ListBox::ListBoxWrapper::GetItemUserData,
    (void*)&D2Client::UI::ListBox::ListBoxWrapper::GetItemCount,
    (void*)&D2Client::UI::ListBox::ListBoxWrapper::Clear
};

} // namespace D2Client::UI::ListBox::ListBoxWrapper

namespace D2Client::UI::ListBox::ListBoxImplementation {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

void * vftable[16] = {
    (void*)&D2Client::UI::ListBox::ListBoxImplementation::ScalarDeletingDestructor,
    (void*)&D2Client::UI::ListBox::ListBoxImplementation::Draw,
    (void*)&D2Client::UI::ListBox::ListBoxImplementation::OnMouseWheel,
    (void*)&D2Client::UI::ListBox::ListBoxImplementation::OnMouseDown,
    (void*)&D2Client::UI::ListBox::ListBoxImplementation::OnMouseUp,
    (void*)&D2Client::UI::ListBox::ListBoxImplementation::OnMouseMove,
    (void*)&D2Client::UI::ListBox::ListBoxImplementation::OnChar,
    (void*)&D2Client::UI::ListBox::ListBoxImplementation::OnUpArrow,
    (void*)&D2Client::UI::ListBox::ListBoxImplementation::OnDownArrow,
    (void*)&D2Client::UI::ListBox::ListBoxImplementation::OnRightArrow,
    (void*)&D2Client::UI::ListBox::ListBoxImplementation::OnLeftArrow,
    (void*)&D2Client::UI::ListBox::ListBoxImplementation::GetValue,
    (void*)&D2Client::UI::ListBox::ListBoxImplementation::DrawScrollbar,
    (void*)&D2Client::UI::ListBox::ListBoxImplementation::GetItemCount,
    (void*)&D2Client::UI::ListBox::ListBoxImplementation::Clear,
    (void*)&D2Client::UI::ListBox::ListBoxImplementation::AddItem
};

} // namespace D2Client::UI::ListBox::ListBoxImplementation

namespace D2Client::GAME::Game {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

_RTL_CRITICAL_SECTION gHostGameStateCs = {};

HACCEL ghAccelTable = nullptr;

// =============================================================================
// Initialized scalars
// =============================================================================

D2DrlgActStrc * sgpDrlgAct = 0;
D2Game_Line0x546 * D2GameGame0x546 = 0;
uint32_t gnWeatherOverlayActId = 0;
D2GameViewStrc * D2GameView = 0;

} // namespace D2Client::GAME::Game

namespace D2Client {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

D2ClientLightPulseStrc gRoomLightPulse = {};

// =============================================================================
// Initialized scalars
// =============================================================================

uint32_t gnTradePlayerGoldAmount = 0;
uint32_t gnTradeAcceptedFlags = 0;
BOOL bReceivedQuestAvailabilityPacket = 0;
int gnNpcShopSecondActiveTab = 0;

} // namespace D2Client

namespace D2Client::GAME::Record {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

} // namespace D2Client::GAME::Record

namespace D2Client::_Message {

// =============================================================================
// Initialized scalars
// =============================================================================

uint32_t gnLastMouseButtonEventType = 0x1;

} // namespace D2Client::_Message

namespace D2Client::Engine {

// =============================================================================
// Initialized scalars
// =============================================================================

uint32_t gbCharScreenOkButtonConfirmed = 0;
uint32_t gbCharScreenCancelPressed = 0;

} // namespace D2Client::Engine

namespace D2Client::UI::ui {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

uint16_t gU16ImmunityStringBuffer2[256] = {};

// =============================================================================
// Initialized scalars
// =============================================================================

int ScreenSizeX = 0x280;
::SpinnerWrapper * gpCurrentDialog = 0;
::EditBoxWrapper * gpDialogDefaultActionCallback = 0;
::ButtonWrapper * gpUiGoldTransactionDialog = 0;
::ButtonWrapper * gpUiGoldDialogCancelButton = 0;
uint32_t gbKeyConfigModeActiveInDialog = 0;
int WindowSizeY = 0;
int gnPlayerCashDisplay = 0;
uint32_t gnNpcShopActiveTab = 0;
DC6 * gpUpgradeMenuDC6 = 0;
DC6 * gpHoradricBackgroundDC6 = 0;

} // namespace D2Client::UI::ui

namespace D2Client::GAME::SCmd {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

} // namespace D2Client::GAME::SCmd

namespace D2Client::Draw::LightMap {

// =============================================================================
// Initialized scalars
// =============================================================================

uint32_t gbLightmapColorEnabled = 0x1;

} // namespace D2Client::Draw::LightMap

namespace D2Client::GAME::Rendering {

// =============================================================================
// Initialized scalars
// =============================================================================

int CurrentRendingEngine = 0x3;
uint32_t gnCurrentEngineIndex = 0;
uint32_t fps = 0;

} // namespace D2Client::GAME::Rendering

namespace D2Client::UI::Panel {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

} // namespace D2Client::UI::Panel

namespace D2Client::UI::Party {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

} // namespace D2Client::UI::Party

namespace D2Client::UI::QuestLog {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

uint16_t gaQuestDescData_DenOfEvil[32] = {
    0xe82,
    0x4c,
    0x4,
    0xe97,
    0x40,
    0xe98,
    0x40,
    0xe99,
    0x40,
    0xe9a,
    0x40,
    0xe9c,
    0x40,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe9c,
    0x40,
    0xe90,
    0xe8d,
    0xe8f,
    0xe8d,
    0xe8e,
    0x40,
    0x0,
    0x0,
    0x0
};

uint16_t gaQuestDescData_SistersBurialGrounds[32] = {
    0xe83,
    0x5c,
    0x2,
    0xe9d,
    0x51,
    0xe9e,
    0x51,
    0xe9f,
    0x51,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe9f,
    0x51,
    0xe90,
    0xe8d,
    0xe8f,
    0xe8d,
    0xe8e,
    0x51,
    0x0,
    0x0,
    0x0
};

uint16_t gaQuestDescData_ToolsOfTheTrade[32] = {
    0xe84,
    0xa3,
    0xffff,
    0xeab,
    0x92,
    0xeac,
    0x92,
    0xe95,
    0x92,
    0xe94,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xead,
    0xa3,
    0xe90,
    0xe8d,
    0xe8f,
    0xe8d,
    0xe8e,
    0x92,
    0x0,
    0x0,
    0x0
};

uint16_t gaQuestDescData_SearchForCain[32] = {
    0xe85,
    0x7b,
    0xffff,
    0xea0,
    0x61,
    0xea1,
    0x61,
    0xea2,
    0x61,
    0xea3,
    0x61,
    0xea4,
    0x61,
    0xea5,
    0x61,
    0xe96,
    0x61,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xea6,
    0x61,
    0xe90,
    0xe8d,
    0xe8f,
    0xe8d,
    0xe8e,
    0x61,
    0x0,
    0x0,
    0x0
};

uint16_t gaQuestDescData_ForgottenTower[32] = {
    0xe86,
    0x7f,
    0xffff,
    0xea7,
    0x7f,
    0xeaa,
    0x7f,
    0xea8,
    0x7f,
    0xea9,
    0x7f,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe90,
    0xe8d,
    0xe8f,
    0xe8d,
    0xe8e,
    0x7f,
    0x0,
    0x0,
    0x0
};

uint16_t gaQuestDescData_SistersToTheSlaughter[32] = {
    0xe87,
    0xb8,
    0x9,
    0xeae,
    0xa6,
    0xeaf,
    0xa6,
    0xeb1,
    0xa6,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xeb0,
    0xa6,
    0xe90,
    0xe8d,
    0xe8f,
    0xe8d,
    0xe8e,
    0xb8,
    0x0,
    0x0,
    0x0
};

uint16_t gaQuestDescData_RadamentsLair[32] = {
    0x39b,
    0x14e,
    0x2,
    0x3ad,
    0x130,
    0x3ae,
    0x130,
    0x3af,
    0x130,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0x3af,
    0xe8d,
    0xe90,
    0xe8d,
    0xe8f,
    0xe8d,
    0xe8e,
    0x130,
    0x0,
    0x0,
    0x0
};

uint16_t gaQuestDescData_HoradricStaff[32] = {
    0x39c,
    0x153,
    0xffff,
    0x3b0,
    0xe8d,
    0x3b1,
    0x14f,
    0x3b2,
    0x152,
    0x3b4,
    0xe8d,
    0x3b3,
    0x153,
    0x3b3,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe92,
    0xe8d,
    0x3b3,
    0xe8d,
    0xe90,
    0xe8d,
    0xe8f,
    0xe8d,
    0xe8e,
    0x153,
    0x0,
    0x0,
    0x0
};

uint16_t gaQuestDescData_TaintedSun[32] = {
    0x39d,
    0xe8d,
    0xffff,
    0x3b6,
    0xe8d,
    0x3b7,
    0xe8d,
    0x3b8,
    0x15c,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0x3b8,
    0xe8d,
    0xe90,
    0xe8d,
    0xe8f,
    0xe8d,
    0xe8e,
    0xe8d,
    0x0,
    0x0,
    0x0
};

uint16_t gaQuestDescData_ArcaneSanctuary[32] = {
    0x39e,
    0xe8d,
    0xffff,
    0x3ba,
    0xe8d,
    0x3b9,
    0x175,
    0x3b9,
    0x179,
    0x3bb,
    0x179,
    0x3bc,
    0x18c,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0x3bc,
    0x18c,
    0xe90,
    0x18c,
    0xe8f,
    0xe8d,
    0xe8e,
    0x18c,
    0x0,
    0x0,
    0x0
};

uint16_t gaQuestDescData_TheSummoner[32] = {
    0x39f,
    0xe8d,
    0xffff,
    0x3bd,
    0xe8d,
    0x3be,
    0xe8d,
    0xe8e,
    0xe8d,
    0x3bf,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0xe8d,
    0x3bf,
    0xe8d,
    0xe90,
    0xe8d,
    0xe8f,
    0xe8d,
    0xe8e,
    0xe8d,
    0x0,
    0x0,
    0x0
};

} // namespace D2Client::UI::QuestLog

namespace D2Client::UI::npcmenu {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

// =============================================================================
// Initialized scalars
// =============================================================================

D2UnitStrc * gnMonsterSpecialType = nullptr;
uint32_t gnNpcMenuMercHireCost1 = 0;
uint32_t gnNpcMenuMercHireCost2 = 0;

} // namespace D2Client::UI::npcmenu

namespace D2Client::Sound {

// =============================================================================
// Initialized scalars
// =============================================================================

int nSoundVolumeLeftChannel = 0x64;
int nSoundVolumeRightChannel = 0x64;
int32_t gnAmbienceLevelId = 0;
uint32_t gnActiveSoundChannelCount = 0;

} // namespace D2Client::Sound

namespace D2Client::UI::UseItem {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

D2UIFlagInitStrc gUIFlagMapInit[8] = {
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x202,
        /* .pfHandler = */ &D2Client::UI::ui::InputGambleRepairClick
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x201,
        /* .pfHandler = */ &D2Client::UI::UseItem::InputUseItemClick
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x204,
        /* .pfHandler = */ &D2Client::UI::UseItem::InputUseItemClick
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x205,
        /* .pfHandler = */ &D2Client::UI::ui::InputGambleRepairClick
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x200,
        /* .pfHandler = */ &D2Client::InputBeltAndInventoryMouseMove
    },
    {
        /* .eEventType = */ 0x3,
        /* .nMessageOrKeyCode = */ 0x1b,
        /* .pfHandler = */ &D2Client::UI::ui::PacketSendUnitInteraction0x44
    },
    {
        /* .eEventType = */ 0x3,
        /* .nMessageOrKeyCode = */ 0x20,
        /* .pfHandler = */ &D2Client::UI::ui::PacketSendUnitInteraction0x44
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x102,
        /* .pfHandler = */ &D2Client::UI::UseItem::InputUseItemPassthrough
    }
};

// =============================================================================
// Initialized scalars
// =============================================================================

int nCashDisplayItemCount = 0x2;
uint32_t gnCursorItemUnitId = 0;
uint32_t gnTextSystemInitFlag = 0;

} // namespace D2Client::UI::UseItem

namespace D2Client::UNIT::UnitSnd {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

int gaUnitSoundIdsAmazon[11] = {
    0xb3e,
    0xb43,
    0xb89,
    0xb8d,
    0xb8b,
    0xb76,
    0xb78,
    0xb8f,
    0xb79,
    0xb91,
    0xad0
};

int gaLevelAmbientMusicPlayedFlags[1024] = {};

// =============================================================================
// Initialized scalars
// =============================================================================

int gnSoundLastInitTick = 0;
uint32_t gdwSoundChannelIndex = 0;
uint32_t gnSoundInitCooldown = 0;
unsigned int gnSoundLastPlayerAnimModeTime = {};
int geSoundLastPlayerAnimMode = 0;

} // namespace D2Client::UNIT::UnitSnd

namespace D2Client::UI::SkillDesc {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

} // namespace D2Client::UI::SkillDesc

namespace D2Client::Lng {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

char gszLngFileName[260] = {};

// =============================================================================
// Initialized scalars
// =============================================================================

HMODULE ghLngLibrary = 0;

} // namespace D2Client::Lng

namespace D2Client::UI::Dialog {

// =============================================================================
// Initialized scalars
// =============================================================================

D2DialogStrc * gpDialog = 0;
D2DialogStrc * gpTradeAgreeDialog = 0;
D2DialogStrc * gpTradeCancelDialog = 0;
D2DialogStrc * gpHoradricCubeDialog = 0;

} // namespace D2Client::UI::Dialog

namespace D2Client::UI::SpellSel {

// =============================================================================
// Initialized scalars
// =============================================================================

int WindowSizeX = 0;

} // namespace D2Client::UI::SpellSel

namespace D2Client::UNIT::CUnit {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

D2UnitStrc * ClientSideUnitHashTables[6][128] = {};

D2UnitStrc * ServerSideUnitHashTables[6][128] = {};

// =============================================================================
// Initialized scalars
// =============================================================================

D2UnitStrc * pPlayerUnit = 0;

} // namespace D2Client::UNIT::CUnit

namespace D2Client::Cursor {

// =============================================================================
// Initialized scalars
// =============================================================================

int gnCursorInitialized = 0;

} // namespace D2Client::Cursor

namespace D2Client::Engine::Gfx {

// =============================================================================
// Initialized scalars
// =============================================================================

int gnGfxDirectionCountCache = 0;

} // namespace D2Client::Engine::Gfx

namespace D2Client::UNIT::Monster {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

uint16_t gnMonsterUniqueNameBuffer[2] = {};

} // namespace D2Client::UNIT::Monster

namespace D2Client::UI::Trade {

// =============================================================================
// Initialized scalars
// =============================================================================

uint32_t gdwTradeThrottleTimestamp = 0;
bool gbTradeResetFlag = 0;
int32_t g_nTradeWindowState = 0;

} // namespace D2Client::UI::Trade

namespace D2Client::UNIT::Object {

// =============================================================================
// Initialized scalars
// =============================================================================

DC6 * gpMessageLogDC6 = 0;

} // namespace D2Client::UNIT::Object

namespace D2Client::GAME::Sound {

// =============================================================================
// Initialized scalars
// =============================================================================

BOOL pAudioMixerInterface = 0;

} // namespace D2Client::GAME::Sound

