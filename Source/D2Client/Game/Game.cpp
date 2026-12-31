#include "Source/D2Client/Game/Game.h"
#include "Source/D2CMP/D2CMP.h"
#include "Source/D2CMP/Src/CelCmp/CELLIST.h"
#include "Source/D2Client/ClientModeInGame.h"
#include "Source/D2Client/Core/Archive.h"
#include "Source/D2Client/Engine/Cursor.h"
#include "Source/D2Client/D2ClientRoot.h"
#include "Source/D2Client/D2GfxDataStrc.h"
#include "Source/D2Client/D2IniConfigStrc.h"
#include "Source/D2Client/Draw/dLightMap.h"
#include "Source/D2Client/Game/Env.h"
#include "Source/D2Client/Engine/Gfx.h"
#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2Client/Game/Msg.h"
#include "Source/D2Client/Game/PalShift.h"
#include "Source/D2Client/Game/Record.h"
#include "Source/D2Client/Game/Rendering.h"
#include "Source/D2Client/Game/Roster.h"
#include "Source/D2Client/Game/RosterPets.h"
#include "Source/D2Client/Game/SCmd.h"
#include "Source/D2Client/Game/Select.h"
#include "Source/D2Client/Game/View.h"
#include "Source/D2Client/Message.h"
#include "Source/D2Client/Sound/SoundHdr.h"
#include "Source/D2Client/Source/ClientEngine.h"
#include "Source/D2Client/UI/Automap.h"
#include "Source/D2Client/UI/LootFilter.h"
#include "Source/D2Client/UI/Chat.h"
#include "Source/D2Client/UI/CmdTbl.h"
#include "Source/D2Client/UI/Draw.h"
#include "Source/D2Client/UI/EscMenu.h"
#include "Source/D2Client/UI/MiniPanel.h"
#include "Source/D2Client/UI/Path.h"
#include "Source/D2Client/UI/Text.h"
#include "Source/D2Client/UI/ui.h"
#include "Source/D2Client/Unit/CUnit.h"
#include "Source/D2Client/Unit/Player.h"
#include "Source/D2Client/Unit/UnitMode.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Hell/D2Hell.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/D2MCPClient/D2MCPClient.h"
#include "Source/D2Net/D2Net.h"
#include "Source/D2Sound/D2Sound.h"
#include "Source/D2Win/D2Win.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/D2WebGpu/D2WebGpu.h"
#include "Source/globals/globals.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Multi/Src/ChatDlg.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/Engine.h"
#include "Source/D2Client/Game/Game.data.h"
#include "Source/D2Client/Game/Server.h"
#include "Source/D2Headers/D2UnitAccess.h"
#include "Source/D2Client/Game/SmoothFrames.h"
#include "Source/Win32Posix/WideScreen.h"

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_AT
#define D2_NEW_AT(T, szFile, nLine) ((T*)D2_ALLOC_AT(sizeof(T), (szFile), (nLine)))
#endif

#ifndef D2_DEFINED_FN_fTownAutoMap
#define D2_DEFINED_FN_fTownAutoMap
typedef void (__stdcall *fTownAutoMap)(eD2LevelId eD2LevelId, int FileIndex, int nCenterX, int nCenterY);
#endif
#ifndef D2_DEFINED_FN_pfnFaultError
#define D2_DEFINED_FN_pfnFaultError
typedef void (__stdcall *pfnFaultError)(LPCSTR szFile, int nLine, LPCSTR szExpression);
#endif

char string_IpAddressTcpIp[24] = {
    '2',
    '0',
    '7',
    '.',
    '8',
    '2',
    '.',
    '8',
    '7',
    '.',
    '2',
    '4',
    '3',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00'
};
char string_IpaddressGameserverBattlenet[24] = {
    '2',
    '0',
    '7',
    '.',
    '8',
    '2',
    '.',
    '8',
    '7',
    '.',
    '1',
    '3',
    '9',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00'
};
static uint32_t gnPrimaryClickState = 0x10;
static int gnMouseButtonEventState = 0x10;
static int gnActTransitionFadeFrames = 0x1;
static D2UIFlagInitStrc g_UIFlagInitGameDataPanel1 = {
    /* .eEventType = */ 0x0,
    /* .nMessageOrKeyCode = */ 0x20a,
    /* .pfHandler = */ &D2Client::GAME::Game::InputHandleMouseWheel
};
static D2UIFlagInitStrc g_UIFlagInitGameDataPanel2[2] = {
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x208,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandleScrollDown
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x207,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandleScrollUp
    }
};
static D2UIFlagInitStrc g_UIFlagInitGameDataPanel3[2] = {
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x20b,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandlePageUpDown
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x20c,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandleScrollToEnd
    }
};
char RealmName[32] = {};
short gnTcpIpJoinId = 0;
eD2PlayerClassID nD2PlayerClassID = 0;
int gConnectLongTimeoutStartTick = 0;
static HANDLE HostGameThread = 0;
static uint32_t gnTcpIpComInt = 0;
namespace D2Game::Save {
char szSaveCharacterName[16] = {};
} // namespace D2Game::Save
static uint32_t gnConnectionRefusedReason = 0;
static char CLIENT_GameName[20] = {};
static D2BNetClientCallbacksStrc * gpBNetClientCallbacks = 0;
static int gConnectShortTimeoutStartTick = 0;
static uint32_t gbBloodFlag = 0;
BOOL gShowEndGameCongrats = 0;
static BOOL gShowEndGameCutscene = 0;
static BOOL gCongratzOkClicked = 0;
static uint8_t CLIENT_nDifficulty = 0;
uint8_t gBetaScreenIndex = 0;
static uint8_t gbActInitExpansionFlag = 0;
eD2GSGameType geGameType = 0;
int D2GS_Connected = 0;
namespace D2Client::GAME::Game {
int ServerLoadingComplete = 0;
} // namespace D2Client::GAME::Game
BOOL D2CLIENT_ExitVar3 = 0;
BOOL gLevelLoadInProgress = 0;
static D2ExitCutsceneState gExitCutsceneState = {};
uint32_t ExitingGame = 0;
uint32_t EnteringGame = 0;
static uint32_t gQueuedPrimaryClick = 0;
static int gQueuedSecondaryClick = 0;
static uint32_t gbMouseButtonEventPending = 0;
static BOOL gRunKeyDown = 0;
namespace D2Client::GAME::Game {
uint32_t gnAlwaysRun = 0;
} // namespace D2Client::GAME::Game
static int gClickModifierDown = 0;
static uint32_t gnQueuedPrimaryClickX = 0;
static BOOL D2CLIENT_ExitVar2 = 0;
int gnCameraWorldDeltaX = 0;
int gnCameraWorldDeltaY = 0;
static uint32_t gbMinimapClickValid = 0;
static D2ClientTimerStrc gLoadTimerDurationMs = {};

namespace D2Client::GAME::Game {

int __fastcall SumPair(int * pPair) {
    return pPair[1] + *pPair;
}

// Setter for gRunKeyDown (run modifier).
void __fastcall SetRunKeyDown(BOOL bRunKeyDown) {
    gRunKeyDown = bRunKeyDown;
}

void __fastcall SetGlobalAlwaysRun(int32_t nValue) {
    gnAlwaysRun = nValue;
}

BOOL __stdcall GetGlobalAlwaysRun() {
    return gnAlwaysRun;
}

void __fastcall SetClickModifier(int32_t bModifierDown) {
    gClickModifierDown = bModifierDown;
}

// Compute mouse click modifier flags (run/always-run, modifier key).
uint16_t __stdcall GetMouseClickFlags() {
    uint32_t flags = 0;
    if (gRunKeyDown) {
      flags = 8;
    }
    if (gnAlwaysRun) {
      flags |= 8;
    }
    if (gClickModifierDown) {
      flags |= 4;
    }

    return flags;
}

void __stdcall SetMouseButtonEventPending() {
    gbMouseButtonEventPending = 1;
}

uint32_t __stdcall GetPrimaryClickState() {
    return gnPrimaryClickState;
}

int __stdcall GetMouseButtonEventState() {
    return gnMouseButtonEventState;
}

int __stdcall GetQueuedPrimaryClick() {
    return gQueuedPrimaryClick;
}

// Handle under-mouse primary click: set queued click, build flags, call ClickMap(0,...).
void __stdcall UnderMousePrimaryClick(D2UIMouseMsgStrc * pMsg) {
    gnPrimaryClickState = 4;
    gbMouseButtonEventPending = 0;
    Select::SetCanBeSelectedToFalse();
    if (!ServerLoadingComplete) {
      return;
    }

    gQueuedPrimaryClick = 1;
    D2UnitStrc* pPlayer = UNIT::Player::GetPlayerUnitUI();
    uint16_t mouseEventFlags = 0;
    if (gRunKeyDown) {
      mouseEventFlags = 8;
    }
    if (gnAlwaysRun) {
      mouseEventFlags |= 8;
    }
    if (gClickModifierDown) {
      mouseEventFlags |= 4;
    }
    if (pPlayer && UnitGetType(pPlayer) == UNIT_PLAYER) {
      gQueuedPrimaryClick = UNIT::Player::ClickMap(0, (uint32_t)pMsg->uLParam.sMousePos.nMouseX, (uint32_t)pMsg->uLParam.sMousePos.nMouseY, mouseEventFlags);
    }

    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

uint32_t __stdcall HasQueuedPrimaryClick2() {
    return (uint32_t)(gnQueuedPrimaryClickX != 0);
}

// Process queued primary click: build flags and call ClickMap(1,x,y,flags).
void __stdcall ProcessQueuedPrimaryClick() {
    gnPrimaryClickState = 8;
    if (!(ServerLoadingComplete && gQueuedPrimaryClick && !gbMouseButtonEventPending)) {
      return;
    }

    gnQueuedPrimaryClickX = 1;
    D2UnitStrc* pPlayerUnit = UNIT::Player::GetPlayerUnitUI();
    uint32_t dwClickFlags = GetMouseClickFlags();
    uint16_t mouseEventFlags = (uint16_t)dwClickFlags;
    if (!(pPlayerUnit && UnitGetType(pPlayerUnit) == UNIT_PLAYER)) {
      return;
    }

    UNIT::Player::ClickMap(1, Cursor::GetMouseX(), Cursor::GetMouseY(), mouseEventFlags);
}

// Immediate primary click handling: reset click state and call ClickMap(2,...).
void __stdcall ProcessPrimaryClickImmediate() {
    gnPrimaryClickState = 0x10;
    gQueuedPrimaryClick = 0;
    gnQueuedPrimaryClickX = 0;
    gbMouseButtonEventPending = 0;
    Select::SetCanBeSelectedToFalse();
    if (!ServerLoadingComplete) {
      return;
    }

    D2UnitStrc* pPlayer = UNIT::Player::GetPlayerUnitUI();
    if (!(pPlayer && UnitGetType(pPlayer) == UNIT_PLAYER)) {
      return;
    }

    uint16_t mouseEventFlags = 0;
    if (gRunKeyDown) {
      mouseEventFlags = 8;
    }
    if (gnAlwaysRun) {
      mouseEventFlags |= 8;
    }
    if (gClickModifierDown) {
      mouseEventFlags |= 4;
    }

    UNIT::Player::ClickMap(2, Cursor::GetMouseX(), Cursor::GetMouseY(), mouseEventFlags);
}

// WM_LBUTTONUP handler: forwards to ProcessPrimaryClickImmediate.
void __stdcall InputHandlePrimaryClickUp(D2UIMouseMsgStrc * pMsg) {
    ProcessPrimaryClickImmediate();
}

// The point lies on the open left panel (the border type says one is open), above the control panel.
static inline BOOL InputIsPointInLeftPanel(int32_t nX, int32_t nY) {
    BOOL bInPanel = FALSE;
    if (UI::Path::DrawGetTypeOfBorder() == 2 && nX > 0 && nX < UI::ui::ScreenSizeX / 2 && nY > 0 && nY < UI::Inv::ScreenSizeY - 0x2f) {
      bInPanel = TRUE;
    }

    return bInPanel;
}

// The point lies on the open right panel.
static inline BOOL InputIsPointInRightPanel(int32_t nX, int32_t nY) {
    BOOL bInPanel = FALSE;
    if (UI::Path::DrawGetTypeOfBorder() == 1 && nX > UI::ui::ScreenSizeX / 2 && nX < UI::ui::ScreenSizeX && nY > 0 && nY < UI::ui::WindowSizeY) {
      bInPanel = TRUE;
    }

    return bInPanel;
}

void __stdcall InputHandleRightClick(D2UIMouseMsgStrc * pMsg) {
    gnMouseButtonEventState = 4;
    gbMouseButtonEventPending = 0;
    Select::SetCanBeSelectedToFalse();
    if (!ServerLoadingComplete || UI::Path::DrawGetTypeOfBorder() == 3) {
      return;
    }

    int32_t nMouseY = (int32_t)pMsg->uLParam.sMousePos.nMouseY;
    int32_t nMouseX = (int32_t)pMsg->uLParam.sMousePos.nMouseX;
    BOOL bInLeftPanel = InputIsPointInLeftPanel(nMouseX, nMouseY);
    BOOL bInRightPanel = InputIsPointInRightPanel(nMouseX, nMouseY);
    if (bInLeftPanel || bInRightPanel) {
      pMsg->bHandled = 0;
      pMsg->dwResult = 0;
      Storm::SMsgBreakHandlerChain(pMsg);
      return;
    }

    gQueuedSecondaryClick = 1;
    D2UnitStrc* pPlayer = UNIT::Player::GetPlayerUnitUI();
    int32_t nFlags = GetMouseClickFlags();
    if (pPlayer && UnitGetType(pPlayer) == UNIT_PLAYER) {
      gQueuedSecondaryClick = UNIT::Player::ClickMap(3, (uint32_t)pMsg->uLParam.sMousePos.nMouseX, (uint32_t)pMsg->uLParam.sMousePos.nMouseY, (uint16_t)nFlags);
    }

    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

// Process queued secondary click: build flags (run/modifier) and call ClickMap(4,x,y,flags).
void __stdcall ProcessQueuedSecondaryClick() {
    gnMouseButtonEventState = 8;
    if (!(ServerLoadingComplete && gQueuedSecondaryClick)) {
      return;
    }

    D2UnitStrc* pPlayer = UNIT::Player::GetPlayerUnitUI();
    uint16_t mouseEventFlags = 0;
    if (gRunKeyDown) {
      mouseEventFlags = 8;
    }
    if (gnAlwaysRun) {
      mouseEventFlags |= 8;
    }
    if (gClickModifierDown) {
      mouseEventFlags |= 4;
    }
    if (!(pPlayer && UnitGetType(pPlayer) == UNIT_PLAYER)) {
      return;
    }

    UNIT::Player::ClickMap(4, Cursor::GetMouseX(), Cursor::GetMouseY(), mouseEventFlags);
}

void __stdcall InputHandleSecondaryClick(D2UIMouseMsgStrc * pMsg) {
    gnMouseButtonEventState = 0x10;
    gQueuedSecondaryClick = 0;
    gbMouseButtonEventPending = 0;
    Select::SetCanBeSelectedToFalse();
    if (!ServerLoadingComplete) {
      return;
    }

    D2UnitStrc* pPlayer = UNIT::Player::GetPlayerUnitUI();
    if (pPlayer && UnitGetType(pPlayer) == UNIT_PLAYER) {
      gQueuedSecondaryClick = UNIT::Player::ClickMap(5, (uint32_t)pMsg->uLParam.sMousePos.nMouseX, (uint32_t)pMsg->uLParam.sMousePos.nMouseY, (uint16_t)pMsg->nWParam);
    }

    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall InputHandleMouseWheel(D2UIMouseMsgStrc * pMsg) {
    static int gnMouseWheelScrollAccumulator;

    if (!ServerLoadingComplete) {
      return;
    }

    short int nWheelDelta = GET_WHEEL_DELTA_WPARAM(pMsg->nWParam); // winuser.h macro
    gnMouseWheelScrollAccumulator += nWheelDelta;
    if (abs(gnMouseWheelScrollAccumulator) >= 0x78) {
      UI::CmdTbl::InvokeCallbackByParam(gnMouseWheelScrollAccumulator / 0x78);
      gnMouseWheelScrollAccumulator = 0;
    }

    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall InputHandleScrollDown(D2UIMouseMsgStrc * pMsg) {
    if (!ServerLoadingComplete) {
      return;
    }

    UI::CmdTbl::InvokeCallback0x1144();
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall InputHandleScrollUp(D2UIMouseMsgStrc * pMsg) {
    if (!ServerLoadingComplete) {
      return;
    }

    UI::CmdTbl::InvokeMouseLeftButtonHandler();
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall InputHandlePageUpDown(D2UIMouseMsgStrc * pMsg) {
    if (!ServerLoadingComplete) {
      return;
    }

    short int nScrollDir = GET_WHEEL_DELTA_WPARAM(pMsg->nWParam); // winuser.h macro
    if (nScrollDir == 1) {
      UI::CmdTbl::InvokeCallback0x1152();
    } else if (nScrollDir == 2) {
      UI::CmdTbl::InvokeCallback0x1148();
    }

    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall InputHandleScrollToEnd(D2UIMouseMsgStrc * pMsg) {
    if (!ServerLoadingComplete) {
      return;
    }

    short int nScrollDir = GET_WHEEL_DELTA_WPARAM(pMsg->nWParam); // winuser.h macro
    if (nScrollDir == 1) {
      UI::CmdTbl::InvokeMouseRightButtonHandler();
    } else if (nScrollDir == 2) {
      UI::CmdTbl::InvokeMouseMiddleButtonHandler();
    }

    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall InputHandleSysCommand(D2UIMouseMsgStrc * pMsg) {
    uint16_t wSysCommand = (uint16_t)pMsg->nWParam & 0xfff0;
    if (wSysCommand != 0xf130 && wSysCommand != 0xf100) {
      uint32_t bIsFullscreen;
      if (wSysCommand != 0xf010) {
        return;
      }

      bIsFullscreen = D2gfx::D2GFX::IsFullscreen();
      if (!bIsFullscreen) {
        return;
      }
    }

    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall InputHandlePassthrough(D2UIMouseMsgStrc * pMsg) {
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

// Handle mouse button event: clear selection/UI, update run key, and normalize queued click state.
void __stdcall HandleMouseButtonEvent(D2UIMouseMsgStrc * pMouseEvent) {
    SHORT keyState;
    _Message::gnLastMouseButtonEventType = (uint32_t)pMouseEvent->nWParam;
    if (pMouseEvent->nWParam) {
      UI::ui::SetUIFlag(UI_HOLDALT, UI_RESET, 0);
      gClickModifierDown = 0;
      Select::ClearSelectedUnit();
      D2Win::Src::D2WinPalette::SetPaletteIndex(0);
    } else {
      uint32_t vKey = UI::CmdTbl::IsCommandBound(0x22, 1);
      if (vKey) {
        keyState = GetAsyncKeyState((uint32_t)UI::CmdTbl::GetKeyForCommand(0x22, 1));
        if (!(keyState & 0x8000)) {
          gRunKeyDown = 0;
        }
      }
      if (gnPrimaryClickState != 0x10) {
        ProcessPrimaryClickImmediate();
      }
      if (gnMouseButtonEventState != 0x10) {
        gnMouseButtonEventState = 0x10;
        gQueuedSecondaryClick = 0;
        gbMouseButtonEventPending = 0;
        Select::SetCanBeSelectedToFalse();
      }
    }

    pMouseEvent->bHandled = 0;
}

void __fastcall NoOpIniConfig1(D2IniConfigStrc * pIni) {

}

void __stdcall CheckAutomapCenterOnLoad() {
    if (!ServerLoadingComplete) {
      return;
    }

    BOOL bPanelsClosed = UI::ui::CloseActivePanels(0, 1);
    if (bPanelsClosed) {
      return;
    }

    UI::Automap::CenterOnPlayer(0);
    UI::ui::CloseActivePanels(1, 0);
}

void __stdcall D2GSHandleAllNonVariableSizePackets() {
    uint32_t iSize;
    uint8_t pBytes[512];
    do {
      iSize = D2Net::SRC::Client::ExtractPacketSizeFrom0xAE((char*)pBytes, 0x200);
      if (iSize != -1) {
        SmoothFrames::Stale();
      }
      SCmd::SCmdConnectionState(pBytes, iSize);
      Sleep(0);
    } while (iSize != -1);

    do {
      iSize = D2Net::SRC::Client::ExtractPacketSizeTo0xAE((char*)pBytes, 0x200);
      if (iSize != -1) {
        SmoothFrames::Stale();
      }
      SCmd::D2GSPacketHandleTo0xAF((char*)pBytes, iSize);
      Sleep(0);
    } while (iSize != -1);
}

// Client-side world tick: init room, missiles, and DenOfEvil lighting for current act.
void __stdcall GameLoop() {
    D2RoomStrc* pRoom;
    for (pRoom = D2Common::DUNGEON::Dungeon::DrlgRoomGetRoomFromAct(sgpDrlgAct); pRoom; pRoom = pRoom->pDrlgRoomNext) {
      if (!(pRoom->eFlags & 1)) {
        Source::ClientEngine::DrlgRoomSpawnRandomMonsters(pRoom);
        UNIT::CUnit::CreateUnitsForMissiles(pRoom);
        Source::ClientEngine::DenOfEvilLight(pRoom);
        pRoom->eFlags |= 1;
      }
    }
}

// Client-side world update. Runs at 25 FPS (same cadence as server loop).
// Per-frame: GameLoop -> UpdateGfxState -> AnimateTiles -> UpdateLights -> sUpdateNearbyUnitGfx.
// Also: day/night cycle, room activation, automap, periodic FreeDungeons (13th frame).
void __stdcall ClientSideGameLoop() {
    gClientGameData.uGlobalTickCountA = GetTickCount();
    GameLoop();
    UNIT::CUnit::UpdateUnitGfxState();
    D2RoomStrc* pRoom = UNIT::CUnit::GetCurrentRoom();
    D2Common::DUNGEON::Dungeon::AnimateTiles(pRoom);
    Source::ClientEngine::UpdateLightTimers();
    Engine::Gfx::ProcessGameGfxLists(1);
    pRoom = UNIT::CUnit::GetCurrentRoom();
    BOOL periodChanged = D2Common::Environment::DrlgEnvUpdatePeriodOfDay(sgpDrlgAct, pRoom);
    if (periodChanged) {
      UNIT::CUnit::UpdateObjectAutoLightOnPeriodChange();
    }

    D2DrlgStrc* pDrlgAct = D2Common::DUNGEON::Dungeon::GetDrlgFromAct(sgpDrlgAct);
    D2Common::DUNGEON::Dungeon::DrlgRoomExUpdateClientRoomExActivation(pDrlgAct);
    UI::Automap::AutoMapUpdate();
    gClientGameData.gnRecordEntryIndex++;
    if (gClientGameData.gnRecordEntryIndex % 0xd != 0) {
      return;
    }

    D2Common::DUNGEON::Dungeon::FreeDungeons(sgpDrlgAct);
}

void __stdcall InitEclipseEnvironment() {
    if (sgpDrlgAct) {
      D2Common::Environment::DrlgEnvInitEnvironment(sgpDrlgAct, UNIT::CUnit::GetCurrentRoom(), 5, 0, 1);
      return;
    }

    gbActInitExpansionFlag = 1;
}

void __stdcall ExitFunc(uint32_t dwUnused, uint32_t dwUnused2, uint32_t dwUnused3) {
    D2gfx::D2GFX::D2GfxDestroyWindow();
    D2gfx::D2GFX::Release();
}

void __fastcall SetExitVar2(BOOL bResult) {
    D2CLIENT_ExitVar2 = bResult;
}

BOOL __stdcall GetExitFlag2() {
    return D2CLIENT_ExitVar2;
}

void __stdcall WeatherFreeDC6GraphicsThunk() {
    ::D2Client::Draw::Weather::FreeDC6Graphics();
}

// FreeClientSideStructures - Client-side cleanup: frees game structures, UI elements, memory pools.
void __stdcall FreeClientSideStructures() {
    D2Client::Draw::Weather::FreeDC6Graphics();
    PalShift::FreeGamePalShift();
    UNIT::CUnit::FreeAllUnits();
    if (sgpDrlgAct) {
      D2Common::DUNGEON::Dungeon::FreeAct(sgpDrlgAct);
    }

    sgpDrlgAct = 0;
    D2CMP::SRC::SpriteCache::CancelPendingLoads();
    D2CMP::SRC::SpriteCache::Unlock();
    UI::Draw::GfxShutdownSpriteCacheAndCofSystem(0);
    View::FreeGameView(D2GameView);
    D2GameView = 0;
    UI::Draw::FreeDraw();
    D2Client::Draw::Weather::EnvFreeClientSide();
    D2Client::Draw::LightMap::FreeAll();
    D2Client::Draw::Weather::Free();
    Fog::Memory::FreeMemoryPool(gClientGameData.gpClientPoolManager);
    memset(&gClientGameData, 0, sizeof(gClientGameData));
    D2_FREE_AT(D2GameGame0x546, ".\\GAME\\Game.cpp", 0x599);
}

void __fastcall SetDrawFunc(int32_t nDrawMode) {
    static fnClientDrawProc gapfnClientDrawProcs[3] = { &D2Client::GAME::Game::InGameDraw, &D2Client::Engine::LoaderDrawInsertDiscScreen, &D2Client::Engine::LoaderDrawConnectionLostScreen };

    gClientGameData.nZeroHead = nDrawMode;
    gClientGameData.CurrentDrawFunction = gapfnClientDrawProcs[nDrawMode];
}

// Returns Levels.txt BlankScreen for the level of the player's current room, 0 when there is no room; halts when the level has no txt line.
static inline int ROOM_GetLevelBlankScreen(D2RoomStrc * pRoom) {
    if (!pRoom) {
      return 0;
    }

    eD2LevelId eLevel = D2Common::DUNGEON::Dungeon::DrlgRoomGetLevelIdFromRoom(pRoom);
    D2LevelsTxt* pLevelTxt = D2Common::DATATBLS::LvlTbls::LevelsGetLine(eLevel);
    if (!pLevelTxt) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x5de);
      exit(-1);
    }

    return pLevelTxt->BlankScreen;
}

// Main render entry point. Called per-frame from GameLoopFrame.
// Flow: BeginScene -> Draw world (floor/units/roofs) -> Draw UI -> EndScene -> Present.
// Viewport centered on player, supports shake, perspective, isometric transform.
void __fastcall InGameDraw(int32_t bSkipCursor) {
    static uint32_t gnLastCameraWorldY = -0x1;
    static uint32_t gnLastCameraWorldX = -0x1;

    UI::ui::CleanupAfterLoadingAct();
    if (D2gfx::D2GFX::EndCutSceneReturnSceneState()) {
      return;
    }

    D2UnitStrc* pUnit = UNIT::Player::GetPlayerUnitUI();
    struct {
      int nLeft;
      int nTop;
      int nRight;
      int nBottom;
    } tViewRect;
    View::GetViewRect(D2GameView, &tViewRect.nLeft, &tViewRect.nTop, &tViewRect.nRight, &tViewRect.nBottom);
    uint32_t myCenterY;
    uint32_t myCenterX;
    myCenterX = D2Common::Units::GetScreenX(pUnit) - (tViewRect.nRight - tViewRect.nLeft) / 2;
    myCenterY = D2Common::Units::GetScreenY(pUnit) - (tViewRect.nBottom - tViewRect.nTop) / 2;
    View::ShakeAdjustCenterByShake(&myCenterX, &myCenterY);
    if (gnLastCameraWorldX != -1 || gnLastCameraWorldY != -1) {
      gnCameraWorldDeltaX = myCenterX - gnLastCameraWorldX;
      gnCameraWorldDeltaY = myCenterY - gnLastCameraWorldY;
    }

    gnLastCameraWorldX = myCenterX;
    gnLastCameraWorldY = myCenterY;
    View::SetCenterXY(D2GameView, myCenterX, myCenterY);
    SmoothFrames::Camera(myCenterX, myCenterY, tViewRect.nLeft, tViewRect.nTop, tViewRect.nRight, tViewRect.nBottom);
    View::PrepareScene(D2GameView, 0);
    D2Client::Draw::Weather::WeatherEffects();
    uint8_t nRed;
    uint8_t nGreen;
    uint8_t nBlue;
    D2Common::Environment::DrlgEnvGetLightColorFromAct(sgpDrlgAct, &nRed, &nGreen, &nBlue);
    D2gfx::D2GFX::SetGlobalLight(nRed, nGreen, nBlue);
    BOOL bSceneBegun = D2gfx::D2GFX::BeginScene(ROOM_GetLevelBlankScreen(UNIT::CUnit::GetCurrentRoom()), 0, 0, 0);
    if (!bSceneBegun) {
      return;
    }

    D2Win::Src::D2WinPalette::DrawSetOrReloadPalleteMain();
    UI::Path::DrawUpdateMouseWorldOffsets();
    uint32_t eBorderType = UI::Path::DrawGetTypeOfBorder();
    if (eBorderType != 3) {
      SmoothFrames::WorldBegins();
      View::ViewDraw2(D2GameView);
    }
    SmoothFrames::WorldDrawn();

    UI::Draw::DrawUI(D2GameView);
    D2Win::Src::D2WinMain::RendererDrawOutOfGameScene();
    UI::ui::NoOpTwoArgs(10, 10);
    if (!bSkipCursor) {
      SmoothFrames::LayerScope tCursorLayer(SmoothFrames::kCursor);
      Cursor::DrawCursor();
    }

    Rendering::DrawUIFPSStats();
    if (gnActTransitionFadeFrames) {
      D2gfx::D2GFX::ClearScreen(0);
      gnActTransitionFadeFrames--;
      if (gnActTransitionFadeFrames < 0) {
        gnActTransitionFadeFrames = 0;
      }
    }

    D2gfx::D2GFX::EndScene();
}

// Draw localized loading message (single or multi-line) centered on screen.
void __stdcall DrawLoadingMessage() {
    static uint16_t gwLoadingMessageStringIds[30] = {
    0x14f5,
    0x14f6,
    0x14f7,
    0x14f8,
    0x14f9,
    0x14fb,
    0x14fa,
    0x14ed,
    0x14ee,
    0x14fc,
    0x14fd,
    0x14fe,
    0x14ff,
    0x1500,
    0x1501,
    0x1502,
    0x1503,
    0x1504,
    0x1505,
    0x14f0,
    0x14f4,
    0x14f3,
    0x14f2,
    0x14f1,
    0x14ef,
    0x2775,
    0x2776,
    0x14fa,
    0x14fb,
    0x0
};

    uint16_t nStringId;
    uint32_t iLine;
    int nLineX;
    D2TextLineStrc* pLineList;
    D2TextLineStrc* pLine;
    uint32_t nLineCount;
    int32_t nTextWidth;
    nTextWidth = D2gfx::D2GFX::EndCutSceneReturnSceneState();
    if (nTextWidth) {
      return;
    }

    BOOL bSceneBegun;
    bSceneBegun = D2gfx::D2GFX::BeginScene(1, 0, 0, 0);
    if (!bSceneBegun) {
      return;
    }

    D2gfx::D2GFX::ClearScreen(0);
    D2Win::Src::D2WinFont::SetAndReturnLastFont(3);
    uint16_t* wMessage;
    wMessage = D2Lang::StrTable::strtable::GetLocaleString(gwLoadingMessageStringIds[gnConnectionRefusedReason]);
    if (ClientModeInGame::D2IniData_client->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Expansion) {
      if (gnConnectionRefusedReason == 0x14) {
        nStringId = 0x5522;
      } else {
        if (gnConnectionRefusedReason != 0x15) {
          goto draw_message;
        }

        nStringId = 0x5521;
      }

      wMessage = D2Lang::StrTable::strtable::GetLocaleString(nStringId);
    }

    draw_message:
    nTextWidth = D2Win::Src::D2WinFont::DrawText0(wMessage);
    if (nTextWidth < UI::SpellSel::WindowSizeX - 0x28) {
      D2Win::Src::D2WinFont::D2WinFontDrawText(wMessage, UI::SpellSel::WindowSizeX - nTextWidth >> 1, 200, 0, 0);
    } else {
      D2Win::Src::D2WinFont::SetAndReturnLastFont(2);
      pLineList = D2Win::Src::D2WinFont::WordWrapString(wMessage, (int*)&nLineCount, 600);
      pLine = pLineList;
      for (iLine = 0; iLine < nLineCount; iLine++) {
        nTextWidth = D2Win::Src::D2WinFont::DrawText0(pLine->wszLine);
        nLineX = UI::SpellSel::WindowSizeX - nTextWidth >> 1;
        D2Win::Src::D2WinFont::D2WinFontDrawText(pLine->wszLine, nLineX, D2Win::Src::D2WinFont::GetCurrentFontHeight() * iLine * 2 + 200, 0, 0);
        pLine = pLine->pNext;
      }

      D2Win::Src::D2WinFont::FreeWordWrapList((void**)&pLineList->wszLine);
    }

    D2Win::Src::D2WinMain::RendererDrawOutOfGameScene();
    D2gfx::D2GFX::EndScene();
}

// Compute frame-skip level based on elapsed ticks and fps_drawn.
uint32_t __thiscall CalcFrameSkipLevel(int32_t nElapsedTicks, int32_t nFpsDrawn) {
    uint32_t nSkipLevel = 0;
    if (nFpsDrawn < 7) {
      nSkipLevel = 1;
    }
    if (nElapsedTicks > 1) {
      nSkipLevel++;
    }
    if (nElapsedTicks > 9) {
      nSkipLevel++;
    }
    if (nElapsedTicks > 0x13) {
      nSkipLevel++;
    }
    if (nElapsedTicks > 0x1d) {
      nSkipLevel++;
    }

    return nSkipLevel;
}

void __stdcall UpdateFrameStats() {
    if (!(gClientGameData.uGlobalTickCountA - gClientGameData.gdwLastFrameSyncTick > 3000)) {
      return;
    }

    gClientGameData.fps_drawn = gClientGameData.framesDrawn / 3;
    gClientGameData.fps_skip = (int)gClientGameData.framesSkipped / 3;
    gClientGameData.gdwLastFrameSyncTick = gClientGameData.uGlobalTickCountA;
    gClientGameData.framesDrawn = 0;
    gClientGameData.framesSkipped = 0;
}

void __stdcall SendPeriodicPing() {
    DWORD dwCurrentTick = GetTickCount();
    if (gClientGameData.TickToSendPingToServer >= dwCurrentTick) {
      return;
    }

    Msg::SendPing();
    gClientGameData.dwGlobalTickCountD = dwCurrentTick;
    if (ClientModeInGame::D2IniData_client->eCTEMP_eD2PlayerStatus & 4) {
      gClientGameData.TickToSendPingToServer = dwCurrentTick + 5000;
    } else {
      gClientGameData.TickToSendPingToServer = dwCurrentTick + 5000;
    }
}

void __fastcall SCmdHeartbeatPing(char * pBytes) {
    gClientGameData.gdwWardenResponseTickPart4 = *(uint32_t*)(pBytes + 1);
    gClientGameData.gdwWardenResponseTickPart3 = *(uint32_t*)(pBytes + 5);
    gClientGameData.gdwWardenResponseTickPart2 = *(uint32_t*)(pBytes + 9);
    gClientGameData.gdwWardenResponseTickPart1 = *(uint32_t*)(pBytes + 0xd);
    gClientGameData.gdwWardenResponseTick = *(uint32_t*)(pBytes + 0x11);
    gClientGameData.gnWardenChecksumModuleName = *(uint32_t*)(pBytes + 0x15);
    gClientGameData.gnWardenChecksumAddr2 = *(uint32_t*)(pBytes + 0x19);
    gClientGameData.gnWardenChecksumModuleOffset = *(uint32_t*)(pBytes + 0x1d);
    gClientGameData.gdwWardenResponseTick = GetTickCount();
    gClientGameData.ping = GetTickCount() - gClientGameData.dwGlobalTickCountD;
    if (gClientGameData.gnPingSampleCount >= 10) {
      return;
    }

    int nPingSum = gClientGameData.gnAveragePing * gClientGameData.gnPingSampleCount;
    gClientGameData.gnPingSampleCount++;
    gClientGameData.gnAveragePing = (gClientGameData.ping + nPingSum) / gClientGameData.gnPingSampleCount;
}

void __fastcall SetSkillDelayEndFrame(int32_t nValue) {
    gClientGameData.gnGameDataValue04fc = nValue;
}

uint32_t __stdcall GetSkillDelayEndFrame() {
    return gClientGameData.gnGameDataValue04fc;
}

uint32_t __stdcall GetPing() {
    return gClientGameData.ping;
}

uint32_t __stdcall GetAveragePing() {
    return gClientGameData.gnAveragePing;
}

// Update mouse modifier key state by reading keybind for command id 0x24; sets gClickModifierDown while pressed.
void __stdcall UpdateMouseModifierKeyState() {
    uint16_t wVirtualKey;
    SHORT nKeyState;
    uint32_t keyCode = UI::CmdTbl::IsCommandBound(0x24, 1);
    if (keyCode) {
      wVirtualKey = UI::CmdTbl::GetKeyForCommand(0x24, 1);
      if (wVirtualKey != 0xffff) {
        nKeyState = GetAsyncKeyState((uint32_t)wVirtualKey);
        if (nKeyState & 0x8000) {
          gClickModifierDown = 1;
          return;
        }
      }
    }

    keyCode = UI::CmdTbl::IsCommandBound(0x24, 0);
    if (keyCode) {
      wVirtualKey = UI::CmdTbl::GetKeyForCommand(0x24, 0);
      if (wVirtualKey != 0xffff) {
        nKeyState = GetAsyncKeyState((uint32_t)wVirtualKey);
        if (nKeyState & 0x8000) {
          gClickModifierDown = 1;
          return;
        }
      }
    }

    gClickModifierDown = 0;
}

// PfModesSave: if hosting, queue EnterGame; otherwise return current client app mode.
eD2ClientAppMode __stdcall PfModesSave() {
    static eD2ClientAppMode geSavedClientAppMode = APPMODE_HOST;

    if (geSavedClientAppMode == APPMODE_HOST) {
      ClientModeInGame::ClientAppModeQueue(APPMODE_ENTERGAME);
    }

    return geSavedClientAppMode;
}

// Advance beta screen slideshow to next page.
void __stdcall BetaScreenNextPage(D2UIMouseMsgStrc * pMsg) {
    gBetaScreenIndex++;
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

// Advance beta screen slideshow if not blocked by input flag.
void __stdcall BetaScreenNextPageIfVisible(D2UIMouseMsgStrc * pMsg) {
    if (!(pMsg->uLParam.nLParam & 0x40000000U)) {
      gBetaScreenIndex++;
    }

    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

// Draw beta screens; caches result in `gBetaScreenEntries[]` and uses `gD2QServer` congrats image/palette handles when the slideshow is active.
uint32_t __stdcall DrawBetaScreen(uint32_t dwUnused) {
    static int gnBetaScreenCount = 0xa;
    static BetaScreenEntry gBetaScreenEntries[10] = {
    {
        /* .lastLoadTick = */ 0x0,
        /* .cachedImage = */ nullptr,
        /* .paletteIndex = */ 0x0,
        /* .fileName = */ (char*)"screen01"
    },
    {
        /* .lastLoadTick = */ 0x0,
        /* .cachedImage = */ nullptr,
        /* .paletteIndex = */ 0x0,
        /* .fileName = */ (char*)"screen02"
    },
    {
        /* .lastLoadTick = */ 0x0,
        /* .cachedImage = */ nullptr,
        /* .paletteIndex = */ 0x0,
        /* .fileName = */ (char*)"screen03"
    },
    {
        /* .lastLoadTick = */ 0x0,
        /* .cachedImage = */ nullptr,
        /* .paletteIndex = */ 0x0,
        /* .fileName = */ (char*)"screen04"
    },
    {
        /* .lastLoadTick = */ 0x0,
        /* .cachedImage = */ nullptr,
        /* .paletteIndex = */ 0x0,
        /* .fileName = */ (char*)"screen05"
    },
    {
        /* .lastLoadTick = */ 0x0,
        /* .cachedImage = */ nullptr,
        /* .paletteIndex = */ 0x0,
        /* .fileName = */ (char*)"screen06"
    },
    {
        /* .lastLoadTick = */ 0x0,
        /* .cachedImage = */ nullptr,
        /* .paletteIndex = */ 0x0,
        /* .fileName = */ (char*)"screen07"
    },
    {
        /* .lastLoadTick = */ 0x0,
        /* .cachedImage = */ nullptr,
        /* .paletteIndex = */ 0x0,
        /* .fileName = */ (char*)"screen08"
    },
    {
        /* .lastLoadTick = */ 0x0,
        /* .cachedImage = */ nullptr,
        /* .paletteIndex = */ 0x0,
        /* .fileName = */ (char*)"screen09"
    },
    {
        /* .lastLoadTick = */ 0x0,
        /* .cachedImage = */ nullptr,
        /* .paletteIndex = */ 0x0,
        /* .fileName = */ (char*)"screen10"
    }
};

    DC6* pLoadedImage;
    DWORD dwNowTick;
    int nScreenCount;
    uint32_t nScreenIndex;
    BetaScreenEntry * ppCachedImage;
    char szImagePath[260];
    D2GfxDataStrc sGfxData;
    int32_t nCutsceneState = D2gfx::D2GFX::EndCutSceneReturnSceneState();
    if (!nCutsceneState) {
      BOOL bSceneBegun;
      bSceneBegun = D2gfx::D2GFX::BeginScene(1, 0, 0, 0);
      if (bSceneBegun) {
      nScreenIndex = (uint32_t)gBetaScreenIndex;
      if ((int)nScreenIndex < gnBetaScreenCount) {
        /* `DrawBetaScreen` caches the DC6 at `gD2QServer.congratsBgImage` when nullptr.
                          */ if (!gBetaScreenEntries[nScreenIndex].cachedImage) {
          wsprintfA(szImagePath, "%s\\ui\\betascreens\\%s", "DATA\\GLOBAL", gBetaScreenEntries[nScreenIndex].fileName);
          pLoadedImage = Core::Archive::ImageLoadDC6Ex(szImagePath, 0);
          gBetaScreenEntries[gBetaScreenIndex].cachedImage = pLoadedImage;
          gBetaScreenEntries[gBetaScreenIndex].lastLoadTick = GetTickCount();
          D2Win::Src::D2WinPalette::LoadActPalette(gBetaScreenEntries[gBetaScreenIndex].paletteIndex);
        }

        memset(&sGfxData, 0, sizeof(sGfxData));
        sGfxData.pDC6 = gBetaScreenEntries[gBetaScreenIndex].cachedImage;
        sGfxData.nDirection = 0;
        sGfxData.nFrameNumber = 0;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0, 0x100, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 1;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0x100, 0x100, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 2;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0x200, 0x100, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 3;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0, 0x1e0, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 4;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0x100, 0x1e0, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 5;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0x200, 0x1e0, -1, DRAW_SOLID, nullptr);
      }

      D2gfx::D2GFX::EndScene();
      } else {
        return 0;
      }
    }
    if (!((int)(uint32_t)gBetaScreenIndex >= gnBetaScreenCount || (dwNowTick = GetTickCount() , dwNowTick > gBetaScreenEntries[gBetaScreenIndex].lastLoadTick + 10000))) {
      return 0;
    }

    gBetaScreenIndex++;
    if ((int)(uint32_t)gBetaScreenIndex < gnBetaScreenCount) {
      return 0;
    }

    int iScreen = 0;
    if (gnBetaScreenCount > 0) {
      ppCachedImage = &gBetaScreenEntries[0];
      nScreenCount = gnBetaScreenCount;
      do {
        if (ppCachedImage->cachedImage) {
          Core::Archive::DC6FreeAndDelete(ppCachedImage->cachedImage);
          nScreenCount = gnBetaScreenCount;
          ppCachedImage->cachedImage = 0;
          ppCachedImage->lastLoadTick = 0;
        }

        iScreen++;
        ppCachedImage++;
      } while (iScreen < nScreenCount);
    }

    ClientModeInGame::SetExitVar1(0);
    return 1;
}

static inline BOOL __stdcall sIsMouseInRect(int32_t leftX, int32_t bottomY, int32_t width, int32_t height) {
    int nMouseX = Cursor::GetMouseX();
    int nMouseY = Cursor::GetMouseY();
    if (nMouseX >= leftX && nMouseX <= leftX + width && nMouseY >= bottomY - height && nMouseY <= bottomY) {
      return 1;
    }

    return 0;
}

// Set gCongratzOkClicked when congratz screen is clicked.
void __stdcall CongratzSetOkClicked(D2UIMouseMsgStrc * pMsg) {
    if (!(pMsg->uLParam.nLParam & 0x40000000U)) {
      gCongratzOkClicked = 1;
    }

    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

int32_t __fastcall GetCenteredTextX(uint16_t nStringId, int32_t nCenterX) {
    int iClear;
    uint16_t wszText[100];
    for (iClear = 0; iClear < (int)_countof(wszText); iClear++) {
      wszText[iClear] = L'\0';
    }

    uint16_t* pSourceStr = D2Lang::StrTable::strtable::GetLocaleString(nStringId);
    D2Lang::Unicode::UNISYS::strcpy(wszText, pSourceStr);
    int32_t nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszText) / 2;
    return nCenterX - nTextWidth;
}

void __stdcall DrawLoadingScreenText() {
    int iLoop;
    uint16_t wszText[100];
    int nCenterX = UI::ui::ScreenSizeX / 2;
    for (iLoop = 0; iLoop < (int)_countof(wszText); iLoop++) {
      wszText[iLoop] = L'\0';
    }

    uint16_t* pClearPtr = D2Lang::StrTable::strtable::GetLocaleString(0x13ea);
    D2Lang::Unicode::UNISYS::strcpy(wszText, pClearPtr);
    int32_t nTextWidth;
    int32_t nTextX = nCenterX - D2Win::Src::D2WinFont::DrawText0(wszText) / 2;
    int32_t nTextY = 0x3e;
    if (gClientGameData.CLIENT_bExpansion) {
      nTextY = 100;
    }

    D2Win::Src::D2WinFont::D2WinFontDrawText(D2Lang::StrTable::strtable::GetLocaleString(0x13ea), nTextX, nTextY, 4, 0);
    if (!gClientGameData.CLIENT_bExpansion) {
      nTextWidth = GetCenteredTextX(0x13eb, UI::ui::ScreenSizeX / 2);
      D2Win::Src::D2WinFont::D2WinFontDrawText(D2Lang::StrTable::strtable::GetLocaleString(0x13eb), nTextWidth, 0x6b, 4, 0);
    }

    nTextWidth = 0xe8;
    if (gClientGameData.CLIENT_bExpansion) {
      nTextWidth = 0x110;
    }

    nCenterX = UI::ui::ScreenSizeX / 2;
    for (iLoop = 0; iLoop < (int)_countof(wszText); iLoop++) {
      wszText[iLoop] = L'\0';
    }

    pClearPtr = D2Lang::StrTable::strtable::GetLocaleString(0x13ec);
    D2Lang::Unicode::UNISYS::strcpy(wszText, pClearPtr);
    nTextX = nCenterX - D2Win::Src::D2WinFont::DrawText0(wszText) / 2;
    D2Win::Src::D2WinFont::D2WinFontDrawText(D2Lang::StrTable::strtable::GetLocaleString(0x13ec), nTextX, nTextWidth, 4, 0);
}

// Set gExitCutscenePlayed flag.
void __stdcall SetExitCutscenePlayed() {
    gExitCutsceneState.cutscenePlayed = 1;
}

void __stdcall SetExitVar3ToTrue() {
    D2CLIENT_ExitVar3 = 1;
}

// Set pending exit cutscene id (quest/cutscene).
void __fastcall SetPendingExitCutsceneId(int32_t nCutsceneId) {
    gExitCutsceneState.pendingCutsceneId = nCutsceneId;
}

D2BNetClientCallbacksStrc * __stdcall GetBNetClientCallbacks() {
    return gpBNetClientCallbacks;
}

// PfModesExitGame: cleanup view/UI/record/rosters, then return APPMODE_CONTINUE.
eD2ClientAppMode __stdcall PfModesExitGame() {
    View::FreeLookupTables();
    Cursor::UIFreeCursor();
    Record::FreeGameRecord();
    Roster::ClearBothRosterLists();
    RosterPets::FreeRosterPet();
    _Message::UndoLastEventRegistrations();
    return APPMODE_CONTINUE;
}

// Apply no-save option (disables saving).
void __fastcall NoSaveFlag(D2IniConfigStrc * pIniConfig) {
    if (!pIniConfig->bNOSAVE) {
      return;
    }

    D2Game::PlayerSaveEnableSaveFileWriting(0);
}

// Set starting act from config; validates and halts on invalid values.
void __fastcall StartingAct(D2IniConfigStrc * pIniConfig) {
    int nAct = pIniConfig->nACT;
    if (!nAct) {
      return;
    }
    if (!(nAct < 6)) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xd26);
      exit(-1);
    }
    if (!(nAct > 0)) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xd27);
      exit(-1);
    }

    D2Game::GAME::Server::InitStartingAct(nAct - 1);
    return;
}

// Apply TCP/IP game server address from config.
void __fastcall JoinTcpIpServer(D2IniConfigStrc * pIniConfig) {
    bool bCharsEqual = !strcmp(pIniConfig->szSERVERIP, "0");
    if (!bCharsEqual) {
      Storm::Source::SSTR::SStrCopy(string_IpAddressTcpIp, pIniConfig->szSERVERIP, 0x7fffffff);
    }

    Storm::Source::SSTR::SStrCopy(CLIENT_GameName, pIniConfig->szGAMENAME, 0x7fffffff);
    geGameType = pIniConfig->nGAMETYPE;
    gnTcpIpJoinId = pIniConfig->nJOINID;
    gnTcpIpComInt = pIniConfig->nCOMINT;
}

// Apply Battle.net server address from config.
void __fastcall JoinBNetServer(D2IniConfigStrc * pIniConfig) {
    bool bBnetIpIsZero = !strcmp(pIniConfig->szBATTLENETIP, "0");
    if (bBnetIpIsZero) {
      return;
    }

    Storm::Source::SSTR::SStrCopy(string_IpaddressGameserverBattlenet, pIniConfig->szSERVERIP, 0x7fffffff);
}

// Apply MCP server address from config.
void __fastcall JoinMcpServer(D2IniConfigStrc * pIniConfig) {
    bool bMcpIpIsZero = !strcmp(pIniConfig->szMCPIP, "0");
    if (bMcpIpIsZero) {
      return;
    }

    Storm::Source::SSTR::SStrCopy(gszMcpServerIpAddress, pIniConfig->szMCPIP, 0x7fffffff);
}

// Apply player class selection from config (string).
void __fastcall PlayerClass(D2IniConfigStrc * pIniConfig) {
    if (pIniConfig->bAMAZON) {
      nD2PlayerClassID = CLASS_AMAZON;
    }
    if (pIniConfig->bPALADIN) {
      nD2PlayerClassID = CLASS_PALADIN;
    }
    if (pIniConfig->bSORCERESS) {
      nD2PlayerClassID = CLASS_SORCERESS;
    }
    if (pIniConfig->bNECROMANCER) {
      nD2PlayerClassID = CLASS_NECROMANCER;
    }
    if (pIniConfig->bBARBARIAN) {
      nD2PlayerClassID = CLASS_BARBARIAN;
    }
    if (pIniConfig->bDRUID) {
      nD2PlayerClassID = CLASS_DRUID;
    }
    if (!pIniConfig->bASSASSIN) {
      return;
    }

    nD2PlayerClassID = CLASS_ASSASSIN;
}

// Set fullscreen rendering mode.
void __fastcall InitFullscreen(D2IniConfigStrc * pIni) {
    if (!pIni->bWINDOW) {
      return;
    }

    Rendering::SetCurrentEngineToOne();
}

// Adjust fixed aspect ratio setting based on config.
void __fastcall AspectRatio(D2IniConfigStrc * pIniConfig) {
    if (!pIniConfig->bASPECT) {
      return;
    }

    D2gfx::D2GFX::DisableFixAspect();
}

// Apply gamma setting from config.
void __fastcall InitGamma(D2IniConfigStrc * pIniConfig) {
    if (!pIniConfig->nGAMMA) {
      return;
    }

    Rendering::InitGamma(pIniConfig->nGAMMA);
}

// Apply vsync setting from config.
void __fastcall InitVsync(D2IniConfigStrc * pIniConfig) {
    if (!pIniConfig->bVSYNC) {
      return;
    }

    D2gfx::D2GFX::EnableVSync();
}

// Enable/init logging from config.
void __fastcall InitLog(D2IniConfigStrc * pIniConfig) {
    if (!pIniConfig->bLOG) {
      return;
    }

    D2Common::Src::LogManager::LoggingEnableLogFile(1);
}

// Apply forced game seed from config.
void __fastcall CustomSeed(D2IniConfigStrc * pIniConfig) {
    if (!pIniConfig->nSEED) {
      return;
    }

    D2Game::GAME::Server::SetForcedGameSeed(pIniConfig->nSEED);
}

// Apply character name from config.
void __fastcall CharName(D2IniConfigStrc * pIniConfig) {
    char* szName = pIniConfig->szNAME;
    if (!strcmp(szName, "0")) {
      return;
    }

    int nLength = strlen(szName);
    nLength++;
    memset(D2Game::Save::szSaveCharacterName, 0, sizeof(D2Game::Save::szSaveCharacterName));
    if (nLength > 0x10) {
      nLength = 0x10;
    }

    strncpy(D2Game::Save::szSaveCharacterName, szName, nLength);
}

// Apply realm selection from config.
void __fastcall GameRealm(D2IniConfigStrc * pIniConfig) {
    Storm::Source::SSTR::SStrCopy(RealmName, pIniConfig->szREALM, sizeof(RealmName));
}

// Set arena flags from config.
void __fastcall ArenaFlags(D2IniConfigStrc * pIni) {
    ToggleDefaultActiveFlag(0);
}

// Apply player class selection by id.
void __fastcall PlayerClassId(D2IniConfigStrc * pIniConfig) {
    SetDefaultCharClass((eD2PlayerClassIDDWORD)(uint8_t)pIniConfig->nCTEMP_MaybePlayerClass);
}

void __fastcall GlobalSetGameVersionInfo(D2IniConfigStrc * pIniConfig) {
    if (!pIniConfig->pBNetClientCallbacks) {
      return;
    }

    gpBNetClientCallbacks = pIniConfig->pBNetClientCallbacks;
}

// Disable data compression and persist setting to registry.
void __fastcall NoCompression(D2IniConfigStrc * pIniConfig) {
    if (!pIniConfig->bNOCOMPRESS) {
      return;
    }

    D2CMP::SRC::SpriteCache::SetCompressedDataGlobalAndSaveItToRegistry((uint32_t)pIniConfig->bNOCOMPRESS);
}

// Enable use of TXT data tables (modding/dev override).
void __fastcall UseTxt(D2IniConfigStrc * pIniConfig) {
    D2Common::DATATBLS::DataTbls::SgtDataTableSetupIfUseTxt((uint32_t)!pIniConfig->bTXT);
}

// Calls every init callback of the ClientInitFunctions table.
BOOL __fastcall LoadDataForGame(D2IniConfigStrc * pIni) {
    static uint32_t gClientInitOk = 0x1;
    static const fpServerInitFunctions ClientInitFunctions[] = {
        &D2Client::GAME::Game::InitFullscreen,
        &D2Client::GAME::Game::InitFullscreen,
        &D2Client::GAME::Game::InitFullscreen,
        &D2Client::GAME::Game::AspectRatio,
        &D2Client::GAME::Game::InitGamma,
        &D2Client::GAME::Game::InitVsync,
        &D2Client::GAME::Game::JoinTcpIpServer,
        &D2Client::GAME::Game::JoinTcpIpServer,
        &D2Client::GAME::Game::JoinTcpIpServer,
        &D2Client::GAME::Game::JoinTcpIpServer,
        &D2Client::GAME::Game::JoinTcpIpServer,
        &D2Client::GAME::Game::JoinBNetServer,
        &D2Client::GAME::Game::JoinMcpServer,
        &D2Client::GAME::Game::PlayerClass,
        &D2Client::GAME::Game::PlayerClass,
        &D2Client::GAME::Game::PlayerClass,
        &D2Client::GAME::Game::PlayerClass,
        &D2Client::GAME::Game::PlayerClass,
        &D2Client::GAME::Game::CharName,
        &D2Client::GAME::Game::GameRealm,
        &D2Client::GAME::Game::PlayerClassId,
        &D2Client::GAME::Game::StartingAct,
        &D2Client::GAME::Game::InitLog,
        &D2Client::GAME::Game::NoSaveFlag,
        &D2Client::GAME::Game::CustomSeed,
        &D2Client::GAME::Game::ArenaFlags,
        &D2Client::GAME::Game::GlobalSetGameVersionInfo,
        &D2Client::GAME::Game::JoinTcpIpServer,
        &D2Client::GAME::Game::NoCompression,
        &D2Client::GAME::Game::UseTxt
    };

    gClientInitOk = 1;
    for (fpServerInitFunctions fpInit : ClientInitFunctions) {
      fpInit(pIni);
    }

    return gClientInitOk;
}

BOOL __stdcall GetExitFlag3() {
    return D2CLIENT_ExitVar3;
}

void __stdcall UIResetInputState() {
    gnMouseButtonEventState = 0x10;
    gnPrimaryClickState = 0x10;
    gQueuedPrimaryClick = 0;
    gQueuedSecondaryClick = 0;
    gnQueuedPrimaryClickX = 0;
    Select::ClearSelectedUnit();
}

void __stdcall ClearQueuedClicks() {
    gQueuedPrimaryClick = 0;
    gQueuedSecondaryClick = 0;
    gnQueuedPrimaryClickX = 0;
}

int32_t __stdcall GetEntryIndex() {
    return gClientGameData.gnRecordEntryIndex;
}

uint32_t __stdcall GetGlobalTickCount() {
    return gClientGameData.uGlobalTickCountA;
}

uint32_t __stdcall GetSyncTickCount() {
    return gClientGameData.gdwSyncTickCount;
}

void __fastcall SetSyncTickCount(uint32_t dwTickCount) {
    gClientGameData.gdwSyncTickCount = dwTickCount;
}

uint32_t __stdcall GetFpsDrawn() {
    return gClientGameData.fps_drawn;
}

uint32_t __stdcall GetFPSSkip() {
    return gClientGameData.fps_skip;
}

int32_t __stdcall GnRecordingIndex() {
    return gClientGameData.gnRecordEntryIndex;
}

uint32_t __stdcall GetStepsOfMissileMovement() {
    return gClientGameData.gdwSyncTickCountPrev;
}

eD2GSGameType __stdcall GetD2GSGameType() {
    return geGameType;
}

void __fastcall ExtendTimeout(int32_t nDelayMs) {
    DWORD dwCurrentTick = GetTickCount();
    if (!(dwCurrentTick + nDelayMs > (uint32_t)gClientGameData.gdwCatchupTimeoutTick)) {
      return;
    }

    gClientGameData.gdwCatchupTimeoutTick = dwCurrentTick + nDelayMs;
}

void __stdcall LoadActTiles(uint8_t nAct) {
    char szFilename[60];
    D2TileLibraryHashStrc* pTileLibrary;
    nAct++;
    for (int nLvlTypeId = 0; nLvlTypeId < 0x24; nLvlTypeId++) {
      if (D2Common::DATATBLS::LvlTbls::LvlTypesCheckIfTypeIsAssignedToAct(nLvlTypeId, nAct)) {
        for (int nFileIndex = 0; nFileIndex < 0x20; nFileIndex++) {
          D2Common::DATATBLS::LvlTbls::GetLvlTypeFilename(nLvlTypeId, nFileIndex, (uint8_t*)szFilename);
          if (szFilename[0] != '0' && szFilename[0] != '\0') {
            D2CMP::SRC::TileProjects::Alloc(&pTileLibrary, szFilename);
          }
        }
      }
    }

    D2CMP::SRC::TileProjects::Alloc(&pTileLibrary, "data\\global\\tiles\\act1\\barracks\\warp.dt1");
    D2CMP::SRC::TileProjects::Alloc(&pTileLibrary, "data\\global\\tiles\\act1\\outdoors\\blank.dt1");
}

void CheckColorTxtOverride() {
    D2MPQFileStrc* pFileHandle;
    char byColorByte;
    if (gbBloodFlag) {
      return;
    }

    BOOL bFileExists = D2Hell::CheckIfFileExists(nullptr, "Data\\Local\\Color.txt", &pFileHandle, 1);
    if (!bFileExists) {
      return;
    }

    D2Hell::D2FileReadFile(nullptr, pFileHandle, &byColorByte, 1);
    D2Hell::D2FileCloseFile(nullptr, pFileHandle);
    if (byColorByte != '1') {
      return;
    }

    gbBloodFlag = 1;
}

BOOL __stdcall GetBloodFlag() {
    return gbBloodFlag;
}

void __fastcall SetDifficulty(char nDifficulty) {
    CLIENT_nDifficulty = nDifficulty;
}

void __fastcall SetExpansion(uint8_t bExpansion) {
    gClientGameData.CLIENT_bExpansion = (uint32_t)bExpansion;
}

void __fastcall SetLadder(BOOL bLadder) {
    gClientGameData.CLIENT_bLadder = bLadder;
}

uint32_t __stdcall GetLadderOrGameType() {
    uint32_t bResult = gClientGameData.CLIENT_bLadder;
    if (!((uint32_t)(geGameType - GAMETYPE_BNET_BETA) > 1)) {
      return bResult;
    }

    bResult = 1;
    return bResult;
}

BOOL __stdcall CheckExpansion() {
    return gClientGameData.CLIENT_bExpansion;
}

uint8_t __stdcall GetDificulity() {
    return CLIENT_nDifficulty;
}

// Clear in-game UI flags for several UI elements.
void __stdcall ClearInGameUIFlags() {
    _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), &g_UIFlagInitGameDataPanel1, 1);
    _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), g_UIFlagInitGameDataPanel2, 2);
    _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), g_UIFlagInitGameDataPanel3, 2);
}

void __stdcall RegisterEventHandlers() {
    _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), &g_UIFlagInitGameDataPanel1, 1);
    _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), g_UIFlagInitGameDataPanel2, 2);
    _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), g_UIFlagInitGameDataPanel3, 2);
}

void __fastcall ExitGame(int32_t nUnused) {
    ClientModeInGame::SetExitVar1(0);
    D2CLIENT_ExitVar2 = 1;
    Msg::SendLeaveGame();
    D2CLIENT_ExitVar3 = 1;
}

static inline uint32_t TIMER_IsExpired(D2ClientTimerStrc * pTimer) {
    if (pTimer->dwDurationMs) {
      int nRemaining;
      DWORD dwNow = GetTickCount();
      if (dwNow >= pTimer->dwStartTick + pTimer->dwDurationMs) {
        pTimer->dwStartTick = 0;
        pTimer->dwDurationMs = 0;
        nRemaining = 0;
      } else {
        nRemaining = pTimer->dwStartTick - dwNow + pTimer->dwDurationMs;
      }

      return nRemaining == 0;
    }

    return 1;
}

uint32_t __fastcall CheckTimerExpired(D2ClientTimerStrc * pTimer) {
    return TIMER_IsExpired(pTimer);
}

// Timer helper: checks [start,duration] pair, clears when expired, returns active status.
uint32_t __fastcall TimerIsActiveAndUpdate(D2ClientTimerStrc * pTimer) {
    return !TIMER_IsExpired(pTimer);
}

// Send exit-game request (0x69) if not already exiting; updates exit flags.
void __stdcall SendExitGameRequest(D2UIMouseMsgStrc * pMsg) {
    gRunKeyDown = 0;
    if (D2CLIENT_ExitVar3) {
      UI::ui::FreeAllPanelAssets();
      Select::InitConstants();
      pMsg->bHandled = 0;
      return;
    }

    Msg::SendLeaveGame();
    D2CLIENT_ExitVar2 = 1;
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
}

void __fastcall AllocAct(uint8_t nActNo, int32_t nMapSeed, int32_t nAutomap, eD2LevelId eLevel) {
    LoadActTiles(nActNo);
    if (sgpDrlgAct) {
      D2Common::DUNGEON::Dungeon::FreeAct(sgpDrlgAct);
    }

    sgpDrlgAct = D2Common::DUNGEON::Dungeon::AllocAct(nActNo, nMapSeed, 1, nullptr, CLIENT_nDifficulty, nullptr, eLevel, UI::Automap::RevealRoomCallback, (fTownAutoMap)UI::Automap::AutoMapAddTown);
    if (gbActInitExpansionFlag != '\0' && nActNo == 1 && sgpDrlgAct) {
      D2Common::Environment::DrlgEnvInitEnvironment(sgpDrlgAct, UNIT::CUnit::GetCurrentRoom(), 5, 0, 1);
    }

    gbActInitExpansionFlag = 0;
    UI::ui::SetActNo((uint32_t)nActNo);
    UI::Draw::LoadGame(1);
    *D2GameGame0x546 = D2Game_Line0x546();
    D2GameGame0x546->nInitSeed = nMapSeed;
    D2GameGame0x546->nAutomap = nAutomap;
    UI::Automap::InitPaletteColors();
    View::Init();
    UI::ui::InitGlobalsWithColors();
    gnWeatherOverlayActId = eLevel;
    Engine::Gfx::FreeMonsterCofCache();
    Engine::Gfx::LoadMonsterCofArchive(nActNo);
    gnActTransitionFadeFrames = 1;
    DWORD dwNow = GetTickCount();
    if (!(dwNow + 10000 > (uint32_t)gClientGameData.gdwCatchupTimeoutTick)) {
      return;
    }

    gClientGameData.gdwCatchupTimeoutTick = dwNow + 10000;
}

// InitClientSide: reset globals, init client pool, view/UI, loading screen, send join packet for network
// games, init palette/weather/lighting/chat; set CurrentDrawFunction and flags.
void __stdcall InitClientSide() {
    gLoadTimerDurationMs.dwStartTick = 0;
    gLoadTimerDurationMs.dwDurationMs = 0;
    gExitCutsceneState.cutscenePlayed = 0;
    gExitCutsceneState.pendingCutsceneId = 0;
    gCongratzOkClicked = 0;
    gLevelLoadInProgress = 0;
    gClickModifierDown = 0;
    memset(&gClientGameData, 0, sizeof(gClientGameData));
    Fog::Memory::InitPoolSystem(&gClientGameData.gpClientPoolManager, "Client Pool System", 0x40000, 0x1000);
    UNIT::Player::HandshakeSetClientPlayerUnit(nullptr);
    CheckColorTxtOverride();
    if (!D2GameView) {
      D2GameView = View::AllocGameView();
    }

    UI::MiniPanel::InitMiniPanel();
    UI::Draw::LoadingsScreen();
    UI::Draw::LoadGame(1);
    if (geGameType == GAMETYPE_OBNET_JOIN || geGameType == GAMETYPE_LAN_JOIN || geGameType == GAMETYPE_OBNET_HOST || geGameType == GAMETYPE_LAN_HOST) {
      Msg::SendSaveFile(1);
    }

    D2Hell::RegisterExitFunc((pfnFaultError)ExitFunc);
    PalShift::InitPal();
    D2CMP::Pallete::PaletteInitItemPalettes();
    UI::Draw::AdjustMemoryBudget(gClientGameData.gpClientPoolManager, 1);
    int initOk = ClientModeInGame::InitCallback();
    D2CLIENT_ExitVar3 = (BOOL)(initOk != 0);
    gConnectLongTimeoutStartTick = GetTickCount();
    gConnectShortTimeoutStartTick = GetTickCount();
    gClientGameData.CurrentDrawFunction = InGameDraw;
    gClientGameData.gnRecordEntryIndex = 0;
    gClientGameData.gnFramesDrawnCounter = 0;
    View::SetCenterXY(D2GameView, 0, 0);
    UI::Path::TypeOfUiOverlayOverWorld(0);
    gClientGameData.gnGameDataValue04fc = 0;
    Source::ClientEngine::ClearActiveUnitSlotArray();
    D2Client::Draw::Weather::EnvInitClientSide2();
    Source::ClientEngine::InitQuestStateGlobals();
    D2GameGame0x546 = D2_NEW_AT(D2Game_Line0x546, ".\\GAME\\Game.cpp", 0x546);
    UNIT::Player::ClearServerAndClientUnitLists();
    D2Client::Draw::LightMap::ClearToBlack();
    D2Client::Draw::Weather::Init();
    UI::Chat::InitHistoryIndices();
    D2CLIENT_ExitVar2 = 0;
    ServerLoadingComplete = 0;
}

void __fastcall ConnectionRefused(int32_t nReason) {
    uint32_t bLoadTimerActive = TimerIsActiveAndUpdate(&gLoadTimerDurationMs);
    if (!(!bLoadTimerActive && !gShowEndGameCutscene && !gExitCutsceneState.cutscenePlayed)) {
      return;
    }

    gnConnectionRefusedReason = nReason;
    if (nReason >= 0x1d) {
      gnConnectionRefusedReason = 9;
    }

    UI::ui::CloseActivePanels(1, 0);
    gLoadTimerDurationMs.dwStartTick = GetTickCount();
    gLoadTimerDurationMs.dwDurationMs = 0x9c4;
    D2CLIENT_ExitVar3 = 1;
    ServerLoadingComplete = 0;
    D2GS_Connected = 0;
    ClientModeInGame::SetExitVar1(0);
}

// While load timer active, draw loading message; otherwise cleanup after loading act.
uint32_t __stdcall LoadingScreenUpdateOrCleanup(uint32_t dwUnused) {
    uint32_t bExpired = 0;
    if (TIMER_IsExpired(&gLoadTimerDurationMs)) {
      UI::ui::CleanupAfterLoadingAct();
      bExpired = 1;
    } else {
      DrawLoadingMessage();
    }

    return bExpired;
}

void __stdcall InputHandleMinimapClick(D2UIMouseMsgStrc * pMsg) {
    int nBottomY = UI::Inv::ScreenSizeY - 0x50;
    int nLeftX = UI::ui::ScreenSizeX / 2 - 0x30;
    int nMouseX = Cursor::GetMouseX();
    int nMouseY = Cursor::GetMouseY();
    if (nMouseX >= nLeftX && nMouseX <= nLeftX + 0x60 && nMouseY >= nBottomY - 0x20 && nMouseY <= nBottomY) {
      gbMinimapClickValid = 1;
      gQueuedPrimaryClick = 0;
      gQueuedSecondaryClick = 0;
      gnQueuedPrimaryClickX = 0;
      pMsg->bHandled = 1;
      pMsg->dwResult = 0;
      Storm::SMsgBreakHandlerChain(pMsg);
      return;
    }

    gQueuedPrimaryClick = 0;
    gQueuedSecondaryClick = 0;
    gnQueuedPrimaryClickX = 0;
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

// Handle congratz OK button hit-test; sets gCongratzOkClicked or clears click queues.
void __stdcall CongratzHandleOkButton(D2UIMouseMsgStrc * pMsg) {
    gbMinimapClickValid = 0;
    if (sIsMouseInRect(UI::ui::ScreenSizeX / 2 - 0x30, UI::Inv::ScreenSizeY - 0x50, 0x60, 0x20)) {
      gCongratzOkClicked = 1;
      pMsg->bHandled = 1;
      pMsg->dwResult = 0;
      Storm::SMsgBreakHandlerChain(pMsg);
      return;
    }

    gQueuedPrimaryClick = 0;
    gQueuedSecondaryClick = 0;
    gnQueuedPrimaryClickX = 0;
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall DrawCharacterPortrait() {
    int nTitleIndex;
    uint16_t awcTitle[100];
    uint16_t awcName[100];
    D2CharPortraitTextStrc sText;
    D2IniConfigStrc* pIniData = ClientModeInGame::D2IniDataGetter();
    for (nTitleIndex = 0; nTitleIndex < (int)_countof(awcName); nTitleIndex++) {
      awcName[nTitleIndex] = L'\0';
    }

    strcpy(sText.szName, pIniData->szNAME);
    D2Lang::toUnicode(awcName, sText.szName, 0x40);
    int32_t nHalfWidth = D2Win::Src::D2WinFont::DrawText0(awcName) / 2;
    int32_t nTextX = UI::ui::ScreenSizeX / 2 - nHalfWidth;
    D2Win::Src::D2WinFont::D2WinFontDrawText(awcName, nTextX, 0xbb, 4, 0);
    int ePlayerStatus = pIniData->eCTEMP_eD2PlayerStatus;
    uint8_t nClassId = nD2PlayerClassID;
    uint32_t nHardcore = ePlayerStatus & PLAYERSTATUS_Hardcore;
    uint32_t nExpansion = ePlayerStatus & PLAYERSTATUS_Expansion;
    for (nTitleIndex = 0; nTitleIndex < (int)_countof(awcTitle); nTitleIndex++) {
      awcTitle[nTitleIndex] = L'\0';
    }

    char* pSrcChar;
    int nDifficulty = CLIENT_nDifficulty;
    if (nDifficulty == 0) {
      nTitleIndex = (nExpansion != 0) + 4;
      if (nHardcore) {
        pSrcChar = D2Win::Src::D2WinSmack::D2CompGetTitleFromProgress(nClassId, nTitleIndex, nHardcore, nExpansion);
      } else {
        pSrcChar = D2Win::Src::D2WinSmack::D2CompGetTitleFromProgress(nClassId, nTitleIndex, 0, nExpansion);
      }
    } else if (nDifficulty == 1) {
      nTitleIndex = (nExpansion != 0) * 2 + 8;
      if (nHardcore) {
        pSrcChar = D2Win::Src::D2WinSmack::D2CompGetTitleFromProgress(nClassId, nTitleIndex, nHardcore, nExpansion);
      } else {
        pSrcChar = D2Win::Src::D2WinSmack::D2CompGetTitleFromProgress(nClassId, nTitleIndex, 0, nExpansion);
      }
    } else if (nDifficulty == 2) {
      nTitleIndex = (nExpansion ? 3 : 0) + 12;
      if (nHardcore) {
        pSrcChar = D2Win::Src::D2WinSmack::D2CompGetTitleFromProgress(nClassId, nTitleIndex, nHardcore, nExpansion);
      } else {
        pSrcChar = D2Win::Src::D2WinSmack::D2CompGetTitleFromProgress(nClassId, nTitleIndex, 0, nExpansion);
      }
    } else {
      return;
    }

    if (!pSrcChar) {
      return;
    }

    strcpy(sText.szTitle, pSrcChar);
    strcat(sText.szTitle, sText.szName);
    D2Lang::toUnicode(awcTitle, sText.szTitle, 0x40);
    nHalfWidth = D2Win::Src::D2WinFont::DrawText0(awcTitle) / 2;
    nTextX = UI::ui::ScreenSizeX / 2 - nHalfWidth;
    int32_t nY = 0x115;
    if (gClientGameData.CLIENT_bExpansion) {
      nY = 0x165;
    }

    D2Win::Src::D2WinFont::D2WinFontDrawText(awcTitle, nTextX, nY, 4, 0);
}

// End-game congrats screen; caches images in `gD2QServer.congratsBgImage`/`congratsOkButton` and uses
// `gD2QServer.frameSkipLevel` to decide whether to skip frames.
uint32_t __stdcall DrawCongratz(uint32_t dwUnused) {
    static DC6 * gpCongratzOkButtonDC6;
    static DC6 * gpCongratsBgDC6;

    int nFrameOffset;
    char szPalettePath[260];
    char szPathBg[260];
    char szPathPal[260];
    char szBaseName[260];
    D2GfxDataStrc sGfxData;
    int32_t nQueryResult = D2gfx::D2GFX::EndCutSceneReturnSceneState();
    if (!nQueryResult) {
      BOOL bDrawFlag;
      bDrawFlag = D2gfx::D2GFX::BeginScene(1, 0, 0, 0);
      if (!bDrawFlag) {
        return 0;
      }
      if (!gpCongratsBgDC6) {
        if (!gClientGameData.CLIENT_bExpansion) {
          strcpy(szBaseName, "endgame");
        } else {
          strcpy(szBaseName, "endgame2");
        }
        sprintf(szPathBg, "%s\\ui\\menu\\%s", "DATA\\GLOBAL", szBaseName);
        gpCongratsBgDC6 = Core::Archive::ImageLoadDC6Ex(szPathBg, 0);
        sprintf(szPathPal, "%s\\Palette\\%s\\pal.dat", "DATA\\GLOBAL", szBaseName);
        sprintf(szPalettePath, "%s\\Palette\\%s\\pal.pl2", "DATA\\GLOBAL", szBaseName);
        D2Win::Src::D2WinPalette::LoadPalette(szPathPal, szPalettePath);
      }
      if (!gpCongratzOkButtonDC6) {
        sprintf(szPathPal, "%s\\ui\\menu\\endgameok", "DATA\\GLOBAL");
        gpCongratzOkButtonDC6 = Core::Archive::ImageLoadDC6Ex(szPathPal, 0);
      }

      memset(&sGfxData, 0, sizeof(sGfxData));
      sGfxData.pDC6 = gpCongratsBgDC6;
      sGfxData.nDirection = 0;
      D2Win::Src::D2WinPalette::DrawSetOrReloadPalleteMain();
      sGfxData.nFrameNumber = 0;
      if (!gClientGameData.CLIENT_bExpansion) {
        D2gfx::D2GFX::DrawImage(&sGfxData, 0, 0x100, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 1;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0x100, 0x100, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 2;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0, UI::Inv::ScreenSizeY - 1, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 3;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0x100, UI::Inv::ScreenSizeY - 1, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 4;
        D2gfx::D2GFX::DrawImage(&sGfxData, UI::ui::ScreenSizeX / 2, 0x100, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 5;
        D2gfx::D2GFX::DrawImage(&sGfxData, UI::ui::ScreenSizeX / 2 + 0x100, 0x100, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 6;
        D2gfx::D2GFX::DrawImage(&sGfxData, UI::ui::ScreenSizeX / 2, UI::Inv::ScreenSizeY, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 7;
        D2gfx::D2GFX::DrawImage(&sGfxData, UI::ui::ScreenSizeX / 2 + 0x100, UI::Inv::ScreenSizeY, -1, DRAW_SOLID, nullptr);
      } else {
        D2gfx::D2GFX::DrawImage(&sGfxData, 0, 0x100, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 1;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0x100, 0x100, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 2;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0x200, 0x100, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 3;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0x300, 0x100, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 4;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0, 0x200, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 5;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0x100, 0x200, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 6;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0x200, 0x200, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 7;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0x300, 0x200, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 8;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0, 600, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 9;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0x100, 600, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 10;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0x200, 600, -1, DRAW_SOLID, nullptr);
        sGfxData.nFrameNumber = 0xb;
        D2gfx::D2GFX::DrawImage(&sGfxData, 0x300, 600, -1, DRAW_SOLID, nullptr);
      }

      D2Win::Src::D2WinFont::SetAndReturnLastFont(3);
      DrawLoadingScreenText();
      DrawCharacterPortrait();
      D2Win::Src::D2WinFont::SetAndReturnLastFont(1);
      memset(&sGfxData, 0, sizeof(sGfxData));
      sGfxData.pDC6 = gpCongratzOkButtonDC6;
      sGfxData.nDirection = 0;
      sGfxData.nFrameNumber = (int)(gbMinimapClickValid != 0);
      D2gfx::D2GFX::DrawImage(&sGfxData, UI::ui::ScreenSizeX / 2 - 0x30, UI::Inv::ScreenSizeY - 0x50, -1, DRAW_SOLID, nullptr);
      nQueryResult = GetCenteredTextX(0x13ee, UI::ui::ScreenSizeX / 2);
      nFrameOffset = 0;
      if (gbMinimapClickValid) {
        nFrameOffset = 2;
      }

      D2Win::Src::D2WinFont::D2WinFontDrawText(D2Lang::StrTable::strtable::GetLocaleString(0x13ee), nQueryResult - nFrameOffset, UI::Inv::ScreenSizeY - 0x58 + nFrameOffset, 0, 0);
      Cursor::DrawCursor();
      D2gfx::D2GFX::EndScene();
    }
    if (gCongratzOkClicked) {
      if (gpCongratsBgDC6) {
        Core::Archive::DC6FreeAndDelete(gpCongratsBgDC6);
        gpCongratsBgDC6 = 0;
      }
      if (gpCongratzOkButtonDC6) {
        Core::Archive::DC6FreeAndDelete(gpCongratzOkButtonDC6);
        gpCongratzOkButtonDC6 = 0;
      }

      ClientModeInGame::SetExitVar1(0);
      return 1;
    }
    return 0;
}

void __stdcall ShowEndGameCutscene() {
    gShowEndGameCutscene = 1;
    ClientModeInGame::D2IniData_client->eCTEMP_eD2PlayerStatus = CLIENT_nDifficulty + 1 << 0xa | ClientModeInGame::D2IniData_client->eCTEMP_eD2PlayerStatus & 0xe0ff;
}

// Client network timeout checks; triggers ConnectionRefused on long waits or failed connects.
void __stdcall CheckConnectionTimeouts() {
    if (!(geGameType != GAMETYPE_SINGLEPLAYER && geGameType != GAMETYPE_SINGLEPLAYER_UNCAPPED)) {
      return;
    }

    DWORD nowTick = GetTickCount();
    int32_t connectOk = D2Net::SRC::Client::IsConnected();
    if (!connectOk && !D2CLIENT_ExitVar3 && ServerLoadingComplete) {
      ConnectionRefused(7);
    }
    if (gLevelLoadInProgress && nowTick - gConnectLongTimeoutStartTick > 300000) {
      ConnectionRefused(7);
    }
    if (nowTick - gConnectShortTimeoutStartTick > 30000 && !ServerLoadingComplete && !D2CLIENT_ExitVar3 && !gLevelLoadInProgress) {
      ConnectionRefused(6);
    }
    if (!(!D2GS_Connected && !ServerLoadingComplete && !D2CLIENT_ExitVar3 && !gLevelLoadInProgress && (geGameType == GAMETYPE_LAN_JOIN || geGameType == GAMETYPE_OBNET_JOIN))) {
      return;
    }

    ConnectionRefused(6);
}

// Main game loop tick. Runs at ~25 FPS.
// SP: Server tick (QSERVER_TickAllGames) + ClientSideGameLoop + render
// MP: Receive packets + ClientSideGameLoop + render
// Frame skip logic prevents runaway when overloaded. Exits when D2CLIENT_ExitVar3 set.
uint32_t __stdcall GameLoopFrame(uint32_t dwUnused) {
    static uint32_t uGlobalTickCountB = 0x28;
    static int gnFrameSkipCounter;

    int32_t didTick = 0;
    int32_t didClientLoop = 0;
    D2UnitStrc* pPlayer = UNIT::Player::GetPlayerUnitUI();
#if defined(__EMSCRIPTEN__)
    // The window's shape, taken before anything of this frame: not while a level loads or a video
    // plays.
    if (ServerLoadingComplete && pPlayer && UNIT::CUnit::GetCurrentRoom() && !D2gfx::D2GFX::EndCutSceneReturnSceneState()) {
      ClientModeInGame::ApplyWidth();
    }
#endif
    if (geGameType == GAMETYPE_SINGLEPLAYER || geGameType == GAMETYPE_SINGLEPLAYER_UNCAPPED) {
      if (D2gfx::D2GFX::EndCutSceneReturnSceneState()) {
        SmoothFrames::Invalidate();
        gClientGameData.uGlobalElapsed = GetTickCount();
        return 0;
      }

      // This is what pauses the game in single player: the (single player) server runs further down.
      if ((UI::ui::GetFlag(UI_ESCMENU) || UI::ui::GetFlag(UI_CONFIG)) && pPlayer && UNIT::CUnit::GetCurrentRoom()) {
        gClientGameData.uGlobalElapsed = GetTickCount();
        if (SmoothFrames::KeepsEveryDraw()) {
          // No more of them than a display shows: what moves in the menu goes by the clock.
          static uint32_t uPausedDraw;
          if ((uint32_t)gClientGameData.uGlobalElapsed - uPausedDraw < 15) {
            return 0;
          }
          uPausedDraw = gClientGameData.uGlobalElapsed;
          SmoothFrames::BeginTickFrame();
        } else {
          SmoothFrames::Invalidate();
        }
        gClientGameData.CurrentDrawFunction(0);
        SmoothFrames::EndTickFrame();
        D2Client::Sound::SoundHdr::DrawAfterDraw();
        return 0;
      }
    }

    Record::RecordCurrentStep();
    if (gQueuedPrimaryClick) {
      ProcessQueuedPrimaryClick();
    }

    if (gQueuedSecondaryClick) {
      ProcessQueuedSecondaryClick();
    }

    UpdateMouseModifierKeyState();
    // Send a ping to the server.
    DWORD nowTick = GetTickCount();
    if (gClientGameData.TickToSendPingToServer < nowTick) {
      Msg::SendPing();
      gClientGameData.dwGlobalTickCountD = nowTick;
      if (ClientModeInGame::D2IniData_client->eCTEMP_eD2PlayerStatus & 4) {
        gClientGameData.TickToSendPingToServer = nowTick + 5000;
      } else {
        gClientGameData.TickToSendPingToServer = nowTick + 5000;
      }
    }

    gClientGameData.uGlobalTickCountA = GetTickCount();
    if (!gClientGameData.uGlobalElapsed) {
      gClientGameData.uGlobalElapsed = gClientGameData.uGlobalTickCountA - uGlobalTickCountB;
    }

    UpdateFrameStats();
    uint32_t frameElapsed = gClientGameData.uGlobalTickCountA - gClientGameData.uGlobalElapsed;
    if (frameElapsed >= uGlobalTickCountB) {
      gClientGameData.uGlobalElapsed = gClientGameData.uGlobalTickCountA;
      didTick = 1;
      if (gClientGameData.uGlobalTickCountA < (uint32_t)gClientGameData.gdwCatchupTimeoutTick) {
        frameElapsed -= uGlobalTickCountB;
        uint32_t catchupDelta = uGlobalTickCountB - 1;
        if (frameElapsed < catchupDelta) {
          catchupDelta = frameElapsed;
        }

        gClientGameData.uGlobalElapsed = gClientGameData.uGlobalTickCountA - catchupDelta;
        gnFrameSkipCounter = 0;
        frameElapsed = uGlobalTickCountB;
        gClientGameData.gdwLastFrameSyncTick = gClientGameData.uGlobalTickCountA;
        gClientGameData.fps_drawn = 25;
        gClientGameData.fps_skip = 0;
        gClientGameData.framesDrawn = 0;
        gClientGameData.framesSkipped = 0;
      }

      if (ServerLoadingComplete) {
        UNIT::UnitMode::ExecuteDeferredAction(pPlayer);
      }
    }

    // In single player (not TCP/IP) the game server runs as part of the drawing process, which is why
    // single player is capped hard at 25 frames: the server side has to run at 25 ticks per second.
    int32_t serverTickResult = 0;
    if (geGameType == GAMETYPE_SINGLEPLAYER) {
      D2Game::GAME::Server::HandleAnyIncomingPacket();
      serverTickResult = D2Game::GAME::Server::SrvProcessAllGames(1);
      if (serverTickResult) {
        D2Game::GAME::Server::QServerDispatchAndCleanup((uint32_t*)0x1, 0);
      }
    } else if (geGameType == GAMETYPE_SINGLEPLAYER_UNCAPPED) {
      D2Game::GAME::Server::HandleAnyIncomingPacket();
      serverTickResult = D2Game::GAME::Server::SrvProcessAllGames(1);
      D2Game::GAME::Server::QServerDispatchAndCleanup(0, 0);
    }

    // With frames drawn between ticks (SmoothFrames.cpp) a game on a server keeps single player's
    // beat: what the server sends waits for the tick that shows it, so the frame kept from the
    // tick before stays good until then, and only a tick draws.
    const bool bBetweenTicks = geGameType != GAMETYPE_SINGLEPLAYER && geGameType != GAMETYPE_SINGLEPLAYER_UNCAPPED &&
                               ServerLoadingComplete && !didTick && SmoothFrames::IsOn();

    // Client side packet receiving and processing.
    if (!bBetweenTicks) {
      D2GSHandleAllNonVariableSizePackets();
      UI::Chat::ProcessBattleNetMessage();
      D2MCPClient::McpConnect::ReadAndParsePacket();
    }
    CheckConnectionTimeouts();
    if (ServerLoadingComplete) {
      if (geGameType != GAMETYPE_SINGLEPLAYER && geGameType != GAMETYPE_SINGLEPLAYER_UNCAPPED) {
        if (didTick) {
          SmoothFrames::Stale();
          ClientSideGameLoop();
          gClientGameData.uGlobalElapsed += uGlobalTickCountB - frameElapsed;
#if defined(__EMSCRIPTEN__)
          // The beat moves to just after the server's messages; not while ticks are behind.
          if (frameElapsed < uGlobalTickCountB * 2) {
            gClientGameData.uGlobalElapsed += SmoothFrames::FollowServer((uint32_t)gClientGameData.uGlobalElapsed);
          }
#endif
          didClientLoop = 1;
          int nFpsDrawn = gClientGameData.fps_drawn;
          int nFrameSkipLevel = CalcFrameSkipLevel(frameElapsed / uGlobalTickCountB, nFpsDrawn);
          if (nFpsDrawn > 0x1c) {
            nFrameSkipLevel = 0;
          }

          if (gnFrameSkipCounter > nFrameSkipLevel) {
            gnFrameSkipCounter = 0;
          }
        } else if (!bBetweenTicks && (int)gClientGameData.fps_drawn > 0x16) {
          gnFrameSkipCounter = 0;
        }
      } else if (serverTickResult) {
        SmoothFrames::Stale();
        ClientSideGameLoop();
        didClientLoop = 1;
        if (frameElapsed <= uGlobalTickCountB) {
          gnFrameSkipCounter = 0;
        } else if (frameElapsed < uGlobalTickCountB * 2) {
          gClientGameData.uGlobalElapsed += uGlobalTickCountB - frameElapsed;
          gnFrameSkipCounter = 0;
        } else {
          gnFrameSkipCounter = (int)(gnFrameSkipCounter <= 1);
          gClientGameData.uGlobalElapsed += 1 - uGlobalTickCountB;
        }
      }
    }

    if (ServerLoadingComplete) {
      UNIT::Player::ClearRecursionClick();
      UI::LootFilter::Poll();
      Select::UpdateSelectedUnit();
      if (D2Sound::Src::D2SoundFast::IsAmbientStreaming()) {
        D2Sound::Src::D2SoundSmp::FreeSoundBuffer(0xb4);
        D2Sound::Src::D2SoundFast::StopMusic();
        D2Sound::Src::D2SoundSmp::SetGlobalVolume(0xff);
      }

      if (!gnFrameSkipCounter) {
        if (UNIT::CUnit::GetCurrentRoom()) {
          // What a tick draws is kept for the frames in between (SmoothFrames.cpp).
          if (didClientLoop || SmoothFrames::KeepsEveryDraw()) {
            SmoothFrames::BeginTickFrame();
          } else {
            SmoothFrames::Invalidate();
          }
          gClientGameData.CurrentDrawFunction(0);
          SmoothFrames::EndTickFrame();
          gClientGameData.gnFramesDrawnCounter++;
          gClientGameData.framesDrawn++;
        }
      } else if (didTick) {
        gClientGameData.framesSkipped++;
      }

      if (didClientLoop) {
        D2Client::Sound::SoundHdr::DrawAfterDraw();
      }

      gnFrameSkipCounter++;
    } else {
      SmoothFrames::Invalidate();
      D2gfx::D2GFX::EndCutSceneReturnSceneState();
    }

    if (!D2CLIENT_ExitVar3) {
      return 0;
    }

    SmoothFrames::Invalidate();
    D2Win::Src::D2WinPalette::LoadActPalette(0);
    UI::ui::CloseActivePanels(1, 0);
    if (geGameType == GAMETYPE_SINGLEPLAYER || geGameType == GAMETYPE_SINGLEPLAYER_UNCAPPED) {
      D2Game::GAME::Server::QServerShutdownAllGames();
    }

    if (geGameType == GAMETYPE_OBNET_HOST || geGameType == GAMETYPE_LAN_HOST) {
      EnterCriticalSection(&gHostGameStateCs);
      ExitingGame = 1;
      LeaveCriticalSection(&gHostGameStateCs);
      WaitForSingleObject(HostGameThread, 10000);
      HostGameThread = nullptr;
    }

    return 1;
}

// EnterGame mode. Setup UI flags, start host thread if hosting, init client-side game + sound, then run
// _Message::MessageGameLoop with DRAW_LowLevelDrawing (main in-game loop). Handles end-of-game
// cutscenes/cleanup.
eD2ClientAppMode __stdcall PfModesEnterGame() {
    static D2UIFlagInitStrc gsGameDataFlagInit[10] = {
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x201,
        /* .pfHandler = */ &D2Client::GAME::Game::UnderMousePrimaryClick
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x202,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandlePrimaryClickUp
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x204,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandleRightClick
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x205,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandleSecondaryClick
    },
    {
        /* .eEventType = */ 0x3,
        /* .nMessageOrKeyCode = */ 0x5b,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandlePassthrough
    },
    {
        /* .eEventType = */ 0x3,
        /* .nMessageOrKeyCode = */ 0x5c,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandlePassthrough
    },
    {
        /* .eEventType = */ 0x3,
        /* .nMessageOrKeyCode = */ 0x5d,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandlePassthrough
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x112,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandleSysCommand
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x10,
        /* .pfHandler = */ &D2Client::GAME::Game::SendExitGameRequest
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x1c,
        /* .pfHandler = */ &D2Client::GAME::Game::HandleMouseButtonEvent
    }
};
    static D2UIFlagInitStrc gsGameDataUIFlagInit[7] = {
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x201,
        /* .pfHandler = */ &D2Client::GAME::Game::BetaScreenNextPage
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x204,
        /* .pfHandler = */ &D2Client::GAME::Game::BetaScreenNextPage
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x100,
        /* .pfHandler = */ &D2Client::GAME::Game::BetaScreenNextPageIfVisible
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x1c,
        /* .pfHandler = */ &D2Client::GAME::Game::HandleMouseButtonEvent
    },
    {
        /* .eEventType = */ 0x3,
        /* .nMessageOrKeyCode = */ 0x5b,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandlePassthrough
    },
    {
        /* .eEventType = */ 0x3,
        /* .nMessageOrKeyCode = */ 0x5c,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandlePassthrough
    },
    {
        /* .eEventType = */ 0x3,
        /* .nMessageOrKeyCode = */ 0x5d,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandlePassthrough
    }
};
    static D2UIFlagInitStrc g_UIFlagInitGameDataPanel4[9] = {
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x201,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandleMinimapClick
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x204,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandleMinimapClick
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x202,
        /* .pfHandler = */ &D2Client::GAME::Game::CongratzHandleOkButton
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x205,
        /* .pfHandler = */ &D2Client::GAME::Game::CongratzHandleOkButton
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x100,
        /* .pfHandler = */ &D2Client::GAME::Game::CongratzSetOkClicked
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x1c,
        /* .pfHandler = */ &D2Client::GAME::Game::HandleMouseButtonEvent
    },
    {
        /* .eEventType = */ 0x3,
        /* .nMessageOrKeyCode = */ 0x5b,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandlePassthrough
    },
    {
        /* .eEventType = */ 0x3,
        /* .nMessageOrKeyCode = */ 0x5c,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandlePassthrough
    },
    {
        /* .eEventType = */ 0x3,
        /* .nMessageOrKeyCode = */ 0x5d,
        /* .pfHandler = */ &D2Client::GAME::Game::InputHandlePassthrough
    }
};
static uint32_t gdwHostGameThreadId;

    tagMSG sMsg;
    if (TIMER_IsExpired(&gLoadTimerDurationMs)) {
      ClientModeInGame::SetExitVar1(1);
    }

    BOOL bResult;

    View::InitLookupTables();
    InvResetItemDescFlags();
    UI::LootFilter::Reset();
    // The taller view: single player's own choice, elsewhere only what the server allows.
    TallScreen_Allowed() = geGameType == GAMETYPE_SINGLEPLAYER || geGameType == GAMETYPE_SINGLEPLAYER_UNCAPPED;
    _Message::SnapshotEventHandlers();
    Cursor::UIInitCursor(0);
    _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), gsGameDataFlagInit, 10);
    _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), &g_UIFlagInitGameDataPanel1, 1);
    _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), g_UIFlagInitGameDataPanel2, 2);
    _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), g_UIFlagInitGameDataPanel3, 2);
    if (geGameType == GAMETYPE_BNET || geGameType == GAMETYPE_OBNET_JOIN || geGameType == GAMETYPE_LAN_JOIN) {
      Msg::SendGameLogon((int16_t)gnTcpIpJoinId, gnTcpIpComInt);
    } else {
      Msg::SendCreateGame(CLIENT_GameName, GetArenaFlags());
      if (geGameType == GAMETYPE_OBNET_HOST || geGameType == GAMETYPE_LAN_HOST) {
        ExitingGame = 0;
        EnteringGame = 0;
        InitializeCriticalSection(&gHostGameStateCs);
        HostGameThread = CreateThread((LPSECURITY_ATTRIBUTES)0x0, 0, (LPTHREAD_START_ROUTINE)Server::QServerCooperativeThreadMain, (LPVOID)0x0, 0, (LPDWORD)&gdwHostGameThreadId);
      }
    }

    D2Client::Sound::SoundHdr::Init((uint32_t)ClientModeInGame::D2IniData_client->bSOUNDBKG);
    InitClientSide();
    bResult = Record::IsNotRecording();
    if (bResult || (bResult = Record::IsRecording() , bResult != 0)) {
      do {
        bResult = PeekMessageA(&sMsg, nullptr, 0, 0, 1);
      } while (bResult);

      bResult = Record::IsRecording();
      if (bResult) {
        Record::SetPlaybackActive();
      } else {
        bResult = Record::IsNotRecording();
        if (bResult) {
          Record::SetCleanupFunc();
        }
      }
    }

    Fog::Memory::SetPoolIdForMemoryManager(nullptr, 0);
    if (geGameType == GAMETYPE_OBNET_HOST || geGameType == GAMETYPE_LAN_HOST) {
      EnterCriticalSection(&gHostGameStateCs);
      EnteringGame = 1;
      LeaveCriticalSection(&gHostGameStateCs);
    }

    _Message::MessageGameLoop((::fpGameLoopFunction)GameLoopFrame);
    D2Sound::Src::D2SoundSmp::FreeSoundBuffer(0xb4);
    D2Client::Sound::SoundHdr::Shutdown();
    uint32_t bLoadTimerActive = TimerIsActiveAndUpdate(&gLoadTimerDurationMs);
    if (bLoadTimerActive && !gShowEndGameCutscene && !gExitCutsceneState.cutscenePlayed) {
      _Message::MessageGameLoop((::fpGameLoopFunction)LoadingScreenUpdateOrCleanup);
    }

    bResult = Record::IsNotRecording();
    if (bResult) {
      Record::SaveGameRecordToFile();
    }
    if (gShowEndGameCongrats) {
      _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), gsGameDataFlagInit, 10);
      _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), &g_UIFlagInitGameDataPanel1, 1);
      _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), g_UIFlagInitGameDataPanel2, 2);
      _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), g_UIFlagInitGameDataPanel3, 2);
      _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), gsGameDataUIFlagInit, 7);
      _Message::MessageGameLoop((::fpGameLoopFunction)DrawBetaScreen);
    } else {
      if (gShowEndGameCutscene) {
        ExitGamePlayCutScene(5);
        _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), gsGameDataFlagInit, 10);
        ClearInGameUIFlags();
        ClientModeInGame::SetScreenResolution(0);
        _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), g_UIFlagInitGameDataPanel4, 9);
        _Message::MessageGameLoop((::fpGameLoopFunction)DrawCongratz);
      } else {
        if (gExitCutsceneState.pendingCutsceneId) {
          ExitGamePlayCutScene(7);
          gExitCutsceneState.cutscenePlayed = 1;
        }
      }
    }

    uint8_t bPlayCongrats = 1;
    if (gExitCutsceneState.cutscenePlayed) {
      int nDifficulty = CLIENT_nDifficulty;
      int nPlayerStatus = (ClientModeInGame::D2IniData_client->eCTEMP_eD2PlayerStatus >> 8) & 0x1f;
      D2IniConfigStrc* pIniData = ClientModeInGame::D2IniData_client;
      switch (nDifficulty) {
        case 0:
          if (nPlayerStatus == 8) {
            bPlayCongrats = 0;
          } else if (nPlayerStatus == 0xc) {
            bPlayCongrats = 0;
          }
          break;
        case 1:
          if (nPlayerStatus == 0xc) {
            bPlayCongrats = 0;
          }
          break;
      }

      pIniData->eCTEMP_eD2PlayerStatus = ((nDifficulty << 0xa) + 0x500) | pIniData->eCTEMP_eD2PlayerStatus & 0xe0ff;
      if (bPlayCongrats) {
        _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), gsGameDataFlagInit, 10);
        ClearInGameUIFlags();
        ClientModeInGame::SetScreenResolution(2);
        _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), g_UIFlagInitGameDataPanel4, 9);
        _Message::MessageGameLoop((::fpGameLoopFunction)DrawCongratz);
      }
    }

    FreeClientSideStructures();
    D2Client::Sound::SoundHdr::ShutdownCleanup();
    View::FreeLookupTables();
    Cursor::UIFreeCursor();
    ClientModeInGame::ClientAppModeQueue(APPMODE_EXITGAME);
    if (gShowEndGameCongrats) {
      _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), gsGameDataUIFlagInit, 7);
      gShowEndGameCongrats = 0;
    } else {
      if (gShowEndGameCutscene) {
        _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), g_UIFlagInitGameDataPanel4, 9);
        gShowEndGameCutscene = 0;
      } else {
        if (bPlayCongrats && gExitCutsceneState.cutscenePlayed) {
          _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), g_UIFlagInitGameDataPanel4, 9);
          gExitCutsceneState.cutscenePlayed = 0;
        } else {
          _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), gsGameDataFlagInit, 10);
          ClearInGameUIFlags();
        }
      }
    }
    if ((geGameType == GAMETYPE_BNET_BETA || geGameType == GAMETYPE_OBNET_HOST || geGameType == GAMETYPE_BNET || geGameType == GAMETYPE_OBNET_JOIN) && gpBNetClientCallbacks) {
      gpBNetClientCallbacks->pfnSendLeaveGame();
    }

    return APPMODE_RENDER;
}

// Register -lng command-line option handler (language file) via SCMD::SCmdRegisterArgument.
BOOL __stdcall RegisterCmdLineLngOption() {
    Storm::Source::SCmdRegisterArgument(0x20000, -1, "lng", Lng::gszLngFileName, 0x104, 0, 0, nullptr);
    return 1;
}

void __stdcall FreeLanguage() {
    if (Lng::ghLngLibrary) {
      FreeLibrary(Lng::ghLngLibrary);
    }

    ghAccelTable = (HACCEL)0x0;
    Lng::ghLngLibrary = (HMODULE)0x0;
}

void __fastcall NoOpIniConfig2(D2IniConfigStrc * pIni) {

}

void __stdcall CheckAutomapCenterOnLoadThunk() {
    ::D2Client::GAME::Game::CheckAutomapCenterOnLoad();
}

::CELLIST * __fastcall ConstructCelList(::CELLIST * pCellList) {
    pCellList->m_linktoslot.m_prevlink = 0;
    pCellList->m_linktoslot.m_next = 0;
    pCellList->m_linktofull.m_prevlink = 0;
    pCellList->m_linktofull.m_next = 0;
    TSList<TCELENTRY, TSGetLink<TCELENTRY> >* pFrameList = &pCellList->m_frames;
    TSLink<TCELENTRY>* pHead = &pFrameList->m_terminator;
    pHead->m_next = 0;
    pHead->m_prevlink = pHead;
    pFrameList->m_linkoffset = 0;
    pFrameList->m_terminator.m_next = ~(intptr_t)pHead;
    return pCellList;
}

} // namespace D2Client::GAME::Game

// =============================================================================
// Co-located global data definitions
// =============================================================================

namespace D2Client::GAME::Game {

// Initialized data

D2ClientGameDataStrc gClientGameData = {};

} // namespace D2Client::GAME::Game

