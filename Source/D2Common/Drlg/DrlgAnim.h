#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgGridStrc;
struct D2DrlgTileDataStrc;
struct D2RoomExStrc;

#ifndef D2_DEFINED_D2DrlgAnimTileGridStrc
#define D2_DEFINED_D2DrlgAnimTileGridStrc
struct D2DrlgAnimTileGridStrc {
    struct D2DrlgTileDataStrc * * ppTileData; // Array of tile data pointers (one per animation frame)
    int nFrames; // Number of animation frames
    int nCurrentFrame; // Current animation frame index
    int nFrameStep; // per-tick frame advance (8.8) added to nCurrentFrame by AnimateTile; AllocAnimatedTiles third argument, 0x50 when zero
    struct D2DrlgAnimTileGridStrc * pNext; // Next animated tile in linked list
};

#endif // D2_DEFINED_D2DrlgAnimTileGridStrc
namespace D2Common::Drlg::DrlgAnim {

// Scans every cell in the room's grid,
// looks up the tile in all tile projects, and for any tile whose library flags include bit 0x100 (animated)
// adds (matchCount-1) to the floor, wall, or roof animated tile counters in pRoomTiles and sets the
// animated-room flag 0x8000000 on pRoomEx.
void __fastcall CountAnimTilesFromGrid(struct D2RoomExStrc * pRoomEx, struct D2DrlgGridStrc * pGrid, struct D2DrlgGridStrc * pOrientGrid, int32_t pUnused, int nKillEdgeX, int nKillEdgeY);
void __fastcall AnimateTiles(struct D2RoomExStrc * pRoomEx);
// Wrapper calling AllocAnimatedTiles for wall/floor/shadow.
void __fastcall AllocAnimTiles(struct D2RoomExStrc * pRoomEx, int nFrameStep, struct D2DrlgGridStrc * pWallGrids, int nUnused1, struct D2DrlgGridStrc * pFloorGrids, int nUnused2, struct D2DrlgGridStrc * pRoofGrids);
int __fastcall GetOrientationFromIndex(int nAnimIndex);
int __fastcall MapTileType(int nAnimIndex);
// 1 internal function (defined in .cpp)

} // namespace D2Common::Drlg::DrlgAnim