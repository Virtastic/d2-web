#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SkillStrc;
struct D2StatListExStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2Skills;
typedef uint32_t eD2States;

union SKILLBAR_SrvStFn38_Whirlwind_Slotm18 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct D2UnitStrc * pNearbyTarget;
    int nCollisionPattern;
    int nAuraEventIdx;
};

namespace D2Game::SKILLS::SkillBar {

// Server-side skill start function for
// skill index 32 (likely Fist of the Heavens or similar melee/charge). Validates skill and retrieves the
// current attack target via GetTargetEx; returns 0 if target is in town. Applies an attack-rate buff from
// calc[2], performs a to-hit check via CalcToHit + DamageCalcHitCheck, builds a D2DamageStrc with
// damage/conversion from calc[0]/calc[3], calls DamageCalcAndApplyDamage, adds a combat-queue bonus from
// calc[1], and applies/creates the skill's aura state via D2SetAurastatsFromSkills.
BOOL __fastcall SrvStFuncStrikeWithAuraState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncTargetRevivableCorpse(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncFindPotion(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
int __fastcall ApplyWarCryBuff(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCaster, eD2Skills eSkill, int32_t nSkillLevel);
BOOL __fastcall SrvDoFuncWarCry(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncDoubleSwing(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CallbackFindTargetForTaunt(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall SrvDoFuncTaunt(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncFindItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncFindItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncDoubleThrow(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncGrimWard(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SkillMeleeAttack(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, eD2Skills eSkill, int32_t nSkillLvl);
int32_t __fastcall ApplyFrenzyStack(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncFrenzyMeleeHit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall StateCallbackWhirlwind(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
BOOL __fastcall SrvStFuncWhirlwind(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall DeactivateAndRestoreCollision(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, eD2Skills eSkill, int32_t nCollideX, int32_t nCollideY);
BOOL __fastcall SrvDoFuncWhirlwind(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncBerserk(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncLeap(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncLeap(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncLeapAttack(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncLeapAttack(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
// 11 internal functions (defined in .cpp)

} // namespace D2Game::SKILLS::SkillBar