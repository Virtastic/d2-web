#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2LevelsTxt;
struct D2MonsterRegionFieldStrc;
struct D2MonsterRegionStrc;
struct D2PoolManagerStrc;
struct D2RoomStrc;
struct D2SeedStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2LevelId;
typedef uint8_t eD2Difficulty;

#ifndef D2_DEFINED_D2MonsterRegionFieldSubStrc
#define D2_DEFINED_D2MonsterRegionFieldSubStrc
struct D2MonsterRegionFieldSubStrc {
    uint8_t aComponentVariants[16]; // Component variant index per slot (16 slots, indexed by MonStats2.aComponents[i])
};

#endif // D2_DEFINED_D2MonsterRegionFieldSubStrc
namespace D2Game::Monster::MonsterRegion {

// Allocates and populates a
// D2MonsterRegionStrc for every level (index 1..nTxtLevelsSize-1) in the game. Per level: pool-allocates a
// zeroed region, fills monster density/boss counts/wander/quest flags from LevelsTxt, rolls monster types via
// sPopulateMonsterTypes, then seeds champion-pack data for each monster slot. Halts with fatal error 0x83 if
// DifficultyLevels txt lookup fails.
void __fastcall AllocMonsterRegion(struct D2PoolManagerStrc * pMemory, struct D2MonsterRegionStrc * * pMonsterRegionList, struct D2SeedStrc * pSeed, int32_t nSeedLow, eD2Difficulty nDifficulty, BOOL bExpansion);
void __fastcall FreeMonsterRegion(struct D2PoolManagerStrc * pMemory, struct D2MonsterRegionStrc * * ppMonsterRegion);
struct D2MonsterRegionStrc * __fastcall ReturnMonsterRegionEntryForLevel(struct D2MonsterRegionStrc * * ppMonsterRegion, eD2LevelId eLevel);
struct D2MonsterRegionFieldStrc * __fastcall InitSpawnCount(struct D2MonsterRegionStrc * * ppMonsterRegion, struct D2RoomStrc * pRoom, struct D2UnitStrc * pUnit);
void __fastcall AllocMonsterRegionForGame(::SGAMEDATA * pGame);
void __fastcall IncreaseMonsterSpawnCount(struct D2MonsterRegionStrc * * ppMonsterRegion, struct D2RoomStrc * pRoom, struct D2UnitStrc * pUnit, int32_t bIsSummoner);
void __fastcall DecreaseMonsterSpawnCount(struct D2MonsterRegionStrc * * ppMonsterRegion, struct D2UnitStrc * pUnit, int32_t nPrevMode, int32_t nCurrMode);
void __fastcall IncreaseMonKillCount(struct D2MonsterRegionStrc * * ppMonsterRegion, struct D2UnitStrc * pUnit);
void __fastcall DecreaseMonKillCount(struct D2MonsterRegionStrc * * ppMonsterRegion, struct D2UnitStrc * pUnit);
void __fastcall UpdateMonsterRegion(struct D2MonsterRegionStrc * * ppMonsterRegion, eD2LevelId eLevel, eD2LevelId eLevel2, int32_t nAlignment, BOOL bIsDead, int32_t bIsSummoner, struct D2UnitStrc * pUnit);
// 1 internal function (defined in .cpp)

} // namespace D2Game::Monster::MonsterRegion