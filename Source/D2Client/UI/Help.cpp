#include "Source/D2Client/UI/Help.h"
#include "Source/D2Client/Core/Archive.h"
#include "Source/D2Client/Engine/Cursor.h"
#include "Source/D2Client/D2GfxDataStrc.h"
#include "Source/D2Client/Engine/Gfx.h"
#include "Source/D2Client/Game/Game.h"
#include "Source/D2Client/UI/CmdTbl.h"
#include "Source/D2Client/UI/EscMenu.h"
#include "Source/D2Client/UI/Party.h"
#include "Source/D2Client/UI/ui.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/D2Win/D2Win.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/UI/Help.data.h"
#include "Source/D2Client/UI/ui.data.h"
#include "Source/Win32Posix/WideScreen.h"

namespace D2Client::UI::Help {
BOOL bSeenHelpMenu = -0x1;
DC6 * pHelpBorder = 0;
DC6 * HelpWhiteBullet = 0;
DC6 * HelpYellowBullet = 0;
} // namespace D2Client::UI::Help
RGBQUAD nColor = RGBQUAD();
static uint32_t gpHelpCloseButton = 0;
namespace D2Client::UI::Help {
int32_t gbMiniPanel = 0;
} // namespace D2Client::UI::Help
static uint32_t gpHelpScrollButtonDown = 0;
static uint32_t gpHelpScrollButtonUp = 0;

namespace D2Client::UI::Help {

// Ours: the screen is laid out for 800x600 and points at the control bar, so in a wider view it
// moves to the middle with it. 0 at 800, and the wide view is only ever resolution 2.
static int HelpShift() { return D2gfx::D2GFX::GetResolutionMode() == 2 ? WideScreen_PanelShift() : 0; }
// In a higher view all of it moves down, so that it still points at the bar. For what is placed from
// the screen's bottom already, the callers take it off again.
static int HelpShiftY() { return D2gfx::D2GFX::GetResolutionMode() == 2 ? WideScreen_BottomShift() : 0; }

static void DrawHelpImage(D2GfxDataStrc * pGfxData, int32_t nX, int32_t nY, int32_t dwGamma, DRAWMODE eDrawMode, D2GamePalShiftGreenBloodStrc * pPalette) {
    D2gfx::D2GFX::DrawImage(pGfxData, nX + HelpShift(), nY + HelpShiftY(), dwGamma, eDrawMode, pPalette);
}

static void DrawHelpLine(int32_t nXStart, int32_t nYStart, int32_t nXEnd, int32_t nYEnd, BYTE nLineColor, BYTE nAlpha) {
    D2gfx::D2GFX::DrawLine(nXStart + HelpShift(), nYStart + HelpShiftY(), nXEnd + HelpShift(), nYEnd + HelpShiftY(), nLineColor, nAlpha);
}

static void DrawHelpText(uint16_t * wszText, int32_t nX, int32_t nY, int32_t dwColor, BOOL bMultiLineCenter) {
    D2Win::Src::D2WinFont::D2WinFontDrawText(wszText, nX + HelpShift(), nY + HelpShiftY(), dwColor, bMultiLineCenter);
}

// The orbs and the skill buttons stand at the view's edges, nAcross from their labels: the line
// turns at nTurnY to reach them. With nAcross 0 it is the original game's straight one.
static void DrawHelpEdgePointer(D2GfxDataStrc * pBullet, int nX, int nTopY, int nTurnY, int nBottomY, int nAcross) {
    DrawHelpImage(pBullet, nX + nAcross - 3, nBottomY + 3, -1, DRAW_SOLID, nullptr);
    if (!nAcross) {
      DrawHelpLine(nX, nTopY, nX, nBottomY, 0xff, 0xff);
      DrawHelpLine(nX + 1, nTopY, nX + 1, nBottomY, 0xff, 0xff);
      return;
    }

    const int nLeft = nAcross < 0 ? nX + nAcross : nX;
    const int nRight = nAcross < 0 ? nX : nX + nAcross;
    for (int i = 0; i < 2; i++) {
      DrawHelpLine(nX + i, nTopY, nX + i, nTurnY, 0xff, 0xff);
      DrawHelpLine(nLeft, nTurnY + i, nRight + 1, nTurnY + i, 0xff, 0xff);
      DrawHelpLine(nX + nAcross + i, nTurnY, nX + nAcross + i, nBottomY, 0xff, 0xff);
    }
}

int32_t __stdcall GetSeenHelpMenuValue() {
    if (bSeenHelpMenu == -1) {
      bSeenHelpMenu = 0;
      Storm::Source::SReg::SRegLoadValue("Diablo II", "Help Menu", 1, &bSeenHelpMenu);
    }

    return bSeenHelpMenu;
}

void __stdcall LoadBorder() {
    char* pFilename;
    DWORD dwResolutionMode;
    dwResolutionMode = D2gfx::D2GFX::GetResolutionMode();
    if (dwResolutionMode == 2) {
      if (!pHelpBorder) {
        pFilename = "Menu\\800helpborder";
        goto load_help_images;
      }

      Core::Archive::DC6FreeAndDelete(pHelpBorder);
      pFilename = "Menu\\800helpborder";
    } else {
      if (!pHelpBorder) {
        pFilename = "Menu\\helpborder";
        goto load_help_images;
      }

      Core::Archive::DC6FreeAndDelete(pHelpBorder);
      pFilename = "Menu\\helpborder";
    }

    pHelpBorder = 0;
    load_help_images:
    pHelpBorder = ui::ArchiveLoadOverlayImageUsedInGame(pFilename);
    if (!HelpWhiteBullet) {
      HelpWhiteBullet = ui::ArchiveLoadOverlayImageUsedInGame("Menu\\helpwhitebullet");
    }
    if (HelpYellowBullet) {
      return;
    }

    HelpYellowBullet = ui::ArchiveLoadOverlayImageUsedInGame("Menu\\helpyellowbullet");
}

void __stdcall DrawBorderClassic() {
    D2GfxDataStrc sGfxData;
    memset(&sGfxData, 0, sizeof(sGfxData));
    sGfxData.pDC6 = pHelpBorder;
    sGfxData.nDirection = 0;
    sGfxData.nFrameNumber = 0;
    DrawHelpImage(&sGfxData, 0, 0x100, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = 1;
    DrawHelpImage(&sGfxData, 0x100, 0x100, -1, DRAW_SOLID, nullptr);
    const int nBottom = Inv::ScreenSizeY - HelpShiftY();
    sGfxData.nFrameNumber = 2;
    DrawHelpImage(&sGfxData, 0, nBottom - 0x30, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = 3;
    DrawHelpImage(&sGfxData, 0x100, nBottom - 0x30, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = 4;
    DrawHelpImage(&sGfxData, 0x140, 0x100, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = 5;
    DrawHelpImage(&sGfxData, 0x240, 0x100, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = 6;
    DrawHelpImage(&sGfxData, 0x140, nBottom - 0x30, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = 7;
    DrawHelpImage(&sGfxData, 0x240, nBottom - 0x30, -1, DRAW_SOLID, nullptr);
}

void __stdcall DrawBorderXpac() {
    D2GfxDataStrc sGfxData;
    memset(&sGfxData, 0, sizeof(sGfxData));
    sGfxData.pDC6 = pHelpBorder;
    sGfxData.nDirection = 0;
    sGfxData.nFrameNumber = 0;
    DrawHelpImage(&sGfxData, 0, 0x100, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = 1;
    DrawHelpImage(&sGfxData, 0, 0x200, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = 2;
    DrawHelpImage(&sGfxData, 0x42, 0x14, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = 3;
    DrawHelpImage(&sGfxData, 0x142, 0x14, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = 4;
    DrawHelpImage(&sGfxData, 0x217, 0x100, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = 5;
    DrawHelpImage(&sGfxData, 0x30c, 0x100, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = 6;
    DrawHelpImage(&sGfxData, 0x30c, 0x200, -1, DRAW_SOLID, nullptr);
}

void __stdcall DrawYellowBullet() {
    D2GfxDataStrc sGfxData;
    memset(&sGfxData, 0, sizeof(sGfxData));
    int nPositionY = 0x49;
    sGfxData.pDC6 = HelpYellowBullet;
    sGfxData.nDirection = 0;
    sGfxData.nFrameNumber = 0;
    int nRemaining = 8;
    do {
      DrawHelpImage(&sGfxData, 0x68, nPositionY, -1, DRAW_SOLID, nullptr);
      nPositionY += 0x14;
      nRemaining--;
    } while (nRemaining);
}

void __stdcall DrawWhiteBulletClassic() {
    D2GfxDataStrc sGfxData;
    memset(&sGfxData, 0, sizeof(sGfxData));
    sGfxData.pDC6 = HelpWhiteBullet;
    sGfxData.nDirection = 0;
    sGfxData.nFrameNumber = 0;
    DrawHelpImage(&sGfxData, 0x33, 0x19e, -1, DRAW_SOLID, nullptr);
    DrawHelpLine(0x36, 0x16d, 0x36, 0x19b, 0xff, 0xff);
    DrawHelpLine(0x37, 0x16d, 0x37, 0x19b, 0xff, 0xff);
    DrawHelpImage(&sGfxData, 0x7f, 0x1bc, -1, DRAW_SOLID, nullptr);
    DrawHelpLine(0x82, 0x145, 0x82, 0x1b9, 0xff, 0xff);
    DrawHelpLine(0x83, 0x145, 0x83, 0x1b9, 0xff, 0xff);
    DrawHelpImage(&sGfxData, 0xb2, 0x1d0, -1, DRAW_SOLID, nullptr);
    DrawHelpLine(0xb5, 0x195, 0xb5, 0x1cd, 0xff, 0xff);
    DrawHelpLine(0xb6, 0x195, 0xb6, 0x1cd, 0xff, 0xff);
    DrawHelpImage(&sGfxData, 0xe3, 0x1d0, -1, DRAW_SOLID, nullptr);
    DrawHelpLine(0xe6, 0x16d, 0xe6, 0x1cd, 0xff, 0xff);
    DrawHelpLine(0xe7, 0x16d, 0xe7, 0x1cd, 0xff, 0xff);
    DrawHelpImage(&sGfxData, 0x11c, 0x1bd, -1, DRAW_SOLID, nullptr);
    DrawHelpLine(0x11f, 0x195, 0x11f, 0x1ba, 0xff, 0xff);
    DrawHelpLine(0x120, 0x195, 0x120, 0x1ba, 0xff, 0xff);
    DrawHelpImage(&sGfxData, 0x15e, 0x19f, -1, DRAW_SOLID, nullptr);
    DrawHelpLine(0x161, 0x145, 0x161, 0x19b, 0xff, 0xff);
    DrawHelpLine(0x162, 0x145, 0x162, 0x19b, 0xff, 0xff);
    DrawHelpImage(&sGfxData, 0x1bd, 0x1c2, -1, DRAW_SOLID, nullptr);
    DrawHelpLine(0x1c0, 0x195, 0x1c0, 0x1be, 0xff, 0xff);
    DrawHelpLine(0x1c1, 0x195, 0x1c1, 0x1be, 0xff, 0xff);
    DrawHelpImage(&sGfxData, 0x1f7, 0x1bd, -1, DRAW_SOLID, nullptr);
    DrawHelpLine(0x1fa, 0x145, 0x1fa, 0x1b9, 0xff, 0xff);
    DrawHelpLine(0x1fb, 0x145, 0x1fb, 0x1b9, 0xff, 0xff);
    DrawHelpImage(&sGfxData, 0x246, 0x19f, -1, DRAW_SOLID, nullptr);
    DrawHelpLine(0x249, 0x16d, 0x249, 0x19b, 0xff, 0xff);
    DrawHelpLine(0x24a, 0x16d, 0x24a, 0x19b, 0xff, 0xff);
}

void __stdcall DrawWhiteBulletXpac() {
    D2GfxDataStrc sGfxData;
    memset(&sGfxData, 0, sizeof(sGfxData));
    sGfxData.pDC6 = HelpWhiteBullet;
    sGfxData.nDirection = 0;
    sGfxData.nFrameNumber = 0;
    DrawHelpEdgePointer(&sGfxData, 0x3a, 0x1e6, 0x20a, 0x214, -HelpShift());
    DrawHelpEdgePointer(&sGfxData, 0x85, 0x1bd, 0x222, 0x231, -HelpShift());
    DrawHelpImage(&sGfxData, 0xd9, 0x23f, -1, DRAW_SOLID, nullptr);
    DrawHelpLine(0xdc, 0x177, 0xdc, 0x23c, 0xff, 0xff);
    DrawHelpLine(0xdd, 0x177, 0xdd, 0x23c, 0xff, 0xff);
    DrawHelpImage(&sGfxData, 0x104, 0x249, -1, DRAW_SOLID, nullptr);
    DrawHelpLine(0x107, 0x20e, 0x107, 0x246, 0xff, 0xff);
    DrawHelpLine(0x108, 0x20e, 0x108, 0x246, 0xff, 0xff);
    DrawHelpImage(&sGfxData, 0x136, 0x249, -1, DRAW_SOLID, nullptr);
    DrawHelpLine(0x139, 0x1e6, 0x139, 0x246, 0xff, 0xff);
    DrawHelpLine(0x13a, 0x1e6, 0x13a, 0x246, 0xff, 0xff);
    DrawHelpImage(&sGfxData, 0x16d, 0x235, -1, DRAW_SOLID, nullptr);
    DrawHelpLine(0x170, 0x20d, 0x170, 0x232, 0xff, 0xff);
    DrawHelpLine(0x171, 0x20d, 0x171, 0x232, 0xff, 0xff);
    DrawHelpImage(&sGfxData, 0x1bd, 0x21c, -1, DRAW_SOLID, nullptr);
    DrawHelpLine(0x1c0, 0x1c3, 0x1c0, 0x219, 0xff, 0xff);
    DrawHelpLine(0x1c1, 0x1c3, 0x1c1, 0x219, 0xff, 0xff);
    DrawHelpImage(&sGfxData, 0x212, 0x239, -1, DRAW_SOLID, nullptr);
    DrawHelpLine(0x215, 0x20d, 0x215, 0x236, 0xff, 0xff);
    DrawHelpLine(0x216, 0x20d, 0x216, 0x236, 0xff, 0xff);
    DrawHelpImage(&sGfxData, 0x23c, 0x23f, -1, DRAW_SOLID, nullptr);
    DrawHelpLine(0x23f, 0x177, 0x23f, 0x23c, 0xff, 0xff);
    DrawHelpLine(0x240, 0x177, 0x240, 0x23c, 0xff, 0xff);
    DrawHelpEdgePointer(&sGfxData, 0x2a1, 0x1bd, 0x222, 0x231, HelpShift());
    DrawHelpEdgePointer(&sGfxData, 0x2e7, 0x1e6, 0x20a, 0x214, HelpShift());
}

void __stdcall DrawSellBtn() {
    D2GfxDataStrc sGfxData;
    memset(&sGfxData, 0, sizeof(sGfxData));
    sGfxData.pDC6 = ui::GetBuySellBtnDC6();
    sGfxData.nDirection = 0;
    sGfxData.nFrameNumber = gpHelpCloseButton != 0 ? 11 : 10;
    DWORD eResMode = D2gfx::D2GFX::GetResolutionMode();
    if (eResMode == 2) {
      DrawHelpImage(&sGfxData, 0x2ad, 0x38, -1, DRAW_SOLID, nullptr);
      return;
    }

    DrawHelpImage(&sGfxData, 0x20d, 0x38, -1, DRAW_SOLID, nullptr);
}

void __stdcall DrawDarkOverlay() {
    Party::SetRedToBlack();
    Engine::Gfx::DrawSolidRectExBySize(0, 0, ui::ScreenSizeX, Inv::ScreenSizeY - 0x31, (uint32_t)nColor.rgbBlue, DRAW_TRANSPARENT);
}

void __stdcall FreeHelpBorder() {
    if (pHelpBorder) {
      Core::Archive::DC6FreeAndDelete(pHelpBorder);
      pHelpBorder = 0;
    }
    if (HelpWhiteBullet) {
      Core::Archive::DC6FreeAndDelete(HelpWhiteBullet);
      HelpWhiteBullet = 0;
    }
    if (!HelpYellowBullet) {
      return;
    }

    Core::Archive::DC6FreeAndDelete(HelpYellowBullet);
    HelpYellowBullet = 0;
}

void __stdcall InputHelpCloseButtonDown(D2UIMouseMsgStrc * pMsg) {
    int nMouseX = pMsg->uLParam.sMousePos.nMouseX - HelpShift();
    int nMouseY = pMsg->uLParam.sMousePos.nMouseY - HelpShiftY();
    if (D2gfx::D2GFX::GetResolutionMode() == 2) {
      if (nMouseX >= 0x2ad && nMouseX <= 0x2cd && nMouseY >= 0x18 && nMouseY <= 0x38) {
        gpHelpCloseButton = 1;
        pMsg->bHandled = 1;
        pMsg->dwResult = 0;
        Storm::SMsgBreakHandlerChain(pMsg);
        return;
      }
    } else if (nMouseX >= 0x20d && nMouseX <= 0x22d && nMouseY >= 0x18 && nMouseY <= 0x38) {
      gpHelpCloseButton = 1;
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

void __stdcall MiniPanelKey(D2UIMouseMsgStrc * pMsg) {

}

void __stdcall HideMiniPanel() {
    if (!gbMiniPanel) {
      return;
    }

    ui::SetUIFlag(UI_MINIPANEL, UI_RESET, 0);
    gbMiniPanel = 0;
}

void __stdcall DrawHelpButtonTooltip() {
    int i;
    uint16_t wszTooltip[200];
    uint16_t wszKeyLine[30];
    for (i = 0; i < (int)_countof(wszTooltip); i++) {
      wszTooltip[i] = L'\0';
    }

    for (int iFill = 0; iFill < (int)_countof(wszKeyLine); iFill++) {
      wszKeyLine[iFill] = L'\0';
    }

    uint16_t* pKeyDescPrimary = D2Lang::StrTable::strtable::GetLocaleString(0x1051);
    D2Lang::Unicode::UNISYS::strcpy(wszTooltip, pKeyDescPrimary);
    uint16_t nKeyCode = CmdTbl::GetKeyForCommand(6, 1);
    if (nKeyCode != 0xffff) {
      memset(wszKeyLine, 0, sizeof(wszKeyLine));
      pKeyDescPrimary = CmdTbl::GetKeyDescForCommand(6, 1);
      D2Lang::Unicode::UNISYS::sprintf(0x1e, wszKeyLine, D2Lang::StrTable::strtable::GetLocaleString(0x1052), pKeyDescPrimary);
      D2Lang::Unicode::UNISYS::toUnicode(wszTooltip, wszKeyLine);
    }

    nKeyCode = CmdTbl::GetKeyForCommand(6, 0);
    if (nKeyCode != 0xffff) {
      memset(wszKeyLine, 0, sizeof(wszKeyLine));
      pKeyDescPrimary = CmdTbl::GetKeyDescForCommand(6, 0);
      D2Lang::Unicode::UNISYS::sprintf(0x1e, wszKeyLine, D2Lang::StrTable::strtable::GetLocaleString(0x1052), pKeyDescPrimary);
      D2Lang::Unicode::UNISYS::toUnicode(wszTooltip, wszKeyLine);
    }

    int32_t nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszTooltip);
    D2Win::Src::D2WinFont::D2WinFontDrawText(wszTooltip, ui::ScreenSizeX - nTextWidth / 2 - 0x3a, Inv::ScreenSizeY - 0xc5, 0, 0);
}

void __stdcall DrawHelpButton() {
    D2GfxDataStrc sGfxData;
    if (ui::GetUIFlag(UI_SKILLTREE) || ui::GetUIFlag(UI_SKILLSELECT) || ui::GetUIFlag(UI_INVENTORY) || ui::GetUIFlag(UI_NPCSHOP) || ui::GetUIFlag(UI_MPTRADE) || ui::GetUIFlag(UI_STASH)) {
      gpHelpScrollButtonUp = 1;
      return;
    }

    gpHelpScrollButtonUp = 0;
    if (!GetSeenHelpMenuValue()) {
      memset(&sGfxData, 0, sizeof(sGfxData));
      DrawHelpButtonTooltip();
      sGfxData.pDC6 = gpUIStatLevelUpButtonImages;
      sGfxData.nDirection = 0;
      sGfxData.nFrameNumber = 0;
      D2gfx::D2GFX::DrawImage(&sGfxData, ui::ScreenSizeX - 0x4b, Inv::ScreenSizeY - 0xa0, -1, DRAW_SOLID, nullptr);
      sGfxData.pDC6 = gpUIStatLevelUpPanelImages;
      sGfxData.nFrameNumber = (int)(gpHelpScrollButtonDown != 0);
      D2gfx::D2GFX::DrawImage(&sGfxData, ui::ScreenSizeX - 0x48, Inv::ScreenSizeY - 0xa4, -1, DRAW_SOLID, nullptr);
      return;
    }

    ui::SetUIFlag(UI_HELPSCREENBTN, UI_RESET, 0);
}

void __stdcall InputHelpScrollButtonDown(D2UIMouseMsgStrc * pMsg) {
    if (gpHelpScrollButtonUp) {
      return;
    }

    int nBottomY = Inv::ScreenSizeY - 0xa0;
    int nLeftX = ui::ScreenSizeX - 0x4b;
    int nMouseX = Cursor::GetMouseX();
    int nMouseY = Cursor::GetMouseY();
    if (nMouseX < nLeftX || nMouseX > nLeftX + 0x23 || nMouseY < nBottomY - 0x24 || nMouseY > nBottomY) {
      return;
    }

    gpHelpScrollButtonDown = 1;
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall InputHelpScrollButtonUp(D2UIMouseMsgStrc * pMsg) {
    if (gpHelpScrollButtonUp) {
      return;
    }

    int nBottomY = Inv::ScreenSizeY - 0xa0;
    int nLeftX = ui::ScreenSizeX - 0x4b;
    int nMouseX = Cursor::GetMouseX();
    int nMouseY = Cursor::GetMouseY();
    if (nMouseX < nLeftX || nMouseX > nLeftX + 0x23 || nMouseY < nBottomY - 0x24 || nMouseY > nBottomY) {
      return;
    }

    ui::SetUIFlag(UI_HELPSCREENBTN, UI_RESET, 0);
    ui::SetUIFlag(UI_HELPSCREEN, UI_TOGGLE, 0);
    bSeenHelpMenu = 1;
    Storm::Source::SReg::SRegSaveValue("Diablo II", "Help Menu", 1, 1);
    gpHelpScrollButtonDown = 0;
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall DrawHelpXpac() {
    int i;
    uint16_t wszBuf5[100];
    uint16_t wszBuf4[100];
    uint16_t wszBuf3[100];
    uint16_t wszBuf2[100];
    uint16_t wszBuf1[100];
    uint16_t wszBuf[100];
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    uint16_t* pStr = D2Lang::StrTable::strtable::GetLocaleString(0x1066);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    int32_t nPrevFont = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1066), 0x17c - nPrevFont / 2, 0x11, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x1030);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nPrevFont = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1030), 0x2bd - nPrevFont / 2, 0x49, 0, 0);
    nPrevFont = D2Win::Src::D2WinFont::SetAndReturnLastFont(5);
    for (i = 0; i < (int)_countof(wszBuf4); i++) {
      wszBuf4[i] = L'\0';
    }

    pStr = CmdTbl::GetKeyNameForCommand(0x22, 1);
    D2Lang::Unicode::UNISYS::sprintf(100, wszBuf4, D2Lang::StrTable::strtable::GetLocaleString(0x1067), pStr);
    DrawHelpText(wszBuf4, 0x75, 0x4e, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf1); i++) {
      wszBuf1[i] = L'\0';
    }

    pStr = CmdTbl::GetKeyNameForCommand(0x25, 1);
    D2Lang::Unicode::UNISYS::sprintf(100, wszBuf1, D2Lang::StrTable::strtable::GetLocaleString(0x1068), pStr);
    DrawHelpText(wszBuf1, 0x75, 0x62, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf2); i++) {
      wszBuf2[i] = L'\0';
    }

    pStr = CmdTbl::GetKeyNameForCommand(0x24, 1);
    D2Lang::Unicode::UNISYS::sprintf(100, wszBuf2, D2Lang::StrTable::strtable::GetLocaleString(0x1069), pStr);
    DrawHelpText(wszBuf2, 0x75, 0x76, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf3); i++) {
      wszBuf3[i] = L'\0';
    }

    pStr = CmdTbl::GetKeyNameForCommand(7, 1);
    D2Lang::Unicode::UNISYS::sprintf(100, wszBuf3, D2Lang::StrTable::strtable::GetLocaleString(0x106a), pStr);
    DrawHelpText(wszBuf3, 0x75, 0x8a, 0, 0);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x106b), 0x75, 0x9e, 0, 0);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x106c), 0x75, 0xb2, 0, 0);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x106d), 0x75, 0xc6, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf5); i++) {
      wszBuf5[i] = L'\0';
    }

    pStr = CmdTbl::GetKeyNameForCommand(6, 1);
    D2Lang::Unicode::UNISYS::sprintf(100, wszBuf5, D2Lang::StrTable::strtable::GetLocaleString(0x106e), pStr);
    DrawHelpText(wszBuf5, 0x75, 0xda, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x106f);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    int32_t nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x106f), 0x3b - nLabelWidth / 2, 0x1e1, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x1070);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1070), 0x86 - nLabelWidth / 2, 0x19a, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x1071);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1071), 0x86 - nLabelWidth / 2, 0x1a9, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x1072);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1072), 0x86 - nLabelWidth / 2, 0x1b8, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0xf92);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0xf92), 0xde - nLabelWidth / 2, 0x177, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x1074);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf) / 2;
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1074), 0x108 - nLabelWidth, 0x1fa, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x1075);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1075), 0x108 - nLabelWidth / 2, 0x209, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x1076);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1076), 0x13a - nLabelWidth / 2, 0x1e1, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x1077);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1077), 0x171 - nLabelWidth / 2, 0x1f9, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x1078);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1078), 0x171 - nLabelWidth / 2, 0x208, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x1079);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1079), 0x1c1 - nLabelWidth / 2, 0x191, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x107a);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x107a), 0x1c1 - nLabelWidth / 2, 0x1a0, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x107b);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x107b), 0x1c1 - nLabelWidth / 2, 0x1af, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x107c);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x107c), 0x1c1 - nLabelWidth / 2, 0x1be, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x107d);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x107d), 0x216 - nLabelWidth / 2, 0x208, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0xf93);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf) / 2;
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0xf93), 0x23c - nLabelWidth, 0x177, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x1073);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1073), 0x2a2 - nLabelWidth / 2, 0x19a, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x1071);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1071), 0x2a2 - nLabelWidth / 2, 0x1a9, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x1072);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1072), 0x2a2 - nLabelWidth / 2, 0x1b8, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pStr = D2Lang::StrTable::strtable::GetLocaleString(0x107e);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pStr);
    nLabelWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x107e), 0x2e8 - nLabelWidth / 2, 0x1e1, 0, 0);
    D2Win::Src::D2WinFont::SetAndReturnLastFont(nPrevFont);
}

void __stdcall DrawHelpClassic() {
    int i;
    uint16_t wszBuf5[100];
    uint16_t wszBuf4[100];
    uint16_t wszBuf3[100];
    uint16_t wszBuf2[100];
    uint16_t wszBuf1[100];
    uint16_t wszBuf[100];
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    uint16_t* pDst = D2Lang::StrTable::strtable::GetLocaleString(0x1066);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    int32_t nPrevFont = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1066), 0x131 - nPrevFont / 2, 0x11, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x1030);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    nPrevFont = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1030), 0x21d - nPrevFont / 2, 0x49, 0, 0);
    nPrevFont = D2Win::Src::D2WinFont::SetAndReturnLastFont(5);
    for (i = 0; i < (int)_countof(wszBuf4); i++) {
      wszBuf4[i] = L'\0';
    }

    pDst = CmdTbl::GetKeyNameForCommand(0x22, 1);
    D2Lang::Unicode::UNISYS::sprintf(100, wszBuf4, D2Lang::StrTable::strtable::GetLocaleString(0x1067), pDst);
    DrawHelpText(wszBuf4, 0x75, 0x4e, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf1); i++) {
      wszBuf1[i] = L'\0';
    }

    pDst = CmdTbl::GetKeyNameForCommand(0x25, 1);
    D2Lang::Unicode::UNISYS::sprintf(100, wszBuf1, D2Lang::StrTable::strtable::GetLocaleString(0x1068), pDst);
    DrawHelpText(wszBuf1, 0x75, 0x62, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf2); i++) {
      wszBuf2[i] = L'\0';
    }

    pDst = CmdTbl::GetKeyNameForCommand(0x24, 1);
    D2Lang::Unicode::UNISYS::sprintf(100, wszBuf2, D2Lang::StrTable::strtable::GetLocaleString(0x1069), pDst);
    DrawHelpText(wszBuf2, 0x75, 0x76, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf3); i++) {
      wszBuf3[i] = L'\0';
    }

    pDst = CmdTbl::GetKeyNameForCommand(7, 1);
    D2Lang::Unicode::UNISYS::sprintf(100, wszBuf3, D2Lang::StrTable::strtable::GetLocaleString(0x106a), pDst);
    DrawHelpText(wszBuf3, 0x75, 0x8a, 0, 0);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x106b), 0x75, 0x9e, 0, 0);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x106c), 0x75, 0xb2, 0, 0);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x106d), 0x75, 0xc6, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf5); i++) {
      wszBuf5[i] = L'\0';
    }

    pDst = CmdTbl::GetKeyNameForCommand(6, 1);
    D2Lang::Unicode::UNISYS::sprintf(100, wszBuf5, D2Lang::StrTable::strtable::GetLocaleString(0x106e), pDst);
    DrawHelpText(wszBuf5, 0x75, 0xda, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x106f);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    int32_t nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x106f), 0x37 - nTextWidth / 2, 0x168, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x1070);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1070), 0x83 - nTextWidth / 2, 0x122, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x1071);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1071), 0x83 - nTextWidth / 2, 0x131, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x1072);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1072), 0x83 - nTextWidth / 2, 0x140, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x1074);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1074), 0xb6 - nTextWidth / 2, 0x181, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x1075);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf) / 2;
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1075), 0xb6 - nTextWidth, 400, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x1076);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1076), 0xe7 - nTextWidth / 2, 0x168, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x1077);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1077), 0x120 - nTextWidth / 2, 0x181, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x1078);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1078), 0x120 - nTextWidth / 2, 400, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x1079);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1079), 0x162 - nTextWidth / 2, 0x113, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x107a);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x107a), 0x162 - nTextWidth / 2, 0x122, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x107b);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x107b), 0x162 - nTextWidth / 2, 0x131, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x107c);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x107c), 0x162 - nTextWidth / 2, 0x140, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x107d);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x107d), 0x1c1 - nTextWidth / 2, 400, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x1073);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1073), 0x1fb - nTextWidth / 2, 0x122, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x1071);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf) / 2;
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1071), 0x1fb - nTextWidth, 0x131, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x1072);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x1072), 0x1fb - nTextWidth / 2, 0x140, 0, 0);
    for (i = 0; i < (int)_countof(wszBuf); i++) {
      wszBuf[i] = L'\0';
    }

    pDst = D2Lang::StrTable::strtable::GetLocaleString(0x107e);
    D2Lang::Unicode::UNISYS::strcpy(wszBuf, pDst);
    nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszBuf);
    DrawHelpText(D2Lang::StrTable::strtable::GetLocaleString(0x107e), 0x24a - nTextWidth / 2, 0x168, 0, 0);
    D2Win::Src::D2WinFont::SetAndReturnLastFont(nPrevFont);
}

void __stdcall DrawBackgroundHelpMenu() {
    BOOL bMiniPanelShown = ui::GetUIFlag(UI_MINIPANEL);
    if (!bMiniPanelShown) {
      ui::SetUIFlag(UI_MINIPANEL, UI_SET, 0);
      gbMiniPanel = 1;
    }

    DWORD eResMode = D2gfx::D2GFX::GetResolutionMode();
    if (eResMode == 2) {
      DrawBorderXpac();
      DrawSellBtn();
      DrawYellowBullet();
      DrawWhiteBulletXpac();
      DrawHelpXpac();
      return;
    }

    DrawBorderClassic();
    DrawSellBtn();
    DrawYellowBullet();
    DrawWhiteBulletClassic();
    DrawHelpClassic();
}

void __stdcall InputHelpCloseButtonUp(D2UIMouseMsgStrc * pMsg) {
    int nMouseX = pMsg->uLParam.sMousePos.nMouseX - HelpShift();
    int nMouseY = pMsg->uLParam.sMousePos.nMouseY - HelpShiftY();
    if (gpHelpCloseButton) {
      if (D2gfx::D2GFX::GetResolutionMode() == 2) {
        if (nMouseX >= 0x2ad && nMouseX <= 0x2cd && nMouseY >= 0x18 && nMouseY <= 0x38) {
          ui::SetUIFlag(UI_HELPSCREEN, UI_TOGGLE, 0);
          HideMiniPanel();
          pMsg->bHandled = 1;
          pMsg->dwResult = 0;
          Storm::SMsgBreakHandlerChain(pMsg);
          return;
        }
      } else if (nMouseX >= 0x20d && nMouseX <= 0x22d && nMouseY >= 0x18 && nMouseY <= 0x38) {
        ui::SetUIFlag(UI_HELPSCREEN, UI_TOGGLE, 0);
        HideMiniPanel();
        pMsg->bHandled = 1;
        pMsg->dwResult = 0;
        Storm::SMsgBreakHandlerChain(pMsg);
        return;
      }
    }

    gpHelpCloseButton = 0;
    GAME::Game::ClearQueuedClicks();
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall OnEscapeOrSpace(D2UIMouseMsgStrc * pMsg) {
    ui::SetUIFlag(UI_HELPSCREEN, UI_RESET, 0);
    if (!gbMiniPanel) {
      return;
    }

    ui::SetUIFlag(UI_MINIPANEL, UI_RESET, 0);
    gbMiniPanel = 0;
}

} // namespace D2Client::UI::Help