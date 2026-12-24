#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/D2SeedStrc.h"
#include "Source/D2Common/Drlg/D2DrlgRoomCoordsStrc.h"

// Forward declarations
struct D2ClientStrc;
struct D2DrlgActStrc;
struct D2DrlgDeleteStrc;
struct D2DrlgRoomTilesStrc;
struct D2RoomExStrc;
struct D2UnitStrc;
typedef uint16_t eCollisionFlags;

#ifndef D2_DEFINED_D2RoomCollisionGridStrc
#define D2_DEFINED_D2RoomCollisionGridStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2RoomCollisionGridStrc {
    D2DrlgRoomCoordsStrc sCoords; // Subtile world position/size + tile rect, copied from room coords
    eCollisionFlags * pMapStart; // Pointer to collision data array (eCollisionFlags[width*height]), points to &aMap[0]
    eCollisionFlags aMap[1]; // Variable-length collision flag array, indexed as [y*width+x], actual size = sCoords.dwXSize*sCoords.dwYSize
}; D2_PACKED_END

#endif // D2_DEFINED_D2RoomCollisionGridStrc
#ifndef D2_DEFINED_D2RoomStrc
#define D2_DEFINED_D2RoomStrc
#pragma pack(push, 1)
struct D2RoomStrc {
    struct D2RoomStrc * * ppRoomList; // Array of adjacent/near active rooms
    uint32_t nClientsMax; // Capacity of pClients array
    struct D2DrlgRoomTilesStrc * pRoomTiles; // Wall/floor/roof tile data arrays
    int nIdleTicks; // Ticks since last client present (0 when clients in room)
    struct D2RoomExStrc * pRoomEx; // Back-pointer to DRLG room
    int nCurrentDeathIndex; // Low byte is the write index into nLastDeadGUIDs; masked & 3 at DUNGEON 1876.
    struct D2DrlgDeleteStrc * pDrlgDelete; // Linked list of pending deletions
    struct D2UnitStrc * pUnitUpdate; // Head of unit update linked list (via pUnitNext_0)
    struct D2RoomCollisionGridStrc * pCollisionGrid; // Subtile collision map
    uint32_t nRoomListCount; // Number of entries in ppRoomList
    int nAllies; // Count of allied units (players + friendly monsters)
    struct D2DrlgActStrc * pDrlgAct; // Parent act
    int dwUnk0x30; // Unknown field
    int eFlags; // Room flags: bit0=initialized, bit1=unitInactiveProcessed, bit2=updateLocked
    uint32_t nLastDeadGUIDs[4]; // Ring of the last four dead unit GUIDs. DUNGEON 1875 does (&base)[idx] = nUnitGUID with idx advanced as (idx + 1) & 3, so this is one array, not four scalars.
    struct D2ClientStrc * * pClients; // Array of client pointers (struct D2ClientStrc*[nClientsMax])
    D2DrlgRoomCoordsStrc sCoords; // Room coordinates in subtile and tile space
    D2SeedStrc sSeed; // Room RNG seed
    struct D2UnitStrc * pUnitList; // Head of unit linked list (via pRoomFirstUnit)
    int nClientsCount; // Current number of clients in pClients array
    struct D2RoomStrc * pDrlgRoomNext; // Next room in act room linked list (D2DrlgActStrc.pRoom)
};
#pragma pack(pop)

#endif // D2_DEFINED_D2RoomStrc