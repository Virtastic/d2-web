#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgTileDataStrc;
struct D2GameViewStrc;
struct D2SeedStrc;
struct D2Wall2CellStrc;

struct D2ColorInfo {
    D2ColorInfo() = default;
    D2ColorInfo(uint32_t v) { *reinterpret_cast<uint32_t*>(this) = v; }
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }
    D2ColorInfo(char nIntensity, char nGreen, char nBlue, char nRed) : nIntensity(nIntensity), nGreen(nGreen), nBlue(nBlue), nRed(nRed) {}

    char nIntensity;
    char nGreen;
    char nBlue;
    char nRed;
};

#ifndef D2_DEFINED_D2DrawFloorStrc
#define D2_DEFINED_D2DrawFloorStrc
struct D2DrawFloorStrc {
    bool bLowQuality;
    uint8_t field_0x1;
    uint8_t field_0x2;
    uint8_t field_0x3;
    uint32_t bIsPerspective;
    BOOL bWeatherSplashEnabled;
    int nRecordingRelated;
    int uWeatherRelated;
    uint32_t nLastSplashFrame;
    uint32_t nRecordingFrameRelated;
    struct D2SeedStrc * nRollSeed;
    uint32_t nWindowBorderType;
    struct D2GameViewStrc * pGameView;
    int bPerspectiveHasEffectOnSprite;
    int nMinTileX;
    int nMaxTileX;
    int nMinTileY;
    int nMaxTileY;
    int nX;
    int nY;
};

#endif // D2_DEFINED_D2DrawFloorStrc
#ifndef D2_DEFINED_D2GfxLightStrc
#define D2_DEFINED_D2GfxLightStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GfxLightStrc {
    D2GfxLightStrc() = default;
    D2GfxLightStrc(uint32_t v) { *reinterpret_cast<uint32_t*>(this) = v; }
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }
    D2GfxLightStrc(BYTE nIntensity, BYTE nRed, BYTE nGreen, BYTE nBlue) : nIntensity(nIntensity), nRed(nRed), nGreen(nGreen), nBlue(nBlue) {}

    BYTE nIntensity;
    BYTE nRed;
    BYTE nGreen;
    BYTE nBlue;
}; D2_PACKED_END

#endif // D2_DEFINED_D2GfxLightStrc
#ifndef D2_DEFINED_D2GfxLightExStrc
#define D2_DEFINED_D2GfxLightExStrc
#pragma pack(push, 1)
struct D2GfxLightExStrc {
    D2GfxLightStrc sLight;
    int nX;
    int nY;
};
#pragma pack(pop)

#endif // D2_DEFINED_D2GfxLightExStrc
namespace D2Client::GAME::Draw {

void __thiscall UpdateTileVisibilityBounds(struct D2DrawFloorStrc * pDrawFloor, struct D2DrlgTileDataStrc * pActSub18, int32_t nWorldX, int32_t nWorldY);
void __stdcall CalcRoofLightOrtho(struct D2GfxLightExStrc * pLightGrid, int32_t nScreenX, int32_t nScreenY, int32_t nTileX, int32_t nTileY, int32_t nIndoorFlag, int32_t nSplitSide, int32_t bBorderOnly);
void __stdcall CalcRoofLightPerspective(D2GfxLightExStrc * pLightGrid, int32_t nTileX, int32_t nTileY, int32_t nDepth, int32_t nSplitSide, int32_t bBorderOnly);
void __thiscall DrawFloorTile(struct D2DrawFloorStrc * pFloor, struct D2DrlgTileDataStrc * pTileData, void * pFilterFlag, int32_t nScreenX, int32_t nScreenY, int32_t nWorldX, int32_t nWorldY);
void __thiscall DrawEdgeFloorTile(struct D2DrawFloorStrc * pDrawFloor, int32_t nWorldX, int32_t nWorldY);
void __thiscall DrawSubTile(struct D2DrawFloorStrc * pDrawFloor, int32_t nTileX, int32_t nTileY, int32_t nStepX, int32_t nStepY);
void __thiscall DrawFloorByViewAndFloor(struct D2DrawFloorStrc * pDrawFloor, struct D2GameViewStrc * pGameView);
// Renders roof tiles for current game view with lighting intensity flags and alpha blending
void __fastcall DRoofDraw(struct D2GameViewStrc * pGameView);
void __fastcall DFloorDraw(struct D2GameViewStrc * pGameView);
void __stdcall DInitWallDraw();
// Draws all wall tiles in DRLG with alpha blending. Iterates wall tile linked list, applies alpha fading
// effects, checks viewport clipping, calls DrawTransWallTile for blended tiles.
void __stdcall Wall2DrawWallTilesWithAlpha(struct D2Wall2CellStrc * pWall2Cell, uint32_t eRenderPass, struct D2GameViewStrc * pCameraView);
void __fastcall DWallPass(struct D2GameViewStrc * pGameView);
void __fastcall UnderFloor(struct D2GameViewStrc * pGameView);
void __fastcall DShadowPass(struct D2GameViewStrc * pGameView);
// 5 internal functions (defined in .cpp)

} // namespace D2Client::GAME::Draw