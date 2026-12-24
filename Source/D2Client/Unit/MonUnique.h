#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;
typedef uint32_t eMissilesId;

namespace D2Client::UNIT::MonUnique {

uint8_t * __fastcall GetMonUModList(struct D2UnitStrc * pUnit);
uint16_t __fastcall GetNameSeed(struct D2UnitStrc * pUnit);
void __fastcall SetNameSeed(struct D2UnitStrc * pUnit, uint16_t nNameSeed);
void __fastcall SetBossId(struct D2UnitStrc * pUnit, int16_t nBossId);
int16_t __fastcall GetBossId(struct D2UnitStrc * pUnit);
BOOL __fastcall CheckMonTypeForMonster(struct D2UnitStrc * pUnit, uint16_t nTypeFlagMask);
void __fastcall SetUnsetMonsterType(struct D2UnitStrc * pUnit, uint16_t eMonsterType, BOOL bSetUnset);
void __fastcall MonsterSetUniqueMonsterFlag0x100(struct D2UnitStrc * pUnit, int32_t bApply);
void __fastcall DefineSuperMonster(struct D2UnitStrc * pUnit, int32_t eModifier, int32_t bApply);
void __fastcall ApplyModifierBishbosh(struct D2UnitStrc * pUnit, int32_t eModifier, int32_t bApply);
void __fastcall ApplyModifierBloodRaven(struct D2UnitStrc * pUnit, int32_t eModifier, int32_t bApply);
void __fastcall SetResistances(struct D2UnitStrc * pUnit, int32_t eModifier, int32_t bApply);
void __fastcall ApplyModifierEffects(struct D2UnitStrc * pUnit);
void __fastcall MakeFireExposionAttack(struct D2UnitStrc * pUnit, int32_t nUMod, int32_t bApply);
void __fastcall MakeMonsterCorpseExplodeAttack(struct D2UnitStrc * pUnit, int32_t nUMod, int32_t bApply);
void __fastcall SpawnDeathMissile(struct D2UnitStrc * pUnit, int32_t eModifier, int32_t bApply);
void __fastcall DurielDeathAndSpawn(struct D2UnitStrc * pUnit, int32_t nUMod, int32_t nUnused);
void __fastcall ApplyModifierGriswold(struct D2UnitStrc * pUnit, int32_t nUMod, int32_t bIsChampion);
void __fastcall ApplyModifierTheSmith(struct D2UnitStrc * pUnit, int32_t nUMod, int32_t bIsChampion);
void __fastcall SpawnBugLightning(struct D2UnitStrc * pUnit, int32_t nUMod, int32_t nUnused);
void __fastcall ApplyModifierNihlathak(struct D2UnitStrc * pUnit, int32_t nUMod, int32_t bIsChampion);
void __fastcall SpawnExplodingArrowDeath(struct D2UnitStrc * pUnit, int32_t nUMod, uint32_t nUnused);
void __fastcall SpawnSuicideExplosion(struct D2UnitStrc * pUnit, int32_t nUMod, uint32_t nUnused);
void __fastcall PregnantCorpseBurst(struct D2UnitStrc * pUnit);
// 1 internal function (defined in .cpp)

} // namespace D2Client::UNIT::MonUnique