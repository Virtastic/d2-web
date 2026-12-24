#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2GameViewStrc;
struct D2UnitStrc;

namespace D2Client::GAME::View {

void __fastcall DrawCoordIsInCoord(int32_t nWorldX, int32_t nWorldY, uint8_t * pOutIntensity, uint8_t * pOutRed, uint8_t * pOutGreen, uint8_t * pOutBlue);
void __stdcall DrawLight();
void __stdcall Init();
uint8_t * __stdcall AllocByteTable(uint32_t nDim, int32_t nSteps);
uint8_t * * __stdcall AllocPalettePointerTable(uint32_t nDim, uint32_t nSteps);
uint8_t * * __stdcall AllocPalettePointerTable2(uint32_t nDim, int32_t nSteps);
void __stdcall InitLookupTables();
void __stdcall FreeDC6Images();
void __stdcall FreeLookupTables();
void __fastcall FreeGameView(struct D2GameViewStrc * pGameView);
void __fastcall SetFlag0x1(struct D2GameViewStrc * pGameView);
void __fastcall SetViewRectangleSize(struct D2GameViewStrc * pGameView, int32_t xLeft, int32_t yTop, int32_t xRight, int32_t yBottom);
void __fastcall GetViewRect(struct D2GameViewStrc * pGameView, int * pLeft, int * pTop, int * pRight, int * pBottom);
void __fastcall SetCenterXY(struct D2GameViewStrc * pGameView, uint32_t x, uint32_t y);
void __fastcall GetCenterXY(struct D2GameViewStrc * pGameView, int * nCenterX, int * nCenterY);
void __fastcall PrepareScene(struct D2GameViewStrc * pGameView, uint32_t nFlags);
void __stdcall GenerateRandomViewParams(int32_t nStarIndex, int32_t bRespawn);
void __stdcall DrawOverlayArcaneStars();
void __fastcall SetShake(int32_t nAmplitude, int32_t nFadeInMs, int32_t nHoldMs, int32_t nFadeOutMs);
BOOL __fastcall ShakeGetShake(int * pShakeX, int * pShakeY);
void __stdcall ShakeReset();
struct D2GameViewStrc * __stdcall AllocGameView();
void __fastcall ViewDraw2(struct D2GameViewStrc * pGameView);
void __fastcall ShakeAdjustCenterByShake(uint32_t * pCenterX, uint32_t * pCenterY);
// 2 internal functions (defined in .cpp)

} // namespace D2Client::GAME::View