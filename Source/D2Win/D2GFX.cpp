#include "Source/D2Win/D2GFX.h"
#include "Source/D2CMP/D2CMP.h"
#include "Source/D2Win/Forms.h"
#include "Source/D2Win/Src/D2Comp.h"
#include "Source/D2Win/Src/D2WinFont.h"
#include "Source/D2Win/Src/D2WinList.h"
#include "Source/D2Win/Src/D2WinPalette.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Multi/Src/ChatDlg.h"
#include "Source/D2Win/D2Win.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Win/D2GFX.data.h"
#include "Source/D2Win/D2WinList.h"
#include "Source/D2Win/Src/D2WinMain.data.h"

DC6 * gpOutOfGameBackgroundDC6 = 0;
BOOL gbWindowed = 0;
static int gnResolutionMode = 0;

namespace D2Win::D2GFX {

BOOL __stdcall CreateWindowWithChecks(BOOL bWindowed, int32_t nResolutionMode) {
    gbGfxWindowCreated = 1;
    BOOL hWnd = D2gfx::D2GFX::D2GfxCreateWindow(bWindowed, nResolutionMode);
    if (!hWnd) {
      return 0;
    }

    D2CMP::SRC::SpriteCache::GfxInitCelDataCache(nullptr, 0x800000, 0x7d000, 0);
    D2gfx::D2GFX::GetHwnd();
    gpOutOfGameBackgroundDC6 = 0;
    Src::D2WinMain::pFormsList = 0;
    Src::D2WinMain::pFormUnknown = 0;
    Src::D2WinButton::gnFormControlCount = 0;
    Src::D2WinMain::pFormTextAndEditBox = 0;
    Src::D2WinMain::gpEscapeButton = 0;
    Src::D2WinMain::pFormSecond = 0;
    pWndProcB = 0;
    Src::D2WinMain::pFormImage = 0;
    gnInitialFormState = 0;
    gnCursorDC6FrameNumber = 0;
    gpfnExitCallback = 0;
    gnResolutionMode = nResolutionMode;
    gbWindowed = bWindowed;
    return 1;
}

int __stdcall InitSetWndProcBGlobalPointer(::WndProcB pWndProcB) {
    D2GFX::pWndProcB = pWndProcB;
    return 1;
}

BOOL __stdcall UIInit() {
    Src::D2WinFont::InitFontSystem();
    Src::D2WinFont::SetAndReturnLastFont(1);
    Src::D2WinList::LoadPentSpinCursor();
    Src::D2Comp::LoadAllItemPalettes();
    int32_t nMsgCount = 0x21;
    pWndProcB = 0;
    Forms::RegisterWindowHandlerArray(D2gfx::D2GFX::GetHwnd(), gaUIWindowHandlers, nMsgCount);
    Src::D2WinPalette::LoadActPalette(0);
    gpfnExitCallback = 0;
    return 1;
}

BOOL __stdcall ShutdownSpriteCacheAndWindow() {
    gbGfxWindowCreated = 0;
    D2CMP::SRC::SpriteCache::Shutdown(1);
    D2gfx::D2GFX::D2GfxDestroyWindow();
    return 1;
}

DWORD __stdcall BeginCutSceneAtResolutionMode0() {
    gnResolutionMode = 0;
    DWORD dwResult = D2gfx::D2GFX::BeginCutScene();
    return dwResult;
}

void __stdcall SetResolutionModeWithEndCutScene(int32_t nResolutionMode) {
    gnResolutionMode = nResolutionMode;
    if (nResolutionMode == 1) {
      D2CMP::SRC::SpriteCache::Shutdown(1);
    }

    D2gfx::D2GFX::EndCutScene(nResolutionMode);
    if (nResolutionMode != 1) {
      return;
    }

    D2CMP::SRC::SpriteCache::GfxInitCelDataCache(nullptr, 0x800000, 0x7d000, 0);
}

BOOL __stdcall SetVideoMode(int32_t nResolutionMode) {
static RECT gWindowRect = {};

    if (!gnResolutionMode && !gWindowRect.right) {
      HWND hWndResult;
      hWndResult = D2gfx::D2GFX::GetHwnd();
      D2gfx::D2GFX::GetScreenSize((int*)&gWindowRect.right, (int*)&gWindowRect.bottom);
      GetWindowRect(hWndResult, &gWindowRect);
    }

    gnResolutionMode = nResolutionMode;
    D2CMP::SRC::SpriteCache::Shutdown(1);
    BOOL bResult = D2gfx::D2GFX::ResizeWindow(nResolutionMode, 0);
    if (!bResult) {
      Fog::Src::LogManager::LogFileWriteStringToFile("Failed to resize window... this is fatal!");
      exit(-1);
    }

    Src::D2WinPalette::SetPaletteIndex(0);
    D2CMP::SRC::SpriteCache::GfxInitCelDataCache(nullptr, 0x800000, 0x7d000, 0);
    return 1;
}

} // namespace D2Win::D2GFX