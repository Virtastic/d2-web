#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2GfxLightExStrc;
struct D2GroundSubTileStrc;
struct D2TileLibraryEntryStrc;

namespace D2gfx {

void __fastcall DrawVisTile(uint8_t * pbTileData, int32_t nScreenX, int32_t nScreenY);
// Stack-slot reuse: with perspective on, the low byte of the pCoords slot caches the first byte read through pCoords (tested against 0xf8).
void __fastcall DrawWallTile(uint8_t * pTileData, int32_t nScreenX, int32_t nScreenY, int32_t * pnLightCorners);
void __fastcall DrawBlendedVisTile(uint8_t * pTileData, int32_t nScreenX, int32_t nScreenY, uint8_t nAlpha);
void __fastcall DrawRoofTile(uint8_t * pTileData, int32_t nScreenX, int32_t nScreenY, int * pCoords, uint8_t nAlpha);
void __fastcall DrawGroundTile(struct D2TileLibraryEntryStrc * nTileBlockPtr, int32_t nScreenX, int32_t nScreenY, struct D2GfxLightExStrc * nLightTablePtr);
void __fastcall FillYBufferTable(void * ppvBits, int32_t nWidth, int32_t nHeight, int32_t nCookie);
void __stdcall ClearYBuffer();
void __fastcall DrawDrawWallTileWithLighting(uint8_t * nTileDataPtr, int32_t nScreenX, int32_t nScreenY, uint8_t nLightLevel);
void __fastcall DrawGroundTileDispatch1(struct D2GroundSubTileStrc * pSubTile, uint8_t * pDst, uint8_t byLightVal);
void __fastcall DrawGroundTileDispatch2(struct D2GroundSubTileStrc * nSubTilePtr, uint8_t * pDst, int * pLightCorners);
void __fastcall DrawGroundTileWithLight(struct D2GroundSubTileStrc * pSubTile, int32_t nScreenX, int32_t nScreenY, uint8_t * pDstBase, uint8_t nLightVal);
void __fastcall DrawGroundTileWithPerspectiveLight(struct D2GroundSubTileStrc * pSubTile, int32_t nScreenX, int32_t nScreenY, uint8_t * pDstBase, int * pLightCorners);
void __stdcall InitRenderFuncs();
void Unknown1();

} // namespace D2gfx