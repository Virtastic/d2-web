#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/D2SeedStrc.h"
#include "Source/D2Common/Drlg/D2DrlgCoordsStrc.h"
#include "Source/D2Common/Drlg/D2DrlgGridStrc.h"

// Forward declarations
struct D2DrlgLevelStrc;
struct D2DrlgOrthStrc;
struct D2DrlgOutdoorRoomStrc;
struct D2DrlgPresetRoomStrc;
struct D2DrlgRoomExRoomTileNodeStrc;
struct D2DrlgTileGridStrc;
struct D2PresetUnitStrc;
struct D2RoomCoordListStrc;
struct D2RoomStrc;

#ifndef D2_DEFINED_D2DrlgCoordListStrc
#define D2_DEFINED_D2DrlgCoordListStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgCoordListStrc {
    int eFlags; // Bit 0: simple/single coord, Bit 1: has grids allocated
    int nListSize; // Number of D2RoomCoordListStrc entries
    D2DrlgGridStrc sOrientationGrid; // Grid for wall/orientation indices
    D2DrlgGridStrc sCoordIndexGrid; // Grid mapping subtile positions to coord regions
    struct D2RoomCoordListStrc * pCoord; // Array of room coord list entries (size = nListSize)
}; D2_PACKED_END

#endif // D2_DEFINED_D2DrlgCoordListStrc
#ifndef D2_DEFINED_D2DrlgRoomExDataUnion
#define D2_DEFINED_D2DrlgRoomExDataUnion
union D2DrlgRoomExDataUnion {
    operator uintptr_t() const { return *reinterpret_cast<const uintptr_t*>(this); }

    struct D2DrlgOutdoorRoomStrc * pRoomExDataOutdoorRoom; // nPresetType == 1: outdoor room (AllocOutdoorRoomData)
    struct D2DrlgPresetRoomStrc * pRoomExDataPreset; // nPresetType == 2: maze and preset rooms
};

#endif // D2_DEFINED_D2DrlgRoomExDataUnion
#ifndef D2_DEFINED_D2RoomExStrc
#define D2_DEFINED_D2RoomExStrc
#pragma pack(push, 1)
struct D2RoomExStrc {
    struct D2DrlgOrthStrc * pOrth; // struct D2DrlgOrthStrc* - linked list of orthogonal room connections
    int nSeed; // Initial seed value
    struct D2RoomExStrc * * ppDrlgRoomsExNear; // struct D2RoomExStrc** - array of near room pointers
    uint16_t awRoomsInList[4]; // Max near rooms array capacity
    D2SeedStrc sSeed; // Room seed (nSeedLow + nSeedHigh)
    struct D2RoomExStrc * pStatusNext; // Forward link in activation priority doubly-linked list
    D2DrlgRoomExDataUnion pRoomExData; // struct D2DrlgOutdoorRoomStrc* for outdoor rooms (nPresetType==1), struct D2DrlgPresetRoomStrc* for maze and preset rooms (nPresetType==2)
    struct D2RoomExStrc * pRoomExNext; // Next room in level list
    int eRoomExFlags; // D2DrlgRoomFlags bitmask
    int nDrlgRoomsExNearCount; // Number of near rooms
    struct D2RoomStrc * pRoom; // Active room (struct D2RoomStrc*), NULL when not tiled
    D2DrlgCoordsStrc sCoords; // Room coordinates: WorldPosition.x/y, WorldSize.x/y
    uint8_t fRoomStatus; // Room activation status/priority (0-4)
    uint8_t field_0x45;
    uint8_t field_0x46;
    uint8_t field_0x47;
    int nPresetType; // 1=outdoor room, 2=preset/maze room
    struct D2DrlgRoomExRoomTileNodeStrc * pRoomTileNodes; // warp tile nodes (D2DrlgRoomExRoomTileNodeStrc, 0x18 each), linked via pRoomTileNext; sAllocRoomTile pushes, FreeDrlgRoomTile frees
    int nDT1Mask; // Bitmask of DT1 tile files to load
    struct D2DrlgTileGridStrc * pRoomTiles; // Room tile data - holds walls/floors/shadows tile arrays
    struct D2DrlgLevelStrc * pLevel; // Parent level
    struct D2PresetUnitStrc * pPresetUnit; // Linked list head of preset units (monsters/objects/items)
    int dwOtherFlags; // Secondary flags field
    struct D2DrlgCoordListStrc * pDrlgCoordList; // Logical room info / coord regions
    void * apTiles[32]; // struct D2TileLibraryHashStrc*[32] - tile cache slots
    struct D2RoomExStrc * pStatusPrev; // Backward link in activation priority doubly-linked list
};
#pragma pack(pop)

#endif // D2_DEFINED_D2RoomExStrc