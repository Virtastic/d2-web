#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Dungeon/Dungeon.h"

// Forward declarations
struct D2DrlgAnimTileGridStrc;
struct D2DrlgTileLinkStrc;

#ifndef D2_DEFINED_D2DrlgTileGridStrc
#define D2_DEFINED_D2DrlgTileGridStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgTileGridStrc {
    struct D2DrlgTileLinkStrc * pMapLinks; // Linked list of tile links (wall/floor classification). In warp nodes: struct D2RoomExStrc* target room
    struct D2DrlgAnimTileGridStrc * pAnimTiles; // Linked list of animated tile grids. In warp nodes: pNext for linked list
    int nWalls; // Current wall tile write index (used during tile creation)
    int nFloors; // Current floor tile write index (used during tile creation)
    int nShadows; // Current shadow/roof tile write index (used during tile creation). In warp nodes: warp destination ID
    D2DrlgRoomTilesStrc sRoomTiles; // Wall tile data array (0x30 bytes per element)
}; D2_PACKED_END

#endif // D2_DEFINED_D2DrlgTileGridStrc