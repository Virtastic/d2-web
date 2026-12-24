#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgRoomCoordsStrc;
struct D2ObjectPopulateEntryStrc;
struct D2RoomStrc;
struct SGAMEDATA;

extern uint8_t gbObjectInitTableSetup;
extern int gaObjectSpawnOffsetGroup0[50];
// Room object-populate dispatch table. 7 records of {int32 nEnabled. Index range 1..6 (the mask loop yields
// 1..7 and the guard requires idx < count <= 7), so 7 records = 56 bytes end exactly at RackType.
extern D2ObjectPopulateEntryStrc gaObjectPopulateTable[7];
