#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SkillStrc;
struct D2UnitStrc;
typedef uint32_t eD2Skills;

namespace D2Client::SKILLS::SkillsBar {

BOOL __fastcall CltStFuncCheckTargetCorpseForRevive(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncBarBloodParticlesOnTarget(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncAllocStatListByCltCalc(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncBarDoubleSwingSound(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncBarThrowItem(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncCheckTargetIsSelectableCorpse(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncBarSoftMonsterBloodParticles(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncBarGrimWard(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncInitLeapTeleportDest(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
int32_t __fastcall InitLeapPath(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill);
void __fastcall CreateLeapArcParticle(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill);
void __fastcall HandleTeleportLanding(struct D2UnitStrc * pUnit);
BOOL __fastcall CltDoFuncBarLeapArcParticle(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncFindTeleportPositionForTarget(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncBarLeapAttackArcParticle(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall DrawUnitAtRotatedAngle(struct D2UnitStrc * pUnit, uint32_t nGamma, int32_t bHalfRotation);
BOOL __fastcall CltStFuncCalcWhirlwindDestViaPathfind(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncBarWhirlwindEndCollision(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall StopAndClearSound(struct D2UnitStrc * pUnit, eD2Skills eSkill);
// 5 internal functions (defined in .cpp)

} // namespace D2Client::SKILLS::SkillsBar