#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

namespace D2Common::Drlg::Transform {

void __stdcall CoordsMapToScreen(int32_t * pX, int32_t * pY);
void __stdcall MapWorldToScreenCoords(int32_t * pX, int32_t * pY);
void __stdcall CoordsMiniMapToScreen(int32_t * pX, int32_t * pY);
void __stdcall OrthToIsoCoordsDiv160(int32_t nX, int32_t nY, int32_t * pX, int32_t * pY);
void __stdcall OrthToIsoCoordsDiv32(int32_t nX, int32_t nY, int32_t * pX, int32_t * pY);
void __stdcall ScreenToWorldShift5(int32_t * pX, int32_t * pY);
void __stdcall CoordsRoomToWorld(int32_t * pX, int32_t * pY);
// Converts world coordinates to screen tile coordinates
// using the isometric transform. Computes pX = (2*Y + X) / 0xA0 and pY = (2*Y - X) / 0xA0. The 0xA0 (160)
// divisor corresponds to the tile dimension. From Drlg.cpp transform utilities.
void __stdcall CoordsScreenToWorldTile(int32_t * pX, int32_t * pY);
void __stdcall SizeMiniMapToScreen(int32_t nWidth, int32_t nHeight, int32_t * pX, int32_t * pY);
void __stdcall SizeMapToScreen(int32_t nWidth, int32_t nHeight, int32_t * pX, int32_t * pY);
void __stdcall SizeRoomToWorld(int32_t nWidth, int32_t nHeight, int32_t * pX, int32_t * pY);
void __stdcall SizeWorldToRoom(int32_t nWidth, int32_t nHeight, int32_t * pX, int32_t * pY);
void __stdcall ScreenToWorldNoShift(int32_t * pX, int32_t * pY);

} // namespace D2Common::Drlg::Transform