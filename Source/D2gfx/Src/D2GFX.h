#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2GamePalShiftGreenBloodStrc;
struct D2GfxDataStrc;
struct D2GfxHelperStrc;
struct D2GfxLightExStrc;
struct D2GfxLightStrc;
struct D2GfxSettingsStrc;
struct D2GfxTileRectStrc;
struct D2SmackerContextStrc;
struct D2TileLibraryEntryStrc;
typedef uint32_t DRAWMODE;
typedef uint32_t GLOBALPALLETE;
typedef int32_t eD2RendererMode;
#ifndef D2_DEFINED_FN_fnBinkFrameCallback
#define D2_DEFINED_FN_fnBinkFrameCallback
typedef void (__stdcall *fnBinkFrameCallback)();
#endif
#ifndef D2_DEFINED_FN_fpEndScene1
#define D2_DEFINED_FN_fpEndScene1
typedef BOOL (__fastcall *fpEndScene1)();
#endif
#ifndef D2_DEFINED_FN_fpEndScene2
#define D2_DEFINED_FN_fpEndScene2
typedef BOOL (__fastcall *fpEndScene2)();
#endif

typedef struct _devicemodeA DEVMODEA;

typedef struct tagWNDCLASSA WNDCLASSA;

D2_PACKED_BEGIN struct __attribute__((packed)) _AppBarData {
    DWORD cbSize;
    HWND hWnd;
    UINT uCallbackMessage;
    UINT uEdge;
    RECT rc;
    LPARAM lParam;
}; D2_PACKED_END

#ifndef D2_DEFINED_D2RendererFunctionsStrc
#define D2_DEFINED_D2RendererFunctionsStrc
struct D2RendererFunctionsStrc {
    BOOL (__fastcall *nfpInitialize)(HINSTANCE);
    BOOL (__fastcall *nfpInitPerspective)(struct D2GfxSettingsStrc *, ::D2GfxHelperStrc *);
    BOOL (__fastcall *nfpRelease)();
    BOOL (__fastcall *nfpCreateWindow)(HWND, int);
    BOOL (__stdcall *nfpDestroyWindow)();
    void (__fastcall *nfpEndCutScene)(HWND, int, int);
    BOOL (__fastcall *nfpBeginScene)(BOOL, BYTE, BYTE, BYTE);
    BOOL (__fastcall *fpEndScene1)();
    BOOL (__fastcall *fpEndScene2)();
    BOOL (__fastcall *nfpResizeWindow)(HWND, BOOL);
    BOOL (__fastcall *nfpGetBackBuffer)(BYTE *);
    BOOL (__fastcall *nfpActivateWindow)(BOOL);
    BOOL (__fastcall *nfpSetOption)(int, intptr_t); // nValue is a value or an out pointer, by option
    BOOL (__stdcall *nfpBeginCutScene)();
    void (__fastcall *nfpPlayCutScene)(char *, int, fnBinkFrameCallback);
    BOOL (__fastcall *nfpCheckCutScene)();
    void (__fastcall *nfpDecodeSmacker)(char *, struct D2SmackerContextStrc *, int);
    void (__fastcall *nfpPlayerSmacker)(struct D2SmackerContextStrc *);
    void (__fastcall *nfpCloseSmacker)(struct D2SmackerContextStrc *);
    int * (__fastcall *nfpGetRenderStatistics)();
    int (__fastcall *nfpGetScreenSize)(int *, int *);
    void (__fastcall *nfpUpdateScaleFactor)(int);
    void (__fastcall *nfpSetGamma)(int);
    int (__fastcall *nfpCheckGamma)();
    void (__fastcall *nfpSetPerspectiveScale)(int, int);
    void (__fastcall *nfpAdjustPerspectivePosition)(int, int, int, int *, int *);
    void (__fastcall *nfpPerspectiveScalePosition)(int, int, int, int *, int *, BOOL);
    void (__fastcall *nfpSetDefaultPerspectiveFactor)();
    void (__fastcall *nfpSetPalette)(LPPALETTEENTRY);
    void (__fastcall *nfpSetPaletteTable)(BYTE * *);
    void (__fastcall *nfpSetGlobalLight)(int, int, int);
    void (__fastcall *nfpDrawGroundTile)(struct D2TileLibraryEntryStrc *, struct D2GfxLightExStrc *, int, int, int, int, BYTE, int, void *);
    void (__fastcall *nfpDrawPerspectiveImage)(struct D2GfxDataStrc *, int, int, DWORD, int, int, BYTE *);
    BOOL (__fastcall *nfpDrawImage)(struct D2GfxDataStrc *, int, int, DWORD, int, BYTE *);
    void (__fastcall *nfpDrawShiftedImage)(struct D2GfxDataStrc *, int, int, DWORD, DRAWMODE, GLOBALPALLETE);
    void (__fastcall *nfpDrawVerticalCropImage)(struct D2GfxDataStrc *, int, int, int, int, int);
    void (__fastcall *nfpDrawShadow)(struct D2GfxDataStrc *, int, int);
    void (__fastcall *nfpDrawImageFast)(struct D2GfxDataStrc *, int, int, BYTE);
    void (__fastcall *nfpDrawClippedImage)(struct D2GfxDataStrc *, int, int, void *, int);
    BOOL (__fastcall *nfpDrawWallTile)(struct D2TileLibraryEntryStrc *, int, int, struct D2GfxLightStrc *, int);
    BOOL (__fastcall *nfpDrawTransWallTile)(struct D2TileLibraryEntryStrc *, int, int, struct D2GfxLightStrc *, int, BYTE);
    BOOL (__fastcall *nfpDrawShadowTile)(struct D2TileLibraryEntryStrc *, int, int, int, int);
    void (__fastcall *nfpDrawRect)(RECT *, BYTE);
    void (__fastcall *nfpDrawRectEx)(RECT *, BYTE);
    void (__fastcall *nfpDrawSolidRect)(RECT *, BYTE);
    void (__fastcall *nfpDrawSolidSquare)(POINT *, BYTE, BYTE);
    void (__fastcall *nfpDrawSolidRectEx)(int, int, int, int, BYTE, DRAWMODE);
    void (__fastcall *nfpDrawSolidRectAlpha)(int, int, int, int, DWORD, BYTE);
    void (__fastcall *nfpDrawLine)(int, int, int, int, BYTE, BYTE);
    void (__fastcall *nfpClearScreen)(BOOL);
    void (__fastcall *nfpDrawString)(int, int, char *, va_list);
    void (__fastcall *nfpDrawLight)(DWORD *, DWORD *, int, int);
    void (__fastcall *nfpDebugFillBackBuffer)(int, int);
    void (__fastcall *nfpClearCaches)();
};

#endif // D2_DEFINED_D2RendererFunctionsStrc
namespace D2gfx::D2GFX {

BOOL __stdcall GetPerspectiveCapableForPerspectiveItem();
BOOL __stdcall CheckGammaForGammaItem();
BOOL __stdcall Release();
DWORD __stdcall GetResolutionMode();
BOOL __stdcall GetPerspectiveCapable();
BOOL __stdcall GetFixAspect();
void __stdcall SetPerspectiveCapable(BOOL bResult);
uint32_t __stdcall IsPerspectiveActive();
void __stdcall SetPerspective(BOOL bPerspective);
void __stdcall SetBlendedShadows(BOOL bResult);
BOOL __stdcall GetLowQuality();
void __stdcall SetLowQuality(BOOL bResult);
void __stdcall SetGamma(DWORD dwGamma);
BOOL __stdcall CheckGamma();
void __stdcall EnableVSync();
void __stdcall DisableFixAspect();
DWORD * __stdcall GetRenderStatistics();
void __fastcall SetOverlayMode(DWORD dwMode);
BOOL __fastcall SetOption(int32_t nOption, intptr_t nValue);
BOOL __stdcall Init(HINSTANCE hInstance, WNDPROC pfWndProc, eD2RendererMode eRenderedMode, BOOL bWindowed);
BOOL __stdcall ToggleLowQuality();
void __stdcall GetWindowSizeByResolutionMode(int32_t nResolutionMode, int * nWidth, int * nHeight);
BOOL __stdcall D2GfxCreateWindow(BOOL bWindowed, int32_t nResolution);
BOOL __stdcall D2GfxDestroyWindow();
void __stdcall OnActivationChange(BOOL bActive);
HWND __stdcall GetHwnd();
int32_t __stdcall GetScreenSize(int * pWidth, int * pHeight);
void __stdcall UpdateOSCursorVisibilty(int32_t shouldHide);
uint32_t __stdcall IsFullscreen();
BOOL __stdcall ResizeWindow(int32_t nResolution, BOOL bForceResize);
BOOL __stdcall UpdateWindowSize(int32_t nResolutionMode);
BOOL __stdcall BeginCutScene();
void __stdcall PlayCutScene(char * szFile, int32_t nResolution, void * pfFrame);
BOOL __stdcall CheckCutScene();
void __stdcall DecodeSmacker(char * szSmacker, struct D2SmackerContextStrc * pBuffer, int32_t nVersion);
void __stdcall PlayerSmacker(struct D2SmackerContextStrc * pContext);
void __stdcall CloseSmacker(struct D2SmackerContextStrc * pContext);
void ResetViewport();
void __stdcall EndCutScene2();
int32_t __stdcall EndCutSceneReturnSceneState();
void __stdcall EndCutScene(int32_t nResolution);
BOOL __stdcall BeginScene(BOOL bClear, DWORD nRed, DWORD nGreen, DWORD nBlue);
BOOL __stdcall EndScene();
BOOL __stdcall GetBackBuffer(BYTE * pBuffer);
uint32_t __stdcall IsWindowActive();
void __stdcall DrawRect(RECT * pRect, BYTE nPaletteIndex);
void __stdcall DrawRectEx(RECT * pRect, BYTE nPaletteIndex);
void __stdcall DrawSolidRectEx(int32_t nXStart, int32_t nYStart, int32_t nXEnd, int32_t nYEnd, BYTE nColor, DRAWMODE nDrawMode);
void __stdcall DrawSolidRectAlpha(int32_t nXStart, int32_t nYStart, int32_t nXEnd, int32_t nYEnd, DWORD dwColor, DWORD nAlpha);
void __stdcall DrawLine(int32_t nXStart, int32_t nYStart, int32_t nXEnd, int32_t nYEnd, BYTE nColor, BYTE nAlpha);
void __stdcall ClearScreen(BOOL bPartial);
void __stdcall SetPalette(LPPALETTEENTRY pPalette);
void __stdcall SetPaletteTable(BYTE * * ppPaletteTable);
void __stdcall SetGlobalLight(int nRed, int nGreen, int nBlue);
void __stdcall DrawPerspectiveImage(struct D2GfxDataStrc * pData, int32_t nPosX, int32_t nPosY, DWORD dwGamma, int32_t nDrawMode, int32_t nScreenMode, BYTE * pPalette);
BOOL __stdcall DrawImage(struct D2GfxDataStrc * pGfxData, int32_t nPositionX, int32_t nPositionY, int32_t dwGamma, DRAWMODE eDrawMode, struct D2GamePalShiftGreenBloodStrc * pPalette);
void __stdcall DrawShiftedImage(struct D2GfxDataStrc * pDC6Context, int32_t nPositionX, int32_t nPositionY, int32_t dwGamma, DRAWMODE eMode, GLOBALPALLETE nGlobalPaletteShift);
void __stdcall DrawVerticalCropImage(struct D2GfxDataStrc * pDC6Context, int32_t nPositionX, int32_t nPositionY, int32_t nPercentHideFromBottom, int32_t nPercentShowFromBottom, DRAWMODE nDrawMode);
void __stdcall DrawSprite6(struct D2GfxDataStrc * pDC6Context, int32_t nPosX, int32_t nPosY, struct D2GfxTileRectStrc * pClipRect, int32_t nDrawMode);
void __stdcall DrawShadow(struct D2GfxDataStrc * pDC6Context, int32_t nPositionX, int32_t nPositionY);
void __stdcall DrawImageColoredShape(struct D2GfxDataStrc * pDC6Context, int32_t nPositionX, int32_t nPositionY, BYTE nPaletteIndex);
void __stdcall UpdateScaleFactor();
int32_t __stdcall GetScaleFactor();
void __stdcall SetDefaultScaleFactor();
void __stdcall SetPerspectiveScale(int32_t nXScale, int32_t nYScale);
uint32_t __stdcall IsInPerspectiveBounds(int32_t nXpos, int32_t nYpos);
void __stdcall AdjustPerspectivePosition(int32_t nXpos, int32_t nYpos, int32_t nBais, int * pXAdjust, int * pYAdjust);
void __stdcall PerspecitveScalePosition(int32_t nXpos, int32_t nYpos, int32_t nAngle, int * pXpos, int * pYpos, BOOL bOrder);
void __stdcall SetDefaultPerspectiveFactor();
void DrawString(int32_t nProbablyX, int32_t nProbablyY, char * szFormatString, ...);
void __stdcall DrawLight(DWORD * pLight, DWORD * pPlayerLight, int32_t nXpos, int32_t nYpos);
void __stdcall DrawGroundTile(struct D2TileLibraryEntryStrc * pTile, struct D2GfxLightExStrc * pLight, int32_t nPosX, int32_t nPosY, int32_t nWorldXpos, int32_t nWorldYpos, BYTE nAlpha, int32_t nScreenPanels, void * pTileData);
BOOL __stdcall DrawWallTile(struct D2TileLibraryEntryStrc * pTile, int32_t nPosX, int32_t nPosY, struct D2GfxLightStrc * pLight, int32_t nScreenPanels);
BOOL __stdcall DrawTransWallTile(struct D2TileLibraryEntryStrc * pTile, int32_t nPosX, int32_t nPosY, struct D2GfxLightStrc * pLight, int32_t nScreenPanels, BYTE nAlpha);
BOOL __stdcall DrawShadowTile(struct D2TileLibraryEntryStrc * pTile, int32_t nPosX, int32_t nPosY, int32_t nDrawMode, int32_t nScreenPanels);
void ResetViewportThunk();
int __stdcall ReturnZero(int nUnused, int nUnused2, int nUnused3);
void __stdcall HideOSCursor();
void __stdcall ShowOSCursor();
void __stdcall DrawHideTaskbarAppBars();
double CalcGammaRamp();
void __stdcall DrawSolidRect(RECT * pRect, BYTE nPaletteIndex);
void __stdcall DrawSolidSquare(POINT * pPoint, BYTE nSize, BYTE nPaletteIndex);
void __fastcall DrawTileSimple(uint8_t * pbSrcBase, uint8_t * pbDstBase, uint8_t * pbPaletteRow);
void __fastcall DrawTileAdvanced(uint8_t * pbSrcBase, uint8_t * pbDstBase, int32_t nLightAccumX, int32_t nLightStepX, int32_t nLightAccumY, int32_t nLightStepY);
void __fastcall DrawWallTileBasic(uint8_t * pbTileData, uint8_t * pbDstRow, uint8_t * pbPaletteRow, int32_t nRowsLeft);
void __fastcall DrawWallTileWithPerspective(uint8_t * pbTileData, uint8_t * pbDstRow, int32_t nLightAccumX, int32_t nLightStepX, int32_t nLightAccumY, int32_t nLightStepY, int32_t nRowsLeft, int32_t byShift);
void __fastcall DrawGroundTileBasic(int32_t nClipOriginX, int32_t nScreenYStart, uint8_t * pbTileData, uint8_t * pbDstRow, uint8_t * pbPaletteRow, int32_t nRowCount);
void __fastcall DrawGroundTileWithPerspective(int32_t nClipOriginX, int32_t nScreenYStart, uint8_t * pbTileData, uint8_t * nDstRowBase, int32_t nLightAccumX, int32_t nLightStepX, int32_t nLightAccumY, int32_t nLightStepY, int32_t nRowCount, int32_t byShift);
void __stdcall InitLineBuffer();
void __fastcall FillYBufferFast(int32_t nScreenWidth, int32_t nScreenHeight);
void __fastcall PaletteInitColorLookupTables(BYTE * * ppPaletteTable);
void __stdcall InitWindowSize();
void StaticInitGpszWindowClassName();
void StaticInitWindowClassName();
void StaticInitGpszWindowTitle();

} // namespace D2gfx::D2GFX