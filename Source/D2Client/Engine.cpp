#include "Source/D2Client/Engine.h"
#include "Source/D2Client/Core/Archive.h"
#include "Source/D2Client/Engine/Cursor.h"
#include "Source/D2Client/D2GfxDataStrc.h"
#include "Source/D2Client/Draw/dLightMap.h"
#include "Source/D2Client/Engine/Gfx.h"
#include "Source/D2Client/Game/Game.h"
#include "Source/D2Client/Game/Msg.h"
#include "Source/D2Client/Message.h"
#include "Source/D2Client/Sound/Sound.h"
#include "Source/D2Client/Sound/SoundHdr.h"
#include "Source/D2Client/UI/EscMenu.h"
#include "Source/D2Client/UI/ui.h"
#include "Source/D2Client/Unit/CUnit.h"
#include "Source/D2Client/Unit/Monster.h"
#include "Source/D2Client/Unit/Player.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/D2Win/D2Win.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/D2ClientRoot.h"
#include "Source/D2Client/Engine.data.h"
#include "Source/D2Common/DataTbls/MonsterTbls.inline.h"
#include "Source/D2Common/Units/Units.inline.h"
#include "Source/D2Common/Units/Units.twin.inline.h"
#include "Source/D2Headers/D2UnitAccess.h"

D2UIFlagInitStrc gsUIEngineFlagInit[4] = {
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x201,
        /* .pfHandler = */ &D2Client::Engine::InputCharScreenOkDown
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x202,
        /* .pfHandler = */ &D2Client::Engine::InputCharScreenOkUp
    },
    {
        /* .eEventType = */ 0x3,
        /* .nMessageOrKeyCode = */ 0x1b,
        /* .pfHandler = */ &D2Client::Engine::InputCharScreenOkCancel
    },
    {
        /* .eEventType = */ 0x3,
        /* .nMessageOrKeyCode = */ 0xd,
        /* .pfHandler = */ &D2Client::Engine::InputCharScreenOkForce
    }
};
D2UIFlagInitStrc gsUIEngineFlagInit2[4] = {
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x201,
        /* .pfHandler = */ &D2Client::Engine::InputCharScreenDualButtonDown
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x202,
        /* .pfHandler = */ &D2Client::Engine::InputCharScreenDualButtonUp
    },
    {
        /* .eEventType = */ 0x3,
        /* .nMessageOrKeyCode = */ 0x1b,
        /* .pfHandler = */ &D2Client::Engine::InputCharScreenDualButtonCancel
    },
    {
        /* .eEventType = */ 0x3,
        /* .nMessageOrKeyCode = */ 0xd,
        /* .pfHandler = */ &D2Client::Engine::InputCharScreenDualButtonForce
    }
};
static uint32_t gbConnectionLost = 0;
D2ArchiveStrc * IMG_popupok_DiscPrompt = 0;
D2ArchiveStrc * IMG_okcancelbtn = 0;
D2ArchiveStrc * IMG_popupok_ConnLost = 0;
static uint32_t gnCharScreenInputState = 0;
static uint32_t gnCharScreenOkButtonPressed = 0;
static uint32_t gnConnectionLostScreenState = 0;
static uint32_t gbCharScreenOkPressed = 0;

namespace D2Client::Engine {

// Loads the popup and OK/cancel button images and the act palette; LoaderFreePopupImages undoes it.
void __stdcall LoaderLoadPopupImages() {
    IMG_popupok_DiscPrompt = (D2ArchiveStrc*)Core::Archive::ImageLoadDC6Ex("Data\\Global\\UI\\Bigmenu\\popupok", 0);
    IMG_popupok_ConnLost = (D2ArchiveStrc*)Core::Archive::ImageLoadDC6Ex("Data\\Global\\UI\\Bigmenu\\popupok", 0);
    IMG_okcancelbtn = (D2ArchiveStrc*)Core::Archive::ImageLoadDC6Ex("Data\\Global\\UI\\Menu\\okcancelbtn", 0);
    D2Win::Src::D2WinPalette::LoadActPalette(0);
}

static inline BOOL __stdcall sUIIsMouseInRect(int32_t nRectLeftX, int32_t nRectBottomY, int32_t nRectWidth, int32_t nRectHeight) {
    int nMouseX = Cursor::GetMouseX();
    int nMouseY = Cursor::GetMouseY();
    if (nMouseX >= nRectLeftX && nMouseX <= nRectLeftX + nRectWidth && nMouseY >= nRectBottomY - nRectHeight && nMouseY <= nRectBottomY) {
      return 1;
    }

    return 0;
}

void __stdcall DrawPopupOk(int32_t bDiscPrompt) {
    D2GfxDataStrc sGfxData;
    memset(&sGfxData, 0, sizeof(sGfxData));
    if (bDiscPrompt) {
      sGfxData.pDC6 = (DC6*)IMG_popupok_DiscPrompt;
    } else {
      sGfxData.pDC6 = (DC6*)IMG_popupok_ConnLost;
    }

    sGfxData.nDirection = 0;
    sGfxData.nFrameNumber = 0;
    D2gfx::D2GFX::DrawImage(&sGfxData, UI::Inv::gnPanelOffsetX + 0xbc, 0x148 - UI::Inv::gnPanelOffsetY, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = 1;
    D2gfx::D2GFX::DrawImage(&sGfxData, UI::Inv::gnPanelOffsetX + 0x1bc, 0x148 - UI::Inv::gnPanelOffsetY, -1, DRAW_SOLID, nullptr);
}

void __stdcall LoaderCheckForInsertedDiscs() {
    int32_t nPrevFont = D2Win::Src::D2WinFont::SetAndReturnLastFont(1);
    /* Please Insert the Diablo II */ UI::ui::DrawTextCentered(UI::ui::ScreenSizeX / 2 - 132, 190 - UI::Inv::gnPanelOffsetY, UI::Inv::gnPanelOffsetX + 452, D2Lang::StrTable::strtable::GetLocaleString(5168), 0);
    BOOL bIsExpansion = Fog::D2CheckExpansionGame();
    int32_t nColor_lcl = 0;
    if (bIsExpansion) {
      UI::ui::DrawTextCentered(UI::ui::ScreenSizeX / 2 - 132, 205 - UI::Inv::gnPanelOffsetY, UI::Inv::gnPanelOffsetX + 452, D2Lang::StrTable::strtable::GetLocaleString(21880), nColor_lcl);
    } else {
      UI::ui::DrawTextCentered(UI::ui::ScreenSizeX / 2 - 132, 205 - UI::Inv::gnPanelOffsetY, UI::Inv::gnPanelOffsetX + 452, D2Lang::StrTable::strtable::GetLocaleString(5169), nColor_lcl);
    }

    D2Win::Src::D2WinFont::SetAndReturnLastFont(nPrevFont);
}

void __stdcall DrawOkCancel(int32_t nFrameNumber) {
    D2GfxDataStrc sGfxData;
    memset(&sGfxData, 0, sizeof(sGfxData));
    sGfxData.pDC6 = (DC6*)IMG_okcancelbtn;
    sGfxData.nFrameNumber = nFrameNumber;
    sGfxData.nDirection = 0;
    D2gfx::D2GFX::DrawImage(&sGfxData, UI::Inv::gnPanelOffsetX + 0x110, 0x13e - UI::Inv::gnPanelOffsetY, -1, DRAW_SOLID, nullptr);
}

void __stdcall LoaderDrawInsertDiscMessage() {
    int32_t nPrevFont = D2Win::Src::D2WinFont::SetAndReturnLastFont(1);
    UI::ui::DrawTextCentered(UI::Inv::gnPanelOffsetX + 0x110, 0x136 - UI::Inv::gnPanelOffsetY, UI::Inv::gnPanelOffsetX + 0x170, D2Lang::StrTable::strtable::GetLocaleString(0x13ee), 0);
    D2Win::Src::D2WinFont::SetAndReturnLastFont(nPrevFont);
}

void __fastcall LoaderDrawInsertDiscScreen(int32_t nUnused) {
    int32_t nSceneState = D2gfx::D2GFX::EndCutSceneReturnSceneState();
    if (nSceneState) {
      return;
    }

    BOOL bBeganScene = D2gfx::D2GFX::BeginScene(1, 0, 0, 0);
    if (!bBeganScene) {
      return;
    }

    D2gfx::D2GFX::ClearScreen(0);
    D2Win::Src::D2WinPalette::DrawSetOrReloadPalleteMain();
    DrawPopupOk(1);
    LoaderCheckForInsertedDiscs();
    DrawOkCancel(gnCharScreenOkButtonPressed);
    LoaderDrawInsertDiscMessage();
    Cursor::DrawCursor();
    D2gfx::D2GFX::EndScene();
}

void __stdcall InputCharScreenOkDown(D2UIMouseMsgStrc * pMsg) {
    if (sUIIsMouseInRect(UI::Inv::gnPanelOffsetX + 0x110, 0x136 - UI::Inv::gnPanelOffsetY, 0x60, 0x20)) {
      gnCharScreenOkButtonPressed = 1;
      gnCharScreenInputState = 1;
      Sound::SoundPlaySound(SOUND_CURSOR_BUTTON_CLICK, nullptr, 0, 0, 0);
      pMsg->bHandled = 1;
      pMsg->dwResult = 0;
      Storm::SMsgBreakHandlerChain(pMsg);
      return;
    }

    GAME::Game::ClearQueuedClicks();
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall InputCharScreenOkUp(D2UIMouseMsgStrc * pMsg) {
    gnCharScreenOkButtonPressed = 0;
    if (gnCharScreenInputState) {
      if (sUIIsMouseInRect(UI::Inv::gnPanelOffsetX + 0x110, 0x136 - UI::Inv::gnPanelOffsetY, 0x60, 0x20)) {
        gbCharScreenOkPressed = 1;
        gnCharScreenInputState = 0;
        pMsg->bHandled = 1;
        pMsg->dwResult = 0;
        Storm::SMsgBreakHandlerChain(pMsg);
        return;
      }
    }

    GAME::Game::ClearQueuedClicks();
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall InputCharScreenOkForce(D2UIMouseMsgStrc * pMsg) {
    gbCharScreenOkPressed = 1;
    gnCharScreenInputState = 0;
    GAME::Game::ClearQueuedClicks();
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

// Escape handler for the char-screen OK dialog: clears gbCharScreenOkPressed.
void __stdcall InputCharScreenOkCancel(D2UIMouseMsgStrc * pMsg) {
    gbCharScreenOkPressed = 0;
}

void __stdcall LoaderDrawConnectionLostMessage() {
    int32_t nPrevFont = D2Win::Src::D2WinFont::SetAndReturnLastFont(1);
    UI::ui::DrawTextCentered(UI::ui::ScreenSizeX / 2 - 0x84, 0xbe - UI::Inv::gnPanelOffsetY, UI::Inv::gnPanelOffsetX + 0x1c4, D2Lang::StrTable::strtable::GetLocaleString(0x1430), 0);
    uint16_t wStrTableId = 0x1432;
    if (gbConnectionLost) {
      wStrTableId = 0x5578;
    }

    UI::ui::DrawTextCentered(UI::ui::ScreenSizeX / 2 - 0x84, 0xcd - UI::Inv::gnPanelOffsetY, UI::Inv::gnPanelOffsetX + 0x1c4, D2Lang::StrTable::strtable::GetLocaleString(wStrTableId), 0);
    D2Win::Src::D2WinFont::SetAndReturnLastFont(nPrevFont);
}

void __stdcall LoaderDrawOkCancelButtons(int32_t nOkFrame, int32_t nCancelFrame) {
    D2GfxDataStrc sGfxData;
    memset(&sGfxData, 0, sizeof(sGfxData));
    sGfxData.pDC6 = (DC6*)IMG_okcancelbtn;
    sGfxData.nFrameNumber = nOkFrame;
    sGfxData.nDirection = 0;
    D2gfx::D2GFX::DrawImage(&sGfxData, UI::Inv::gnPanelOffsetX + 0xce, 0x13e - UI::Inv::gnPanelOffsetY, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = nCancelFrame;
    D2gfx::D2GFX::DrawImage(&sGfxData, UI::Inv::gnPanelOffsetX + 0x152, 0x13e - UI::Inv::gnPanelOffsetY, -1, DRAW_SOLID, nullptr);
}

void __stdcall DrawUIOkCancel() {
    int32_t nPrevFont = D2Win::Src::D2WinFont::SetAndReturnLastFont(1);
    UI::ui::DrawTextCentered(UI::Inv::gnPanelOffsetX + 0xce, 0x136 - UI::Inv::gnPanelOffsetY, UI::Inv::gnPanelOffsetX + 0x12e, D2Lang::StrTable::strtable::GetLocaleString(0x13ee), 0);
    UI::ui::DrawTextCentered(UI::Inv::gnPanelOffsetX + 0x152, 0x136 - UI::Inv::gnPanelOffsetY, UI::Inv::gnPanelOffsetX + 0x1b2, D2Lang::StrTable::strtable::GetLocaleString(0x13ef), 0);
    D2Win::Src::D2WinFont::SetAndReturnLastFont(nPrevFont);
}

void __fastcall LoaderDrawConnectionLostScreen(int32_t nUnused) {
    int32_t nSceneState = D2gfx::D2GFX::EndCutSceneReturnSceneState();
    if (nSceneState) {
      return;
    }

    BOOL bBeganScene = D2gfx::D2GFX::BeginScene(1, 0, 0, 0);
    if (!bBeganScene) {
      return;
    }

    D2gfx::D2GFX::ClearScreen(0);
    D2Win::Src::D2WinPalette::DrawSetOrReloadPalleteMain();
    DrawPopupOk(0);
    LoaderDrawConnectionLostMessage();
    LoaderDrawOkCancelButtons(gnCharScreenOkButtonPressed, gnConnectionLostScreenState);
    DrawUIOkCancel();
    Cursor::DrawCursor();
    D2gfx::D2GFX::EndScene();
}

void __stdcall InputCharScreenDualButtonDown(D2UIMouseMsgStrc * pMsg) {
    if (sUIIsMouseInRect(UI::Inv::gnPanelOffsetX + 0xce, 0x136 - UI::Inv::gnPanelOffsetY, 0x60, 0x20)) {
      gnCharScreenOkButtonPressed = 1;
      gnCharScreenInputState = 1;
      Sound::SoundPlaySound(SOUND_CURSOR_BUTTON_CLICK, nullptr, 0, 0, 0);
      pMsg->bHandled = 1;
      pMsg->dwResult = 0;
      Storm::SMsgBreakHandlerChain(pMsg);
      return;
    }

    if (sUIIsMouseInRect(UI::Inv::gnPanelOffsetX + 0x152, 0x136 - UI::Inv::gnPanelOffsetY, 0x60, 0x20)) {
      gnConnectionLostScreenState = 1;
      gnCharScreenInputState = 1;
      Sound::SoundPlaySound(SOUND_CURSOR_BUTTON_CLICK, nullptr, 0, 0, 0);
      pMsg->bHandled = 1;
      pMsg->dwResult = 0;
      Storm::SMsgBreakHandlerChain(pMsg);
      return;
    }

    GAME::Game::ClearQueuedClicks();
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall InputCharScreenDualButtonUp(D2UIMouseMsgStrc * pMsg) {
    gnCharScreenOkButtonPressed = 0;
    gnConnectionLostScreenState = 0;
    if (gnCharScreenInputState) {
      if (sUIIsMouseInRect(UI::Inv::gnPanelOffsetX + 0xce, 0x136 - UI::Inv::gnPanelOffsetY, 0x60, 0x20)) {
        gbCharScreenOkButtonConfirmed = 1;
        gnCharScreenInputState = 0;
      }

      if (sUIIsMouseInRect(UI::Inv::gnPanelOffsetX + 0x152, 0x136 - UI::Inv::gnPanelOffsetY, 0x60, 0x20)) {
        gbCharScreenCancelPressed = 1;
        gnCharScreenInputState = 0;
      }

      pMsg->bHandled = 1;
      pMsg->dwResult = 0;
      Storm::SMsgBreakHandlerChain(pMsg);
      return;
    }

    GAME::Game::ClearQueuedClicks();
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall InputCharScreenDualButtonForce(D2UIMouseMsgStrc * pMsg) {
    gbCharScreenOkButtonConfirmed = 1;
    gnCharScreenInputState = 0;
    GAME::Game::ClearQueuedClicks();
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

// Escape handler for the char-screen dual-button dialog: sets gbCharScreenCancelPressed.
void __stdcall InputCharScreenDualButtonCancel(D2UIMouseMsgStrc * pMsg) {
    gbCharScreenCancelPressed = 1;
}

void __stdcall LoaderFreePopupImages() {
    if (IMG_popupok_DiscPrompt) {
      Core::Archive::DC6FreeAndDelete((DC6*)IMG_popupok_DiscPrompt);
      IMG_popupok_DiscPrompt = 0;
    }
    if (IMG_popupok_ConnLost) {
      Core::Archive::DC6FreeAndDelete((DC6*)IMG_popupok_ConnLost);
      IMG_popupok_ConnLost = 0;
    }
    if (IMG_okcancelbtn) {
      Core::Archive::DC6FreeAndDelete((DC6*)IMG_okcancelbtn);
      IMG_okcancelbtn = 0;
    }

    UI::ui::PaletteLoadLoadingScreenPalette();
}

void __fastcall LoaderSetConnectionLostFlag(BOOL bConnectionLost) {
    gbConnectionLost = bConnectionLost;
}

// Simple UI draw loop used by MessageGameLoop (clear, palette, popup/ok/cancel, cursor).
// Returns nonzero to exit.
uint32_t __stdcall GameLoopFunc(uint32_t dwUnused) {
    GAME::Msg::SendPing();
    int32_t nSceneState = D2gfx::D2GFX::EndCutSceneReturnSceneState();
    if (!nSceneState) {
      BOOL bBeganScene;
      bBeganScene = D2gfx::D2GFX::BeginScene(1, 0, 0, 0);
      if (bBeganScene) {
        D2gfx::D2GFX::ClearScreen(0);
        D2Win::Src::D2WinPalette::DrawSetOrReloadPalleteMain();
        DrawPopupOk(1);
        LoaderCheckForInsertedDiscs();
        DrawOkCancel(gnCharScreenOkButtonPressed);
        LoaderDrawInsertDiscMessage();
        Cursor::DrawCursor();
        D2gfx::D2GFX::EndScene();
      }
    }

    Sound::SoundHdr::DrawAfterDraw();
    return (uint32_t)(gbCharScreenOkPressed != 0);
}

BOOL RequiredUserAction() {
    gbCharScreenOkPressed = 0;
    D2Win::Src::D2WinPalette::SetPaletteIndex(0);
    LoaderLoadPopupImages();
    GAME::Game::SetDrawFunc(1);
    _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), gsUIEngineFlagInit, 4);
    _Message::MessageGameLoop((::fpGameLoopFunction)GameLoopFunc);
    _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), gsUIEngineFlagInit, 4);
    GAME::Game::SetDrawFunc(0);
    LoaderFreePopupImages();
    return 1;
}

BOOL __stdcall LoaderRunInsertDiscPopup() {
    gbCharScreenOkPressed = 0;
    D2Win::Src::D2WinPalette::SetPaletteIndex(0);
    LoaderLoadPopupImages();
    GAME::Game::SetDrawFunc(1);
    _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), gsUIEngineFlagInit, 4);
    _Message::MessageGameLoop((::fpGameLoopFunction)GameLoopFunc);
    _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), gsUIEngineFlagInit, 4);
    GAME::Game::SetDrawFunc(0);
    LoaderFreePopupImages();
    return 1;
}

uint32_t __stdcall LoaderPopupGameLoopCallback(uint32_t nUnused) {
    GAME::Msg::SendPing();
    LoaderDrawConnectionLostScreen(1);
    Sound::SoundHdr::DrawAfterDraw();
    if (!gbCharScreenOkButtonConfirmed && !gbCharScreenCancelPressed) {
      return 0;
    }

    return 1;
}

BOOL __stdcall UIShowPopupDialog() {
    BOOL bResult = TRUE;
    gbCharScreenCancelPressed = 0;
    gbCharScreenOkButtonConfirmed = 0;
    D2Win::Src::D2WinPalette::SetPaletteIndex(0);
    LoaderLoadPopupImages();
    GAME::Game::SetDrawFunc(2);
    _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), gsUIEngineFlagInit2, 4);
    _Message::MessageGameLoop((::fpGameLoopFunction)LoaderPopupGameLoopCallback);
    if (gbCharScreenCancelPressed) {
      bResult = FALSE;
    }

    _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), gsUIEngineFlagInit2, 4);
    GAME::Game::SetDrawFunc(0);
    LoaderFreePopupImages();
    return bResult;
}

using ::D2Common::Units::GetTypeInline;

void __stdcall PreloadMonsterCofsInAdjacentRooms() {
    BOOL eState;
    uint32_t nCount;
    D2RoomStrc** pAdjacentRooms;
    uint32_t nRoomCount;
    D2UnitStrc* pUnit = UNIT::Player::UnitGetControlUnit();
    if (!pUnit) {
      return;
    }

    D2RoomStrc* pRoom = UNIT::CUnit::GetCurrentRoom();
    if (!pRoom) {
      return;
    }

    D2Common::DUNGEON::Dungeon::DrlgRoomGetAdjacentRoomsList(pRoom, &pAdjacentRooms, (int*)&nRoomCount);
    for (nCount = 0; nCount < nRoomCount; nCount++) {
      for (pUnit = pAdjacentRooms[nCount]->pUnitList; pUnit; pUnit = pUnit->pRoomNext) {
        if (GetTypeInline(pUnit) == UNIT_MONSTER) {
          eState = D2Common::DATATBLS::ItemStats::StatsGetState(pUnit, STATE_dopplezon);
          if (eState) {
            Gfx::LoadUnitModeCof(pUnit, 0);
          }
        }
      }
    }
}

void __fastcall UpdateUnitLightRadius(D2UnitStrc * pUnit, int32_t nRadiusBonus) {
    D2MonStats2Txt* pMonStats2;
    uint32_t nLightRadius;
    if (!pUnit) {
      return;
    }

    eD2UnitType eUnitType = UnitGetType(pUnit);
    if (!(eUnitType == UNIT_PLAYER || eUnitType == UNIT_MONSTER)) {
      return;
    }

    D2LightMapStrc* pLightMap = pUnit->uSideData.pClientSide.pLight;
    if (!pLightMap) {
      return;
    }
    if (eUnitType == UNIT_PLAYER) {
      nLightRadius = 0xd;
    } else {
      int32_t nMaxLightRadius;
      pMonStats2 = D2Common::DATATBLS::MonsterTbls::MonStatsGetMonStats2(UnitGetClass(pUnit));
      if (!pMonStats2) {
        return;
      }

      nMaxLightRadius = D2Common::Monsters::MONSTERS::GetMaxLightRadiusFromEquipment(pUnit);
      nLightRadius = (uint32_t)nMaxLightRadius;
      if (nMaxLightRadius < pMonStats2->byLight) {
        nLightRadius = (uint32_t)pMonStats2->byLight;
      }
    }

    nLightRadius += nRadiusBonus;
    Draw::LightMap::SetRadius(pLightMap, (int)nLightRadius <= 0 ? 0 : nLightRadius);
}

void __fastcall SetUnitLightColor(D2UnitStrc * pUnit, int32_t dwRGB) {
    if (!(pUnit && (UnitGetType(pUnit) == UNIT_PLAYER || UnitGetType(pUnit) == UNIT_MONSTER))) {
      return;
    }

    D2LightMapStrc* pLightMap = pUnit->uSideData.pClientSide.pLight;
    if (!pLightMap) {
      return;
    }

    uint8_t byRed = 0xff;
    uint8_t byGreen = 0xff;
    uint8_t byBlue = 0xff;
    if (dwRGB) {
      byRed = (uint8_t)(dwRGB >> 0x10);
      byGreen = (uint8_t)(dwRGB >> 8);
      byBlue = (uint8_t)dwRGB;
    }

    Draw::LightMap::SetRGB(pLightMap, byRed, byGreen, byBlue);
}

} // namespace D2Client::Engine