#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/Game/Wall2.h"

#ifndef D2_DEFINED_D2Wall2CellStrc
#define D2_DEFINED_D2Wall2CellStrc
struct D2Wall2CellStrc {
    uint32_t dwFlags; // cleared by CollectRoomTilesAndUnits; sAddWallTile/AddLowerWallTile set bit 2
    uint8_t field_0x4;
    uint8_t field_0x5;
    uint8_t field_0x6;
    uint8_t field_0x7;
    int32_t nGridIsoX;
    int32_t nGridIsoY;
    struct D2Wall2DrawEntryStrc * pShadowPassList; // units, shadow-pass tiles and unit shadows; sInsertUnitDraw/InsertUnitShadowDraw/AddShadowPassTile append, dShadowPass walks
    struct D2Wall2DrawEntryStrc * pWallList; // sAddWallTile appends; dWallPass and Wall2DrawWallTilesWithAlpha walk
    struct D2Wall2DrawEntryStrc * pUnitBelowList; // sInsertUnitDrawBelow appends
    struct D2Wall2DrawEntryStrc * pRoofPassList; // sAddRoofTile (tile type 0xf) inserts sorted; dRoofDraw walks
    struct D2Wall2DrawEntryStrc * pUnderFloorList; // sAddLowerWallTile (tile types 0x10..0x13) inserts sorted; sWall2DrawUnderFloorTiles walks
};

#endif // D2_DEFINED_D2Wall2CellStrc
#ifndef D2_DEFINED_D2Wall2DrawListStrc
#define D2_DEFINED_D2Wall2DrawListStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2Wall2DrawListStrc {
    uint32_t dwWall2PassMask; // pass mask: bit0 under-floor (AddLowerWallTile), bit1 roof (AddRoofTile), bit3 shadow pass (AddShadowPassTile/InsertUnitDraw)
    D2Wall2DrawEntryStrc aWall2Entries[3000]; // draw-entry pool; every WALL2_Add*/Insert* takes aWall2Entries[nWall2EntryCount++] while it is < 3000
    uint32_t nWall2EntryCount; // entries used; BuildSceneDrawList zeroes it
    int nWall2GridOriginX; // iso X of cell 0 (sIsInDrawGrid subtracts it)
    int nWall2GridOriginY; // iso Y of cell 0
    struct D2Wall2CellStrc * pWall2; // nWall2GridDim*nWall2GridDim cells, (re)allocated by sAllocDrawList
    int nWall2CellCount; // cell count of the current pWall2 allocation; sAllocDrawList reallocates when it changes
    int32_t nWall2GridDim; // grid side: view width/0xa0 + 0xb + view height/0x50
    int nWall2GridWidth; // view width/0xa0 + 0xb
    int nWall2GridHeight; // view height/0x50 + 0xc
}; D2_PACKED_END

#endif // D2_DEFINED_D2Wall2DrawListStrc
#ifndef D2_DEFINED_D2GameViewStrc
#define D2_DEFINED_D2GameViewStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GameViewStrc {
    uint32_t nFlags;
    tagRECT pView;
    tagRECT rcExtendedView;
    int nCenterX;
    int nCenterY;
    uint8_t * * pPalPointerTable32x8;
    uint8_t * pPalByteTable32x16;
    uint8_t * pPalByteTable16x32;
    D2Wall2DrawListStrc sWall2; // wall2 draw list: pass mask, 3000-entry pool, count and the cell grid. sIsInDrawGrid and the Add*/Insert* helpers take &sWall2 and reach the grid fields through it
}; D2_PACKED_END

#endif // D2_DEFINED_D2GameViewStrc