#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DamageStrc;
struct D2StatListExStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2Skills;
typedef uint32_t eD2States;
typedef uint32_t eMissilesId;

namespace D2Game::SKILLS::SkillEMonst {

BOOL __fastcall BaalWaveFunc(::SGAMEDATA * pGame, struct D2UnitStrc * pAttacker, struct D2UnitStrc * pUnit, int32_t nSkillLvl, uint32_t dwUnused);
void __fastcall ApplyReflectedDamage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pAttacker, struct D2DamageStrc * pCombatEntry);
BOOL __fastcall SrvDoFuncCatapultFireBomb(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncImpInferno(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncImpInferno(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncSuckBlood(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncSuckBlood(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncMonsterCreateMinion(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall AttachToHost(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pHostUnit, eD2Skills eSkill, int32_t nSkillLevel);
void __fastcall DetachFromHost(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pHostUnit, int32_t nEventParam, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncAttachOrDetachFromHost(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncSelfResurrect(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncSpawnSubMissiles(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncConditionalTransformOrBuff(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncFireClassUpgradedMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CanImpregnateTarget(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
void __fastcall OnDeathSpawnExpire(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * nStatListParam);
BOOL __fastcall SrvDoFuncSetDeathSpawnState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncAreaExplosionAttack(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncMinionSpawner(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncSpawnMinionFromParams(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncFireSpeedScaledMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncCorpseConsumptionAura(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncFirePerpendicularMissileLine(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncFireOrthogonalMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncCorpseCycler(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncReturnToOwner(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
int __fastcall ProcessBloodMana(struct D2UnitStrc * pUnit, int32_t nHpCost);
BOOL __fastcall SrvDoFuncBaalTentacle(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncBaalCorpseExplosionWave(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
struct D2UnitStrc * __fastcall FindNearbyCorpse(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pExcludeUnit, int32_t nSearchRadius);
// 4 internal functions (defined in .cpp)

} // namespace D2Game::SKILLS::SkillEMonst