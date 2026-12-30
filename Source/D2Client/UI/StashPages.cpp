// See StashPages.h. Two rows under the grid, on the carved front of the chest: whose pages, and which.
#include "Source/D2Client/UI/StashPages.h"

#include <stdio.h>
#include <string.h>

#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Client/Game/Msg.h"
#include "Source/D2Client/Sound/Sound.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Game/D2Game.h"
#include "Source/D2Game/Player/StashPages.h"
#include "Source/D2Headers/D2UnitAccess.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/D2Win/Src/D2WinFont.h"
#include "Source/D2gfx/D2gfx.public.h"

namespace D2Client::UI::StashPages {

namespace {

namespace Font = D2Win::Src::D2WinFont;
namespace Pages = D2Game::PLAYER::StashPages;

enum Button { NONE = -1, PERSONAL, SHARED, PREVIOUS, NEXT, BUTTONS };

struct Rect {
    int nLeft, nTop, nRight, nBottom;
    bool Has(int nX, int nY) const { return nX >= nLeft && nX < nRight && nY >= nTop && nY < nBottom; }
};

constexpr int kRowTop = 73;     // under the grid
constexpr int kRowHeight = 18;
constexpr int kArrowWidth = 28;
constexpr int kWhite = 0, kGold = 4, kGrey = 5;  // the font's colours
constexpr BYTE kBlack = 0;

bool gbActive = false;
uint8_t gnFlags = 0;
int gnPage = 0, gnPages = 1;
char gszName[16] = {};
Rect gaRects[BUTTONS] = {};
int gnPressed = NONE;

bool Shared() { return gnFlags & Pages::PAGE_SHARED; }

int At(int nX, int nY) {
    for (int i = 0; gbActive && i < BUTTONS; i++) {
      if (gaRects[i].Has(nX, nY)) {
        return i;
      }
    }
    return NONE;
}

void Send(uint16_t nButton, uint32_t nValue) {
    GAME::Msg::D2GSSendShortShortShort(0x4f, (int16_t)nButton, (int16_t)(nValue >> 16), (int16_t)nValue);
}

void Text(const char * sz, int nCentre, int nBaseline, int nColor) {
    uint16_t wsz[64];
    D2Lang::Unicode::UNISYS::win2Unicode(wsz, const_cast<char*>(sz), 64);
    Font::D2WinFontDrawText(wsz, nCentre - Font::DrawText0(wsz) / 2, nBaseline, nColor, 0);
}

void Box(const Rect & r) {
    D2gfx::D2GFX::DrawSolidRectEx(r.nLeft, r.nTop, r.nRight, r.nBottom, kBlack, DRAW_SOLID);
}

} // namespace

bool Active() { return gbActive; }

void Reset() {
    gbActive = false;
    gnPressed = NONE;
}

void OnMessage(const D2SCmdSystemMsgStrc * pMessage) {
    gbActive = true;
    gnFlags = pMessage->nColor;
    gnPage = (int)(pMessage->nMessageValue & 0xffff);
    gnPages = (int)(pMessage->nMessageValue >> 16);
    snprintf(gszName, sizeof(gszName), "%.15s", pMessage->szName1);
}

void Draw(int nLeft, int nRight, int nBottom, int nMouseX, int nMouseY) {
    if (!gbActive) {
      return;
    }

    const int nTop = nBottom + kRowTop, nNext = nTop + kRowHeight + 1, nMiddle = (nLeft + nRight) / 2;
    gaRects[PERSONAL] = {nLeft, nTop, nMiddle, nTop + kRowHeight};
    gaRects[SHARED] = {nMiddle + 1, nTop, nRight, nTop + kRowHeight};
    gaRects[PREVIOUS] = {nLeft, nNext, nLeft + kArrowWidth, nNext + kRowHeight};
    gaRects[NEXT] = {nRight - kArrowWidth, nNext, nRight, nNext + kRowHeight};
    const Rect page = {nLeft + kArrowWidth + 1, nNext, nRight - kArrowWidth - 1, nNext + kRowHeight};

    const int nHover = At(nMouseX, nMouseY);
    const int nFont = Font::SetAndReturnLastFont(0);
    char szPage[48];
    snprintf(szPage, sizeof(szPage), "%s%s%d / %d", gszName, *gszName ? "  " : "", gnPage + 1, gnPages);
    const char * const aText[BUTTONS] = {"Personal", "Shared", "<", ">"};
    const bool aChosen[BUTTONS] = {!Shared(), Shared(), false, false};
    const bool aOff[BUTTONS] = {false, (gnFlags & Pages::PAGE_SHARED_CLOSED) != 0, gnPage == 0, false};
    for (int i = 0; i < BUTTONS; i++) {
      Box(gaRects[i]);
      const int nDown = i == gnPressed && i == nHover ? 1 : 0;
      Text(aText[i], (gaRects[i].nLeft + gaRects[i].nRight) / 2 + nDown, gaRects[i].nBottom - 4 + nDown, aChosen[i] ? kGold : aOff[i] ? kGrey : kWhite);
    }
    Box(page);
    Text(szPage, (page.nLeft + page.nRight) / 2, page.nBottom - 4, kWhite);

    if (nHover != NONE) {
      const char * const aHint[BUTTONS] = {
          "This character's own pages",
          aOff[SHARED] ? "Shared pages: in use by another of your characters" : "Pages all your characters share",
          "Previous page (Shift: first)",
          "Next page (Shift: last)"};
      uint16_t wsz[64];
      D2Lang::Unicode::UNISYS::win2Unicode(wsz, const_cast<char*>(aHint[nHover]), 64);
      Font::SetAndReturnLastFont(1);
      Font::TextTooltipSetAttributes(wsz, nMiddle - Font::DrawText0(wsz) / 2, nTop - 4, 0, 0);
    }
    Font::SetAndReturnLastFont(nFont);
}

bool OnMouseDown(int nX, int nY) {
    gnPressed = At(nX, nY);
    if (gnPressed == NONE) {
      return false;
    }
    Sound::SoundPlaySound(SOUND_CURSOR_BUTTON_CLICK, nullptr, 0, 0, 0);
    return true;
}

bool OnMouseUp(int nX, int nY) {
    const int nPressed = gnPressed;
    gnPressed = NONE;
    if (nPressed == NONE) {
      return false;
    }
    if (At(nX, nY) != nPressed) {
      return true;
    }

    const bool bShift = GetAsyncKeyState(0x10 /* VK_SHIFT */) & 0x8000;
    switch (nPressed) {
      case PERSONAL:
      case SHARED:
        if (Shared() != (nPressed == SHARED)) {
          Send(Pages::BUTTON_OTHER, 0);
        }
        break;
      case PREVIOUS:
        Send(bShift ? Pages::BUTTON_FIRST : Pages::BUTTON_PREVIOUS, 0);
        break;
      case NEXT:
        Send(bShift ? Pages::BUTTON_LAST : Pages::BUTTON_NEXT, 0);
        break;
    }
    return true;
}

void MoveItem(D2UnitStrc * pItem) {
    if (pItem) {
      Send(Pages::BUTTON_MOVE, (uint32_t)UnitGetId(pItem));
    }
}

Shown GetShown() {
    return {Shared(), (gnFlags & Pages::PAGE_SHARED_CLOSED) != 0, gnPage, gnPages};
}

bool FindButton(const char * szName, int * pX, int * pY) {
    static const char * const aNames[BUTTONS] = {"personal", "shared", "previous", "next"};
    for (int i = 0; gbActive && i < BUTTONS; i++) {
      if (!strcmp(szName, aNames[i]) && gaRects[i].nRight) {
        *pX = (gaRects[i].nLeft + gaRects[i].nRight) / 2;
        *pY = (gaRects[i].nTop + gaRects[i].nBottom) / 2;
        return true;
      }
    }
    return false;
}

} // namespace D2Client::UI::StashPages
