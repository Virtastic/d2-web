#include "Source/D2Client/Engine/Cursor.h"
#include "Source/D2CMP/D2CMP.h"
#include "Source/D2Client/Core/Archive.h"
#include "Source/D2Client/D2GfxDataStrc.h"
#include "Source/D2Client/Engine/Gfx.h"
#include "Source/D2Client/Engine/GfxUtil.h"
#include "Source/D2Client/Message.h"
#include "Source/D2Client/UI/EscMenu.h"
#include "Source/D2Client/UI/ui.h"
#include "Source/D2Client/Unit/Player.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/Engine/Cursor.data.h"
#include "Source/D2Headers/D2UnitAccess.h"

static D2UIFlagInitStrc gUIFlagGeneralInit[3] = {
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x200,
        /* .pfHandler = */ &D2Client::Cursor::UIHandleMousePositionUpdate
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0xa0,
        /* .pfHandler = */ &D2Client::Cursor::UIHandleCursorMouseDown
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x202,
        /* .pfHandler = */ &D2Client::Cursor::UIHandleCursorMouseUp
    }
};
static D2CursorDataStrc CursorData[7] = {
    {
        /* .bAnimated = */ 0x0,
        /* .nFrameOffset = */ 0x0,
        /* .nMaxFrames = */ 0x1,
        /* .nAnimStep = */ 0x0,
        /* .bKeyPressSwitch = */ 0x1,
        /* .pFunction = */ &D2Client::Cursor::MouseDrawCursorSprite,
        /* .szCursorname = */ (char*)"Gaunt"
    },
    {
        /* .bAnimated = */ 0x1,
        /* .nFrameOffset = */ 0x0,
        /* .nMaxFrames = */ 0x8,
        /* .nAnimStep = */ 0x0,
        /* .bKeyPressSwitch = */ 0x1,
        /* .pFunction = */ &D2Client::Cursor::MouseDrawCursorSprite,
        /* .szCursorname = */ (char*)"grasp"
    },
    {
        /* .bAnimated = */ 0x1,
        /* .nFrameOffset = */ 0x0,
        /* .nMaxFrames = */ 0x8,
        /* .nAnimStep = */ 0x40,
        /* .bKeyPressSwitch = */ 0x1,
        /* .pFunction = */ &D2Client::Cursor::MouseDrawCursorSprite,
        /* .szCursorname = */ (char*)"ohand"
    },
    {
        /* .bAnimated = */ 0x1,
        /* .nFrameOffset = */ 0x1,
        /* .nMaxFrames = */ 0x8,
        /* .nAnimStep = */ 0x20,
        /* .bKeyPressSwitch = */ 0x1,
        /* .pFunction = */ &D2Client::Cursor::MouseDrawCursorSprite,
        /* .szCursorname = */ (char*)"orotate"
    },
    {
        /* .bAnimated = */ 0x1,
        /* .nFrameOffset = */ 0x1,
        /* .nMaxFrames = */ 0x8,
        /* .nAnimStep = */ 0x40,
        /* .bKeyPressSwitch = */ 0x1,
        /* .pFunction = */ &D2Client::Cursor::MouseDrawCursorSprite,
        /* .szCursorname = */ (char*)"ppress"
    },
    {
        /* .bAnimated = */ 0x1,
        /* .nFrameOffset = */ 0x1,
        /* .nMaxFrames = */ 0x8,
        /* .nAnimStep = */ 0x40,
        /* .bKeyPressSwitch = */ 0x1,
        /* .pFunction = */ &D2Client::Cursor::MouseDrawCursorSprite,
        /* .szCursorname = */ (char*)"protate"
    },
    {
        /* .bAnimated = */ 0x0,
        /* .nFrameOffset = */ 0x0,
        /* .nMaxFrames = */ 0x1,
        /* .nAnimStep = */ 0x0,
        /* .bKeyPressSwitch = */ 0x0,
        /* .pFunction = */ &D2Client::Cursor::UIDrawCursorIcon,
        /* .szCursorname = */ gszCursorNameBuySell
    }
};
static int gnCursorDataCount = 0x7;
// The cursor table walk steps 7 dwords per D2CursorDataStrc from its szCursorname, which sits at +24; the
// record holds two pointers on x64.
#define D2_CURSOR_NEXT_NAME(pp) ((pp) = (char**)((char*)(pp) + sizeof(D2CursorDataStrc)))
#define D2_CURSOR_NAME_OFFSET offsetof(D2CursorDataStrc, szCursorname)

namespace D2Client::Cursor {
int MouseY = 0;
int MouseX = 0;
} // namespace D2Client::Cursor
static int gnCursorType = 0;
static D2UnitStrc * pCursorItem = 0;
namespace D2Client::Cursor {
DC6 * pCursorsDC6[7] = {};
int nCursorDataIndex = 0;
} // namespace D2Client::Cursor
int32_t gCursorAnimationFrame = 0;
static uint32_t gnCursorAnimStartTick = 0;
namespace D2Client::Cursor {
int ItemTypeOnHand = 0;

// Returns CursorData[nCursor].bAnimated. Halts unless gnCursorDataCount is 7, and when nCursor >= 7.
static inline BOOL __stdcall IsAnimated(int nCursor) {
    if (gnCursorDataCount != 7) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x84);
      exit(-1);
    }
    if (!(nCursor < 7)) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x85);
      exit(-1);
    }

    return CursorData[nCursor].bAnimated;
}

static int sUIGetCursorFrameOffset(int32_t nCursorIndex) {
    if (gnCursorDataCount != 7) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x8f);
      exit(-1);
    }
    if (!(nCursorIndex < 7)) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x90);
      exit(-1);
    }

    return CursorData[nCursorIndex].nFrameOffset;
}

static int32_t sUIGetCursorMaxFrames(int32_t nCursorIndex) {
    if (gnCursorDataCount != 7) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x9a);
      exit(-1);
    }
    if (!(nCursorIndex < 7)) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x9b);
      exit(-1);
    }

    return CursorData[nCursorIndex].nMaxFrames << 8;
}

void __stdcall UIHandleCursorMouseDown(D2UIMouseMsgStrc * pMsg)
{
    if (pMsg->nWParam == 2) {
      gnCursorInitialized = 0;
      D2gfx::D2GFX::UpdateOSCursorVisibilty(0);
    } else {
      gnCursorInitialized = 0;
    }

    pMsg->bHandled = 0;
    pMsg->dwResult = 0;
}

void __stdcall UIHandleCursorMouseMove(D2UIMouseMsgStrc * pMsgEvent) {
    POINT sPair;
    sPair.x = (int)pMsgEvent->uLParam.sMousePos.nMouseX;
    sPair.y = (int)pMsgEvent->uLParam.sMousePos.nMouseY;
    MouseX = sPair.x;
    MouseY = sPair.y;
    const DWORD dwTick = GetTickCount();
    const int nButtonMode = 5;
    gnCursorAnimStartTick = dwTick;
    if (ItemTypeOnHand != nButtonMode) {
      if (CursorData[nCursorDataIndex].bKeyPressSwitch) {
        pMsgEvent->bHandled = 0;
        ItemTypeOnHand = nButtonMode;
        nCursorDataIndex = 4;
        gCursorAnimationFrame = 0;
        return;
      }
      pMsgEvent->bHandled = 0;
    } else {
      pMsgEvent->bHandled = 0;
    }
}

void __stdcall UIHandleCursorMouseUp(D2UIMouseMsgStrc * pMsg) {
    POINT sPair;
    sPair.x = (int)pMsg->uLParam.sMousePos.nMouseX;
    sPair.y = (int)pMsg->uLParam.sMousePos.nMouseY;
    MouseX = sPair.x;
    MouseY = sPair.y;
    gnCursorAnimStartTick = GetTickCount();
    if (ItemTypeOnHand == 5) {
      nCursorDataIndex = 5;
      pMsg->bHandled = 0;
      ItemTypeOnHand = 1;
      gCursorAnimationFrame = 0;
      return;
    }

    pMsg->bHandled = 0;
}

void __fastcall SetCursorItem(D2UnitStrc * pUnit, int32_t nAnimFrame) {
    pCursorItem = pUnit;
    nCursorDataIndex = 6;
    gCursorAnimationFrame = nAnimFrame;
    ItemTypeOnHand = 6;
}

void __fastcall UISetCursorToSpecialIcon(int32_t nAnimFrame, int32_t bAltIcon) {
    pCursorItem = 0;
    nCursorDataIndex = 6;
    gCursorAnimationFrame = nAnimFrame;
    ItemTypeOnHand = bAltIcon != 0 ? 8 : 7;
}

void __fastcall ItemSetItemOnHand(D2UnitStrc * pUnit) {
    pCursorItem = pUnit;
    nCursorDataIndex = 5;
    if (!pUnit) {
      gCursorAnimationFrame = 0;
      ItemTypeOnHand = 1;
      return;
    }

    gCursorAnimationFrame = 0;
    ItemTypeOnHand = 4;
}

D2UnitStrc * __stdcall GetCursorItem() {
    return pCursorItem;
}

int __fastcall UIInitCursor(int32_t nCursorType) {

    char szPath[80];
    int32_t nEventCount = 3;
    gnCursorType = nCursorType;
    _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), gUIFlagGeneralInit, nEventCount);
    DC6** ppCursorDC6 = pCursorsDC6;
    char** ppszCursorName = &CursorData[0].szCursorname;
    do {
      DC6* pCursorDC6;
      wsprintfA(szPath, "%s\\UI\\CURSOR\\%s", "DATA\\GLOBAL", *ppszCursorName);
      pCursorDC6 = Core::Archive::ImageLoadDC6Ex(szPath, 0);
      *ppCursorDC6 = pCursorDC6;
      D2_CURSOR_NEXT_NAME(ppszCursorName);
      ppCursorDC6++;
    } while ((intptr_t)ppszCursorName < (intptr_t)((char*)&CursorData + sizeof(CursorData) + D2_CURSOR_NAME_OFFSET));

    gnCursorInitialized = 1;
    ItemTypeOnHand = 1;
    nCursorDataIndex = 5;
    gCursorAnimationFrame = 0;
    gnCursorAnimStartTick = GetTickCount();
    MouseX = UI::ui::ScreenSizeX / 2;
    MouseY = UI::Inv::ScreenSizeY / 2;
    return 1;
}

void __stdcall UIFreeCursor() {
    _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), gUIFlagGeneralInit, 3);
    gnCursorInitialized = 0;
    DC6** ppCursorDC6 = pCursorsDC6;
    do {
      if (*ppCursorDC6) {
        Core::Archive::DC6FreeAndDelete(*ppCursorDC6);
        *ppCursorDC6 = 0;
      }

      ppCursorDC6++;
    } while ((intptr_t)ppCursorDC6 < (intptr_t)((char*)&pCursorsDC6 + sizeof(pCursorsDC6)));
}

void __stdcall UIAnimateCursorForward() {
    uint32_t sNewSeed;
    D2UnitStrc* pPlayerUnit_lcl = UNIT::Player::GetPlayerUnitUI();
    if (!pPlayerUnit_lcl) {
      return;
    }
    int nSavedCursorIndex = nCursorDataIndex;
    if (ItemTypeOnHand == 1) {
      sNewSeed = D2_SeedRoll(&pPlayerUnit_lcl->sSeed);
      const int nRoll = sNewSeed % 64;
      if (nRoll < 16) {
        gCursorAnimationFrame += 0x20;
      }
    } else {
      gCursorAnimationFrame += CursorData[nSavedCursorIndex].nAnimStep;
    }

    int32_t nMaxFrames = sUIGetCursorMaxFrames(nSavedCursorIndex);
    if (gCursorAnimationFrame < nMaxFrames) {
      return;
    }

    int nFrameOffset = sUIGetCursorFrameOffset(nCursorDataIndex);
    if (nFrameOffset) {
      nMaxFrames = sUIGetCursorMaxFrames(nCursorDataIndex);
      gCursorAnimationFrame -= nMaxFrames;
      return;
    }
    if (ItemTypeOnHand == 2) {
      ItemTypeOnHand = 4;
      nCursorDataIndex = 3;
      gCursorAnimationFrame = 0;
      return;
    }
    if (ItemTypeOnHand == 5) {
      ItemTypeOnHand = 1;
      nCursorDataIndex = 5;
      gCursorAnimationFrame = 0;
      return;
    }

    Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x1e9);
    exit(-1);
}

void __stdcall UIAnimateCursorBackward() {
    int nFrameOffset;
    gCursorAnimationFrame += -0x40;
    if (gCursorAnimationFrame >= 0) {
      return;
    }

    nFrameOffset = sUIGetCursorFrameOffset(nCursorDataIndex);
    if (nFrameOffset) {
      int32_t nMaxFrames;
      nMaxFrames = sUIGetCursorMaxFrames(nCursorDataIndex);
      gCursorAnimationFrame -= nMaxFrames;
      return;
    }

    ItemTypeOnHand = 1;
    nCursorDataIndex = 5;
    gCursorAnimationFrame = 0;
}

void __stdcall UIUpdateCursorAnimation() {
    static uint32_t gdwCursorAnimLastTick;

    DWORD dwTickCount = GetTickCount();
    if (IsAnimated(nCursorDataIndex) && dwTickCount > gdwCursorAnimLastTick + 0x10) {
      gdwCursorAnimLastTick = dwTickCount;
      if (ItemTypeOnHand != 3) {
        UIAnimateCursorForward();
      } else {
        UIAnimateCursorBackward();
      }
    }
    if (!(ItemTypeOnHand == 1 && gnCursorAnimStartTick + 5000U < dwTickCount)) {
      return;
    }

    ItemTypeOnHand = 2;
    nCursorDataIndex = 2;
    gCursorAnimationFrame = 0;
    return;
}

void __stdcall MouseDrawCursorSprite() {
    D2GfxDataStrc sGfxData;
    int nPositionX = MouseX + (int)gnCursorType;
    int nPositionY = MouseY;
    if (MouseY < 0) {
      nPositionY = 0;
    } else if (MouseY > UI::Inv::ScreenSizeY - 1) {
      nPositionY = UI::Inv::ScreenSizeY - 1;
    }
    nPositionX = nPositionX < (int)gnCursorType ? (int)gnCursorType : (nPositionX > UI::ui::ScreenSizeX - (int)gnCursorType - 1 ? UI::ui::ScreenSizeX - (int)gnCursorType - 1 : nPositionX);
    memset(&sGfxData, 0, sizeof(sGfxData));
    sGfxData.pDC6 = pCursorsDC6[nCursorDataIndex];
    sGfxData.nDirection = 0;
    sGfxData.nFrameNumber = gCursorAnimationFrame >> 8;
    D2gfx::D2GFX::DrawImage(&sGfxData, nPositionX, nPositionY, -1, DRAW_SOLID, nullptr);
    UIUpdateCursorAnimation();
}

void __stdcall UIDrawCursorIcon() {
    D2GfxDataStrc sGfxData;
    memset(&sGfxData, 0, sizeof(sGfxData));
    sGfxData.pDC6 = pCursorsDC6[6];
    sGfxData.nFrameNumber = gCursorAnimationFrame;
    sGfxData.nDirection = 0;
    int t2_c0 = MouseX;
    D2gfx::D2GFX::DrawImage(&sGfxData, gnCursorType + t2_c0, MouseY + 0x21, -1, DRAW_SOLID, nullptr);
}

void __stdcall DrawCursor() {
    int nSpriteLoaded;
    D2GfxDataStrc sGfxData;
    int nOutValue;
    D2UnitStrc* pUnit = pCursorItem;
    if (!gnCursorInitialized) {
      return;
    }
    if (!pCursorItem || UnitGetType(pCursorItem) != UNIT_ITEM || ItemTypeOnHand >= 6 || ItemTypeOnHand >= 8) {
      CursorData[nCursorDataIndex].pFunction();
    } else {
      int32_t nResult;
      memset(&sGfxData, 0, sizeof(sGfxData));
      nResult = Engine::GfxUtil::DC6AssignParams(&sGfxData, pUnit, nullptr, 0, 0, &nOutValue, '\x01', -1);
      if (nResult) {
        nSpriteLoaded = D2CMP::SRC::SpriteCache::GetOrLoadSprite(&sGfxData, 0, 1);
        if (nSpriteLoaded) {
          if (!sGfxData.pDC6Block) {
            Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x27d);
            exit(-1);
          }

          Engine::Gfx::DrawItemGfx(pCursorItem, gnCursorType - ((uint32_t)D2CMP::SRC::CelCmp::GetDC6Width(sGfxData.pDC6Block) >> 1) + MouseX, MouseY - ((uint32_t)D2CMP::SRC::CelCmp::GetDC6Height(sGfxData.pDC6Block) >> 1));
          return;
        }
      }
    }
}

int __stdcall GetMouseX() {
    return MouseX;
}

int __stdcall GetMouseY() {
    return MouseY;
}

void __fastcall SetMouseXY(int32_t x, int32_t y) {
    if (x < 0) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x30f);
      exit(-1);
    }
    if (y < 0) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x310);
      exit(-1);
    }
    if (!D2gfx::D2GFX::IsFullscreen()) {
      RECT sWindowRect;
      GetWindowRect(D2gfx::D2GFX::GetHwnd(), &sWindowRect);
      int nScreenY = GetSystemMetrics(4) + sWindowRect.top + y;
      int nScreenX = GetSystemMetrics(7) + sWindowRect.left + x;
      SetCursorPos(nScreenX, nScreenY);
    } else {
      SetCursorPos(x, y);
    }

    MouseY = y;
    MouseX = x;
}

int __stdcall GetItemType() {
    return ItemTypeOnHand;
}

void __stdcall UIHandleMousePositionUpdate(D2UIMouseMsgStrc * pMsg) {
    int nMouseX;
    int nMouseY;
    BOOL bClamped;
    nMouseX = (int)pMsg->uLParam.sMousePos.nMouseX;
    nMouseY = (int)pMsg->uLParam.sMousePos.nMouseY;
    gnCursorInitialized = 1;
    MouseX = nMouseX;
    MouseY = nMouseY;
    if (D2gfx::D2GFX::IsWindowActive() && !Fog::Src::ErrorManager::GetErrorState()) {
      bClamped = FALSE;
      if (MouseX > UI::ui::ScreenSizeX - 1) {
        MouseX = UI::ui::ScreenSizeX - 1;
        bClamped = TRUE;
      }
      if (MouseY > UI::Inv::ScreenSizeY - 1) {
        MouseY = UI::Inv::ScreenSizeY - 1;
        bClamped = TRUE;
      }
      if (bClamped) {
        nMouseY = MouseY;
        nMouseX = MouseX;
        SetCursorPos(MouseX, MouseY);
        MouseX = nMouseX;
        MouseY = nMouseY;
        return;
      }
    }

    D2gfx::D2GFX::UpdateOSCursorVisibilty(1);
    gnCursorAnimStartTick = GetTickCount();
    if (ItemTypeOnHand == 4 || ItemTypeOnHand == 2) {
      ItemTypeOnHand = 3;
      nCursorDataIndex = 2;
      gCursorAnimationFrame = 0;
      gCursorAnimationFrame = sUIGetCursorMaxFrames(2) - 0x100;
    }

    pMsg->bHandled = 0;
    pMsg->dwResult = 0;
}

} // namespace D2Client::Cursor

