#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;
typedef uint32_t eD2Skills;

namespace D2Client::SKILLS::SkillsSor {

// Client DoFunc for Sorceress skills
// that fire a counted number of linear missiles (e.g. Charged Bolt variants). Reads missile count from skill
// calc[0], sets UNITFLAG_SKSRVDOFUNC, resolves target coords, then loops MakeMissile nMissileCount times
// using SetMissilePathLinear as the path function. Missile type selected via GetCltMissileByAuraLevel.
BOOL __fastcall CltDoFuncSorLinearMissileCount(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncApplyInfernoState(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall SetInfernoFrames(struct D2UnitStrc * pUnit, int32_t nTotalFrames);
struct D2UnitStrc * __fastcall CltCreateInfernoMissile(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncSorInferno(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncCheckTargetInAuraRange(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nTargetY);
BOOL __fastcall CltDoFuncNova(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncSorFireWall(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncSorMissileWithChargeCount(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncSorOffsetMissileCount(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncSorCollisionCheckedMissile(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncCheckCasterHasRoomNotInTown(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncSorSimpleMakeMissile(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall CltCreateBlazeMissile(struct D2UnitStrc * pUnit);
BOOL __fastcall CltDoFuncSorThunderStormBolt(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
int32_t __fastcall CltEventFuncChillingArmor(int32_t nClientEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pMissile, int32_t nUnused, eD2Skills eSkill, int32_t nSkillLevel);
BOOL __fastcall CltDoFuncSorRandomRadiusMissile(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);

} // namespace D2Client::SKILLS::SkillsSor