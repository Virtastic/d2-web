#include "Source/D2gfx/Src/D2GFX.h"
#include "Source/D2WebGpu/D2WebGpu.h"
#include "Source/D2Client/D2GfxSettingsStrc.h"
#include "Source/D2Client/Engine/Gfx.h"
#include "Source/D2Client/Game/PalShift.h"
#include "Source/D2Hell/D2Hell.h"
#include "Source/D2gfx/D2GfxHelperStrc.h"
#include "Source/Win32Posix/WideScreen.h"
#include "Source/Fog/Fog.h"
#include "Source/globals/globals.h"
#include "Source/D2gfx/D2gfx.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/UI/Help.data.h"
#include "Source/D2gfx/Src/D2GFX.data.h"
#include "Source/D2gfx/D2GfxHelperStrc.data.h"
#include "Source/D2CMP/D2CMP.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Client/Game/Draw.h"
#include "Source/D2Uni/D2Uni.h"

#ifndef D2_DEFINED_FN_fnBinkFrameCallback
#define D2_DEFINED_FN_fnBinkFrameCallback
typedef void (__stdcall *fnBinkFrameCallback)();
#endif

D2GfxSettingsStrc D2GFXRenderedData = {
    /* .bPerspectiveEnabled = */ 0x0,
    /* .bPerspectiveCapable = */ 0x1,
    /* .bLowQuality = */ 0x0,
    /* .nGamma = */ 0x9b,
    /* .bVSync = */ 0x1,
    /* .bBlendedShadows = */ 0x1
};
static BOOL bAspect = 0x1;
static uint32_t IsOSCursorVisible = 0x1;
static char * gpszDiabloIIClassNameSource = (char*)"Diablo II";
static int gnD2GFX_RequestedScaleFactor = 0x100;
static uint32_t gnD2GFX_ActiveScaleFactor = 0x100;
static HINSTANCE ghD2GFXInstance = 0;
namespace D2gfx::D2GFX {
eD2RendererMode eRendererMode = 0;
} // namespace D2gfx::D2GFX
BOOL bD2GFX_Windowed = 0;
uint32_t gnD2GFXResolutionMode = 0;
HWND hwndD2GFX_Window = 0;
D2RendererFunctionsStrc * RENDERER_CurrentRenderedFunctions = 0;
namespace D2gfx::D2GFX {
uint32_t gnGfxOverlayMode = 0;
} // namespace D2gfx::D2GFX
::D2GfxHelperStrc * D2GfxRendereInitFunctionsStrc = 0;
static LPCSTR gpszWindowClassName = 0;
tagRECT rInitialWindowRect = {};
static int32_t nWindowSizeY = 0;
static uint32_t ghWndMain = 0;
static uint32_t D2GFX_EndCutSceneCurrentState = 0;
uint32_t EndCutScene2 = 0;
static LPCSTR szWindowClassName = 0;
static LPCSTR gpszWindowTitle = 0;
static int nD2GFX_PerspectiveScaleY = 0;
static int32_t nD2GFX_PerspectiveScaleX = 0;
static BYTE * gaPaletteBlendEntries[72] = {};

// A row's offset in the back buffer, from 32 rows above it to past its end: 732 in the original,
// for 600 lines; the taller view (WideScreen.h) has up to 900.
static int32_t gaYBufferRowOffsets[732 + kTallScreenMax - 600] = {};
static uint32_t gbPerspectiveRenderEnabled = 0;
namespace D2gfx::D2GFX {
uint8_t gaPaletteColorLUT[49][256] = {};
} // namespace D2gfx::D2GFX
static uint8_t * pRenderSurfaceBuffer = 0;
int32_t gRenderBufferPitch = 0;
namespace D2gfx {
static int gnTileClipLeft = 0;
static int gnMinTileScreenY_b = 0;
static int gnTileClipRight = 0;
} // namespace D2gfx
namespace D2gfx::D2GFX {

BOOL __stdcall GetPerspectiveCapableForPerspectiveItem() {
    return ::D2gfx::D2GFX::GetPerspectiveCapable();
}

BOOL __stdcall CheckGammaForGammaItem() {
    return ::D2gfx::D2GFX::CheckGamma();
}

void ResetViewportThunk() {
    ::D2gfx::D2GFX::ResetViewport();
}

int __stdcall ReturnZero(int nUnused, int nUnused2, int nUnused3) {
    return 0;
}

BOOL __stdcall Release() {
    char szErrorMsg[256];
    char szCaption[256];
    RENDERER_CurrentRenderedFunctions->nfpRelease();
    UnregisterClassA(gpszWindowClassName, ghD2GFXInstance);
    if (ghWndMain) {
      sprintf(szCaption, "Diablo II Critical Error");
      sprintf(szErrorMsg, "Error 21: A critical error has occurred while initializing the display.");

      MessageBoxA(nullptr, szErrorMsg, szCaption, 0x30);
    }

    RENDERER_CurrentRenderedFunctions = nullptr;
    return 1;
}

DWORD __stdcall GetResolutionMode() {
    return gnD2GFXResolutionMode;
}

BOOL __stdcall GetPerspectiveCapable() {
    return D2GFXRenderedData.bPerspectiveCapable;
}

BOOL __stdcall GetFixAspect() {
    return bAspect;
}

// The WebGPU renderer keeps the software mode, and draws the perspective view that mode has not got.
static BOOL WebGpuPerspective() {
#if defined(__EMSCRIPTEN__)
    static const BOOL bWebGpu = getenv("D2_WEBGPU") != nullptr;
    return bWebGpu;
#else
    return FALSE;
#endif
}

void __stdcall SetPerspectiveCapable(BOOL bResult) {
    if (!WebGpuPerspective()) {
      bResult = FALSE;
    }

    D2GFXRenderedData.bPerspectiveCapable = bResult;
}

uint32_t __stdcall IsPerspectiveActive() {
    return D2GFXRenderedData.bPerspectiveCapable ? D2GFXRenderedData.bPerspectiveEnabled : 0;
}

void __stdcall SetPerspective(BOOL bPerspective) {
    D2GFXRenderedData.bPerspectiveEnabled = bPerspective;
}

void __stdcall SetBlendedShadows(BOOL bResult) {
    D2GFXRenderedData.bBlendedShadows = bResult;
}

BOOL __stdcall GetLowQuality() {
    return D2GFXRenderedData.bLowQuality;
}

void __stdcall SetLowQuality(BOOL bResult) {
    D2GFXRenderedData.bLowQuality = bResult;
}

void __stdcall SetGamma(DWORD dwGamma) {
    if (dwGamma) {
      D2GFXRenderedData.nGamma = dwGamma;
    }

    RENDERER_CurrentRenderedFunctions->nfpSetGamma(D2GFXRenderedData.nGamma);
}

BOOL __stdcall CheckGamma() {
    int bResult = RENDERER_CurrentRenderedFunctions->nfpCheckGamma();
    return bResult;
}

void __stdcall EnableVSync() {
    D2GFXRenderedData.bVSync = 1;
}

void __stdcall DisableFixAspect() {
    bAspect = 0;
}

DWORD * __stdcall GetRenderStatistics() {
    DWORD* pStats = (DWORD*)RENDERER_CurrentRenderedFunctions->nfpGetRenderStatistics();
    return pStats;
}

void __fastcall SetOverlayMode(DWORD dwMode) {
    gnGfxOverlayMode = dwMode;
}

BOOL __fastcall SetOption(int32_t nOption, intptr_t nValue) {
    BOOL bResult = RENDERER_CurrentRenderedFunctions->nfpSetOption(nOption, nValue);
    return bResult;
}

// The software mode's calls, which D2WebGpu draws when the page sets D2_WEBGPU. False in the server,
// which renders nothing and does not link D2gfx's drawing.
static BOOL SelectRenderer() {
#if D2_TARGET_CLIENT
    RENDERER_CurrentRenderedFunctions = &UniFunctionTable;
#if defined(__EMSCRIPTEN__)
    if (getenv("D2_WEBGPU")) {
      RENDERER_CurrentRenderedFunctions = D2WebGpu_Table();
    }
#endif
    return 1;
#else
    return 0;
#endif
}

BOOL __stdcall Init(HINSTANCE hInstance, WNDPROC pfWndProc, eD2RendererMode eRenderedMode, BOOL bWindowed) {
    static ::D2GfxHelperStrc gtTileDrawHelpers = {
    /* .nfpFillYBufferTable = */ (::fpFillYBufferTable)&D2gfx::FillYBufferTable,
    /* .nfpDrawVisTile = */ &D2gfx::DrawVisTile,
    /* .nfpDrawVisTileLit = */ (fpUnknown)&D2gfx::DrawDrawWallTileWithLighting,
    /* .nfpDrawGroundTile = */ (::fpDrawGroundTile)&D2gfx::DrawGroundTile,
    /* .nfpDrawWallTile = */ &D2gfx::DrawWallTile,
    /* .nfpDrawBlendedVisTile = */ &D2gfx::DrawBlendedVisTile,
    /* .nfpDrawRoofTile = */ &D2gfx::DrawRoofTile
};

    ghD2GFXInstance = hInstance;
    WNDCLASSA wndClass;
    wndClass.style = 0;
    wndClass.lpfnWndProc = pfWndProc;
    wndClass.cbClsExtra = 0;
    wndClass.cbWndExtra = 0;
    wndClass.hInstance = hInstance;
    const int nIconId = Fog::D2CheckExpansionGame() ? 0x67 : 0x66;
    wndClass.hIcon = (HICON)LoadImageA(ghD2GFXInstance, MAKEINTRESOURCEA(nIconId), IMAGE_ICON, 0, 0, 0);
    wndClass.hCursor = LoadCursorA(nullptr, IDC_ARROW);
    wndClass.hbrBackground = (HBRUSH)GetStockObject(NULL_BRUSH);
    wndClass.lpszMenuName = nullptr;
    wndClass.lpszClassName = gpszWindowClassName;
    if (!RegisterClassA(&wndClass)) {
      D2Hell::FaultShowFormattedErrorWithArgs(GetLastError());
      return 0;
    }

    InitRenderFuncs();
    atexit(ResetViewportThunk);
    eRendererMode = eRenderedMode;
    bD2GFX_Windowed = bWindowed;
    if (!SelectRenderer()) {
      return 0;
    }

    RENDERER_CurrentRenderedFunctions->nfpSetOption(8, (uint32_t)(bWindowed == 1));
    if (!RENDERER_CurrentRenderedFunctions->nfpInitialize(hInstance)) {
      Fog::Src::ErrorManager::ErrorHandler(ERROR_RegistryError, nullptr, 0, "%s", gszUnsupportedModeInitError);
      return 0;
    }

    SetPerspectiveCapable(D2GFXRenderedData.bPerspectiveCapable);
    BOOL bResult = RENDERER_CurrentRenderedFunctions->nfpInitPerspective(&D2GFXRenderedData, &gtTileDrawHelpers);
    if (!bResult) {
      if (!RENDERER_CurrentRenderedFunctions->nfpInitialize(hInstance)) {
        Fog::Src::ErrorManager::ErrorHandler(ERROR_RegistryError, nullptr, 0, "%s", gszUnsupportedModePerspectiveError);
      } else {
        bResult = RENDERER_CurrentRenderedFunctions->nfpInitPerspective(&D2GFXRenderedData, &gtTileDrawHelpers);
      }
    }

    return bResult;
}

BOOL __stdcall ToggleLowQuality() {
    BOOL bNewLowQuality = (BOOL)!D2GFXRenderedData.bLowQuality;
    D2GFXRenderedData.bLowQuality = bNewLowQuality;
    return bNewLowQuality;
}

void __stdcall HideOSCursor() {
    int displayCount;
    if (!IsOSCursorVisible) {
      return;
    }

    do {
      displayCount = ShowCursor(0);
    } while (displayCount >= 0);

    IsOSCursorVisible = 0;
}

void __stdcall ShowOSCursor() {
    int displayCount;
    if (IsOSCursorVisible) {
      return;
    }

    do {
      displayCount = ShowCursor(1);
    } while (displayCount < 0);

    IsOSCursorVisible = 1;
}

void __stdcall GetWindowSizeByResolutionMode(int32_t nResolutionMode, int * nWidth, int * nHeight) {
    int32_t nLine;
    switch (nResolutionMode) {
      case 0:
        *nWidth = 640;
      *nHeight = 480;
      return;
      case 1:
        *nWidth = 800;
      *nHeight = 600;
      return;
      case 2:
        *nWidth = WideScreen_Width();
      *nHeight = WideScreen_Height();
      return;
      case 3:
        *nWidth = 0x540;
      *nHeight = 700;
      return;
      default:
        *nWidth = 0;
      nLine = 0x6d;
      *nHeight = 0;
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), nLine);
      exit(-1);
    }
}

BOOL __stdcall D2GfxCreateWindow(BOOL bWindowed, int32_t nResolution) {
    if (FindWindowA(szWindowClassName, nullptr)) {
      char szCaption[256];
      char szMessage[256];
      sprintf(szCaption, "Diablo II Critical Error");
      sprintf(szMessage, "Only one copy of Diablo II may run at a time.");
      MessageBoxA(nullptr, szMessage, szCaption, 0x30 /* MB_ICONEXCLAMATION */);
      return 0;
    }

    if (!RENDERER_CurrentRenderedFunctions) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x90);
      exit(-1);
    }
    if (hwndD2GFX_Window) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x91);
      exit(-1);
    }

    bD2GFX_Windowed = bWindowed;
    gnD2GFXResolutionMode = nResolution;
    tagRECT WindowRectangle;
    WindowRectangle.left = 0;
    WindowRectangle.top = 0;
    GetWindowSizeByResolutionMode(nResolution, (int*)&WindowRectangle.right, (int*)&WindowRectangle.bottom);
    nWindowSizeY = WindowRectangle.bottom;
    DWORD dwStyle;
    if (bD2GFX_Windowed == 1) {
      dwStyle = 0xcb0000; // WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX
    } else {
      dwStyle = 0x80080000; // WS_POPUP | WS_SYSMENU
    }

    AdjustWindowRectEx(&WindowRectangle, dwStyle, 0, 0x40000 /* WS_EX_APPWINDOW */);
    int nWindowWidth = WindowRectangle.right - WindowRectangle.left;
    int nWindowHeight = WindowRectangle.bottom - WindowRectangle.top;
    nWindowSizeY = nWindowHeight - nWindowSizeY;
    int nWindowY = 0;
    int nWindowX = 0;
    if (bD2GFX_Windowed == 1) {
      tagRECT rcDesktop;
      GetClientRect(GetDesktopWindow(), &rcDesktop);
      nWindowX = (rcDesktop.right - nWindowWidth) >> 1;
      if (nWindowX < 0) {
        nWindowX = 0;
      }
      nWindowY = (rcDesktop.bottom - nWindowHeight) >> 1;
      if (nWindowY < 0) {
        nWindowY = 0;
      }
    }

    if (GetSystemMetrics(0 /* SM_CXSCREEN */) < 800) {
      DEVMODEA sDevMode;
      memset(&sDevMode, 0, sizeof(sDevMode));
      sDevMode.dmSize = sizeof(sDevMode);
      sDevMode.dmBitsPerPel = 8;
      sDevMode.dmPelsWidth = 800;
      sDevMode.dmPelsHeight = 600;
      sDevMode.dmFields = 0x1c0000; // DM_BITSPERPEL | DM_PELSWIDTH | DM_PELSHEIGHT
      ChangeDisplaySettingsA(&sDevMode, 0);
    }

    hwndD2GFX_Window = CreateWindowExA(0x40008 /* WS_EX_APPWINDOW | WS_EX_TOPMOST */, szWindowClassName, gpszWindowTitle, dwStyle, nWindowX, nWindowY, nWindowWidth, nWindowHeight, nullptr, nullptr, ghD2GFXInstance, nullptr);
    if (!hwndD2GFX_Window) {
      D2Hell::FaultShowFormattedErrorWithArgs(GetLastError());
      return 0;
    }

    ShowWindow(hwndD2GFX_Window, 1 /* SW_SHOWNORMAL */);
    UpdateWindow(hwndD2GFX_Window);
    SetFocus(hwndD2GFX_Window);
    GdiSetBatchLimit(1);
    HideOSCursor();
    BOOL bResult = RENDERER_CurrentRenderedFunctions->nfpCreateWindow(hwndD2GFX_Window, gnD2GFXResolutionMode);
    if (!bResult) {
      ghWndMain = 1;
      ShowOSCursor();
      if (hwndD2GFX_Window) {
        DestroyWindow(hwndD2GFX_Window);
        hwndD2GFX_Window = nullptr;
      }
    }

    InitWindowSize();
    SetWindowPos(hwndD2GFX_Window, HWND_NOTOPMOST, 0, 0, nWindowWidth, nWindowHeight, 2 /* SWP_NOMOVE */);
    return bResult;
}

BOOL __stdcall D2GfxDestroyWindow() {
    BOOL bSuccess = TRUE;
    if (!RENDERER_CurrentRenderedFunctions) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 300);
      exit(-1);
    }
    if (!IsOSCursorVisible) {
      while (ShowCursor(TRUE) < 0) {
      }

      IsOSCursorVisible = TRUE;
    }
    if (!RENDERER_CurrentRenderedFunctions->nfpDestroyWindow()) {
      bSuccess = FALSE;
    }
    if (hwndD2GFX_Window) {
      if (!DestroyWindow(hwndD2GFX_Window)) {
        bSuccess = FALSE;
      }

      hwndD2GFX_Window = nullptr;
    }

    ChangeDisplaySettingsA(nullptr, 0);
    return bSuccess;
}

void __stdcall OnActivationChange(BOOL bActive) {
    D2GFX_EndCutSceneCurrentState = bActive;
}

HWND __stdcall GetHwnd() {
    return hwndD2GFX_Window;
}

int32_t __stdcall GetScreenSize(int * pWidth, int * pHeight) {
    if (!RENDERER_CurrentRenderedFunctions) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x1a7);
      exit(-1);
    }

    int nResult = RENDERER_CurrentRenderedFunctions->nfpGetScreenSize(pWidth, pHeight);
    return nResult;
}

void __stdcall UpdateOSCursorVisibilty(int32_t shouldHide) {
    if (!bD2GFX_Windowed) {
      return;
    }
    if (shouldHide) {
      HideOSCursor();
      return;
    }

    ShowOSCursor();
}

uint32_t __stdcall IsFullscreen() {
    uint32_t bIsFullscreen = 0;
    if (!RENDERER_CurrentRenderedFunctions) {
      return bIsFullscreen;
    }

    bIsFullscreen = (uint32_t)!bD2GFX_Windowed;
    return bIsFullscreen;
}

BOOL __stdcall ResizeWindow(int32_t nResolution, BOOL bForceResize) {
    tagRECT rcNewWindow;
    if (!RENDERER_CurrentRenderedFunctions) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x1e5);
      exit(-1);
    }
    if (!bForceResize && nResolution == gnD2GFXResolutionMode) {
      return 1;
    }

    gnD2GFXResolutionMode = nResolution;
    if (bD2GFX_Windowed == 1) {
      tagRECT rcCurrentClient = {0};
      GetClientRect(hwndD2GFX_Window, &rcCurrentClient);
      if (rcCurrentClient.right - rcCurrentClient.left <= WideScreen_WindowLimit() && rcCurrentClient.bottom - rcCurrentClient.top <= WideScreen_WindowHeightLimit()) {
        rcNewWindow.left = 0;
        rcNewWindow.top = 0;
        GetWindowSizeByResolutionMode(nResolution, (int*)&rcNewWindow.right, (int*)&rcNewWindow.bottom);
        AdjustWindowRectEx(&rcNewWindow, 0xcb0000, 0, 0x40000);
        SetWindowPos(hwndD2GFX_Window, HWND_NOTOPMOST, 0, 0, rcNewWindow.right - rcNewWindow.left, rcNewWindow.bottom - rcNewWindow.top, 0x16);
      }
    }

    BOOL bResult = RENDERER_CurrentRenderedFunctions->nfpResizeWindow(hwndD2GFX_Window, nResolution);
    InitWindowSize();
    return bResult;
}

BOOL __stdcall UpdateWindowSize(int32_t nResolutionMode) {
    if (!RENDERER_CurrentRenderedFunctions) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x232);
      exit(-1);
    }

    gnD2GFXResolutionMode = nResolutionMode;
    if (bD2GFX_Windowed == 1) {
      HWND hWnd = hwndD2GFX_Window;
      RECT rcClient = { 0 };
      GetClientRect(hWnd, &rcClient);
      if (rcClient.right - rcClient.left <= WideScreen_WindowLimit() && rcClient.bottom - rcClient.top <= WideScreen_WindowHeightLimit()) {
        RECT rcWorkArea = { 0 };
        SystemParametersInfoA(SPI_GETWORKAREA, 0, &rcWorkArea, 0);
        const int nWorkAreaHeight = rcWorkArea.bottom - rcWorkArea.top;
        const int nWorkAreaWidth = rcWorkArea.right - rcWorkArea.left;

        RECT rcWindow = {};
        GetWindowRect(hWnd, &rcWindow);

        RECT rcNewWindow = { 0 };
        GetWindowSizeByResolutionMode(nResolutionMode, (int*)&rcNewWindow.right, (int*)&rcNewWindow.bottom);
        nWindowSizeY = rcNewWindow.bottom;
        AdjustWindowRectEx(&rcNewWindow, 0xcb0000, 0, 0x40000);
        const int nHeight = rcNewWindow.bottom - rcNewWindow.top;
        const int nWidth = rcNewWindow.right - rcNewWindow.left;
        nWindowSizeY = nHeight - nWindowSizeY;

        int nX = (nWorkAreaWidth - nWidth) / 2 + rcWorkArea.left;
        if (nX < 0) {
          nX = 0;
        }

        int nY = (nWorkAreaHeight - nHeight) / 2 + rcWorkArea.top;
        if (nY < 0) {
          nY = 0;
        }

        SetWindowPos(hwndD2GFX_Window, HWND_NOTOPMOST, nX, nY, nWidth, nHeight, 0x14);
        GetWindowSizeByResolutionMode(nResolutionMode, (int*)&rInitialWindowRect.right, (int*)&rInitialWindowRect.bottom);
        GetWindowRect(hWnd, &rInitialWindowRect);
      }
    }

    return 1;
}

BOOL __stdcall BeginCutScene() {
    if (!RENDERER_CurrentRenderedFunctions) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x2ad);
      exit(-1);
    }

    BOOL bResult = RENDERER_CurrentRenderedFunctions->nfpBeginCutScene();
    return bResult;
}

void __stdcall PlayCutScene(char * szFile, int32_t nResolution, void * pfFrame) {
    if (!RENDERER_CurrentRenderedFunctions) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x2dc);
      exit(-1);
    }

    RENDERER_CurrentRenderedFunctions->nfpPlayCutScene(szFile, nResolution, (fnBinkFrameCallback)pfFrame);
}

BOOL __stdcall CheckCutScene() {
    if (!RENDERER_CurrentRenderedFunctions) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x2f6);
      exit(-1);
    }

    BOOL bResult = RENDERER_CurrentRenderedFunctions->nfpCheckCutScene();
    return bResult;
}

void __stdcall DecodeSmacker(char * szSmacker, D2SmackerContextStrc * pBuffer, int32_t nVersion) {
    if (!RENDERER_CurrentRenderedFunctions) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x302);
      exit(-1);
    }

    RENDERER_CurrentRenderedFunctions->nfpDecodeSmacker(szSmacker, pBuffer, nVersion);
}

void __stdcall PlayerSmacker(D2SmackerContextStrc * pContext) {
    if (!RENDERER_CurrentRenderedFunctions) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x30e);
      exit(-1);
    }

    RENDERER_CurrentRenderedFunctions->nfpPlayerSmacker(pContext);
}

void __stdcall CloseSmacker(D2SmackerContextStrc * pContext) {
    if (!RENDERER_CurrentRenderedFunctions) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x31a);
      exit(-1);
    }

    RENDERER_CurrentRenderedFunctions->nfpCloseSmacker(pContext);
}

// No taskbar or app bars off Windows: nothing to hide, nothing to restore.
void __stdcall DrawHideTaskbarAppBars() {
}

void ResetViewport() {
}
void __stdcall EndCutScene2() {
    BOOL bIsIconic;
    int nCursorDisplayCount;
    if (!(::EndCutScene2 != D2GFX_EndCutSceneCurrentState && hwndD2GFX_Window)) {
      return;
    }
    if (!RENDERER_CurrentRenderedFunctions) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x169);
      exit(-1);
    }
    if (!(D2GFX_EndCutSceneCurrentState || (bIsIconic = IsIconic(hwndD2GFX_Window) , !bIsIconic))) {
      return;
    }

    ::EndCutScene2 = D2GFX_EndCutSceneCurrentState;
    if (D2GFX_EndCutSceneCurrentState) {
      ShowWindow(hwndD2GFX_Window, 6);
      ResetViewport();
      do {
        nCursorDisplayCount = ShowCursor(1);
      } while (nCursorDisplayCount < 0);
    } else {
      DrawHideTaskbarAppBars();
      do {
        nCursorDisplayCount = ShowCursor(0);
      } while (nCursorDisplayCount >= 0);
    }

    RENDERER_CurrentRenderedFunctions->nfpEndCutScene(hwndD2GFX_Window, gnD2GFXResolutionMode, ::EndCutScene2);
    if (::EndCutScene2) {
      return;
    }

    SetPalette((LPPALETTEENTRY)0x0);
    InitWindowSize();
}

int32_t __stdcall EndCutSceneReturnSceneState() {
    EndCutScene2();
    return ::EndCutScene2;
}

void __stdcall EndCutScene(int32_t nResolution) {
    BOOL bResizeOk;
    if (!RENDERER_CurrentRenderedFunctions) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x2b9);
      exit(-1);
    }

    EndCutScene2();
    if (::EndCutScene2) {
      gnD2GFXResolutionMode = nResolution;
    } else {
      bResizeOk = ResizeWindow(nResolution, 1);
      if (!bResizeOk) {
        Fog::Src::LogManager::LogFileWriteStringToFile("Failed to resize window after cutscenes... this is fatal!");
        exit(-1);
      }
    }

    SetPalette((LPPALETTEENTRY)0x0);
}

// Start render frame. Dispatches to backend via vtable. bClear=1 clears backbuffer. RGB sets clear color
// (level-specific darkness).
BOOL __stdcall BeginScene(BOOL bClear, DWORD nRed, DWORD nGreen, DWORD nBlue) {
    BOOL bResult = RENDERER_CurrentRenderedFunctions->nfpBeginScene(bClear, (uint8_t)nRed, (uint8_t)nGreen, (uint8_t)nBlue);
    return bResult;
}

double CalcGammaRamp() {
static LARGE_INTEGER gliPerfCounterStart = {};
    static unsigned int gbGammaRampInitialized;

    LARGE_INTEGER liFrequency;
    LARGE_INTEGER liElapsed;
    if (!(gbGammaRampInitialized & 1)) {
      gbGammaRampInitialized |= 1;
      QueryPerformanceCounter(&gliPerfCounterStart);
    }

    QueryPerformanceCounter(&liElapsed);
    liElapsed.QuadPart -= gliPerfCounterStart.QuadPart;
    double dElapsed = (double)liElapsed.QuadPart;
    QueryPerformanceFrequency(&liFrequency);
    return dElapsed / ((double)liFrequency.QuadPart / 1000.0);
}

// End render frame. Dispatches EndScene1/2 to backend, then Sleep() for frame pacing.
// 5ms frame budget enforced - if frame took <5ms, sleeps remainder to throttle FPS.
BOOL __stdcall EndScene() {
    static double gdFrameSleepRemainder = 0;
    static double gdFrameStartTime = 0;
    static unsigned int gbGammaRampInitialized_b;

    if (!(gbGammaRampInitialized_b & 1)) {
      gbGammaRampInitialized_b |= 1;
      gdFrameStartTime = CalcGammaRamp();
    }

    double dFrameEndTime = CalcGammaRamp();
    if (dFrameEndTime - gdFrameStartTime <= 5.0) {
      double dSleepTime = 5.0 - (dFrameEndTime - gdFrameStartTime) + gdFrameSleepRemainder;
      int nMilliseconds = (int)dSleepTime;
      gdFrameSleepRemainder = dSleepTime - nMilliseconds;
      if (nMilliseconds > 0) {
        if (nMilliseconds <= 5) {
          Sleep(nMilliseconds);
          gdFrameSleepRemainder -= CalcGammaRamp() - dFrameEndTime - nMilliseconds;
        } else {
          gdFrameSleepRemainder = 0.0;
        }
      } else {
        gdFrameSleepRemainder = 0.0;
      }
    }

    gdFrameStartTime = CalcGammaRamp();
    RENDERER_CurrentRenderedFunctions->fpEndScene1();
    RENDERER_CurrentRenderedFunctions->fpEndScene2();
    return 1;
}

BOOL __stdcall GetBackBuffer(BYTE * pBuffer) {
    BOOL bResult = RENDERER_CurrentRenderedFunctions->nfpGetBackBuffer(pBuffer);
    return bResult;
}

// Its callers keep the pointer on the screen, which the perspective view needs: a pointer past the
// edge would walk and pick elsewhere.
uint32_t __stdcall IsWindowActive() {
    return (uint32_t)WebGpuPerspective();
}

void __stdcall DrawRect(RECT * pRect, BYTE nPaletteIndex) {
    RENDERER_CurrentRenderedFunctions->nfpDrawRect(pRect, nPaletteIndex);
}

void __stdcall DrawRectEx(RECT * pRect, BYTE nPaletteIndex) {
    RENDERER_CurrentRenderedFunctions->nfpDrawRectEx(pRect, nPaletteIndex);
}

void __stdcall DrawSolidRect(RECT * pRect, BYTE nPaletteIndex) {
    RENDERER_CurrentRenderedFunctions->nfpDrawSolidRect(pRect, nPaletteIndex);
}

void __stdcall DrawSolidSquare(POINT * pPoint, BYTE nSize, BYTE nPaletteIndex) {
    RENDERER_CurrentRenderedFunctions->nfpDrawSolidSquare(pPoint, nSize, nPaletteIndex);
}

void __stdcall DrawSolidRectEx(int32_t nXStart, int32_t nYStart, int32_t nXEnd, int32_t nYEnd, BYTE nColor, DRAWMODE nDrawMode) {
    if (!(nXEnd >= nXStart && nYEnd >= nYStart)) {
      return;
    }

    RENDERER_CurrentRenderedFunctions->nfpDrawSolidRectEx(nXStart, nYStart, nXEnd, nYEnd, nColor, nDrawMode);
}

void __stdcall DrawSolidRectAlpha(int32_t nXStart, int32_t nYStart, int32_t nXEnd, int32_t nYEnd, DWORD dwColor, DWORD nAlpha) {
    if (!(nXEnd >= nXStart && nYEnd >= nYStart)) {
      return;
    }

    RENDERER_CurrentRenderedFunctions->nfpDrawSolidRectAlpha(nXStart, nYStart, nXEnd, nYEnd, dwColor, (uint8_t)nAlpha);
}

void __stdcall DrawLine(int32_t nXStart, int32_t nYStart, int32_t nXEnd, int32_t nYEnd, BYTE nColor, BYTE nAlpha) {
    RENDERER_CurrentRenderedFunctions->nfpDrawLine(nXStart, nYStart, nXEnd, nYEnd, nColor, nAlpha);
}

void __stdcall ClearScreen(BOOL bPartial) {
    RENDERER_CurrentRenderedFunctions->nfpClearScreen(bPartial);
}

void __stdcall SetPalette(LPPALETTEENTRY pPalette) {
    static tagPALETTEENTRY gaPaletteCurrentBuffer[256] = {};

    if (pPalette) {
      memcpy(gaPaletteCurrentBuffer, pPalette, sizeof(gaPaletteCurrentBuffer));
      RENDERER_CurrentRenderedFunctions->nfpSetPalette(pPalette);
      return;
    }

    RENDERER_CurrentRenderedFunctions->nfpSetPalette(gaPaletteCurrentBuffer);
}

void __stdcall SetPaletteTable(BYTE * * ppPaletteTable) {
    RENDERER_CurrentRenderedFunctions->nfpSetPaletteTable(ppPaletteTable);
    PaletteInitColorLookupTables(ppPaletteTable);
}

void __stdcall SetGlobalLight(int nRed, int nGreen, int nBlue) {
    RENDERER_CurrentRenderedFunctions->nfpSetGlobalLight(nRed, nGreen, nBlue);
}

void __stdcall DrawPerspectiveImage(D2GfxDataStrc * pData, int32_t nPosX, int32_t nPosY, DWORD dwGamma, int32_t nDrawMode, int32_t nScreenMode, BYTE * pPalette) {
    RENDERER_CurrentRenderedFunctions->nfpDrawPerspectiveImage(pData, nPosX, nPosY, dwGamma, nDrawMode, nScreenMode, pPalette);
}

BOOL __stdcall DrawImage(D2GfxDataStrc * pGfxData, int32_t nPositionX, int32_t nPositionY, int32_t dwGamma, DRAWMODE eDrawMode, D2GamePalShiftGreenBloodStrc * pPalette) {
    // The remap table is the whole record, and callers pass null for "none": cast, not &null->abyRemap.
    BOOL bResult = RENDERER_CurrentRenderedFunctions->nfpDrawImage(pGfxData, nPositionX, nPositionY, dwGamma, eDrawMode, reinterpret_cast<uint8_t*>(pPalette));
    return bResult;
}

void __stdcall DrawShiftedImage(D2GfxDataStrc * pDC6Context, int32_t nPositionX, int32_t nPositionY, int32_t dwGamma, DRAWMODE eMode, GLOBALPALLETE nGlobalPaletteShift) {
    RENDERER_CurrentRenderedFunctions->nfpDrawShiftedImage(pDC6Context, nPositionX, nPositionY, dwGamma, eMode, nGlobalPaletteShift);
}

void __stdcall DrawVerticalCropImage(D2GfxDataStrc * pDC6Context, int32_t nPositionX, int32_t nPositionY, int32_t nPercentHideFromBottom, int32_t nPercentShowFromBottom, DRAWMODE nDrawMode) {
    if (!nPercentShowFromBottom) {
      return;
    }

    RENDERER_CurrentRenderedFunctions->nfpDrawVerticalCropImage(pDC6Context, nPositionX, nPositionY, nPercentHideFromBottom, nPercentShowFromBottom, nDrawMode);
}

void __stdcall DrawSprite6(D2GfxDataStrc * pDC6Context, int32_t nPosX, int32_t nPosY, D2GfxTileRectStrc * pClipRect, int32_t nDrawMode) {
    RENDERER_CurrentRenderedFunctions->nfpDrawClippedImage(pDC6Context, nPosX, nPosY, pClipRect, nDrawMode);
}

void __stdcall DrawShadow(D2GfxDataStrc * pDC6Context, int32_t nPositionX, int32_t nPositionY) {
    RENDERER_CurrentRenderedFunctions->nfpDrawShadow(pDC6Context, nPositionX + 2, nPositionY);
}

void __stdcall DrawImageColoredShape(D2GfxDataStrc * pDC6Context, int32_t nPositionX, int32_t nPositionY, BYTE nPaletteIndex) {
    RENDERER_CurrentRenderedFunctions->nfpDrawImageFast(pDC6Context, nPositionX, nPositionY, nPaletteIndex);
}

void __stdcall UpdateScaleFactor() {
    gnD2GFX_ActiveScaleFactor = gnD2GFX_RequestedScaleFactor;
    RENDERER_CurrentRenderedFunctions->nfpUpdateScaleFactor(gnD2GFX_RequestedScaleFactor);
}

int32_t __stdcall GetScaleFactor() {
    return gnD2GFX_ActiveScaleFactor;
}

void __stdcall SetDefaultScaleFactor() {
    gnD2GFX_ActiveScaleFactor = 0x100;
    RENDERER_CurrentRenderedFunctions->nfpUpdateScaleFactor(0x100);
}

void __stdcall SetPerspectiveScale(int32_t nXScale, int32_t nYScale) {
    if (!WebGpuPerspective()) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x61);
      exit(-1);
    }
    if (!D2GFXRenderedData.bPerspectiveEnabled) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x62);
      exit(-1);
    }

    nD2GFX_PerspectiveScaleX = nXScale;
    nD2GFX_PerspectiveScaleY = nYScale;
    RENDERER_CurrentRenderedFunctions->nfpSetPerspectiveScale(nXScale, nYScale);
    return;
}

uint32_t __stdcall IsInPerspectiveBounds(int32_t nXpos, int32_t nYpos) {
    if (!WebGpuPerspective()) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x74);
      exit(-1);
    }

    {
      int nDelta;
      if (!D2GFXRenderedData.bPerspectiveEnabled) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x75);
        exit(-1);
      }

      nDelta = nXpos - nD2GFX_PerspectiveScaleX;
      if (nDelta < 0) {
        nDelta = -nDelta;
      }
      if (nDelta > 0x320000) {
        return 0;
      }

      nDelta = nYpos - nD2GFX_PerspectiveScaleY;
      if (nDelta < 0) {
        nDelta = -nDelta;
      }

      return (uint32_t)(nDelta <= 0x320000);
    }
}

void __stdcall AdjustPerspectivePosition(int32_t nXpos, int32_t nYpos, int32_t nBais, int * pXAdjust, int * pYAdjust) {
    if (!WebGpuPerspective()) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x8b);
      exit(-1);
    } else {
      if (!D2GFXRenderedData.bPerspectiveEnabled) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x8c);
        exit(-1);
      }

      RENDERER_CurrentRenderedFunctions->nfpAdjustPerspectivePosition(nXpos, nYpos, nBais, pXAdjust, pYAdjust);
      return;
    }
}

void __stdcall PerspecitveScalePosition(int32_t nXpos, int32_t nYpos, int32_t nAngle, int * pXpos, int * pYpos, BOOL bOrder) {
    if (!WebGpuPerspective()) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x98);
      exit(-1);
    }
    if (!D2GFXRenderedData.bPerspectiveEnabled) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x99);
      exit(-1);
    }

    RENDERER_CurrentRenderedFunctions->nfpPerspectiveScalePosition(nXpos, nYpos, 0, pXpos, pYpos, bOrder);
    return;
}

void __stdcall SetDefaultPerspectiveFactor() {
    if (!WebGpuPerspective()) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xa8);
      exit(-1);
    }
    if (!D2GFXRenderedData.bPerspectiveEnabled) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xa9);
      exit(-1);
    }

    RENDERER_CurrentRenderedFunctions->nfpSetDefaultPerspectiveFactor();
    return;
}

void DrawString(int32_t nProbablyX, int32_t nProbablyY, char * szFormatString, ...) {
    va_list __va;
    va_start(__va, szFormatString);
    RENDERER_CurrentRenderedFunctions->nfpDrawString(nProbablyX, nProbablyY, szFormatString, __va);
}

void __stdcall DrawLight(DWORD * pLight, DWORD * pPlayerLight, int32_t nXpos, int32_t nYpos) {
    RENDERER_CurrentRenderedFunctions->nfpDrawLight(pLight, pPlayerLight, nXpos, nYpos);
}

void __stdcall DrawGroundTile(D2TileLibraryEntryStrc * pTile, D2GfxLightExStrc * pLight, int32_t nPosX, int32_t nPosY, int32_t nWorldXpos, int32_t nWorldYpos, BYTE nAlpha, int32_t nScreenPanels, void * pTileData) {
    RENDERER_CurrentRenderedFunctions->nfpDrawGroundTile(pTile, pLight, nPosX, nPosY, nWorldXpos, nWorldYpos, nAlpha, nScreenPanels, pTileData);
}

BOOL __stdcall DrawWallTile(D2TileLibraryEntryStrc * pTile, int32_t nPosX, int32_t nPosY, D2GfxLightStrc * pLight, int32_t nScreenPanels) {
    BOOL bResult = RENDERER_CurrentRenderedFunctions->nfpDrawWallTile(pTile, nPosX, nPosY, pLight, nScreenPanels);
    return bResult;
}

BOOL __stdcall DrawTransWallTile(D2TileLibraryEntryStrc * pTile, int32_t nPosX, int32_t nPosY, D2GfxLightStrc * pLight, int32_t nScreenPanels, BYTE nAlpha) {
    BOOL bResult = RENDERER_CurrentRenderedFunctions->nfpDrawTransWallTile(pTile, nPosX, nPosY, pLight, nScreenPanels, nAlpha);
    return bResult;
}

BOOL __stdcall DrawShadowTile(D2TileLibraryEntryStrc * pTile, int32_t nPosX, int32_t nPosY, int32_t nDrawMode, int32_t nScreenPanels) {
    BOOL bResult = RENDERER_CurrentRenderedFunctions->nfpDrawShadowTile(pTile, nPosX, nPosY, nDrawMode, nScreenPanels);
    return bResult;
}

void __fastcall DrawTileSimple(uint8_t * pbSrcBase, uint8_t * pbDstBase, uint8_t * pbPaletteRow) {
    uint8_t* pbDstRow = pbDstBase;
    for (int iRow = 0; iRow < (int)_countof(gaGroundTileRowOffsets); iRow++) {
      uint8_t* pbDstPixel = &pbDstRow[gaGroundTileRowOffsets[iRow]];
      uint8_t* pbSrcPixel = &pbSrcBase[gaGroundTileSrcPointers[iRow]];
      switch (gaGroundTileRowWidths[iRow]) {
        case 32:
          pbDstPixel[31] = pbPaletteRow[pbSrcPixel[31]];
          pbDstPixel[30] = pbPaletteRow[pbSrcPixel[30]];
          pbDstPixel[29] = pbPaletteRow[pbSrcPixel[29]];
          pbDstPixel[28] = pbPaletteRow[pbSrcPixel[28]];
        case 28:
          pbDstPixel[27] = pbPaletteRow[pbSrcPixel[27]];
          pbDstPixel[26] = pbPaletteRow[pbSrcPixel[26]];
          pbDstPixel[25] = pbPaletteRow[pbSrcPixel[25]];
          pbDstPixel[24] = pbPaletteRow[pbSrcPixel[24]];
        case 24:
          pbDstPixel[23] = pbPaletteRow[pbSrcPixel[23]];
          pbDstPixel[22] = pbPaletteRow[pbSrcPixel[22]];
          pbDstPixel[21] = pbPaletteRow[pbSrcPixel[21]];
          pbDstPixel[20] = pbPaletteRow[pbSrcPixel[20]];
        case 20:
          pbDstPixel[19] = pbPaletteRow[pbSrcPixel[19]];
          pbDstPixel[18] = pbPaletteRow[pbSrcPixel[18]];
          pbDstPixel[17] = pbPaletteRow[pbSrcPixel[17]];
          pbDstPixel[16] = pbPaletteRow[pbSrcPixel[16]];
        case 16:
          pbDstPixel[15] = pbPaletteRow[pbSrcPixel[15]];
          pbDstPixel[14] = pbPaletteRow[pbSrcPixel[14]];
          pbDstPixel[13] = pbPaletteRow[pbSrcPixel[13]];
          pbDstPixel[12] = pbPaletteRow[pbSrcPixel[12]];
        case 12:
          pbDstPixel[11] = pbPaletteRow[pbSrcPixel[11]];
          pbDstPixel[10] = pbPaletteRow[pbSrcPixel[10]];
          pbDstPixel[9] = pbPaletteRow[pbSrcPixel[9]];
          pbDstPixel[8] = pbPaletteRow[pbSrcPixel[8]];
        case 8:
          pbDstPixel[7] = pbPaletteRow[pbSrcPixel[7]];
          pbDstPixel[6] = pbPaletteRow[pbSrcPixel[6]];
          pbDstPixel[5] = pbPaletteRow[pbSrcPixel[5]];
          pbDstPixel[4] = pbPaletteRow[pbSrcPixel[4]];
        case 4:
          pbDstPixel[3] = pbPaletteRow[pbSrcPixel[3]];
          pbDstPixel[2] = pbPaletteRow[pbSrcPixel[2]];
          pbDstPixel[1] = pbPaletteRow[pbSrcPixel[1]];
          pbDstPixel[0] = pbPaletteRow[pbSrcPixel[0]];
      }

      pbDstRow += gRenderBufferPitch;
    }
}

void __fastcall DrawTileAdvanced(uint8_t * pbSrcBase, uint8_t * pbDstBase, int32_t nLightAccumX, int32_t nLightStepX, int32_t nLightAccumY, int32_t nLightStepY) {
    int nDstRowOffset;
    uint8_t* pbLightBufPixel;
    uint8_t* pbDstRow = pbDstBase;
    int iRowOffset = 0;
    do {
      uint8_t* pbSrcPixel;
      nDstRowOffset = gaGroundTileRowOffsets[iRowOffset];
      pbLightBufPixel = gpLineBufferTileArray[nLightAccumX >> 7][nLightAccumY >> 7] + nDstRowOffset;
      pbSrcPixel = pbSrcBase + gaGroundTileSrcPointers[iRowOffset];
      switch ((uint32_t)gaGroundTileRowWidths[iRowOffset]) {
        case 0x20:
          pbDstRow[nDstRowOffset + 0x1f] = gaPaletteColorLUT[pbLightBufPixel[0x1f]][pbSrcPixel[0x1f]];
        pbDstRow[nDstRowOffset + 0x1e] = gaPaletteColorLUT[pbLightBufPixel[0x1e]][pbSrcPixel[0x1e]];
        pbDstRow[nDstRowOffset + 0x1d] = gaPaletteColorLUT[pbLightBufPixel[0x1d]][pbSrcPixel[0x1d]];
        pbDstRow[nDstRowOffset + 0x1c] = gaPaletteColorLUT[pbLightBufPixel[0x1c]][pbSrcPixel[0x1c]];
        case 0x1c:
          pbDstRow[nDstRowOffset + 0x1b] = gaPaletteColorLUT[pbLightBufPixel[0x1b]][pbSrcPixel[0x1b]];
        pbDstRow[nDstRowOffset + 0x1a] = gaPaletteColorLUT[pbLightBufPixel[0x1a]][pbSrcPixel[0x1a]];
        pbDstRow[nDstRowOffset + 0x19] = gaPaletteColorLUT[pbLightBufPixel[0x19]][pbSrcPixel[0x19]];
        pbDstRow[nDstRowOffset + 0x18] = gaPaletteColorLUT[pbLightBufPixel[0x18]][pbSrcPixel[0x18]];
        case 0x18:
          pbDstRow[nDstRowOffset + 0x17] = gaPaletteColorLUT[pbLightBufPixel[0x17]][pbSrcPixel[0x17]];
        pbDstRow[nDstRowOffset + 0x16] = gaPaletteColorLUT[pbLightBufPixel[0x16]][pbSrcPixel[0x16]];
        pbDstRow[nDstRowOffset + 0x15] = gaPaletteColorLUT[pbLightBufPixel[0x15]][pbSrcPixel[0x15]];
        pbDstRow[nDstRowOffset + 0x14] = gaPaletteColorLUT[pbLightBufPixel[0x14]][pbSrcPixel[0x14]];
        case 0x14:
          pbDstRow[nDstRowOffset + 0x13] = gaPaletteColorLUT[pbLightBufPixel[0x13]][pbSrcPixel[0x13]];
        pbDstRow[nDstRowOffset + 0x12] = gaPaletteColorLUT[pbLightBufPixel[0x12]][pbSrcPixel[0x12]];
        pbDstRow[nDstRowOffset + 0x11] = gaPaletteColorLUT[pbLightBufPixel[0x11]][pbSrcPixel[0x11]];
        pbDstRow[nDstRowOffset + 0x10] = gaPaletteColorLUT[pbLightBufPixel[0x10]][pbSrcPixel[0x10]];
        case 0x10:
          pbDstRow[nDstRowOffset + 0xf] = gaPaletteColorLUT[pbLightBufPixel[0xf]][pbSrcPixel[0xf]];
        pbDstRow[nDstRowOffset + 0xe] = gaPaletteColorLUT[pbLightBufPixel[0xe]][pbSrcPixel[0xe]];
        pbDstRow[nDstRowOffset + 0xd] = gaPaletteColorLUT[pbLightBufPixel[0xd]][pbSrcPixel[0xd]];
        pbDstRow[nDstRowOffset + 0xc] = gaPaletteColorLUT[pbLightBufPixel[0xc]][pbSrcPixel[0xc]];
        case 0xc:
          pbDstRow[nDstRowOffset + 0xb] = gaPaletteColorLUT[pbLightBufPixel[0xb]][pbSrcPixel[0xb]];
        pbDstRow[nDstRowOffset + 10] = gaPaletteColorLUT[pbLightBufPixel[10]][pbSrcPixel[10]];
        pbDstRow[nDstRowOffset + 9] = gaPaletteColorLUT[pbLightBufPixel[9]][pbSrcPixel[9]];
        pbDstRow[nDstRowOffset + 8] = gaPaletteColorLUT[pbLightBufPixel[8]][pbSrcPixel[8]];
        case 8:
          pbDstRow[nDstRowOffset + 7] = gaPaletteColorLUT[pbLightBufPixel[7]][pbSrcPixel[7]];
        pbDstRow[nDstRowOffset + 6] = gaPaletteColorLUT[pbLightBufPixel[6]][pbSrcPixel[6]];
        pbDstRow[nDstRowOffset + 5] = gaPaletteColorLUT[pbLightBufPixel[5]][pbSrcPixel[5]];
        pbDstRow[nDstRowOffset + 4] = gaPaletteColorLUT[pbLightBufPixel[4]][pbSrcPixel[4]];
        case 4:
          pbDstRow[nDstRowOffset + 3] = gaPaletteColorLUT[pbLightBufPixel[3]][pbSrcPixel[3]];
        pbDstRow[nDstRowOffset + 2] = gaPaletteColorLUT[pbLightBufPixel[2]][pbSrcPixel[2]];
        pbDstRow[nDstRowOffset + 1] = gaPaletteColorLUT[pbLightBufPixel[1]][pbSrcPixel[1]];
        pbDstRow[nDstRowOffset] = gaPaletteColorLUT[*pbLightBufPixel][*pbSrcPixel];
      }

      pbDstRow += gRenderBufferPitch;
      nLightAccumX += nLightStepX;
      nLightAccumY += nLightStepY;
      iRowOffset++;
    } while (iRowOffset < 15);
}

void __fastcall DrawWallTileBasic(uint8_t * pbTileData, uint8_t * pbDstRow, uint8_t * pbPaletteRow, int32_t nRowsLeft) {
    uint8_t* pbDst = pbDstRow;
    while (nRowsLeft) {
      uint32_t nSkip = *pbTileData++;
      uint32_t nRunLength = *pbTileData++;
      if (!nSkip && !nRunLength) {
        nRowsLeft--;
        pbDstRow += gRenderBufferPitch;
        pbDst = pbDstRow;
        continue;
      }

      pbDst += nSkip;
      switch (nRunLength) {
        case 0x20:
          pbDst[0x1f] = pbPaletteRow[pbTileData[0x1f]];
        case 0x1f:
          pbDst[0x1e] = pbPaletteRow[pbTileData[0x1e]];
        case 0x1e:
          pbDst[0x1d] = pbPaletteRow[pbTileData[0x1d]];
        case 0x1d:
          pbDst[0x1c] = pbPaletteRow[pbTileData[0x1c]];
        case 0x1c:
          pbDst[0x1b] = pbPaletteRow[pbTileData[0x1b]];
        case 0x1b:
          pbDst[0x1a] = pbPaletteRow[pbTileData[0x1a]];
        case 0x1a:
          pbDst[0x19] = pbPaletteRow[pbTileData[0x19]];
        case 0x19:
          pbDst[0x18] = pbPaletteRow[pbTileData[0x18]];
        case 0x18:
          pbDst[0x17] = pbPaletteRow[pbTileData[0x17]];
        case 0x17:
          pbDst[0x16] = pbPaletteRow[pbTileData[0x16]];
        case 0x16:
          pbDst[0x15] = pbPaletteRow[pbTileData[0x15]];
        case 0x15:
          pbDst[0x14] = pbPaletteRow[pbTileData[0x14]];
        case 0x14:
          pbDst[0x13] = pbPaletteRow[pbTileData[0x13]];
        case 0x13:
          pbDst[0x12] = pbPaletteRow[pbTileData[0x12]];
        case 0x12:
          pbDst[0x11] = pbPaletteRow[pbTileData[0x11]];
        case 0x11:
          pbDst[0x10] = pbPaletteRow[pbTileData[0x10]];
        case 0x10:
          pbDst[0xf] = pbPaletteRow[pbTileData[0xf]];
        case 0xf:
          pbDst[0xe] = pbPaletteRow[pbTileData[0xe]];
        case 0xe:
          pbDst[0xd] = pbPaletteRow[pbTileData[0xd]];
        case 0xd:
          pbDst[0xc] = pbPaletteRow[pbTileData[0xc]];
        case 0xc:
          pbDst[0xb] = pbPaletteRow[pbTileData[0xb]];
        case 0xb:
          pbDst[0xa] = pbPaletteRow[pbTileData[0xa]];
        case 0xa:
          pbDst[0x9] = pbPaletteRow[pbTileData[0x9]];
        case 0x9:
          pbDst[0x8] = pbPaletteRow[pbTileData[0x8]];
        case 0x8:
          pbDst[0x7] = pbPaletteRow[pbTileData[0x7]];
        case 0x7:
          pbDst[0x6] = pbPaletteRow[pbTileData[0x6]];
        case 0x6:
          pbDst[0x5] = pbPaletteRow[pbTileData[0x5]];
        case 0x5:
          pbDst[0x4] = pbPaletteRow[pbTileData[0x4]];
        case 0x4:
          pbDst[0x3] = pbPaletteRow[pbTileData[0x3]];
        case 0x3:
          pbDst[0x2] = pbPaletteRow[pbTileData[0x2]];
        case 0x2:
          pbDst[0x1] = pbPaletteRow[pbTileData[0x1]];
        case 0x1:
          pbDst[0x0] = pbPaletteRow[pbTileData[0x0]];
      }
      pbDst += nRunLength;
      pbTileData += nRunLength;
    }
}

void __fastcall DrawWallTileWithPerspective(uint8_t * pbTileData, uint8_t * pbDstRow, int32_t nLightAccumX, int32_t nLightStepX, int32_t nLightAccumY, int32_t nLightStepY, int32_t nRowsLeft, int32_t byShift) {
    uint32_t nRunLength;
    uint32_t nSkipCount;
    uint8_t* pbDstWritePtr = pbDstRow;
    uint8_t (*pbLineBufRowPtr)[32] = gpLineBufferTileArray[nLightAccumX >> D2_SHIFT_COUNT(byShift)] + (nLightAccumY >> D2_SHIFT_COUNT(byShift));
    while (nRowsLeft) {
      nSkipCount = *pbTileData++;
      nRunLength = *pbTileData++;
      if (!nSkipCount && !nRunLength) {
        nLightAccumX += nLightStepX;
        nLightAccumY += nLightStepY;
        pbDstRow += gRenderBufferPitch;
        nRowsLeft--;
        pbDstWritePtr = pbDstRow;
        pbLineBufRowPtr = gpLineBufferTileArray[nLightAccumX >> D2_SHIFT_COUNT(byShift)] + (nLightAccumY >> D2_SHIFT_COUNT(byShift));
      } else {
        pbDstWritePtr += nSkipCount;
        uint8_t* pbLineBufSrcPixel = *pbLineBufRowPtr + nSkipCount;
        switch (nRunLength) {
        case 0x20:
          pbDstWritePtr[0x1f] = gaPaletteColorLUT[pbLineBufSrcPixel[0x1f]][pbTileData[0x1f]];
        case 0x1f:
          pbDstWritePtr[0x1e] = gaPaletteColorLUT[pbLineBufSrcPixel[0x1e]][pbTileData[0x1e]];
        case 0x1e:
          pbDstWritePtr[0x1d] = gaPaletteColorLUT[pbLineBufSrcPixel[0x1d]][pbTileData[0x1d]];
        case 0x1d:
          pbDstWritePtr[0x1c] = gaPaletteColorLUT[pbLineBufSrcPixel[0x1c]][pbTileData[0x1c]];
        case 0x1c:
          pbDstWritePtr[0x1b] = gaPaletteColorLUT[pbLineBufSrcPixel[0x1b]][pbTileData[0x1b]];
        case 0x1b:
          pbDstWritePtr[0x1a] = gaPaletteColorLUT[pbLineBufSrcPixel[0x1a]][pbTileData[0x1a]];
        case 0x1a:
          pbDstWritePtr[0x19] = gaPaletteColorLUT[pbLineBufSrcPixel[0x19]][pbTileData[0x19]];
        case 0x19:
          pbDstWritePtr[0x18] = gaPaletteColorLUT[pbLineBufSrcPixel[0x18]][pbTileData[0x18]];
        case 0x18:
          pbDstWritePtr[0x17] = gaPaletteColorLUT[pbLineBufSrcPixel[0x17]][pbTileData[0x17]];
        case 0x17:
          pbDstWritePtr[0x16] = gaPaletteColorLUT[pbLineBufSrcPixel[0x16]][pbTileData[0x16]];
        case 0x16:
          pbDstWritePtr[0x15] = gaPaletteColorLUT[pbLineBufSrcPixel[0x15]][pbTileData[0x15]];
        case 0x15:
          pbDstWritePtr[0x14] = gaPaletteColorLUT[pbLineBufSrcPixel[0x14]][pbTileData[0x14]];
        case 0x14:
          pbDstWritePtr[0x13] = gaPaletteColorLUT[pbLineBufSrcPixel[0x13]][pbTileData[0x13]];
        case 0x13:
          pbDstWritePtr[0x12] = gaPaletteColorLUT[pbLineBufSrcPixel[0x12]][pbTileData[0x12]];
        case 0x12:
          pbDstWritePtr[0x11] = gaPaletteColorLUT[pbLineBufSrcPixel[0x11]][pbTileData[0x11]];
        case 0x11:
          pbDstWritePtr[0x10] = gaPaletteColorLUT[pbLineBufSrcPixel[0x10]][pbTileData[0x10]];
        case 0x10:
          pbDstWritePtr[0xf] = gaPaletteColorLUT[pbLineBufSrcPixel[0xf]][pbTileData[0xf]];
        case 0xf:
          pbDstWritePtr[0xe] = gaPaletteColorLUT[pbLineBufSrcPixel[0xe]][pbTileData[0xe]];
        case 0xe:
          pbDstWritePtr[0xd] = gaPaletteColorLUT[pbLineBufSrcPixel[0xd]][pbTileData[0xd]];
        case 0xd:
          pbDstWritePtr[0xc] = gaPaletteColorLUT[pbLineBufSrcPixel[0xc]][pbTileData[0xc]];
        case 0xc:
          pbDstWritePtr[0xb] = gaPaletteColorLUT[pbLineBufSrcPixel[0xb]][pbTileData[0xb]];
        case 0xb:
          pbDstWritePtr[0xa] = gaPaletteColorLUT[pbLineBufSrcPixel[0xa]][pbTileData[0xa]];
        case 0xa:
          pbDstWritePtr[0x9] = gaPaletteColorLUT[pbLineBufSrcPixel[0x9]][pbTileData[0x9]];
        case 0x9:
          pbDstWritePtr[0x8] = gaPaletteColorLUT[pbLineBufSrcPixel[0x8]][pbTileData[0x8]];
        case 0x8:
          pbDstWritePtr[0x7] = gaPaletteColorLUT[pbLineBufSrcPixel[0x7]][pbTileData[0x7]];
        case 0x7:
          pbDstWritePtr[0x6] = gaPaletteColorLUT[pbLineBufSrcPixel[0x6]][pbTileData[0x6]];
        case 0x6:
          pbDstWritePtr[0x5] = gaPaletteColorLUT[pbLineBufSrcPixel[0x5]][pbTileData[0x5]];
        case 0x5:
          pbDstWritePtr[0x4] = gaPaletteColorLUT[pbLineBufSrcPixel[0x4]][pbTileData[0x4]];
        case 0x4:
          pbDstWritePtr[0x3] = gaPaletteColorLUT[pbLineBufSrcPixel[0x3]][pbTileData[0x3]];
        case 0x3:
          pbDstWritePtr[0x2] = gaPaletteColorLUT[pbLineBufSrcPixel[0x2]][pbTileData[0x2]];
        case 0x2:
          pbDstWritePtr[0x1] = gaPaletteColorLUT[pbLineBufSrcPixel[0x1]][pbTileData[0x1]];
        case 1:
          *pbDstWritePtr = gaPaletteColorLUT[*pbLineBufSrcPixel][*pbTileData];
        }
        pbDstWritePtr += nRunLength;
        pbTileData += nRunLength;
        pbLineBufRowPtr = (uint8_t (*)[32])(pbLineBufSrcPixel + nRunLength);
      }
    }
}

void __fastcall DrawGroundTileBasic(int32_t nClipOriginX, int32_t nScreenYStart, uint8_t * pbTileData, uint8_t * pbDstRow, uint8_t * pbPaletteRow, int32_t nRowCount) {
    uint8_t* pbDstPixel = pbDstRow;
    int iRow = 0;
    if (nRowCount <= 0) {
      return;
    }

    int nScreenY = nScreenYStart;
    do {
      int nGapPixels = *pbTileData++;
      int nPixelCount = *pbTileData++;
      if (!nGapPixels && !nPixelCount) {
        iRow++;
        nScreenY++;
        pbDstRow += gRenderBufferPitch;
        pbDstPixel = pbDstRow;
      } else {
        if (nScreenY >= gnMinTileScreenY) {
          return;
        }

        pbDstPixel += nGapPixels;
        if (nScreenY >= gnMinTileScreenY_b) {
          uint8_t* pbNextSrc = pbTileData + nPixelCount;
          uint8_t* pbNextDst = pbDstPixel + nPixelCount;
          int nScreenX = pbDstPixel - pbDstRow + nClipOriginX;
          int nClipLeft = gnTileClipLeft - nScreenX;
          nClipLeft = nClipLeft > 0 ? nClipLeft : 0;
          int nClipRight = gnTileClipRight - nScreenX;
          nClipRight = nClipRight > 0 ? nClipRight : 0;
          nClipRight = nClipRight < nPixelCount ? nClipRight : nPixelCount;
          int nLength = nClipRight - nClipLeft;
          if (nLength > 0) {
            pbDstPixel += nClipLeft;
            pbTileData += nClipLeft;
            switch (nLength) {
              case 32:
                pbDstPixel[31] = pbPaletteRow[pbTileData[31]];
              case 31:
                pbDstPixel[30] = pbPaletteRow[pbTileData[30]];
              case 30:
                pbDstPixel[29] = pbPaletteRow[pbTileData[29]];
              case 29:
                pbDstPixel[28] = pbPaletteRow[pbTileData[28]];
              case 28:
                pbDstPixel[27] = pbPaletteRow[pbTileData[27]];
              case 27:
                pbDstPixel[26] = pbPaletteRow[pbTileData[26]];
              case 26:
                pbDstPixel[25] = pbPaletteRow[pbTileData[25]];
              case 25:
                pbDstPixel[24] = pbPaletteRow[pbTileData[24]];
              case 24:
                pbDstPixel[23] = pbPaletteRow[pbTileData[23]];
              case 23:
                pbDstPixel[22] = pbPaletteRow[pbTileData[22]];
              case 22:
                pbDstPixel[21] = pbPaletteRow[pbTileData[21]];
              case 21:
                pbDstPixel[20] = pbPaletteRow[pbTileData[20]];
              case 20:
                pbDstPixel[19] = pbPaletteRow[pbTileData[19]];
              case 19:
                pbDstPixel[18] = pbPaletteRow[pbTileData[18]];
              case 18:
                pbDstPixel[17] = pbPaletteRow[pbTileData[17]];
              case 17:
                pbDstPixel[16] = pbPaletteRow[pbTileData[16]];
              case 16:
                pbDstPixel[15] = pbPaletteRow[pbTileData[15]];
              case 15:
                pbDstPixel[14] = pbPaletteRow[pbTileData[14]];
              case 14:
                pbDstPixel[13] = pbPaletteRow[pbTileData[13]];
              case 13:
                pbDstPixel[12] = pbPaletteRow[pbTileData[12]];
              case 12:
                pbDstPixel[11] = pbPaletteRow[pbTileData[11]];
              case 11:
                pbDstPixel[10] = pbPaletteRow[pbTileData[10]];
              case 10:
                pbDstPixel[9] = pbPaletteRow[pbTileData[9]];
              case 9:
                pbDstPixel[8] = pbPaletteRow[pbTileData[8]];
              case 8:
                pbDstPixel[7] = pbPaletteRow[pbTileData[7]];
              case 7:
                pbDstPixel[6] = pbPaletteRow[pbTileData[6]];
              case 6:
                pbDstPixel[5] = pbPaletteRow[pbTileData[5]];
              case 5:
                pbDstPixel[4] = pbPaletteRow[pbTileData[4]];
              case 4:
                pbDstPixel[3] = pbPaletteRow[pbTileData[3]];
              case 3:
                pbDstPixel[2] = pbPaletteRow[pbTileData[2]];
              case 2:
                pbDstPixel[1] = pbPaletteRow[pbTileData[1]];
              case 1:
                pbDstPixel[0] = pbPaletteRow[pbTileData[0]];
            }
          }

          pbTileData = pbNextSrc;
          pbDstPixel = pbNextDst;
        } else {
          pbDstPixel += nPixelCount;
          pbTileData += nPixelCount;
        }
      }
    } while (iRow < nRowCount);
}

void __fastcall DrawGroundTileWithPerspective(int32_t nClipOriginX, int32_t nScreenYStart, uint8_t * pbTileData, uint8_t * nDstRowBase, int32_t nLightAccumX, int32_t nLightStepX, int32_t nLightAccumY, int32_t nLightStepY, int32_t nRowCount, int32_t byShift) {
    uint8_t* pbDstPixel = nDstRowBase;
    uint8_t* pbLight = gpLineBufferTileArray[nLightAccumX >> D2_SHIFT_COUNT(byShift)][nLightAccumY >> D2_SHIFT_COUNT(byShift)];
    int iRow = 0;
    if (nRowCount <= 0) {
      return;
    }

    int nScreenY = nScreenYStart;
    do {
      int nGapPixels = *pbTileData++;
      int nPixelCount = *pbTileData++;
      if (!nGapPixels && !nPixelCount) {
        iRow++;
        nScreenY++;
        nDstRowBase += gRenderBufferPitch;
        pbDstPixel = nDstRowBase;
        nLightAccumX += nLightStepX;
        nLightAccumY += nLightStepY;
        pbLight = gpLineBufferTileArray[nLightAccumX >> D2_SHIFT_COUNT(byShift)][nLightAccumY >> D2_SHIFT_COUNT(byShift)];
      } else {
        if (nScreenY >= gnMinTileScreenY) {
          return;
        }

        pbDstPixel += nGapPixels;
        pbLight += nGapPixels;
        if (nScreenY >= gnMinTileScreenY_b) {
          uint8_t* pbNextSrc = pbTileData + nPixelCount;
          uint8_t* pbNextDst = pbDstPixel + nPixelCount;
          int nScreenX = pbDstPixel - nDstRowBase + nClipOriginX;
          int nClipLeft = gnTileClipLeft - nScreenX;
          nClipLeft = nClipLeft > 0 ? nClipLeft : 0;
          int nClipRight = gnTileClipRight - nScreenX;
          nClipRight = nClipRight > 0 ? nClipRight : 0;
          if (nClipRight >= nPixelCount) {
            nClipRight = nPixelCount;
          }

          int nLength = nClipRight - nClipLeft;
          if (nLength > 0) {
            pbDstPixel += nClipLeft;
            pbTileData += nClipLeft;
            switch (nLength) {
              case 32:
                pbDstPixel[31] = gaPaletteColorLUT[pbLight[31]][pbTileData[31]];
              case 31:
                pbDstPixel[30] = gaPaletteColorLUT[pbLight[30]][pbTileData[30]];
              case 30:
                pbDstPixel[29] = gaPaletteColorLUT[pbLight[29]][pbTileData[29]];
              case 29:
                pbDstPixel[28] = gaPaletteColorLUT[pbLight[28]][pbTileData[28]];
              case 28:
                pbDstPixel[27] = gaPaletteColorLUT[pbLight[27]][pbTileData[27]];
              case 27:
                pbDstPixel[26] = gaPaletteColorLUT[pbLight[26]][pbTileData[26]];
              case 26:
                pbDstPixel[25] = gaPaletteColorLUT[pbLight[25]][pbTileData[25]];
              case 25:
                pbDstPixel[24] = gaPaletteColorLUT[pbLight[24]][pbTileData[24]];
              case 24:
                pbDstPixel[23] = gaPaletteColorLUT[pbLight[23]][pbTileData[23]];
              case 23:
                pbDstPixel[22] = gaPaletteColorLUT[pbLight[22]][pbTileData[22]];
              case 22:
                pbDstPixel[21] = gaPaletteColorLUT[pbLight[21]][pbTileData[21]];
              case 21:
                pbDstPixel[20] = gaPaletteColorLUT[pbLight[20]][pbTileData[20]];
              case 20:
                pbDstPixel[19] = gaPaletteColorLUT[pbLight[19]][pbTileData[19]];
              case 19:
                pbDstPixel[18] = gaPaletteColorLUT[pbLight[18]][pbTileData[18]];
              case 18:
                pbDstPixel[17] = gaPaletteColorLUT[pbLight[17]][pbTileData[17]];
              case 17:
                pbDstPixel[16] = gaPaletteColorLUT[pbLight[16]][pbTileData[16]];
              case 16:
                pbDstPixel[15] = gaPaletteColorLUT[pbLight[15]][pbTileData[15]];
              case 15:
                pbDstPixel[14] = gaPaletteColorLUT[pbLight[14]][pbTileData[14]];
              case 14:
                pbDstPixel[13] = gaPaletteColorLUT[pbLight[13]][pbTileData[13]];
              case 13:
                pbDstPixel[12] = gaPaletteColorLUT[pbLight[12]][pbTileData[12]];
              case 12:
                pbDstPixel[11] = gaPaletteColorLUT[pbLight[11]][pbTileData[11]];
              case 11:
                pbDstPixel[10] = gaPaletteColorLUT[pbLight[10]][pbTileData[10]];
              case 10:
                pbDstPixel[9] = gaPaletteColorLUT[pbLight[9]][pbTileData[9]];
              case 9:
                pbDstPixel[8] = gaPaletteColorLUT[pbLight[8]][pbTileData[8]];
              case 8:
                pbDstPixel[7] = gaPaletteColorLUT[pbLight[7]][pbTileData[7]];
              case 7:
                pbDstPixel[6] = gaPaletteColorLUT[pbLight[6]][pbTileData[6]];
              case 6:
                pbDstPixel[5] = gaPaletteColorLUT[pbLight[5]][pbTileData[5]];
              case 5:
                pbDstPixel[4] = gaPaletteColorLUT[pbLight[4]][pbTileData[4]];
              case 4:
                pbDstPixel[3] = gaPaletteColorLUT[pbLight[3]][pbTileData[3]];
              case 3:
                pbDstPixel[2] = gaPaletteColorLUT[pbLight[2]][pbTileData[2]];
              case 2:
                pbDstPixel[1] = gaPaletteColorLUT[pbLight[1]][pbTileData[1]];
              case 1:
                pbDstPixel[0] = gaPaletteColorLUT[pbLight[0]][pbTileData[0]];
            }
          }

          pbTileData = pbNextSrc;
          pbDstPixel = pbNextDst;
          pbLight += nPixelCount;
        } else {
          pbDstPixel += nPixelCount;
          pbLight += nPixelCount;
          pbTileData += nPixelCount;
        }
      }
    } while (iRow < nRowCount);
}

void __stdcall InitLineBuffer() {
    for (int i = 0; i < (int)_countof(gpLineBufferTileArray); i++) {
      for (int j = 0; j < (int)_countof(gpLineBufferTileArray[0]); j++) {
        int nValue = i << 0x18;
        int nStep = ((j - i) << 0x18) >> 5;
        for (int k = 0; k < (int)_countof(gpLineBufferTileArray[0][0]); k++) {
          nValue = nValue <= 0 ? 0 : nValue;
          if (nValue >= 0x1f000000) {
            nValue = 0x1f000000;
          }

          gpLineBufferTileArray[i][j][k] = (uint8_t)(nValue >> 0x18);
          nValue += nStep;
        }

        if (nValue >> 0x18 != j) {
          Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x285);
          exit(-1);
        }
      }
    }
}

void __fastcall FillYBufferFast(int32_t nScreenWidth, int32_t nScreenHeight) {
    int nLeft = 0;
    int nRight = nScreenWidth;
    const int nBottom = nScreenHeight - 0x2f;
    if (gnGfxOverlayMode == 1) {
      nRight -= nScreenWidth / 2;
    } else if (gnGfxOverlayMode == 2) {
      nLeft = nScreenWidth / 2;
    }

    gnTileClipBottom = nBottom;
    gnTileViewportXOffset = nLeft;
    gnTileInnerClipXMax_b = nLeft;
    gnTileClipLeft = nLeft;
    gnTileClipZMin = -0x10;
    gnTileClipXMin = nLeft - 0x20;
    gnTileClipZMax = nBottom - 0x10;
    gnTileInnerXMax = nRight;
    gnTileInnerClipZMin = 0;
    gnTileInnerClipXMax = nRight - 0x20;
    gnMinTileDrawY = -0x20;
    gnTileInnerClipYMin = nRight;
    gnTileClipYMin = nBottom;
    gnTileInnerClipYMinRow = 0;
    gnTileInnerClipXMin = nLeft - 0x20;
    gnTileInnerClipYMax = nBottom - 0x20;
    gnTileClipXMax = nRight - 0x20;
    gnMinTileScreenY_b = 0;
    gnTileClipRight = nRight;
    gnMinTileScreenY = nBottom;
}

} // namespace D2gfx::D2GFX

namespace D2gfx {

void __stdcall ClearYBuffer() {
    uint32_t nRowOffset = gRenderBufferPitch * -0x20;
    uint32_t* pRow = (uint32_t*)gaYBufferRowOffsets;
    do {
      int32_t nPitch = gRenderBufferPitch;
      *pRow = nRowOffset;
      pRow++;
      nRowOffset += nPitch;
    } while ((intptr_t)pRow < (intptr_t)((char*)&gaYBufferRowOffsets + sizeof(gaYBufferRowOffsets)));
}

void __fastcall DrawVisTile(uint8_t * pbTileData, int32_t nScreenX, int32_t nScreenY) {
    if (nScreenY < gnMinTileDrawY || nScreenY >= gnTileClipYMin || nScreenX < gnTileInnerClipXMin || nScreenX >= gnTileInnerClipYMin) {
      return;
    }

    if (!pRenderSurfaceBuffer) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x2f4);
      exit(-1);
    }

    uint8_t* pbDstRow = gaYBufferRowOffsets[nScreenY + 0x20] + pRenderSurfaceBuffer + nScreenX;
    uint8_t* pbDstPixel = pbDstRow;
    if (nScreenY >= gnTileInnerClipYMinRow && nScreenY < gnTileInnerClipYMax && nScreenX >= gnTileInnerClipXMax_b && nScreenX < gnTileClipXMax) {
      int nRowsLeft = 0x20;
      while (nRowsLeft) {
        int nGapPixels = *pbTileData++;
        int nPixelCount = *pbTileData++;
        if (!nGapPixels && !nPixelCount) {
          nRowsLeft--;
          pbDstRow += gRenderBufferPitch;
          pbDstPixel = pbDstRow;
        } else {
          pbDstPixel += nGapPixels;
          memcpy(pbDstPixel, pbTileData, nPixelCount);
          pbDstPixel += nPixelCount;
          pbTileData += nPixelCount;
        }
      }
    } else {
      int iRow = 0;
      int nRowY = nScreenY;
      while (iRow < 0x20) {
        int nGapPixels = *pbTileData++;
        int nPixelCount = *pbTileData++;
        if (!nGapPixels && !nPixelCount) {
          iRow++;
          nRowY++;
          pbDstRow += gRenderBufferPitch;
          pbDstPixel = pbDstRow;
        } else {
          if (nRowY >= gnMinTileScreenY) {
            return;
          }

          pbDstPixel += nGapPixels;
          if (nRowY >= gnMinTileScreenY_b) {
            int nPosX = pbDstPixel - pbDstRow + nScreenX;
            int nClipLeft = gnTileClipLeft - nPosX;
            nClipLeft = nClipLeft > 0 ? nClipLeft : 0;
            int nClipRight = gnTileClipRight - nPosX;
            nClipRight = nClipRight > 0 ? nClipRight : 0;
            if (nClipRight >= nPixelCount) {
              nClipRight = nPixelCount;
            }

            int nLength = nClipRight - nClipLeft;
            if (nLength > 0) {
              memcpy(pbDstPixel + nClipLeft, pbTileData + nClipLeft, nLength);
            }

            pbTileData += nPixelCount;
            pbDstPixel += nPixelCount;
          } else {
            pbDstPixel += nPixelCount;
            pbTileData += nPixelCount;
          }
        }
      }
    }
}

void __fastcall DrawDrawWallTileWithLighting(uint8_t * nTileDataPtr, int32_t nScreenX, int32_t nScreenY, uint8_t nLightLevel) {
    if (!(nScreenY >= gnMinTileDrawY && nScreenY < gnTileClipYMin && nScreenX >= gnTileInnerClipXMin && nScreenX < gnTileInnerClipYMin)) {
      return;
    }

    uint8_t* pPaletteLUT = D2GFX::gaPaletteColorLUT[nLightLevel >> 3];
    uint8_t* pDst = pRenderSurfaceBuffer + (nScreenX + gaYBufferRowOffsets[nScreenY + 0x20]);
    if (!pRenderSurfaceBuffer) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x373);
      exit(-1);
    }
    if (nScreenY >= gnTileInnerClipYMinRow && nScreenY < gnTileInnerClipYMax && nScreenX >= gnTileInnerClipXMax_b && nScreenX < gnTileClipXMax) {
      D2GFX::DrawWallTileBasic(nTileDataPtr, pDst, pPaletteLUT, 0x20);
      return;
    }

    D2GFX::DrawGroundTileBasic(nScreenX, nScreenY, nTileDataPtr, pDst, pPaletteLUT, 0x20);
}

// Stack-slot reuse: with perspective on, the low byte of the pCoords slot caches the first byte read through pCoords (tested against 0xf8).
void __fastcall DrawWallTile(uint8_t * pTileData, int32_t nScreenX, int32_t nScreenY, int32_t * pnLightCorners) {
    if (gbPerspectiveRenderEnabled) {
      uint8_t nLight = (uint8_t)pnLightCorners[0];
      if ((nLight & 0xf8) == 0xf8) {
        DrawVisTile(pTileData, nScreenX, nScreenY);
        return;
      }

      DrawDrawWallTileWithLighting(pTileData, nScreenX, nScreenY, nLight);
      return;
    }

    int nLightX = pnLightCorners[0] << 5;
    int nLightStepX = pnLightCorners[3] - pnLightCorners[0];
    int nLightY = pnLightCorners[1] << 5;
    int nLightStepY = pnLightCorners[2] - pnLightCorners[1];
    int nLightDelta = pnLightCorners[1] - pnLightCorners[0];
    int nAbsDelta = nLightDelta < 0 ? -nLightDelta : nLightDelta;
    int nAbsStepX = nLightStepX < 0 ? -nLightStepX : nLightStepX;
    int nAbsStepY = nLightStepY < 0 ? -nLightStepY : nLightStepY;
    if (!D2GFXRenderedData.bLowQuality && nAbsStepY + nAbsStepX + nAbsDelta >= 10) {
      if (nScreenY < gnMinTileDrawY || nScreenY >= gnTileClipYMin || nScreenX < gnTileInnerClipXMin || nScreenX >= gnTileInnerClipYMin) {
        return;
      }

      if (!pRenderSurfaceBuffer) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x3be);
        exit(-1);
      }

      uint8_t* pbDstRow = gaYBufferRowOffsets[nScreenY + 0x20] + pRenderSurfaceBuffer + nScreenX;
      if (nScreenY >= gnTileInnerClipYMinRow && nScreenY < gnTileInnerClipYMax && nScreenX >= gnTileInnerClipXMax_b && nScreenX < gnTileClipXMax) {
        D2GFX::DrawWallTileWithPerspective(pTileData, pbDstRow, nLightX, nLightStepX, nLightY, nLightStepY, 0x20, 8);
      } else {
        D2GFX::DrawGroundTileWithPerspective(nScreenX, nScreenY, pTileData, pbDstRow, nLightX, nLightStepX, nLightY, nLightStepY, 0x20, 8);
      }

      return;
    }

    if ((nLightX >> 8) == 0x1f) {
      DrawVisTile(pTileData, nScreenX, nScreenY);
      return;
    }

    DrawDrawWallTileWithLighting(pTileData, nScreenX, nScreenY, (uint8_t)pnLightCorners[0]);
}

void __fastcall DrawBlendedVisTile(uint8_t * pTileData, int32_t nScreenX, int32_t nScreenY, uint8_t nAlpha) {
    uint8_t* nBlendTableBase;
    if (nAlpha >= 0xc0) {
      nBlendTableBase = gpPaletteBlendLookupTable[0];
    } else if (nAlpha >= 0x80) {
      nBlendTableBase = gpPaletteBlendLookupTable[1];
    } else if (nAlpha >= 0x40) {
      nBlendTableBase = gpPaletteBlendLookupTable[2];
    } else {
      return;
    }

    if (nScreenY < gnMinTileDrawY || nScreenY >= gnTileClipYMin || nScreenX < gnTileInnerClipXMin || nScreenX >= gnTileInnerClipYMin) {
      return;
    }
    if (!pRenderSurfaceBuffer) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x3f8);
      exit(-1);
    }

    uint8_t* pRowDst = gaYBufferRowOffsets[nScreenY + 0x20] + pRenderSurfaceBuffer + nScreenX;
    uint8_t* pDst = pRowDst;
    if (nScreenY >= gnTileInnerClipYMinRow && nScreenY < gnTileInnerClipYMax && nScreenX >= gnTileInnerClipXMax_b && nScreenX < gnTileClipXMax) {
      int nRowsLeft = 0x20;
      while (nRowsLeft) {
        int nSkip = *pTileData++;
        int nRunLen = *pTileData++;
        if (!nSkip && !nRunLen) {
          --nRowsLeft;
          pRowDst += gRenderBufferPitch;
          pDst = pRowDst;
        } else {
          uint8_t* pRunEnd = pTileData + nRunLen;
          pDst += nSkip;
          while (pTileData < pRunEnd) {
            *pDst = nBlendTableBase[(*pDst << 8) + *pTileData++];
            ++pDst;
          }
        }
      }
    } else {
      int nRow = 0;
      int nRowY = nScreenY;
      while (nRow < 0x20) {
        int nSkip = *pTileData++;
        int nRunLen = *pTileData++;
        if (!nSkip && !nRunLen) {
          ++nRow;
          ++nRowY;
          pRowDst += gRenderBufferPitch;
          pDst = pRowDst;
        } else {
          if (nRowY >= gnMinTileScreenY) {
            return;
          }

          pDst += nSkip;
          if (nRowY >= gnMinTileScreenY_b) {
            uint8_t* pNextSrc = pTileData + nRunLen;
            int nColumn = pDst - pRowDst + nScreenX;
            uint8_t* pNextDst = pDst + nRunLen;
            nColumn = -nColumn;
            int nClipLeft = gnTileClipLeft + nColumn;
            nClipLeft = nClipLeft > 0 ? nClipLeft : 0;
            int nClipRight = gnTileClipRight + nColumn;
            nClipRight = nClipRight > 0 ? nClipRight : 0;
            if (nClipRight >= nRunLen) {
              nClipRight = nRunLen;
            }

            const int nVisible = nClipRight - nClipLeft;
            if (nVisible > 0) {
              pTileData += nClipLeft;
              uint8_t* pVisibleEnd = pTileData + nVisible;
              pDst += nClipLeft;
              while (pTileData < pVisibleEnd) {
                *pDst = nBlendTableBase[(*pDst << 8) + *pTileData];
                ++pTileData;
                ++pDst;
              }
            }

            pTileData = pNextSrc;
            pDst = pNextDst;
          } else {
            pDst += nRunLen;
            pTileData += nRunLen;
          }
        }
      }
    }
}

void __fastcall DrawRoofTile(uint8_t * pTileData, int32_t nScreenX, int32_t nScreenY, int * pCoords, uint8_t nAlpha) {
    uint8_t* pbBlendTable;
    if (nAlpha >= 0xc0) {
      pbBlendTable = gpPaletteBlendLookupTable[0];
    } else if (nAlpha >= 0x80) {
      pbBlendTable = gpPaletteBlendLookupTable[1];
    } else if (nAlpha >= 0x40) {
      pbBlendTable = gpPaletteBlendLookupTable[2];
    } else {
      return;
    }

    int nLightX = pCoords[0] << 5;
    int nLightStepX = pCoords[3] - pCoords[0];
    int nLightY = pCoords[1] << 5;
    int nLightStepY = pCoords[2] - pCoords[1];
    if (nScreenY < gnMinTileDrawY || nScreenY >= gnTileClipYMin || nScreenX < gnTileInnerClipXMin || nScreenX >= gnTileInnerClipYMin) {
      return;
    }

    if (!pRenderSurfaceBuffer) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x48b);
      exit(-1);
    }

    uint8_t* pbDstRow = gaYBufferRowOffsets[nScreenY + 0x20] + pRenderSurfaceBuffer + nScreenX;
    uint8_t* pbDstPixel = pbDstRow;
    uint8_t* pbLight = D2GFX::gpLineBufferTileArray[nLightX >> 8][nLightY >> 8];
    if (nScreenY >= gnTileInnerClipYMinRow && nScreenY < gnTileInnerClipYMax && nScreenX >= gnTileInnerClipXMax_b && nScreenX < gnTileClipXMax) {
      int nRowsLeft = 0x20;
      while (nRowsLeft) {
        int nGapPixels = *pTileData++;
        int nPixelCount = *pTileData++;
        if (!nGapPixels && !nPixelCount) {
          nRowsLeft--;
          pbDstRow += gRenderBufferPitch;
          pbDstPixel = pbDstRow;
          nLightX += nLightStepX;
          nLightY += nLightStepY;
          pbLight = D2GFX::gpLineBufferTileArray[nLightX >> 8][nLightY >> 8];
        } else {
          pbDstPixel += nGapPixels;
          pbLight += nGapPixels;
          uint8_t* pbRunEnd = pTileData + nPixelCount;
          while (pTileData < pbRunEnd) {
            uint8_t nLit = D2GFX::gaPaletteColorLUT[*pbLight][*pTileData];
            pTileData++;
            *pbDstPixel = pbBlendTable[(nLit << 8) + *pbDstPixel];
            pbLight++;
            pbDstPixel++;
          }
        }
      }
    } else {
      int iRow = 0;
      int nRowY = nScreenY;
      while (iRow < 0x20) {
        int nGapPixels = *pTileData++;
        int nPixelCount = *pTileData++;
        if (!nGapPixels && !nPixelCount) {
          iRow++;
          nRowY++;
          pbDstRow += gRenderBufferPitch;
          pbDstPixel = pbDstRow;
          nLightX += nLightStepX;
          nLightY += nLightStepY;
          pbLight = D2GFX::gpLineBufferTileArray[nLightX >> 8][nLightY >> 8];
        } else {
          if (nRowY >= gnMinTileScreenY) {
            return;
          }

          pbDstPixel += nGapPixels;
          pbLight += nGapPixels;
          if (nRowY >= gnMinTileScreenY_b) {
            uint8_t* pbNextSrc = pTileData + nPixelCount;
            uint8_t* pbNextDst = pbDstPixel + nPixelCount;
            uint8_t* pbNextLight = pbLight + nPixelCount;
            int nPosX = pbDstPixel - pbDstRow + nScreenX;
            int nClipLeft = gnTileClipLeft - nPosX;
            nClipLeft = nClipLeft > 0 ? nClipLeft : 0;
            int nClipRight = gnTileClipRight - nPosX;
            nClipRight = nClipRight > 0 ? nClipRight : 0;
            if (nClipRight >= nPixelCount) {
              nClipRight = nPixelCount;
            }

            int nLength = nClipRight - nClipLeft;
            if (nLength > 0) {
              pTileData += nClipLeft;
              uint8_t* pbRunEnd = pTileData + nLength;
              pbDstPixel += nClipLeft;
              while (pTileData < pbRunEnd) {
                uint8_t nLit = D2GFX::gaPaletteColorLUT[*pbLight][*pTileData];
                pTileData++;
                *pbDstPixel = pbBlendTable[(nLit << 8) + *pbDstPixel];
                pbLight++;
                pbDstPixel++;
              }
            }

            pTileData = pbNextSrc;
            pbDstPixel = pbNextDst;
            pbLight = pbNextLight;
          } else {
            pbDstPixel += nPixelCount;
            pbLight += nPixelCount;
            pTileData += nPixelCount;
          }
        }
      }
    }
}

void __fastcall DrawGroundTileDispatch1(D2GroundSubTileStrc * pSubTile, uint8_t * pDst, uint8_t byLightVal) {
    if (pSubTile->wFormat & 4) {
      D2GFX::DrawWallTileBasic(pSubTile->pPixelData, pDst, D2GFX::gaPaletteColorLUT[byLightVal >> 3], 0xf);
      return;
    }

    D2GFX::DrawTileSimple(pSubTile->pPixelData, pDst, D2GFX::gaPaletteColorLUT[byLightVal >> 3]);
}

void __fastcall DrawGroundTileDispatch2(D2GroundSubTileStrc * nSubTilePtr, uint8_t * pDst, int * pLightCorners) {
    int nLightY = *pLightCorners << 4;
    int nDeltaX = pLightCorners[3] - *pLightCorners;
    int nLightX = pLightCorners[1] << 4;
    int nDeltaY = pLightCorners[2] - pLightCorners[1];
    if (nSubTilePtr->wFormat & 4) {
      D2GFX::DrawWallTileWithPerspective(nSubTilePtr->pPixelData, pDst, nLightY, nDeltaX, nLightX, nDeltaY, 0xf, 7);
      return;
    }

    D2GFX::DrawTileAdvanced(nSubTilePtr->pPixelData, pDst, nLightY, nDeltaX, nLightX, nDeltaY);
}

void __fastcall DrawGroundTileWithLight(D2GroundSubTileStrc * pSubTile, int32_t nScreenX, int32_t nScreenY, uint8_t * pDstBase, uint8_t nLightVal) {
    uint8_t* pPalette = D2GFX::gaPaletteColorLUT[nLightVal >> 3];
    if (pSubTile->wFormat & 4) {
      D2GFX::DrawGroundTileBasic(nScreenX, nScreenY, pSubTile->pPixelData, pDstBase, pPalette, 0xf);
      return;
    }

    int nStartRow = gnMinTileScreenY_b - nScreenY <= 0 ? 0 : gnMinTileScreenY_b - nScreenY;
    int nEndRow = gnMinTileScreenY - nScreenY < 0xf ? gnMinTileScreenY - nScreenY : 0xf;
    uint8_t* pDstRow = pDstBase + gRenderBufferPitch * nStartRow;
    for (int nRow = nStartRow; nRow < nEndRow; nRow++) {
      int nRowX = -(D2GFX::gaGroundTileRowOffsets[nRow] + nScreenX);
      uint8_t* pDst = pDstRow + D2GFX::gaGroundTileRowOffsets[nRow];
      uint8_t* pbSrc = pSubTile->pPixelData + D2GFX::gaGroundTileSrcPointers[nRow];
      int nClipLeft = gnTileClipLeft + nRowX;
      nClipLeft = nClipLeft <= 0 ? 0 : nClipLeft;
      int nClipRight = nRowX + gnTileClipRight;
      int nRowWidth = D2GFX::gaGroundTileRowWidths[nRow];
      nClipRight = nClipRight <= 0 ? 0 : nClipRight;
      int nCount = (nClipRight < nRowWidth ? nClipRight : nRowWidth) - nClipLeft;
      if (nCount > 0) {
        pbSrc += nClipLeft;
        pDst += nClipLeft;
        for (uint8_t* pbSrcEnd = pbSrc + nCount; pbSrc < pbSrcEnd; pbSrc++) {
          *pDst = pPalette[*pbSrc];
          pDst++;
        }
      }

      pDstRow += gRenderBufferPitch;
    }
}

void __fastcall DrawGroundTileWithPerspectiveLight(D2GroundSubTileStrc * pSubTile, int32_t nScreenX, int32_t nScreenY, uint8_t * pDstBase, int * pLightCorners) {
    int nLightX = *pLightCorners << 4;
    int nDeltaX = pLightCorners[3] - *pLightCorners;
    int nLightY = pLightCorners[1] << 4;
    int nDeltaY = pLightCorners[2] - pLightCorners[1];
    if (pSubTile->wFormat & 4) {
      D2GFX::DrawGroundTileWithPerspective(nScreenX, nScreenY, pSubTile->pPixelData, pDstBase, nLightX, nDeltaX, nLightY, nDeltaY, 0xf, 7);
      return;
    }

    int nStartRow = gnMinTileScreenY_b - nScreenY <= 0 ? 0 : gnMinTileScreenY_b - nScreenY;
    int nEndRow = gnMinTileScreenY - nScreenY < 0xf ? gnMinTileScreenY - nScreenY : 0xf;
    uint8_t* pDstRow = pDstBase + gRenderBufferPitch * nStartRow;
    for (int nRow = nStartRow; nRow < nEndRow; nRow++) {
      int nRowX = -(nScreenX + D2GFX::gaGroundTileRowOffsets[nRow]);
      uint8_t* pbLight = D2GFX::gpLineBufferTileArray[nLightX >> 7][nLightY >> 7] + D2GFX::gaGroundTileRowOffsets[nRow];
      uint8_t* pDst = pDstRow + D2GFX::gaGroundTileRowOffsets[nRow];
      uint8_t* pbSrc = pSubTile->pPixelData + D2GFX::gaGroundTileSrcPointers[nRow];
      int nClipLeft = gnTileClipLeft + nRowX;
      nClipLeft = nClipLeft <= 0 ? 0 : nClipLeft;
      int nClipRight = nRowX + gnTileClipRight;
      int nRowWidth = D2GFX::gaGroundTileRowWidths[nRow];
      nClipRight = nClipRight <= 0 ? 0 : nClipRight;
      if (nClipRight >= nRowWidth) {
        nClipRight = nRowWidth;
      }

      int nCount = nClipRight - nClipLeft;
      if (nCount > 0) {
        pbSrc += nClipLeft;
        pDst += nClipLeft;
        for (uint8_t* pbSrcEnd = pbSrc + nCount; pbSrc < pbSrcEnd; pbSrc++) {
          *pDst = D2GFX::gaPaletteColorLUT[*pbLight][*pbSrc];
          pDst++;
          pbLight++;
        }
      }

      pDstRow += gRenderBufferPitch;
      nLightX += nDeltaX;
      nLightY += nDeltaY;
    }
}

static inline int D2GFX_AbsLightDelta(int nLight, int nOther) {
    const int nDelta = nLight - nOther;
    return nDelta < 0 ? -nDelta : nDelta;
}

// Renders a single ground tile at isometric coordinates with perspective lighting. Checks collision bounds
// and dispatches to perspective or flat-shaded path based on RenderMode and quality settings.
void __fastcall DrawGroundTile(D2TileLibraryEntryStrc * nTileBlockPtr, int32_t nScreenX, int32_t nScreenY, D2GfxLightExStrc * nLightTablePtr) {
    int nSubTileX = 0;
    uint8_t* pScreen = gRenderBufferPitch * nScreenY + pRenderSurfaceBuffer + nScreenX;
    for (int i = 0; i < nTileBlockPtr->nSubTiles; i++) {
      D2GroundSubTileStrc* pSubTile = &nTileBlockPtr->pSubTiles[i];
      uint8_t* pDst = pSubTile->nOffsetY * gRenderBufferPitch + pSubTile->nOffsetX + pScreen;
      if (!(pSubTile->wFormat & 1)) {
        continue;
      }

      nSubTileX = pSubTile->nOffsetX + nScreenX;
      const int nSubTileY = nScreenY + pSubTile->nOffsetY;
      if (nSubTileY < D2GFX::gnTileClipZMin || nSubTileY >= D2GFX::gnTileClipBottom || nSubTileX < D2GFX::gnTileClipXMin || nSubTileX >= D2GFX::gnTileInnerXMax) {
        continue;
      }

      int32_t aLightCorners[4];
      BOOL bFlatShaded = FALSE;
      uint8_t nLight = 0;
      if (gbPerspectiveRenderEnabled) {
        bFlatShaded = TRUE;
        nLight = nLightTablePtr[(pSubTile->nSubIdxHi + 1) * 8 + pSubTile->nSubIdxLo + 1].sLight.nIntensity;
      } else {
        const D2GfxLightExStrc* pCell = &nLightTablePtr[pSubTile->nSubIdxHi * 8 + pSubTile->nSubIdxLo];
        // nLightXY is the intensity at (X, Y) relative to pCell, with eight cells per row.
        D2GfxLightStrc tLeft = pCell[8].sLight;
        const int nLight01 = tLeft.nIntensity;
        const int nLight12 = pCell[17].sLight.nIntensity;
        const int nLight11 = pCell[9].sLight.nIntensity;
        const int nLight21 = pCell[10].sLight.nIntensity;
        const int nLight22 = pCell[18].sLight.nIntensity;

        const int nDiff1 = D2GFX_AbsLightDelta(nLight21, nLight11);
        const int nDiff2 = D2GFX_AbsLightDelta(nLight12, nLight11);
        const int nDiff3 = D2GFX_AbsLightDelta(nLight22, nLight21);
        if (D2GFXRenderedData.bLowQuality || nDiff3 + nDiff2 + nDiff1 < 10) {
          nLight = nLight11;
          bFlatShaded = TRUE;
        } else {
          // bind the promoted samples and sums so the four center lights stay live across the quality test,
          // as in the corner averages.
          tLeft = pCell[16].sLight;
          const int& nLight02 = tLeft.nIntensity;
          const int& nLight31 = pCell[11].sLight.nIntensity;
          const int& nLight32 = pCell[19].sLight.nIntensity;

          aLightCorners[0] = (nLight02 + pCell[17].sLight.nIntensity + nLight11 + nLight01) >> 2;
          aLightCorners[1] = (pCell[2].sLight.nIntensity + nLight21 + nLight11 + pCell[1].sLight.nIntensity) >> 2;

          // The right corner shares cell (1, 2) with the left and bottom corners.
          const int& nRightPair = nLight32 + nLight12;
          const int& nRightSum = nRightPair + nLight31 + nLight21;
          aLightCorners[2] = nRightSum >> 2;

          const int& nBottomPartial = pCell[26].sLight.nIntensity + nLight22 + pCell[25].sLight.nIntensity;
          const int& nBottomSum = nBottomPartial + nLight12;
          aLightCorners[3] = nBottomSum >> 2;
        }
      }

      if (nSubTileY >= D2GFX::gnTileInnerClipZMin && nSubTileY < D2GFX::gnTileClipZMax && nSubTileX >= D2GFX::gnTileViewportXOffset && nSubTileX < D2GFX::gnTileInnerClipXMax) {
        if (bFlatShaded) {
          DrawGroundTileDispatch1(pSubTile, pDst, nLight);
        } else {
          DrawGroundTileDispatch2(pSubTile, pDst, aLightCorners);
        }
      } else if (bFlatShaded) {
        DrawGroundTileWithLight(pSubTile, nSubTileX, nSubTileY, pDst, nLight);
      } else {
        DrawGroundTileWithPerspectiveLight(pSubTile, nSubTileX, nSubTileY, pDst, aLightCorners);
      }
    }
}

void __stdcall InitRenderFuncs() {
    D2GFX::InitLineBuffer();
    pRenderSurfaceBuffer = 0;
}

void NoOp() {

}

void __fastcall FillYBufferTable(void * ppvBits, int32_t nWidth, int32_t nHeight, int32_t nCookie) {
    static uint32_t fnFillYTableCookie = -0x1;
    static uint32_t gnLastRenderBufferWidth;

    pRenderSurfaceBuffer = (uint8_t*)ppvBits;
    gRenderBufferPitch = nWidth;
    if (nWidth != gnLastRenderBufferWidth) {
      gRenderBufferPitch = nWidth;
      gnLastRenderBufferWidth = nWidth;
      ClearYBuffer();
    }
    if (D2GFX::gnGfxOverlayMode == fnFillYTableCookie) {
      return;
    }

    D2GFX::FillYBufferFast(nWidth, nHeight);
}

} // namespace D2gfx

namespace D2gfx::D2GFX {

// Initializes color lookup tables for palette blending. Populates gPaletteBlendLookupTable (256x256 entries)
// by blending all combinations of source and destination palette indices. Used by rendering functions for
// alpha blending and color effects.
void __fastcall PaletteInitColorLookupTables(BYTE * * ppPaletteTable) {
    memcpy(gaPaletteBlendEntries, ppPaletteTable, sizeof(gaPaletteBlendEntries));
    gpPaletteBlendLookupTable = gaPaletteBlendEntries;
    for (int i = 0; i < (int)_countof(gaPaletteColorLUT); i++) {
      memcpy(gaPaletteColorLUT[i], gaPaletteBlendEntries[i + 3], sizeof(gaPaletteColorLUT[i]));
    }
}

void __stdcall InitWindowSize() {
    // Frame slots -12..-4 are ONE object: &dwGamma is passed out and the callee reaches the rest by byte
    // offset.
    struct __frame0_t {
      DWORD dwGamma;
      uint32_t nContrast;
    };
    __frame0_t __frame0;
    __frame0.nContrast = 100;
    Storm::Source::SReg::SRegLoadValue("Diablo II", "Contrast", 0, (int32_t*)&__frame0.nContrast);
    SetOption(0xb, __frame0.nContrast);
    __frame0.dwGamma = 0x9b;
    Storm::Source::SReg::SRegLoadValue("Diablo II", "Gamma", 0, (int32_t*)&__frame0.dwGamma);
    D2GFXRenderedData.nGamma = __frame0.dwGamma;
    SetGamma(__frame0.dwGamma);
}

void StaticInitGpszWindowClassName() {
    static char * fnCursorVisibilityHook = (char*)"Diablo II";

    gpszWindowClassName = fnCursorVisibilityHook;
}

void StaticInitWindowClassName() {
    szWindowClassName = gpszDiabloIIClassNameSource;
}

void StaticInitGpszWindowTitle() {
    gpszWindowTitle = gpszDiabloIIClassNameSource;
}

} // namespace D2gfx::D2GFX