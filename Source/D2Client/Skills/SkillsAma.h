#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;
typedef uint32_t eD2Skills;

namespace D2Client::SKILLS::SkillsAma {

BOOL __fastcall CltStFuncCheckThrowableAmmo(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncSetParam1Zero(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncCheckAmmoFindClosestTarget(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncFindClosestMeleeTargetSetParams(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncFindMeleeTargetSetCalcParam(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAmaPlayDoSound(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAmaMultiShotArrows(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAmaGuidedArrow(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAmaLinearMissileSpray(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAmaStrafe(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAmaFend(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAmaPiercingShot(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);

} // namespace D2Client::SKILLS::SkillsAma