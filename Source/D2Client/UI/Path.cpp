#include "Source/D2Client/UI/Path.h"
#include "Source/D2CMP/D2CMP.h"
#include "Source/D2Client/Game/Game.h"
#include "Source/D2Client/Game/View.h"
#include "Source/D2Client/Unit/CUnit.h"
#include "Source/D2Client/Unit/Player.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Units/Units.twin.inline.h"
#include "Source/D2Headers/D2UnitAccess.h"

namespace D2Client::UI::Path {
uint32_t MouseYOffset = 0;
uint32_t MouseXOffset = 0;
} // namespace D2Client::UI::Path
static uint32_t gnBorderType = 0;
static uint32_t MouseYRelatedB = 0;

namespace D2Client::UI::Path {

uint32_t __stdcall DrawGetTypeOfBorder() {
    return gnBorderType;
}

void __fastcall TypeOfUiOverlayOverWorld(uint32_t eBorderType) {
    switch (eBorderType) {
      case 0:
      case 3:
        MouseYRelatedB = 0;
        break;
      case 1:
        MouseYRelatedB = -(ui::ScreenSizeX / 4);
        break;
      case 2:
        MouseYRelatedB = ui::ScreenSizeX / 4;
        break;
    }

    gnBorderType = eBorderType;
    D2gfx::D2GFX::SetOverlayMode(MouseYRelatedB);
    int nViewOffsetX = SpellSel::WindowSizeX / 4;
    switch (eBorderType) {
      case 0:
        GAME::View::SetViewRectangleSize(GAME::Game::D2GameView, 0, 0, SpellSel::WindowSizeX, ui::WindowSizeY);
      break;
      case 1:
        GAME::View::SetViewRectangleSize(GAME::Game::D2GameView, -nViewOffsetX, 0, SpellSel::WindowSizeX - nViewOffsetX, ui::WindowSizeY);
      return;
      case 2:
        GAME::View::SetViewRectangleSize(GAME::Game::D2GameView, nViewOffsetX, 0, SpellSel::WindowSizeX + nViewOffsetX, ui::WindowSizeY);
      return;
      case 3:
        GAME::View::SetViewRectangleSize(GAME::Game::D2GameView, 0, 0, SpellSel::WindowSizeX, ui::WindowSizeY);
      GAME::Game::ClearQueuedClicks();
      return;
    }
}

int __stdcall GetMouseXOffset() {
    return MouseXOffset;
}

int __stdcall GetMouseYOffset() {
    return MouseYOffset;
}

int32_t __stdcall DrawGetWorldOffsetX() {
    return MouseXOffset - MouseYRelatedB;
}

int32_t __stdcall DrawGetWorldOffsetY() {
    return MouseYOffset - 8;
}

void __fastcall ConvertCoordToPerspectiveView(int * pX, int * pY) {
    int nX = *pX;
    int nY = *pY;
    uint32_t bPerspective = D2gfx::D2GFX::IsPerspectiveActive();
    if (bPerspective) {
      nY += nY / -40;
      nX += (0x28 - nY / 4) * (nX - ui::ScreenSizeX / 2) / (ui::ScreenSizeX / 2);
    }

    nY += MouseYOffset;
    nX += MouseXOffset - MouseYRelatedB;
    D2Common::Drlg::Transform::ScreenToWorldShift5(&nX, &nY);
    *pX = nX;
    *pY = nY;
}

void __stdcall DrawUpdateMouseWorldOffsets() {

    int nShakeY;
    int nShakeX;
    if (gnBorderType == 2) {
    } else if (gnBorderType == 3) {
    }

    D2UnitStrc* pUnit = UNIT::Player::GetPlayerUnitUI();
    int32_t nTargetX = D2Common::Units::GetScreenX(pUnit);
    int32_t nTargetY = D2Common::Units::GetScreenY(pUnit);
    MouseXOffset = nTargetX - ui::ScreenSizeX / 2;
    MouseYOffset = nTargetY - Inv::ScreenSizeY / 2 + 0x10;
    BOOL bHasShake = GAME::View::ShakeGetShake(&nShakeX, &nShakeY);
    if (!bHasShake) {
      return;
    }

    MouseXOffset += nShakeX;
    MouseYOffset += nShakeY;
}

} // namespace D2Client::UI::Path