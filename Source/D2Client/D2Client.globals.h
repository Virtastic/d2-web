// Data of module D2Client that no single translation unit holds. Declarations another
// module references come first; the rest compile only inside D2Client.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"
#include "Source/globals/globals.h"

// Forward declarations
struct ButtonWrapper;
struct D2AutomapLayerStrc;
struct D2BitBufferStrc;
struct D2DialogStrc;
struct D2DrlgActStrc;
struct D2GameViewStrc;
struct D2Game_Line0x546 {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    int nInitSeed;
    int nAutomap;
};
struct D2IniConfigStrc;
struct D2LightMapStrc;
struct D2MonsterCofStatusEntryStrc;
struct D2NpcMenuOptions;
struct D2RosterStrc;
struct D2UIFlagInitStrc;
struct D2UIMouseMsgStrc;
struct D2UnitStrc;
struct D2WaypointStrc;
struct DC6;
struct EditBoxWrapper;
struct SpinnerWrapper;
typedef int (__stdcall *D2NpcMenuOptionFunc)();

// Full type definitions (used by value in globals)
#ifndef D2_DEFINED_D2ClientLightPulseStrc
#define D2_DEFINED_D2ClientLightPulseStrc
struct D2ClientLightPulseStrc {
    BOOL bRoomLightPulseActive;
    int32_t nLightPulseIntensity;
    uint8_t nLightRoomRed;
    uint8_t nLightRoomGreen;
    uint8_t nLightRoomBlue;
    uint8_t _pad0b;
    int32_t nFadeInDuration;
    int32_t nFadeOutDuration;
    int32_t nHoldDuration;
    int32_t nTotalDuration;
    int32_t nCurrentTick;
    int32_t nSinOffset;
    int32_t eLevelId;
    uint32_t bApplied;
};
#endif // D2_DEFINED_D2ClientLightPulseStrc

#ifndef D2_DEFINED_D2UIFlagDescStrc
#define D2_DEFINED_D2UIFlagDescStrc
struct D2UIFlagDescStrc {
    uint32_t anDismissMode[38]; // indexed by eD2UIvars; old nDismissMode@0x54 is anDismissMode[0x15]
};
#endif // D2_DEFINED_D2UIFlagDescStrc

#ifndef D2_DEFINED_D2UIFlagStrc
#define D2_DEFINED_D2UIFlagStrc
struct D2UIFlagStrc {
    BOOL Game;
    BOOL Inventory;
    BOOL CharStat;
    BOOL QuickSkill;
    BOOL Skill;
    BOOL ChatInput;
    BOOL EquipmentPane;
    BOOL NewSkill;
    BOOL NpcMenu;
    BOOL EscMenu;
    BOOL Automap;
    BOOL ConfigControls;
    BOOL NpcShop;
    BOOL AltShowItems;
    BOOL Cash;
    BOOL Quest;
    BOOL PartyPane;
    BOOL QuestLogButton;
    BOOL StatusArea;
    BOOL PartyIcons;
    BOOL WaypointMenu;
    BOOL MiniPanel;
    BOOL PartyMenu;
    BOOL TradePrompt;
    BOOL MessageLog;
    BOOL StashMenu;
    BOOL CubeMenu;
    BOOL SteegStone;
    BOOL GuildVault;
    BOOL _x1D;
    BOOL _x1E;
    BOOL FullBelt;
    BOOL _x20;
    BOOL HelpMenu;
    BOOL HelpScreenRedButton;
    BOOL HireIcons;
    BOOL MercMenu;
    BOOL UnusedScroll;
};
#endif // D2_DEFINED_D2UIFlagStrc

namespace D2Client::GAME::Game {
extern char gszTypeNameSGameData[16];
} // namespace D2Client::GAME::Game
namespace D2Client::NPC {
extern struct D2NpcMenuOptions D2NpcMenuOptions[48];
} // namespace D2Client::NPC
namespace D2Client::UI::Chat {
extern int gnLanguageCode;
} // namespace D2Client::UI::Chat
namespace D2Client::UI::Inv {
extern uint32_t nScreenMode;
} // namespace D2Client::UI::Inv
namespace D2Client::UNIT::CUnit {
extern D2UnitStrc * pPlayerUnit;
} // namespace D2Client::UNIT::CUnit
namespace D2Client::Waypoint {
extern D2WaypointStrc * pWaypoint;
} // namespace D2Client::Waypoint

namespace D2Client {
extern char gszTypeNameSGameDataList[48];
// D2ClientLightPulseStrc (44 bytes). InitKeyConfigUI opens with memset(&gRoomLightPulse, 0, 0x2c) then writes
// bRoomLightPulseActive / nFadeInDuration / nFadeOutDuration / nHoldDuration / nTotalDuration / eLevelId - so
// the 44-byte clear and the field writes are one object.
extern D2ClientLightPulseStrc gRoomLightPulse;
extern uint32_t gnTradePlayerGoldAmount;
extern uint32_t gnTradeAcceptedFlags;
extern BOOL bReceivedQuestAvailabilityPacket;
extern int gnNpcShopSecondActiveTab;
} // namespace D2Client
namespace D2Client::_Message {
extern uint32_t gnLastMouseButtonEventType;
} // namespace D2Client::_Message
namespace D2Client::ClientModeInGame {
extern eD2ClientAppMode gdwAppMode;
extern D2IniConfigStrc * D2IniData_client;
} // namespace D2Client::ClientModeInGame
namespace D2Client::Cursor {
extern int MouseY;
extern int MouseX;
extern int ItemTypeOnHand;
extern int gnCursorInitialized;
} // namespace D2Client::Cursor
namespace D2Client::Draw::LightMap {
extern uint32_t gbLightmapColorEnabled;
extern int gnLightmapWorldRefreshFlag;
extern int gnLightmapBufferState;
} // namespace D2Client::Draw::LightMap
namespace D2Client::Engine {
extern uint32_t gbCharScreenOkButtonConfirmed;
extern uint32_t gbCharScreenCancelPressed;
} // namespace D2Client::Engine
namespace D2Client::Engine::Gfx {
extern int gnGfxDirectionCountCache;
} // namespace D2Client::Engine::Gfx
namespace D2Client::GAME::Game {
// lpCriticalSection parameter of DeleteCriticalSection
// lpCriticalSection parameter of InitializeCriticalSection
// lpCriticalSection parameter of LeaveCriticalSection
// lpCriticalSection parameter of EnterCriticalSection
extern _RTL_CRITICAL_SECTION gHostGameStateCs;
extern int ServerLoadingComplete;
extern D2DrlgActStrc * sgpDrlgAct;
extern D2Game_Line0x546 * D2GameGame0x546;
extern uint32_t gnWeatherOverlayActId;
extern D2GameViewStrc * D2GameView;
extern uint32_t gnAlwaysRun;
// NAME IS WRONG - this is the accelerator table, not a "loaded" flag.
extern HACCEL ghAccelTable;
} // namespace D2Client::GAME::Game
namespace D2Client::GAME::Record {
extern char gszTypeNameSGameDataHashChunk[56];
} // namespace D2Client::GAME::Record
namespace D2Client::GAME::Rendering {
extern int CurrentRendingEngine;
extern uint32_t gnCurrentEngineIndex;
extern uint32_t fps;
} // namespace D2Client::GAME::Rendering
namespace D2Client::GAME::Select {
extern uint32_t gbSuppressItemSelection;
} // namespace D2Client::GAME::Select
namespace D2Client::GAME::Sound {
extern BOOL pAudioMixerInterface;
} // namespace D2Client::GAME::Sound
namespace D2Client::GAME::View {
extern uint32_t gnLastLightmapUpdateFrame;
} // namespace D2Client::GAME::View
namespace D2Client::Lng {
extern HMODULE ghLngLibrary;
// lpLibFileName parameter of LoadLibraryExA
extern char gszLngFileName[260];
} // namespace D2Client::Lng
namespace D2Client::Merc {
extern int nMercReviveCost;
} // namespace D2Client::Merc
namespace D2Client::NPC {
extern int D2NpcMenuOptionsCount;
} // namespace D2Client::NPC
namespace D2Client::Sound {
extern int nSoundVolumeLeftChannel;
extern int nSoundVolumeRightChannel;
extern int32_t gnAmbienceLevelId;
extern uint32_t gnActiveSoundChannelCount;
} // namespace D2Client::Sound
namespace D2Client::UI {
extern void * vftable[12];
} // namespace D2Client::UI
namespace D2Client::UI::Automap {
extern int nAutoMapZoomDivisor;
extern D2AutomapLayerStrc * sgpAutomapLayer;
extern int nAutoMapScrollX;
} // namespace D2Client::UI::Automap
namespace D2Client::UI::Button::ButtonImplementation {
extern void * vftable[13];
} // namespace D2Client::UI::Button::ButtonImplementation
namespace D2Client::UI::Button::ButtonWrapper {
extern void * vftable[13];
} // namespace D2Client::UI::Button::ButtonWrapper
namespace D2Client::UI::Chat {
// wchar16[257] - the chat input line. Next symbol gaChatHistoryBuffer is 520 bytes away, so 514 fits.
// Declared as 4 bytes, every keystroke in the chat box wrote past the symbol.
extern uint16_t gwszChatInputText[257];
} // namespace D2Client::UI::Chat
namespace D2Client::UI::Dialog {
extern D2DialogStrc * gpDialog;
extern uint32_t gnDialogCounter_b;
extern D2DialogStrc * gpTradeAgreeDialog;
extern D2DialogStrc * gpTradeCancelDialog;
extern D2DialogStrc * gpHoradricCubeDialog;
} // namespace D2Client::UI::Dialog
namespace D2Client::UI::Draw {
extern D2UIFlagInitStrc g_UIFlagInitDrawMouseDown[4];
extern D2UIFlagStrc GFX_bShowUIFlag;
extern D2UIFlagDescStrc gaUIFlagDescsClient[3];
} // namespace D2Client::UI::Draw
namespace D2Client::UI::Editbox::EditBoxImplementation {
extern void * vftable[19];
} // namespace D2Client::UI::Editbox::EditBoxImplementation
namespace D2Client::UI::Editbox::EditBoxWrapper {
extern void * vftable[19];
} // namespace D2Client::UI::Editbox::EditBoxWrapper
namespace D2Client::UI::Inv {
extern int ScreenSizeY;
extern int32_t gpInventoryContextUi;
extern int gnPanelOffsetX;
extern int gnPanelOffsetY;
extern int g_nCurrentInventoryPage;
extern uint32_t gbInvExpansionTabVisible;
extern uint32_t gpInvItemDescPending;
} // namespace D2Client::UI::Inv
namespace D2Client::UI::ListBox::ListBoxImplementation {
extern void * vftable[16];
} // namespace D2Client::UI::ListBox::ListBoxImplementation
namespace D2Client::UI::ListBox::ListBoxWrapper {
extern void * vftable[16];
} // namespace D2Client::UI::ListBox::ListBoxWrapper
namespace D2Client::UI::npcmenu {
extern D2UnitStrc * gnMonsterSpecialType;
extern uint32_t gnNpcMenuMercHireCost1;
extern uint32_t gnNpcMenuMercHireCost2;
extern uint8_t gbNpcMenuTransactionPending;
extern uint32_t gnNpcMenuTransactionItemGUID;
} // namespace D2Client::UI::npcmenu
namespace D2Client::UI::Path {
extern uint32_t MouseYOffset;
extern uint32_t MouseXOffset;
} // namespace D2Client::UI::Path
namespace D2Client::UI::QuestLog {
extern uint16_t gaQuestDescData_DenOfEvil[32];
extern uint16_t gaQuestDescData_SistersBurialGrounds[32];
extern uint16_t gaQuestDescData_ToolsOfTheTrade[32];
extern uint16_t gaQuestDescData_SearchForCain[32];
extern uint16_t gaQuestDescData_ForgottenTower[32];
extern uint16_t gaQuestDescData_SistersToTheSlaughter[32];
extern uint16_t gaQuestDescData_RadamentsLair[32];
extern uint16_t gaQuestDescData_HoradricStaff[32];
extern uint16_t gaQuestDescData_TaintedSun[32];
extern uint16_t gaQuestDescData_ArcaneSanctuary[32];
extern uint16_t gaQuestDescData_TheSummoner[32];
} // namespace D2Client::UI::QuestLog
namespace D2Client::UI::SpellSel {
extern int WindowSizeX;
} // namespace D2Client::UI::SpellSel
namespace D2Client::UI::Spinner::SpinnerImplementation {
extern void * vftable[13];
} // namespace D2Client::UI::Spinner::SpinnerImplementation
namespace D2Client::UI::Spinner::SpinnerWrapper {
extern void * vftable[13];
} // namespace D2Client::UI::Spinner::SpinnerWrapper
namespace D2Client::UI::Trade {
extern uint32_t gdwTradeThrottleTimestamp;
extern bool gbTradeResetFlag;
extern int32_t g_nTradeWindowState;
} // namespace D2Client::UI::Trade
namespace D2Client::UI::ui {
extern int ScreenSizeX;
extern int gnGoldDialogTransactionType;
extern ::SpinnerWrapper * gpCurrentDialog;
extern ::EditBoxWrapper * gpDialogDefaultActionCallback;
extern ::ButtonWrapper * gpUiGoldTransactionDialog;
extern ::ButtonWrapper * gpUiGoldDialogCancelButton;
extern uint32_t gbKeyConfigModeActiveInDialog;
extern uint32_t gnGoldDialogTransactionMode;
extern uint16_t gU16ImmunityStringBuffer2[256];
extern int WindowSizeY;
extern int gnPlayerCashDisplay;
extern uint32_t gnNpcShopActiveTab;
extern DC6 * gpUpgradeMenuDC6;
extern DC6 * gpHoradricBackgroundDC6;
} // namespace D2Client::UI::ui
namespace D2Client::UI::UseItem {
extern int nCashDisplayItemCount;
extern D2UIFlagInitStrc gUIFlagMapInit[8];
extern uint32_t gnCursorItemUnitId;
extern uint32_t gnTextSystemInitFlag;
} // namespace D2Client::UI::UseItem
namespace D2Client::UNIT::CUnit {
extern D2UnitStrc * ClientSideUnitHashTables[6][128];
extern D2UnitStrc * ServerSideUnitHashTables[6][128];
extern uint32_t nNextGUID;
} // namespace D2Client::UNIT::CUnit
namespace D2Client::UNIT::Monster {
extern uint16_t gnMonsterUniqueNameBuffer[2];
} // namespace D2Client::UNIT::Monster
namespace D2Client::UNIT::Object {
extern DC6 * gpMessageLogDC6;
} // namespace D2Client::UNIT::Object
namespace D2Client::UNIT::UnitSnd {
extern int gaUnitSoundIdsAmazon[11];
extern int gaLevelAmbientMusicPlayedFlags[1024];
extern int gnSoundLastInitTick;
extern uint32_t gdwSoundChannelIndex;
extern uint32_t gnSoundInitCooldown;
extern unsigned int gnSoundLastPlayerAnimModeTime;
extern int geSoundLastPlayerAnimMode;
} // namespace D2Client::UNIT::UnitSnd
namespace D2Client::Waypoint {
extern int32_t nWaypointSignature;
extern bool bNeedAllocation;
} // namespace D2Client::Waypoint
