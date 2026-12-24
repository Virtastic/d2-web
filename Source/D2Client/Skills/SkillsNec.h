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

namespace D2Client::SKILLS::SkillsNec {

BOOL __fastcall CltStFuncSpawnCltMissileC(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncNecCurseCenterStreamMissile(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncSpawnCltMissileCTowardTarget(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncCheckCorpseSetPositionParams(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncNecTargetedMissileAtParam(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncCheckSelectableCorpseSetParams(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
int __fastcall CltCreateTeethMissiles(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl, int32_t nTargetX, int32_t nTargetY, int32_t nTargetClassId);
BOOL __fastcall CltDoFuncNecCorpseExplosion(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
int __fastcall CltCreateBoneSpearMissile(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl, int32_t nTargetX, int32_t nTargetY, int32_t nTargetClassId);
BOOL __fastcall CltDoFuncNecPoisonExplosion(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncCheckCasterRoomNotInTownNec(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncCheckTargetIsUnclaimedGroundItem(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncSelectReviveMissileByMonsterSize(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
// 1 internal function (defined in .cpp)

} // namespace D2Client::SKILLS::SkillsNec