// uniCore.cpp - D2Uni's slot layer: the renderer function table and the slots that go to the back end
// (sdlCore.cpp). The drawing slots work on the 8-bit back buffer alone and live in uniEngine.cpp, uniSmack.cpp
// and uniSprite.cpp.

#include "Source/D2Uni/Src/uniInternal.h"

int gnUniMode;
D2GfxSettingsStrc * gpUniSettings;
D2GfxHelperStrc * gpUniHelpers;
BYTE * gpUniBackBuffer;
int gnUniBackBufferWidth;
int gnUniBackBufferHeight;
int gnUniBackBufferDepth;
int gnUniScreenWidth;
int gnUniScreenHeight;
BOOL gbUniCutsceneQuit;
BOOL gbUniSurfaceReleased;
D2DisplayModeStrc gaUniDisplayModes[2];
CTabHandle ghUniColorTable;
GDHandle ghUniDevice;
BOOL gbUniInScene;
BYTE * gapUniPaletteTables[72];
int gnUniCutsceneDepth = 32;
int gnUniGamma = 0x9B;
int gnUniContrast = 100;

// The back end is chosen by SetOption(8), not here.
BOOL __fastcall UniSetFullScreen(BOOL bFullScreen) {
    return 0;
}

BOOL __fastcall UniDetect(HINSTANCE hInstance) {
    LogPrintf("UniDetect: Initializing software video drivers.");
    return SdlDetect();
}

// Builds the shared 256-entry colour table once (value i at entry i, all black), then initializes the chosen
// back end.
BOOL __fastcall UniInit(D2GfxSettingsStrc * pSettings, D2GfxHelperStrc * pHelpers) {
    if (!ghUniColorTable) {
        ghUniColorTable = (CTabHandle)NewHandleClear(0x808);
        if (!ghUniColorTable) {
            LogPrintf("UniDetect: *** NewHandleClear failed.");
            return 0;
        }
        HLockHi((Handle)ghUniColorTable);
        (*ghUniColorTable)->ctSeed = GetCTSeed();
        (*ghUniColorTable)->ctFlags = 0xC000;
        (*ghUniColorTable)->ctSize = 255;
        for (int16_t i = 0; i < 256; i++) {
            (*ghUniColorTable)->ctTable[i].value = i;
        }
    }

    if (gnUniMode == UNIMODE_SDL) {
        return SdlInit(pSettings, pHelpers);
    }
    return 0;
}

BOOL __fastcall UniRelease() {
    if (ghUniColorTable) {
        DisposeHandle((Handle)ghUniColorTable);
        ghUniColorTable = nullptr;
    }
    if (gnUniMode == UNIMODE_SDL) {
        return SdlRelease();
    }
    return 0;
}

// Ends any movie first.
BOOL __stdcall UniCloseSurface() {
    gbUniCutsceneQuit = 1;
    if (gnUniMode == UNIMODE_SDL) {
        return SdlCloseSurface();
    }
    return 0;
}

// Resolution 2 is treated as 1.
BOOL __fastcall UniChangeRes(HWND hWnd, BOOL nResolution) {
    gbUniCutsceneQuit = 1;
    if (gnUniMode == UNIMODE_SDL) {
        return SdlChangeRes(hWnd, nResolution);
    }
    return 0;
}

// Nothing is cached.
void __fastcall UniClearCaches() {
}

BOOL __fastcall UniSetOption(int nOption, intptr_t nValue) {
    switch (nOption) {
        case 0:
            // The device to run on.
            ghUniDevice = (GDHandle)(intptr_t)nValue;
            return 1;
        case 1:
            // SDL's is the one set: there is no device list to search.
            if (gnUniMode == UNIMODE_SDL) {
                *(GDHandle *)(intptr_t)nValue = ghUniDevice;
                return 1;
            }
            return 0;
        case 2:
            gaUniDisplayModes[0] = *(const D2DisplayModeStrc *)(intptr_t)nValue;
            return 1;
        case 3:
            gaUniDisplayModes[1] = *(const D2DisplayModeStrc *)(intptr_t)nValue;
            return 1;
        case 8:
            // SDL runs both: a window, or the same window full screen (SdlCreateSurface).
            gnUniMode = UNIMODE_SDL;
            return 1;
        case 10:
            *(BOOL *)(intptr_t)nValue = gbUniInScene;
            return 1;
        case 11:
            // The contrast for the gamma curve.
            gnUniContrast = (int)nValue; // a value, never a pointer: its low 32 bits
            SdlSendTone();
            return 1;
    }
    return 0;
}

// Resolution 2 is treated as 1.
BOOL __fastcall UniCreateSurface(HWND hWnd, int nResolution) {
    if (gnUniMode == UNIMODE_SDL) {
        return SdlCreateSurface(hWnd, nResolution);
    }
    return 0;
}

void __fastcall UniEndCutScene(HWND hWnd, int nResolution, int bRelease) {
    if (gnUniMode == UNIMODE_SDL) {
        SdlEndCutScene(hWnd, nResolution, bRelease);
    }
}

BOOL __stdcall UniCutsceneCreateWindow() {
    if (gnUniMode == UNIMODE_SDL) {
        return SdlCutsceneCreateWindow();
    }
    return 0;
}

void __fastcall UniPlayCutscene(char * szFile, int nResolution, fnBinkFrameCallback pfnFrame) {
    if (gnUniMode == UNIMODE_SDL) {
        SdlPlayCutscene(szFile, nResolution, pfnFrame);
    }
}

BOOL __fastcall UniCheckCutscene() {
    if (gnUniMode == UNIMODE_SDL) {
        return SdlCheckCutscene();
    }
    return 0;
}

// The clear colour is ignored: the clear is to index 0.
BOOL __fastcall UniStartDraw(BOOL bClear, BYTE nRed, BYTE nGreen, BYTE nBlue) {
    if (gnUniMode == UNIMODE_SDL) {
        return SdlStartDraw(bClear);
    }
    return 0;
}

BOOL __fastcall UniEndDraw() {
    if (gnUniMode == UNIMODE_SDL) {
        return SdlEndDraw();
    }
    return 0;
}

BOOL __fastcall UniEndScene2() {
    if (gnUniMode == UNIMODE_SDL) {
        return SdlBlit();
    }
    return 0;
}

BOOL UniBinkBlit(Rect * pRect) {
    if (gnUniMode == UNIMODE_SDL) {
        return SdlBinkBlit(pRect);
    }
    return 0;
}

// Writes the back buffer as 24-bit RGB rows, through the colour table at 8 bits or from the pixels at 32.
BOOL __fastcall UniGetBackBuffer(BYTE * pBuffer) {
    uint32_t nWidth;
    uint32_t nHeight;

    if (gnUniMode == UNIMODE_SDL) {
        SdlGetScreenSize((int *)&nWidth, (int *)&nHeight);
    }

    if (gnUniBackBufferDepth == 8) {
        const BYTE * pSrc = gpUniBackBuffer;
        const ColorSpec * pTable = (*ghUniColorTable)->ctTable;
        for (uint32_t nRow = 0; nRow < nHeight; nRow++) {
            for (uint32_t nCol = 0; nCol < nWidth; nCol++) {
                const RGBColor & tColor = pTable[*pSrc++].rgb;
                pBuffer[0] = (BYTE)(tColor.red >> 8);
                pBuffer[1] = (BYTE)(tColor.green >> 8);
                pBuffer[2] = (BYTE)(tColor.blue >> 8);
                pBuffer += 3;
            }
            pSrc += gnUniBackBufferWidth - nWidth;
        }
        return 1;
    }

    if (gnUniBackBufferDepth == 32) {
        const uint32_t * pSrc = (const uint32_t *)gpUniBackBuffer;
        for (uint32_t nRow = 0; nRow < nHeight; nRow++) {
            for (uint32_t nCol = 0; nCol < nWidth; nCol++) {
                uint32_t nPixel = *pSrc++;
                pBuffer[0] = (BYTE)(nPixel >> 16);
                pBuffer[1] = (BYTE)(nPixel >> 8);
                pBuffer[2] = (BYTE)nPixel;
                pBuffer += 3;
            }
            pSrc = (const uint32_t *)((const BYTE *)pSrc + (gnUniBackBufferWidth - nWidth));
        }
        return 1;
    }

    return 0;
}

// The slot's return value is not used.
int __fastcall UniGetScreenSize(int * pWidth, int * pHeight) {
    if (gnUniMode == UNIMODE_SDL) {
        SdlGetScreenSize(pWidth, pHeight);
    }
    return 0;
}

void __fastcall UniSetPalette(LPPALETTEENTRY pPalette) {
    if (gnUniMode == UNIMODE_SDL) {
        SdlSetPalette(pPalette);
    }
}

void __fastcall UniSetPaletteTable(BYTE ** ppTables) {
    if (gnUniMode == UNIMODE_SDL) {
        SdlSetPaletteTable(ppTables);
    }
}

void __fastcall UniUpdateScaleFactor(int nScale) {
}

// The stored setting comes before the back end is chosen (D2GFX::InitWindowSize): it is kept all the same.
void __fastcall UniSetGamma(int nGamma) {
    SdlSetGamma(nGamma);
}

int __fastcall UniCheckGamma() {
    if (gnUniMode == UNIMODE_SDL) {
        return SdlCheckGamma();
    }
    return 0;
}

void __fastcall UniSetGlobalLight(int nRed, int nGreen, int nBlue) {
}

void __fastcall UniSetPerspectiveScale(int nScaleX, int nScaleY) {
}

void __fastcall UniAdjustPerspectivePosition(int nPosX, int nPosY, int nBias, int * pXAdjust, int * pYAdjust) {
}

void __fastcall UniPerspectiveScalePosition(int nPosX, int nPosY, int nAngle, int * pXAdjust, int * pYAdjust,
                                            BOOL bOrder) {
}

void __fastcall UniSetDefaultPerspectiveFactor() {
}

int * __fastcall UniGetRenderStatistics() {
    if (gnUniMode == UNIMODE_SDL) {
        return SdlGetRenderStatistics();
    }
    return nullptr;
}

D2RendererFunctionsStrc UniFunctionTable = {
    UniDetect,
    UniInit,
    UniRelease,
    UniCreateSurface,
    UniCloseSurface,
    UniEndCutScene,
    UniStartDraw,
    UniEndDraw,
    UniEndScene2,
    UniChangeRes,
    UniGetBackBuffer,
    UniSetFullScreen,
    UniSetOption,
    UniCutsceneCreateWindow,
    UniPlayCutscene,
    UniCheckCutscene,
    UniDecodeSmacker,
    UniPlayerSmacker,
    UniCloseSmacker,
    UniGetRenderStatistics,
    UniGetScreenSize,
    UniUpdateScaleFactor,
    UniSetGamma,
    UniCheckGamma,
    UniSetPerspectiveScale,
    UniAdjustPerspectivePosition,
    UniPerspectiveScalePosition,
    UniSetDefaultPerspectiveFactor,
    UniSetPalette,
    UniSetPaletteTable,
    UniSetGlobalLight,
    UniDrawGroundTile,
    UniDrawPerspectiveImage,
    UniDrawImage,
    UniDrawShiftedImage,
    UniDrawVerticalCropImage,
    UniDrawShadow,
    UniDrawImageFast,
    UniDrawClippedImage,
    UniDrawWallTile,
    UniDrawTransWallTile,
    UniDrawShadowTile,
    UniDrawRect,
    UniDrawRectEx,
    UniDrawSolidRect,
    UniDrawSolidSquare,
    UniDrawSolidRectEx,
    UniDrawSolidRectAlpha,
    UniDrawLine,
    UniClearScreen,
    UniDrawString,
    UniDrawLight,
    UniDebugFillBackBuffer,
    UniClearCaches,
};
