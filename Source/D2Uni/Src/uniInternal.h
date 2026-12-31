// What the software renderer's files share (Source/D2Uni/README.md).
#pragma once

#include "Source/D2Uni/Src/uniPosix.h"
#include "Source/D2Client/D2GfxDataStrc.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/D2Client/D2GfxSettingsStrc.h"
#include "Source/D2Client/Engine/Gfx.h"
#include "Source/D2Common/D2TileLibraryEntryStrc.h"
#include "Source/D2CMP/D2CMP.h"
#include "Source/Storm/Storm.h"
#include "Source/D2Uni/D2Uni.h"

// Whether the back end is running (gnUniMode): SetOption(8) starts it.
enum eD2UniMode {
    UNIMODE_NONE = 0,
    UNIMODE_SDL = 4,
};

// A display mode record (SetOption 2 and 3 store one each, 8 bytes; index 0 is 640x480, 1 is 800x600).
struct D2DisplayModeStrc {
    uint16_t wWidth;      // bit 15: flag, masked off before use
    int16_t nHeight;
    int32_t fRefreshRate; // Fixed 16.16
};

// ---------------------------------------------------------------------------------------------
// Shared state (uniCore.cpp)
extern int gnUniMode;
extern D2GfxSettingsStrc * gpUniSettings;        // the InitPerspective settings
extern D2GfxHelperStrc * gpUniHelpers;           // D2gfx's software primitives
extern BYTE * gpUniBackBuffer;                   // the 8-bit back buffer
extern int gnUniBackBufferWidth;                 // pixels per row (the pitch)
extern int gnUniBackBufferHeight;
extern int gnUniBackBufferDepth;                 // bits per pixel of the back buffer
extern int gnUniScreenWidth;
extern int gnUniScreenHeight;
extern BOOL gbUniCutsceneQuit;                   // ends the Bink loop
extern BOOL gbUniSurfaceReleased;                // set while EndCutScene has the surface down
extern D2DisplayModeStrc gaUniDisplayModes[2];
extern CTabHandle ghUniColorTable;               // the 256-entry palette, built by UniInit
extern GDHandle ghUniDevice;                     // SetOption 0
extern BOOL gbUniInScene;                        // SetOption 10
extern BYTE * gapUniPaletteTables[72];           // copied in by SetPaletteTable
extern int gnUniGamma;
extern int gnUniContrast;                        // SetOption 11
extern int gnUniCutsceneDepth;

// uniSmack.cpp
extern BOOL gbUniSmackPaletteReady;
extern BYTE gabUniSmackRemap[256];               // Smacker palette index -> game palette index

// ---------------------------------------------------------------------------------------------
// uniEngine.cpp
void UniPlayBinkFile(char * szFile, int nResolution, BYTE * pDest, int nDestPitch, uint32_t dwSurfaceType,
                     fnBinkFrameCallback pfnFrame);
void UniBinkRenderFrame(BYTE * pDest, int nDestPitch, uint32_t dwSurfaceType);
void UniEngineReset();
void UniEngineSetResolution();
BOOL __stdcall UniAreBlendedShadowsEnabled();

// The table slots defined in uniEngine.cpp, uniSmack.cpp and uniSprite.cpp (uniCore.cpp fills
// the table with them).
void __fastcall UniDrawGroundTile(D2TileLibraryEntryStrc * pTile, D2GfxLightExStrc * pLight, int nPosX, int nPosY,
                                  int nWorldX, int nWorldY, BYTE nAlpha, int nScreenPanels, void * pTileData);
void __fastcall UniDrawSolidRectEx(int nXStart, int nYStart, int nXEnd, int nYEnd, BYTE nColor, DRAWMODE eDrawMode);
void __fastcall UniDrawSolidRectAlpha(int nXStart, int nYStart, int nXEnd, int nYEnd, DWORD dwColor, BYTE nAlpha);
void __fastcall UniDrawLine(int nXStart, int nYStart, int nXEnd, int nYEnd, BYTE dwColor, BYTE nAlpha);
void __fastcall UniDrawRect(RECT * pRect, BYTE nColor);
void __fastcall UniDrawRectEx(RECT * pRect, BYTE nColor);
void __fastcall UniDrawSolidRect(RECT * pRect, BYTE nColor);
void __fastcall UniDrawSolidSquare(POINT * pCenter, BYTE nSize, BYTE nColor);
void __fastcall UniClearScreen(BOOL bPartial);
void __fastcall UniDrawString(int nPosX, int nPosY, char * szFormat, va_list va);
void __fastcall UniDrawLight(DWORD * pLight, DWORD * pPlayerLight, int nPosX, int nPosY);
void __fastcall UniDecodeSmacker(char * szFile, D2SmackerContextStrc * pContext, int nMode);
void __fastcall UniPlayerSmacker(D2SmackerContextStrc * pContext);
void __fastcall UniCloseSmacker(D2SmackerContextStrc * pContext);
BOOL __fastcall UniDrawShadowTile(D2TileLibraryEntryStrc * pTile, int nPosX, int nPosY, int nUnused, int nScreenPanels);
BOOL __fastcall UniDrawTransWallTile(D2TileLibraryEntryStrc * pTile, int nPosX, int nPosY, D2GfxLightStrc * pLight,
                                     int nScreenPanels, BYTE nAlpha);
BOOL __fastcall UniDrawWallTile(D2TileLibraryEntryStrc * pTile, int nPosX, int nPosY, D2GfxLightStrc * pLight,
                                int nScreenPanels);
void __fastcall UniDrawPerspectiveImage(D2GfxDataStrc * pData, int nPosX, int nPosY, DWORD dwGamma, int nDrawMode,
                                        int nScreenMode, BYTE * pPalette);
BOOL __fastcall UniDrawImage(D2GfxDataStrc * pData, int nPosX, int nPosY, DWORD dwGamma, int nDrawMode, BYTE * pPalette);
void __fastcall UniDrawShiftedImage(D2GfxDataStrc * pData, int nPosX, int nPosY, DWORD dwGamma, DRAWMODE eDrawMode,
                                    GLOBALPALLETE nGlobalPaletteShift);
void __fastcall UniDrawVerticalCropImage(D2GfxDataStrc * pData, int nPosX, int nPosY, int nSkipLines, int nDrawLines,
                                         int nDrawMode);
void __fastcall UniDrawClippedImage(D2GfxDataStrc * pData, int nPosX, int nPosY, void * pCropRect, int nDrawMode);
void __fastcall UniDrawShadow(D2GfxDataStrc * pData, int nPosX, int nPosY);
void __fastcall UniDrawImageFast(D2GfxDataStrc * pData, int nPosX, int nPosY, BYTE nPaletteIndex);
void __fastcall UniDebugFillBackBuffer(int nPosX, int nPosY);

// uniSprite.cpp
void UniSpriteSetResolution(BOOL bLarge);
BYTE * UniGetPaletteTable(int nDrawMode, int * pnTableKind);

// uniCore.cpp
BOOL UniBinkBlit(Rect * pRect);

// ---------------------------------------------------------------------------------------------
// sdlCore.cpp - the back end: hands the 8-bit back buffer and its palette to the page.
BOOL SdlDetect();
BOOL SdlInit(D2GfxSettingsStrc * pSettings, D2GfxHelperStrc * pHelpers);
BOOL SdlRelease();
BOOL SdlCreateSurface(HWND hWnd, int nResolution);
BOOL SdlCloseSurface();
BOOL SdlChangeRes(HWND hWnd, int nResolution);
void SdlEndCutScene(HWND hWnd, int nResolution, BOOL bRelease);
BOOL SdlCutsceneCreateWindow();
void SdlPlayCutscene(char * szFile, int nResolution, fnBinkFrameCallback pfnFrame);
BOOL SdlCheckCutscene();
BOOL SdlStartDraw(BOOL bClear);
BOOL SdlEndDraw();
BOOL SdlBlit();
BOOL SdlBinkBlit(Rect * pRect);
void SdlGetScreenSize(int * pWidth, int * pHeight);
void SdlSetPalette(PALETTEENTRY * pPalette);
void SdlSetPaletteTable(BYTE ** ppTables);
void SdlSetGamma(int nGamma);
int SdlCheckGamma();
void SdlSendTone();  // the gamma and contrast, to the page
int * SdlGetRenderStatistics();
// A key or mouse button press is waiting (it is taken off the queue): the Bink loop's quit test.
BOOL SdlInputPending();

// ---------------------------------------------------------------------------------------------
// What it calls in the rest of the game.

void LogPrintf(const char * szFormat, ...);
void UniFatal(const char * szMessage);
namespace Fog::Source::SFile {
BOOL __stdcall GetUseDirectCommand();
}
namespace Fog {
inline BOOL GetUseDirectCommand() {
    return Fog::Source::SFile::GetUseDirectCommand();
}
}
namespace Fog::Memory {
void * __fastcall AllocClientMemory(size_t nAllocSize, char * szFile, int32_t nLine, int32_t nNull);
BOOL __fastcall FreeClientMemory(void * pMemoryToFree, char * szFile, int32_t nLine, int32_t nNull);
}

// D2Lang and D2Win, for UniDrawString. A D2Lang character is one 16-bit unit.
struct Unicode {
    uint16_t wChar;
    Unicode() : wChar(0) {}
    static Unicode * toUnicode(Unicode * pDest, const char * szSrc, int nMax);
};
namespace D2Lang::Unicode::UNISYS {
uint16_t * __fastcall StringConvertCharToWchar(uint16_t * pwszBuffer, char * pszBuffer, int32_t nSize);
}
namespace D2Win::Src::D2WinFont {
void __fastcall D2WinFontDrawText(uint16_t * wMessage, int32_t nX, int32_t nY, int32_t dwColor, BOOL bMultiLineCenter);
int32_t __fastcall SetAndReturnLastFont(int32_t nFontId);
}
static_assert(sizeof(Unicode) == sizeof(uint16_t), "a D2Lang character is one 16-bit unit");
inline Unicode * Unicode::toUnicode(Unicode * pDest, const char * szSrc, int nMax) {
    D2Lang::Unicode::UNISYS::StringConvertCharToWchar((uint16_t *)pDest, (char *)szSrc, nMax);
    return pDest;
}
inline int D2Win_SetTextFont(int nFont) {
    return D2Win::Src::D2WinFont::SetAndReturnLastFont(nFont);
}
inline void D2Win_DrawText(const Unicode * wszText, int nX, int nY, int nColor, BOOL bCentered) {
    D2Win::Src::D2WinFont::D2WinFontDrawText((uint16_t *)wszText, nX, nY, nColor, bCentered);
}

