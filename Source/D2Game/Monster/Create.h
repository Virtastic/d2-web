#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2RoomCoordListStrc;
struct D2RoomStrc;
struct D2UnitStrc;
struct D2UnknownCreateMonsterStrc;
struct SGAMEDATA;
typedef uint32_t eD2MonsterAnimMode;

namespace D2Game::Monster::Create {

int32_t __fastcall MonStatsGetBaseIdNoChecks(int32_t nMonsterId);
int * * __fastcall FindUnitInPartySlot(struct D2UnitStrc * pUnit, ::SGAMEDATA * pGame);
void __fastcall SetClearPartyFlags(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwFlagMask, int32_t bSet);
struct D2UnitStrc * __fastcall SpawnMonsterAtUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nClassId, eD2MonsterAnimMode eMode, int32_t nSpawnRadius, int16_t nFlags);
struct D2UnitStrc * __fastcall SpawnMonsterBase(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nMonsterId, eD2MonsterAnimMode eMode, int32_t nSpawnRadius, int16_t nFlags);
BOOL __fastcall SpawnMinionsBySlot(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nClassId, eD2MonsterAnimMode eMode, int32_t nSpawnRadius, int32_t nMinionCount, int16_t wFlags);
BOOL __fastcall SpawnMinionsByPattern(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nClassId, eD2MonsterAnimMode eMode, int32_t nMinionCount, int32_t nSpawnX, int16_t wFlags);
BOOL __stdcall FindDiagonalNonCollisionCoords(struct D2RoomStrc * pRoom, int * pX, int * pY);
struct D2UnitStrc * __fastcall CreateMonster(struct D2UnknownCreateMonsterStrc * pMonsterSpawnData);
struct D2UnitStrc * __fastcall SpawnMonsterAtRoomPos(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, uint32_t nClassId, eD2MonsterAnimMode eMode, int32_t nSpawnRadius, int16_t nFlags);
struct D2UnitStrc * __fastcall SpawnMonsterAtCoordList(::SGAMEDATA * pGame, struct D2RoomCoordListStrc * pCoordList, struct D2UnitStrc * pUnit, int32_t nClassId, eD2MonsterAnimMode eMode, int32_t nSpawnRadius, int16_t nFlags);
struct D2UnitStrc * __fastcall SpawnMonsterInRoomCoordList(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, struct D2RoomCoordListStrc * pCoordList, int32_t nX, int32_t nY, uint32_t nClassId, eD2MonsterAnimMode eMode, int32_t nSpawnRadius, int16_t nFlags);
struct D2UnitStrc * __fastcall SpawnMonsterAtRoomPosSimple(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, int32_t nClassId, eD2MonsterAnimMode eMode, int16_t nFlags);
struct D2UnitStrc * __fastcall SpawnMonsterAtRoomPosGuid(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, int32_t nClassId, eD2MonsterAnimMode eMode, int32_t nGUID, int32_t nSpawnRadius, int16_t nFlags);
struct D2UnitStrc * __fastcall SpawnMonsterSetOwnOwner(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, int32_t nClassId, eD2MonsterAnimMode eMode, int32_t nSpawnRadius, BOOL bTransferBoss, int16_t wFlags);
BOOL __fastcall SpawnMinionsAtXY(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nX, int32_t nY, int32_t nClassId, eD2MonsterAnimMode eMode, int32_t nSpawnRadius, int32_t nMinionCount, int16_t nFlags);
BOOL __fastcall SpawnMonsterAtUnitOffset(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nOffsetX, int32_t nOffsetY, struct D2UnitStrc * pUnit, int32_t nClassId, eD2MonsterAnimMode eMode, int * pSpawnData, uint16_t wFlags);
BOOL __fastcall SpawnPredefinedAtUnit(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nUnused1, int32_t nUnused2, struct D2UnitStrc * pUnit, int32_t nClassId, uint16_t wFlags);
BOOL __fastcall SpawnRandomMonster(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY);
// 4 internal functions (defined in .cpp)

} // namespace D2Game::Monster::Create