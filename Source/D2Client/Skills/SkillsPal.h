#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;
typedef uint32_t eD2Skills;

namespace D2Client::SKILLS::SkillsPal {

// Client do-func 34: Sacrifice, the
// blood splash on the caster. Picks the direction quadrant from the unit's movement direction (random when
// stationary), applies a random +-1 offset from gnPaladinSkillIndexTable/gnPaladinSkillOffsetTable and spawns
// the skill's cltmissilea at the computed position. Slot from skills.txt cltdofunc 34.
BOOL __fastcall CltDoFuncPalSacrifice(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncPalBlessedHammer(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncPalFistOfHeavens(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncPalRandomRadiusMissileField(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall DrawChargeTrail(struct D2UnitStrc * pUnit, uint32_t nGamma, int32_t nDirectionFlag);
BOOL __fastcall CltStFuncInitHolyChargeMovement(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
int32_t __fastcall GetSequenceEventFrame(struct D2UnitStrc * pUnit);
BOOL __fastcall CltDoFuncPalCharge(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall StopAndClearUninterruptable(struct D2UnitStrc * pUnit, eD2Skills eSkill);
BOOL __fastcall CltDoFuncStateOpenWounds(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall ExecuteItemCast(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t pDoFuncData, struct D2UnitStrc * pTargetUnit, int nTargetX, int nTargetY, uint16_t bHasTarget);
BOOL __fastcall ExecuteItemCastOnUnit(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t pSkillLevelData, struct D2UnitStrc * pTargetUnit, uint16_t bHasTarget);
int __fastcall ExecuteItemCastAtCoords(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t pSkillLevelData, int32_t nTargetX, int32_t nTargetY, uint16_t nItemParam);
// 1 internal function (defined in .cpp)

} // namespace D2Client::SKILLS::SkillsPal