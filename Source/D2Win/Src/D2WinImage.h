#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ControlMsg;
struct D2GfxDataStrc;
struct D2WinImage;
struct D2WinImageEx;
struct D2WinImageHitArea;
struct D2WinTextBox;
struct DC6;
typedef uint32_t DRAWMODE;
#ifndef D2_DEFINED_FN_Key
#define D2_DEFINED_FN_Key
typedef BOOL (__stdcall *Key)(struct D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_OnPress
#define D2_DEFINED_FN_OnPress
typedef BOOL (__stdcall *OnPress)(struct D2ControlMsg * pControlMsg);
#endif

struct D2GfxNinePatchCoordsStrc {
    int nScreenX[4]; // 4 screen X boundaries: left, left+scrollX, right-scrollX, right
    int nScreenY[4]; // 4 screen Y boundaries: top, top+scrollY, bottom-scrollY, bottom
    int nVScale[4]; // 4 V-axis UV scale values: 0, scrollY, 0x100-scrollY, 0x100
    int nUScale[4]; // 4 U-axis UV scale values: 0, scrollX, 0x100-scrollX, 0x100
};

#ifndef D2_DEFINED_D2GfxTileRectStrc
#define D2_DEFINED_D2GfxTileRectStrc
struct D2GfxTileRectStrc {
    int nX0; // Left screen X
    int nX1; // Right screen X
    int nY0; // Top screen Y
    int nY1; // Bottom screen Y
};

#endif // D2_DEFINED_D2GfxTileRectStrc
namespace D2Win::Src::D2WinImage {

void __fastcall SetTextW(::D2WinTextBox * pTextBox, uint16_t * wszText);
BOOL __stdcall SetPosition(::D2WinImage * pImage, int32_t nPosX, int32_t nPosY);
BOOL __stdcall SetFrame(::D2WinImage * pImage, int32_t nFrame);
BOOL __stdcall SetDrawModeSolid(::D2WinImage * pImage, DRAWMODE eDrawModeIgnored);
int __stdcall GetFrameCount(::D2WinImage * pImage);
BOOL __fastcall Draw(::D2WinImage * pImage);
BOOL __fastcall Draw(struct D2WinImageEx * pImageEx);
BOOL __stdcall Push(struct D2ControlMsg * pControlMsg);
::D2WinImage * __fastcall D2WinImage(int32_t nPosX, int32_t nPosY, int32_t nSizeX, int32_t nSizeY, struct DC6 * pDC6, OnPress pfnOnPress, struct D2WinImageHitArea * pHitAreas, ::Key pKey);
BOOL __fastcall FormsFreeD2WinImage(::D2WinImage * pWinImage);
BOOL __fastcall FormsFreeD2WinImageEx(struct D2WinImageEx * pWinImageEx);
struct D2WinImageEx * __fastcall CreateImageEx(int32_t nPosX, int32_t nPosY, int32_t nSizeX, int32_t nSizeY, struct DC6 * pDC6, int32_t nBorderX, int32_t nBorderY);
// 1 internal function (defined in .cpp)

} // namespace D2Win::Src::D2WinImage