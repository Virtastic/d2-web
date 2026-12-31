// sdlCore.cpp - the software renderer's back end: the 8-bit back buffer, its palette, and handing both to the
// page (WebHost.h), which draws them with WebGPU. The Bink cutscene's surface is 32 bits (BINKSURFACE32: B, G,
// R, A bytes), read as ARGB words.

#include <SDL3/SDL.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>

#include "Source/D2Uni/Src/uniInternal.h"
#include "Source/Win32Posix/SmoothPresenter.h"
#include "Source/Win32Posix/WebHost.h"
#include "Source/Win32Posix/WideScreen.h"
#include "Source/Win32Posix/Win32PosixLockstep.h"

static_assert(SDL_BYTEORDER == SDL_LIL_ENDIAN,
              "the Bink cutscene surface (B, G, R, A bytes) is read as ARGB8888 words");

// The Win32 messages the cutscene's quit test takes off the queue (winuser.h).
enum : UINT {
    kSdlWmQuit = 0x0012,
    kSdlWmKeyFirst = 0x0100,  // WM_KEYDOWN
    kSdlWmKeyLast = 0x0109,   // WM_UNICHAR
    kSdlWmKeyDown = 0x0100,
    kSdlWmSysKeyDown = 0x0104,
    kSdlWmMouseFirst = 0x0200, // WM_MOUSEMOVE
    kSdlWmMouseLast = 0x020E,  // WM_MOUSEHWHEEL
    kSdlWmLButtonDown = 0x0201,
    kSdlWmRButtonDown = 0x0204,
    kSdlWmMButtonDown = 0x0207,
};

static const int gaSdlScreenWidths[2] = {640, 800};
static const int gaSdlScreenHeights[2] = {480, 600};

static HWND ghSdlWindow;               // the game window the surface was made for
static uint32_t * gpSdlFrame;          // the converted frame, gnUniScreenWidth ARGB words a row
static uint32_t gaSdlPalette[256];     // the colour table as ARGB words
static BOOL gbSdlInCutscene;

void LogPrintf(const char * szFormat, ...) {
    char szLine[1024];
    va_list va;
    va_start(va, szFormat);
    vsnprintf(szLine, sizeof(szLine), szFormat, va);
    va_end(va);
    fprintf(stderr, "D2Uni: %s\n", szLine);
}

void UniFatal(const char * szMessage) {
    fprintf(stderr, "D2Uni: fatal: %s\n", szMessage);
    abort();
}

// ---- the palette ----

// Rebuilds the ARGB words from the shared colour table (16-bit components, the top byte the
// colour). Gamma and contrast are not in these words: the page applies them (SdlSendTone).
static void sSdlRebuildPalette() {
    if (!ghUniColorTable) {
        return;
    }
    const ColorSpec * pTable = (*ghUniColorTable)->ctTable;
    for (int i = 0; i < 256; i++) {
        gaSdlPalette[i] = 0xFF000000u | (uint32_t)(pTable[i].rgb.red >> 8) << 16 |
                          (uint32_t)(pTable[i].rgb.green >> 8) << 8 | (uint32_t)(pTable[i].rgb.blue >> 8);
    }
}

// ---- the surface ----

// Drops the back buffer, the frame and every size, and tells D2gfx there is no buffer.
static void sSdlDeactivateSurface() {
    free(gpUniBackBuffer);
    gpUniBackBuffer = nullptr;
    free(gpSdlFrame);
    gpSdlFrame = nullptr;
    gnUniBackBufferDepth = 0;
    gnUniScreenHeight = 0;
    gnUniScreenWidth = 0;
    gnUniBackBufferHeight = 0;
    gnUniBackBufferWidth = 0;
    UniEngineReset();
    gpUniHelpers->nfpFillYBufferTable(nullptr, 0, 0, 0);
}

// Builds the back buffer (8 bits, or 32 for a cutscene) at the resolution.
static BOOL sSdlCreateSurface(int nResolution, int nDepth) {
    if (nResolution < 0 || nResolution > 2) {
        LogPrintf("SDLCreateSurface: *** No %d resolution.", nResolution);
        return 0;
    }

    UniEngineSetResolution();
    UniSpriteSetResolution(nResolution);
    gnUniScreenWidth = nResolution == 2 ? WideScreen_Width() : gaSdlScreenWidths[nResolution];
    gnUniScreenHeight = nResolution == 2 ? WideScreen_Height() : gaSdlScreenHeights[nResolution];

    if (!Win32Posix_GetSdlWindow(ghSdlWindow)) {
        LogPrintf("SDLCreateSurface: *** The window has no SDL window.");
        sSdlDeactivateSurface();
        return 0;
    }
    size_t nPixels = (size_t)gnUniScreenWidth * (size_t)gnUniScreenHeight;
    gpUniBackBuffer = (BYTE *)calloc(nPixels, (size_t)nDepth / 8);
    gpSdlFrame = (uint32_t *)calloc(nPixels, sizeof(uint32_t));
    if (!gpUniBackBuffer || !gpSdlFrame) {
        LogPrintf("SDLCreateSurface: *** Out of memory for a %dx%dx%d surface.", gnUniScreenWidth, gnUniScreenHeight,
                  nDepth);
        sSdlDeactivateSurface();
        return 0;
    }

    gnUniBackBufferWidth = gnUniScreenWidth;
    gnUniBackBufferHeight = gnUniScreenHeight;
    gnUniBackBufferDepth = nDepth;
    if (nDepth == 8) {
        UniClearScreen(0);
    }
    sSdlRebuildPalette();
    return 1;
}

// Converts the back buffer into gpSdlFrame: through the palette at 8 bits, copied at 32 (the
// Bink surface, ARGB words already).
static void sSdlConvertFrame() {
    int nWidth = gnUniScreenWidth;
    int nHeight = gnUniScreenHeight;
    if (gnUniBackBufferDepth == 8) {
        for (int nRow = 0; nRow < nHeight; nRow++) {
            const BYTE * pSrc = gpUniBackBuffer + (size_t)nRow * (size_t)gnUniBackBufferWidth;
            uint32_t * pDst = gpSdlFrame + (size_t)nRow * (size_t)nWidth;
            for (int nCol = 0; nCol < nWidth; nCol++) {
                pDst[nCol] = gaSdlPalette[pSrc[nCol]];
            }
        }
    } else if (gnUniBackBufferDepth == 32) {
        memcpy(gpSdlFrame, gpUniBackBuffer, (size_t)nWidth * (size_t)nHeight * sizeof(uint32_t));
    }
}

// A "shot" step of the run's script: the frame the game drew, at its own size, before the
// window's scaling. gpSdlFrame holds it.
static void sSdlTakeShot() {
    char szShot[1024];
    if (!Win32Posix_TakeShotRequest(szShot, sizeof(szShot))) {
        return;
    }
    sSdlConvertFrame();
    SDL_Surface * pShot = SDL_CreateSurfaceFrom(gnUniScreenWidth, gnUniScreenHeight, SDL_PIXELFORMAT_ARGB8888,
                                                gpSdlFrame, gnUniScreenWidth * (int)sizeof(uint32_t));
    if (!pShot || !SDL_SaveBMP(pShot, szShot)) {
        LogPrintf("SDLPresent: screenshot %s failed: %s", szShot, SDL_GetError());
    }
    SDL_DestroySurface(pShot);
}

// The presented frame in a lockstep run (Win32PosixLockstep.h): the back buffer before the palette.
static void sSdlLockstepFrame() {
    const size_t nPixel = (size_t)gnUniBackBufferDepth / 8;
    Win32Posix::Lockstep::Present(gpUniBackBuffer, (size_t)gnUniScreenWidth * nPixel, (size_t)gnUniScreenHeight,
        (size_t)gnUniBackBufferWidth * nPixel, gaSdlPalette, sizeof(gaSdlPalette));
}

void WebHost_WorldDrawn(void) {
    if (gpUniBackBuffer && gnUniBackBufferDepth == 8 && gnUniBackBufferWidth == gnUniScreenWidth) {
        WebHost_KeepWorld(gpUniBackBuffer, gnUniScreenWidth, gnUniScreenHeight);
    }
}

bool WebHost_CopyBackBuffer(uint8_t * pOut, int nWidth, int nHeight) {
    if (!gpUniBackBuffer || gnUniBackBufferDepth != 8 || gnUniScreenWidth != nWidth || gnUniScreenHeight != nHeight) {
        return false;
    }
    memcpy(pOut, gpUniBackBuffer, (size_t)nWidth * (size_t)nHeight);
    return true;
}

// Hands the unconverted frame and its palette to the page, which draws them with WebGPU.
static void sSdlShow() {
    WebFrame tFrame = {};
    tFrame.pPixels = gpUniBackBuffer;
    tFrame.nWidth = gnUniScreenWidth;
    tFrame.nHeight = gnUniScreenHeight;
    tFrame.nDepth = gnUniBackBufferDepth;
    tFrame.pPalette = gaSdlPalette;
    Win32Posix_GetViewport(ghSdlWindow, &tFrame.nViewX, &tFrame.nViewY, &tFrame.nViewWidth, &tFrame.nViewHeight);
    tFrame.nScaleMode = Win32Posix_GetScaleMode();
    tFrame.bWait = gpUniSettings && gpUniSettings->bVSync;
    WebHost_Present(tFrame);
}

static BOOL sSdlPresent() {
    if (!gpUniBackBuffer) {
        return 0;
    }
    sSdlTakeShot();
    sSdlLockstepFrame();
    sSdlShow();
    return 1;
}

// Frames between game ticks (Win32Posix/SmoothPresenter.h). The back buffer is the record, and
// the game does not draw every pixel every tick (the panel's top row keeps the tick before's): so
// an extra frame is drawn over it and taken out again.
static std::vector<BYTE> gaSdlTickBuffer;

static void sSdlUnrecorded(bool bOn) {
    if (!gpUniBackBuffer) {
        return;
    }
    size_t nBytes = (size_t)gnUniBackBufferWidth * gnUniBackBufferHeight * (gnUniBackBufferDepth / 8);
    if (bOn) {
        gaSdlTickBuffer.assign(gpUniBackBuffer, gpUniBackBuffer + nBytes);
    } else if (gaSdlTickBuffer.size() == nBytes) {
        memcpy(gpUniBackBuffer, gaSdlTickBuffer.data(), nBytes);
    }
}

static const Win32Posix::SmoothPresenter gtSdlSmooth = {
    [] { return WebHost_FrameTaken(); },
    [] {
        if (gpUniBackBuffer) {
            sSdlTakeShot();
            sSdlLockstepFrame();
        }
    },
    sSdlUnrecorded,
    [] {
        if (gpUniBackBuffer) {
            sSdlShow();
        }
    },
};
// ---- the back-end entry points (uniCore.cpp dispatches to these) ----

BOOL SdlDetect() {
    return 1;
}

BOOL SdlInit(D2GfxSettingsStrc * pSettings, D2GfxHelperStrc * pHelpers) {
    gpUniSettings = pSettings;
    gpUniHelpers = pHelpers;
    // The game window is made after this, by D2gfx: no GL context on it.
    Win32Posix_SetWindowCreateFlags(0);
    Win32Posix::gpSmoothPresenter = &gtSdlSmooth;
    return 1;
}

BOOL SdlRelease() {
    if (gpUniBackBuffer) {
        sSdlDeactivateSurface();
    }
    ghSdlWindow = nullptr;
    return 1;
}

BOOL SdlCreateSurface(HWND hWnd, int nResolution) {
    ghSdlWindow = hWnd;
    return sSdlCreateSurface(nResolution, 8);
}

// The window is about to go (D2gfx destroys it next).
BOOL SdlCloseSurface() {
    sSdlDeactivateSurface();
    return 1;
}

BOOL SdlChangeRes(HWND hWnd, int nResolution) {
    sSdlDeactivateSurface();
    ghSdlWindow = hWnd;
    sSdlCreateSurface(nResolution, 8);
    return 1;
}

// Rebuilds the 8-bit surface after a cutscene, or (bRelease) drops it.
void SdlEndCutScene(HWND hWnd, int nResolution, BOOL bRelease) {
    if (!bRelease) {
        ghSdlWindow = hWnd;
        sSdlDeactivateSurface();
        sSdlCreateSurface(nResolution, 8);
        gbUniSurfaceReleased = 0;
        return;
    }

    gbUniCutsceneQuit = 1;
    sSdlDeactivateSurface();
    gbUniSurfaceReleased = 1;
}

// BeginCutScene: the surface rebuilt at the Bink depth.
BOOL SdlCutsceneCreateWindow() {
    if (gbUniSurfaceReleased) {
        return 0;
    }
    sSdlDeactivateSurface();
    if (!sSdlCreateSurface(0, gnUniCutsceneDepth)) {
        LogPrintf("SDLPlayCutscene: *** Couldn't build a Bink surface.");
        return 0;
    }
    return 1;
}

void SdlPlayCutscene(char * szFile, int nResolution, fnBinkFrameCallback pfnFrame) {
    gbSdlInCutscene = 1;
    if (gnUniBackBufferDepth != 32 && !gbUniSurfaceReleased) {
        sSdlDeactivateSurface();
        if (!sSdlCreateSurface(0, gnUniCutsceneDepth)) {
            LogPrintf("SDLPlayCutscene: *** Couldn't build a Bink surface.");
        }
    }
    if (gpUniBackBuffer) {
        int nPitch = gnUniBackBufferWidth * (gnUniBackBufferDepth / 8);
        ZeroMemory(gpUniBackBuffer, gnUniBackBufferHeight * nPitch);
        UniPlayBinkFile(szFile, nResolution, gpUniBackBuffer, nPitch, BINKSURFACE32, pfnFrame);
    }
    gbSdlInCutscene = 0;
}

BOOL SdlCheckCutscene() {
    return gbSdlInCutscene;
}

BOOL SdlStartDraw(BOOL bClear) {
    gbUniInScene = 1;
    gpUniHelpers->nfpFillYBufferTable(gpUniBackBuffer, gnUniBackBufferWidth, gnUniBackBufferHeight, 0);
    if (bClear) {
        UniClearScreen(1);
    }
    return 1;
}

BOOL SdlEndDraw() {
    gbUniInScene = 0;
    gpUniHelpers->nfpFillYBufferTable(nullptr, 0, 0, 0);
    return 1;
}

BOOL SdlBlit() {
    return sSdlPresent();
}

// A Bink frame changed: the whole frame is presented (the 64-bit Bink keeps no dirty rectangles).
BOOL SdlBinkBlit(Rect * pRect) {
    (void)pRect;
    return sSdlPresent();
}

void SdlGetScreenSize(int * pWidth, int * pHeight) {
    *pWidth = gnUniScreenWidth;
    *pHeight = gnUniScreenHeight;
}

// From the first entry that differs, into the shared colour table (each 8-bit
// component widened to 16 by repeating it), then the ARGB words.
void SdlSetPalette(PALETTEENTRY * pPalette) {
    if (!ghUniColorTable) {
        LogPrintf("SDLSetPalette: *** No colour table.");
        return;
    }

    ColorSpec * pTable = (*ghUniColorTable)->ctTable;
    int nFirst = 0;
    while (nFirst < 256 && (pTable[nFirst].rgb.red >> 8) == pPalette[nFirst].peRed &&
           (pTable[nFirst].rgb.green >> 8) == pPalette[nFirst].peGreen &&
           (pTable[nFirst].rgb.blue >> 8) == pPalette[nFirst].peBlue) {
        nFirst++;
    }
    if (nFirst == 256) {
        return;
    }

    for (int i = nFirst; i < 256; i++) {
        pTable[i].rgb.red = (uint16_t)(pPalette[i].peRed << 8 | pPalette[i].peRed);
        pTable[i].rgb.green = (uint16_t)(pPalette[i].peGreen << 8 | pPalette[i].peGreen);
        pTable[i].rgb.blue = (uint16_t)(pPalette[i].peBlue << 8 | pPalette[i].peBlue);
    }
    sSdlRebuildPalette();
}

// D2gfx's table of palette-table pointers, copied whole: its size is the array's, so the copy is
// pointer-width on a 64-bit target.
void SdlSetPaletteTable(BYTE ** ppTables) {
    CopyMemory(gapUniPaletteTables, ppTables, sizeof(gapUniPaletteTables));
}

void SdlSetGamma(int nGamma) {
    if (nGamma < 0x37) {
        nGamma = 0x37;
    }
    if (nGamma > 0xFF) {
        nGamma = 0xFF;
    }
    gnUniGamma = nGamma;
    SdlSendTone();
}

// The page applies both, to the finished picture. Its defaults send nothing: the picture is as drawn.
void SdlSendTone() {
    int nContrast = gnUniContrast < 0 ? 0 : gnUniContrast > 100 ? 100 : gnUniContrast;
    bool bAsDrawn = gnUniGamma == 0x9B && nContrast >= 99;
    WebHost_SetTone(bAsDrawn ? 0 : (uint32_t)(gnUniGamma | nContrast << 8));
}

int SdlCheckGamma() {
    return 1;
}

int * SdlGetRenderStatistics() {
    return nullptr;
}

// The Bink loop's quit test: a key or mouse button press waiting, taken off the queue with every other key
// and mouse message behind it (FlushEvents). A filtered peek also hands out a posted WM_QUIT (as on Windows):
// it is posted again and ends the video.
BOOL SdlInputPending() {
    MSG tMsg;
    BOOL bPressed = 0;
    while (PeekMessageA(&tMsg, nullptr, kSdlWmKeyFirst, kSdlWmKeyLast, PM_REMOVE)) {
        if (tMsg.message == kSdlWmQuit) {
            PostQuitMessage((int)tMsg.wParam);
            return 1;
        }
        if (tMsg.message == kSdlWmKeyDown || tMsg.message == kSdlWmSysKeyDown) {
            bPressed = 1;
        }
    }
    while (PeekMessageA(&tMsg, nullptr, kSdlWmMouseFirst, kSdlWmMouseLast, PM_REMOVE)) {
        if (tMsg.message == kSdlWmQuit) {
            PostQuitMessage((int)tMsg.wParam);
            return 1;
        }
        if (tMsg.message == kSdlWmLButtonDown || tMsg.message == kSdlWmRButtonDown ||
            tMsg.message == kSdlWmMButtonDown) {
            bPressed = 1;
        }
    }
    return bPressed;
}

