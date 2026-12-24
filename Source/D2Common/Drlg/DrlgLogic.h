#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgCoordListStrc;
struct D2DrlgGridStrc;
struct D2DrlgTileDataStrc;
struct D2DrlgVertexStrc;
struct D2PoolManagerStrc;
struct D2RoomCoordListStrc;
struct D2RoomExStrc;

#ifndef D2_DEFINED_D2DrlgCoordIndexCtxStrc
#define D2_DEFINED_D2DrlgCoordIndexCtxStrc
struct D2DrlgCoordIndexCtxStrc {
    struct D2RoomExStrc * pRoomEx;
    struct D2DrlgGridStrc * pCoordGrid;
    struct D2DrlgGridStrc * pOrientGrid;
    struct D2DrlgGridStrc * nReserved0C; // zeroed, no reader found
    struct D2DrlgGridStrc * pFloorFlagsGrid;
    struct D2DrlgGridStrc * pFloorGrid;
    int32_t nCoordIndex; // in/out counter
    uint32_t dwCoordFlags;
};

#endif // D2_DEFINED_D2DrlgCoordIndexCtxStrc
namespace D2Common::Drlg::DrlgLogic {

void __fastcall FreeDrlgCoordList(struct D2RoomExStrc * pRoomEx);
void __fastcall InitDrlgCoordList(struct D2RoomExStrc * pRoomEx, int nMatchIndex, int nNewIndex, int bNode);
int __fastcall IsPlainWallTile(struct D2DrlgTileDataStrc * pTileData);
void __stdcall SetGridWallFlags(struct D2RoomExStrc * pRoomEx, struct D2DrlgGridStrc * pGrid);
// Reads grid flags at each tile position and stores them in the tile entry.
void __stdcall FillTileGridFlags(struct D2RoomExStrc * pRoomEx);
void __stdcall BuildCoordRegions(struct D2RoomExStrc * pRoomEx, struct D2DrlgCoordListStrc * pCoordList);
void __fastcall AllocDrlgCoordList(struct D2RoomExStrc * pRoomEx);
int32_t __fastcall GetGridIndex(struct D2RoomExStrc * pRoomEx, int32_t nX, int32_t nY);
// Converts subtile coords to world coords and looks up coord list entry.
struct D2RoomCoordListStrc * __fastcall GetCoordListFromSubtilePos(struct D2RoomExStrc * pRoomEx, int32_t nX, int32_t nY);
struct D2RoomCoordListStrc * __fastcall GetCoordList(struct D2RoomExStrc * pRoomEx);
// Allocates D2DrlgCoordListStrc, builds grid, populates coord list.
void __fastcall BuildRoomCoordList(struct D2RoomExStrc * pRoomEx, struct D2DrlgGridStrc * nOrientGridFlags, struct D2DrlgGridStrc * nFloorGridFlags, struct D2DrlgGridStrc * pGrid);
// 7 internal functions (defined in .cpp)

} // namespace D2Common::Drlg::DrlgLogic