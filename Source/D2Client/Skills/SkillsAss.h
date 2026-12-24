#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;
typedef uint32_t eD2Skills;

namespace D2Client::SKILLS::SkillsAss {

BOOL __fastcall CltStFuncCheckTargetLivingAndOutOfTown(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAssMeleeTargetValidate(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncSetParam1FromCalc(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAssBladeDecrementCharge(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
int32_t __fastcall GetCltMissileByAuraLevel(struct D2UnitStrc * pUnit, int32_t nSkillId);
uint32_t __fastcall GetPrgCalcByAuraLevel(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAssAuraLevelSpawnMissileRandom(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncCheckAuraStateInactive(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltSetChargeUpState(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nUnused);
BOOL __fastcall CltStFuncSetChargeUpState(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAssAuraLevelSpawnMissileCharge(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncAllocStatListByParam3(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAssAuraLevelCastAttackTarget(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAssAuraLevelStreamMissile(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);

} // namespace D2Client::SKILLS::SkillsAss