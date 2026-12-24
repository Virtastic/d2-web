#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DamageStrc;
struct D2SkillCallbackContextStrc;
struct D2StatListExStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2Skills;
typedef uint32_t eD2States;
typedef uint32_t eMissilesId;

D2_PACKED_BEGIN struct __attribute__((packed)) D2StaticFieldArgStrc {
    int32_t nCalc1;
    int32_t nDrainPct;
    int32_t nStaticMin;
    int32_t nSynergyBonus;
    eSkillEType eElemType;
}; D2_PACKED_END

union Skills_SrvDoFunc_025_Enchant_Slotmc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct SGAMEDATA * pGameSaved;
    int nAuraStatRemaining;
};

union Skills_SrvDoFunc_029_ThunderStorm_Slotmc {
    eMissilesId eMissileId;
    struct D2UnitStrc * pMissile;
};

namespace D2Game::SKILLS::SkillSor {

// Per-tick server handler for the
// Sorceress Inferno skill. Validates the skill/missile records, retrieves the cursor target position, then
// spawns an Inferno missile each tick for as many frames as the calc specifies. For monsters using Inferno it
// manages the inferno state and schedules the end-anim event via SetEvent; for players it sets up the anim
// timer events.
BOOL __fastcall InfernoCastInfernoTick(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl2, eMissilesId eMissileId);
BOOL __fastcall InfernoBeginOrContinueChannel(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl2, eMissilesId eMissileId);
BOOL __fastcall SrvStFuncInfernoChannel(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncTargetInAuraRange(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncThunderStorm(::SGAMEDATA * pGame, struct D2UnitStrc * pAttacker, eD2Skills eD2Skill, int nSkillLvl);
BOOL __fastcall SrvStFuncHydra(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall InitChargedBoltPath(struct D2UnitStrc * pUnit, intptr_t nMissileIdx);
BOOL __fastcall SrvDoFuncChargedBolt(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall SetFrozenArmorState(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * nUnused);
BOOL __fastcall SrvDoFuncArmor(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncInferno(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
uint32_t __fastcall ApplyStaticFieldToUnit(struct D2SkillCallbackContextStrc * pContext, struct D2UnitStrc * pUnit);
BOOL __fastcall SrvDoFuncStatic(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncTelekenis(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncNovaFrostNova(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncBlazeEnergyShield(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall BlazePath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall SrvDoFuncFireWall(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncEnchant(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncChainLighting(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncFireDirectionalMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncTeleport(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncMeteorBlizzard(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncThunderStorm(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventSorAuraManaAbsorb(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncHydra(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills iHydraIdx, int32_t nSkillLvl);
// 2 internal functions (defined in .cpp)

} // namespace D2Game::SKILLS::SkillSor