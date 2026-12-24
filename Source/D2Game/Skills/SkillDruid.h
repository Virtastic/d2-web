#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DamageStrc;
struct D2SkillsTxt;
struct D2StatListExStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2Skills;
typedef uint32_t eD2States;
typedef uint32_t eMissilesId;

namespace D2Game::SKILLS::SkillDruid {

// Server DoFunc for Druid skill 114
// (Raven). Resolves the raven monster class ID and pet type, sets UNITFLAG_SKSRVDOFUNC, creates the summon
// via CreateSummon, then clears UNITSTAT_hpregen and UNITFLAG_CANBEATTACKED on the raven. Applies
// SKILLNEC_ReviveCorpseAsMinion (level from calc[1]) and ApplySummonBuffs. Returns TRUE if the raven was
// created.
BOOL __fastcall SrvDoFuncSummonRaven(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncSummonPoisonCreeper(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
int32_t __fastcall GetTransformGfx(struct D2UnitStrc * pUnit, int32_t nDefaultGfx);
void __fastcall OnShapeshiftExpire(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
void __fastcall D2SetAurastatsFromSkills(struct D2UnitStrc * pUnit, struct D2StatListExStrc * pStatList, struct D2SkillsTxt * pSkillsTxt, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall D2SetPassiveStatsFromSkills(struct D2UnitStrc * pUnit, struct D2StatListExStrc * pStatList, struct D2SkillsTxt * pSkillsTxt, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncWerewolf(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CastMultiMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nMissileCount, eMissilesId pMissileId, eD2Skills eSkill, int32_t nSkillLvl, int32_t bFireDirectMissile);
BOOL __fastcall SrvDoFuncFirestorm(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncTwister(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncSummonDireWolf(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CreateSummon(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl2);
BOOL __fastcall SrvStFuncFeralRageMaul(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncFeralRage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncRabies(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __stdcall ApplyTimedAuraBuff(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, int32_t nDuration, eD2Skills eSkill, int32_t nSkillLvl);
int __fastcall ApplyAuraWithMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit, int32_t nDuration, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncFireClaws(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncHunger(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncVolcano(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncArmageddon(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncHurricane(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncArmageddonTick(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventCycloneArmorAbsorb(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall ApplyAccumulatedStateDamage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncRabies(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
int32_t __fastcall GetTxtTableParam6(int32_t nSkillId);
// 3 internal functions (defined in .cpp)

} // namespace D2Game::SKILLS::SkillDruid