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

namespace D2Client::SKILLS::SkillsDru {

BOOL __fastcall CltStFuncAddAuraToggleOverlay(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltCreateElementalMissiles(struct D2UnitStrc * pUnit, int32_t nNumMissiles, eMissilesId eMissileId, eD2Skills eSkill, int32_t nSkillLevel, int32_t nAnimSpeed, int32_t bSpawnLeadMissile, int32_t bClearPathFlag0x40);
BOOL __fastcall CltDoFuncDruFirestorm(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncDruTwister(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncDruTornado(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);

} // namespace D2Client::SKILLS::SkillsDru