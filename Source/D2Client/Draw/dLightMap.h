#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2LightMapStrc;
struct D2RoomStrc;
struct D2UnitStrc;

struct D2ColorInfo2 {
    D2ColorInfo2() = default;
    D2ColorInfo2(uint32_t v) { *reinterpret_cast<uint32_t*>(this) = v; }
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }
    D2ColorInfo2(char nIntensity, char nBlue, char nGreen, char nRed) : nIntensity(nIntensity), nBlue(nBlue), nGreen(nGreen), nRed(nRed) {}

    char nIntensity;
    char nBlue;
    char nGreen;
    char nRed;
};

#ifndef D2_DEFINED_D2LightMapCellStrc
#define D2_DEFINED_D2LightMapCellStrc
struct D2LightMapCellStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    int nCollisionGrid; // Collision flags: 1 = blocks player/missile
    uint8_t nCellIntensity; // Light intensity 0-255
    uint8_t nRed; // Red channel 0-255
    uint8_t nGreen; // Green channel 0-255
    uint8_t nBlue; // Blue channel 0-255
};

#endif // D2_DEFINED_D2LightMapCellStrc
union LIGHTMAP_ApplyStaticLightWithShadow_Slotm24 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    int nCoordYFar;
    uint32_t * pBufferRow;
};

union LIGHTMAP_ApplyStaticLightWithShadow_Slotm28 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    int nCoordXFar;
    uint32_t * pBufferCell;
};

// =============================================================================
// Global data (co-located with struct definitions)
// =============================================================================

namespace D2Client::Draw::LightMap {

extern D2LightMapCellStrc gaLightMapCells[2304];

// Client-side light-map activation callback. Iterates the gpLightMap linked list
// looking for dynamic (nLightType==2) entries. For each, resolves the owning unit (client- or server-side
// lookup via bUnknown flag) and checks whether the light radius edge (±nRadiusX>>3 cells in X and Y) touches
// pRoom via DungeonFindRoomGame. If the light bleeds into pRoom, marks bPixelMapReady=0 so the renderer will
// rebuild the pixel map for that room on the next frame.
void __fastcall ActCallbackFunc(struct D2RoomStrc * pRoom);
struct D2LightMapStrc * __fastcall AllocLightMap(struct D2UnitStrc * pUnit, int32_t nLightType, int32_t nDiameter, uint8_t nGamma, uint8_t nRed, uint8_t nGreen, uint8_t nBlue);
void __fastcall SetRadiusY(struct D2LightMapStrc * pLightMap, int32_t nValue);
void __fastcall SetRadius(struct D2LightMapStrc * pLightMap, int32_t nDiameter);
int32_t __fastcall GetRadiusX(struct D2LightMapStrc * pLightMap);
int ReturnThirtyTwo();
void __fastcall SetRGB(struct D2LightMapStrc * pLightMap, uint8_t nRed, uint8_t nGreen, uint8_t nBlue);
void __fastcall FreeLightMap(struct D2LightMapStrc * pLightMap);
void __fastcall CheckAndReset(struct D2LightMapStrc * pLightMap);
void __fastcall RoomGetAmbientLightColor(struct D2RoomStrc * pRoom, uint32_t * pIntensity, char * pRed, char * pGreen, char * pBlue, uint32_t bUseLevel);
void __stdcall InitFromPlayerAndRooms(uint32_t bForceBlack);
void __stdcall ClearToBlack();
void __stdcall BuildCollisionFlags();
int __stdcall GetQualityLevel();
void __stdcall dLightMapUpdate();
void __stdcall FreeAll();
// The list's head, for a renderer that reads the lights (pPrev goes on through them).
const struct D2LightMapStrc * __stdcall FirstLight();
// 11 internal functions (defined in .cpp)

} // namespace D2Client::Draw::LightMap