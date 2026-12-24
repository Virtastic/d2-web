#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SkillsTxt;
struct D2UnitStrc;
typedef uint32_t eD2Skills;
typedef uint32_t eMissilesId;

namespace D2Client::SKILLS {

// Client-side skill handler for Baal's
// Corpse Explosion (skill 0x11D). Finds all units within the explosion radius centred on pUnit using
// UnitFinds, then casts MISSILE_Baalcorpseexplodedelay at each corpse position. Randomises the missile start
// frame using the unit seed to stagger the visual burst. Returns TRUE always.
BOOL __fastcall CltDoFuncBaalCorpseExplosion(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncMultiMissileDirected(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncDualMissileWithZ(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncDualMissileAtCoords(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncCheckTargetIsMonsterOrPlayer(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall CreateMissileWithGfx(struct D2UnitStrc * pUnit, uint32_t nSeed, eMissilesId pMissileId, int32_t nCenterX, int32_t nCenterY, int32_t nCount, eD2Skills eSkill, int32_t nSkillLevel);
BOOL __fastcall CltDoFuncAuraLevelMissileAtTarget(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall SetMissilePathAndCalc(struct D2UnitStrc * pUnit, intptr_t nInitSeed);
void __fastcall SetMissilePathExtended(struct D2UnitStrc * pUnit, intptr_t nInitSeed);
BOOL __fastcall CltDoFuncAuraLevelMissilesOnTargetVelocity(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAuraLevelCltCreateMissileAtTarget(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAuraLevelMissileAtTargetExtendedPath(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAuraStateOverlayOnTarget(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAuraStateOverlayOnCaster(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAuraLevelCastAttackAtCoords(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncAuraLevelProjectileMissile(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
uint32_t __fastcall CalcChargeSkillDuration(struct D2UnitStrc * pMonUnit, int32_t nSkillId);
// 4 internal functions (defined in .cpp)

} // namespace D2Client::SKILLS