#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;
typedef uint32_t eD2Skills;
typedef uint32_t eMissilesId;

namespace D2Client::SKILLS::SkillsEMon {

// Enhanced-monster skill client
// do-func: creates a client missile that travels perpendicular to the direction of the primary missile.
// Resolves missile type via GetCltMissileByAuraLevel, computes direction delta from caster to target, creates
// the missile, then rotates the direction 90 degrees (swaps/negates X/Y) by setting TargetX/TargetY on the
// missile unit.
BOOL __fastcall CltDoFuncEMonPerpendicularMissile(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncEMonFallingMissileWithZ(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncEMonMissileAtOwnerWithZ(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncCastBaalTauntMissile(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncCastMissileWithPositionOffset(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncSpawnCltMissileAtSelf(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncEMonCastAttackMissileB(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncEMonOffsetParticleMissile(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncSetSrvDoFlagAndReviveGfx(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncEMonScreenShake(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncEMonDelayedLineMissileChain(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncSetTimedDurationAndInfernoState(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncEMonInfernoWithZ(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncSetParamsFromTargetPositionEMon(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncEMonMissileAtParam(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncCheckReviveCorpseSetParams(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncEMonMissileAtParamSP1(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncEMonHomingToOwner(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncEMonVineAttack(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncEMonBloodAndMissileB(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncEMonWallMissileRow(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncEMonPerpendicularMissile2(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
// 2 internal functions (defined in .cpp)

} // namespace D2Client::SKILLS::SkillsEMon