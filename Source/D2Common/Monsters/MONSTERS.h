#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2MonStatsTxt;
struct D2RoomStrc;
struct D2UnitStrc;
typedef uint32_t eD2MonsterAnimMode;
typedef uint32_t eMissilesId;
#ifndef D2_DEFINED_FN_pfnMonsterSpawnClassIdCb
#define D2_DEFINED_FN_pfnMonsterSpawnClassIdCb
typedef int32_t (__fastcall *pfnMonsterSpawnClassIdCb)(struct D2UnitStrc * pUnit);
#endif

namespace D2Common::Monsters::MONSTERS {

inline int32_t __fastcall GetMonsterClassByDifficulty(int32_t nMonstatId, int32_t nDifficulty);
// Returns the missile id that a monster should fire at its current animation event frame. If pCurrentFrame is
// nonzero, scans forward through GetEventFrameInfo to find a throw/shoot event (type 1 or 2) within the delta
// since the last frame; returns ~MISSILE_Arrow (-1) if none found. Then indexes aMonstatsIndexUnknown by anim
// mode and monster class to get the missile id.
eMissilesId __stdcall GetMissileForAnimEvent(struct D2UnitStrc * pUnit, int32_t pCurrentFrame);
uint8_t __stdcall GetGfxOffsetTable2(uint8_t byDirection);
void __stdcall GetCompositeDimensions(uint8_t nDirection, int * pnOffsetX, int * pnOffsetY);
void __fastcall SetSuperUniqueName(struct D2UnitStrc * pUnit, uint16_t * wszText);
BOOL __stdcall IsSandLeaper(struct D2UnitStrc * pUnit, int32_t bSkip);
uint32_t __stdcall IsDemon(struct D2UnitStrc * pUnit);
BOOL __stdcall IsMonsterUndead(struct D2UnitStrc * pUnit);
uint32_t __stdcall UnitIsMarkedBoss(struct D2MonStatsTxt * pMonStatsTxt, struct D2UnitStrc * pUnit);
BOOL __stdcall CheckIfMonsterIsDead(struct D2UnitStrc * pUnit);
int32_t __stdcall SummonOrSpawnMode(struct D2UnitStrc * pUnit, int32_t bUseMonStatsSpawn, int32_t nSkillId, int32_t nMode, int * pnMode, int * pnSpawnX, int * pnSpawnY);
void __stdcall OnInitMonster3(struct D2UnitStrc * pUnit, uint32_t dwUnused);
uint8_t __stdcall GetMaxLightRadiusFromEquipment(struct D2UnitStrc * pUnit);
int32_t __stdcall GetMonsterBaseId(struct D2RoomStrc * pRoom, int32_t nMonsterId);
uint32_t __stdcall CheckMonStatFlag0xcBit7(struct D2UnitStrc * pUnit);
void __stdcall GetUpgradeSkillsAndCount(struct D2UnitStrc * pUnit, uint32_t * pdwAnimFlags, uint32_t * pdwValidFlags);
uint32_t __stdcall GetMercType(struct D2UnitStrc * pUnit);
void __stdcall ApplyDifficultyScaling(struct D2UnitStrc * pUnit, int32_t bExpansion, uint8_t byDifficulty);
void __stdcall GetSpawnParameters(struct D2UnitStrc * pUnit, int * pnMonId, uint32_t * pnPosX, uint32_t * pnPosY, eD2MonsterAnimMode * pdwSpawnMode, int32_t nRandSeed, pfnMonsterSpawnClassIdCb pfnCallback);
uint8_t __stdcall GetGfxOffsetTable1(uint8_t byDirection);
uint8_t __stdcall GetGfxOffsetTable3(uint8_t byDirection);
uint32_t __fastcall CanBeInTown(struct D2UnitStrc * pUnit);

} // namespace D2Common::Monsters::MONSTERS