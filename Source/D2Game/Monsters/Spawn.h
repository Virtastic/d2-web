#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2LevelsTxt;
struct D2MonsterRegionStrc;
struct D2RoomCoordListStrc;
struct D2RoomStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2LevelId;
typedef uint32_t eD2MonsterAnimMode;

namespace D2Game::Monsters::Spawn {

// Tries up to 20 times (nTryCount <
// 20) to find a valid spawn position for a monster in pRoom. Each attempt draws a random (nX, nY) from the
// room's seed within the room bounding box. If bCheckWarpDistance!=0 it additionally validates the position
// via CheckWarpSpawnCoords. On success calls SpawnMonster at that location (optionally using pCoordList for
// grid-index matching), writes the position to *pX/*pY, and returns TRUE. Returns FALSE after 20 failed
// attempts.
BOOL __fastcall FindRandomPositionForMonster(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, struct D2RoomCoordListStrc * pCoordList, uint32_t nClassId, int * pX, int * pY, int32_t bCheckWarpDistance);
BOOL __stdcall SpawnMonsterGroupAtRandom(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, struct D2RoomCoordListStrc * pCoordList, int32_t nClassId, int * pnGroupLayout, int32_t * pOffsetX, int32_t * pOffsetY);
// High-level monster-spawn dispatcher resolving a presets/level "monster code" (nMonCode) into one or more
// actual monster spawns. If nMonCode indexes past MonStats it is treated as a unique-monster or super-unique
// index (SpawnUniqueMonster). For a plain monster id it applies quest/difficulty class overrides (e.g. Bloody
// Foothills siege/Nihlathak cases, classIds 0x1F2/0x205/0x1C5/0x211) then spawns via
// sSpawnMonsterWithCollisionObj. For special preset codes it switches: code 2 = roll+spawn a random unique
// pack for the room's monster region; 3 = champion boss with minions; 4/5/8 = fixed classIds; 10/0xB =
// swamp/sewer critter by area+difficulty; 0x18/0x1A = act-boss minion groups (normal only); 0x11..0x20 =
// scripted named/boss spawns (with resurrect/event handling for classIds 0x1B6 etc, setting
// UNITFLAG_ISRESURRECT). Returns the spawned D2UnitStrc* (or null for group/pack codes and on failure).
struct D2UnitStrc * __fastcall SpawnMonster(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nMonCode, int32_t nX, int32_t nY, int32_t nAnimMode);
BOOL __fastcall CheckIfBaseIsFallenOrScarabAndSet(int32_t nMonstatId);
void __fastcall SpawnRoomMonsters(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom);
void __fastcall TrySpawnWanderingMonster(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom);
// 13 internal functions (defined in .cpp)

} // namespace D2Game::Monsters::Spawn