#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Game/D2DamageStrc.h"

// Forward declarations
struct D2StatListExStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2Skills;
typedef uint32_t eD2States;

struct D2SkillAuraArgStrc {
    int32_t nAuraState;
    int32_t eSkill;
    int32_t nSkillLvl;
    int32_t nDelayFrame;
    int32_t anStats[6];
    int32_t anCalcs[6];
    int32_t nAppliedCount;
    void * pStatList;
    int32_t nFlag;
    void * pExtra;
};

#ifndef D2_DEFINED_D2SkillCallbackContextStrc
#define D2_DEFINED_D2SkillCallbackContextStrc
struct D2SkillCallbackContextStrc {
    struct SGAMEDATA * pGame;
    struct D2UnitStrc * pUnit;
    int nHitCount; // ApplyAreaEffect: callbacks that returned nonzero so far; 0 in InvokeCallbackNoTarget
    void * pCallbackArg; // the builder's caller-supplied argument (damage block, event data, ...)
};

#endif // D2_DEFINED_D2SkillCallbackContextStrc
struct D2SkillHitCountArgStrc {
    int32_t eSkill;
    int32_t nSkillLvl;
    int32_t nHitCount;
};

union Skills_SrvDoFunc_066_Conviction_Slotm8 {
    operator uintptr_t() const { return *reinterpret_cast<const uintptr_t*>(this); }

    int * pnPassiveCalc;
    short * psAuraStat;
};

union Skills_SrvDoFunc_066_Conviction_Slotmc {
    operator uintptr_t() const { return *reinterpret_cast<const uintptr_t*>(this); }

    short * psValue;
    int * pnValue;
};

union Skills_SrvDoFunc_081_HolyFreeze_Slotm8 {
    operator uintptr_t() const { return *reinterpret_cast<const uintptr_t*>(this); }

    short * psValue;
    int * pnValue;
};

union Skills_SrvDoFunc_081_HolyFreeze_Slotmc {
    operator uintptr_t() const { return *reinterpret_cast<const uintptr_t*>(this); }

    int * pnPassiveCalc;
    short * psAuraStat;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2DamageAuraArgView {
    uint32_t adwDamageHead[8]; // D2DamageStrc, unused by this facet
    D2SkillAuraArgStrc sAuraArg;
}; D2_PACKED_END

union D2DamageAuraArgUnion {
    D2DamageAuraArgView sAura; // D2SkillAuraArgStrc, built for ApplyAuraStateToTarget
    D2DamageStrc sDamage; // copied from D2SkillAuraArgStrc.pExtra, then passed to DamageApplyDamageToUnit
};

namespace D2Game::SKILLS::SkillPal {

// Paladin melee strike-step with range
// guard. Checks target is within melee range (IsInMeleeRange) before rolling ToHit + DamageCalcHitCheck. On
// hit: calculates physical damage via calc[0], optional elemental conversion (calc[3]/EType), calls
// SetDamageOnEvent, then ORs the skill's ResultFlags and HitFlags into the damage struct before applying via
// DamageCalcAndApplyDamage (SrcDam=0x80).
BOOL __fastcall SrvStFuncSacrifice(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncSacrifice(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncSmite(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall OnAuraExpire(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
BOOL __stdcall ReducePoisonAndCurseDuration(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nPercent);
int __fastcall ApplyAuraStateToTarget(struct D2SkillCallbackContextStrc * pContext, struct D2UnitStrc * pUnit);
BOOL __fastcall SrvDoFuncPrayer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
uint32_t __fastcall AuraCallbackOffensiveAura(struct D2SkillCallbackContextStrc * pContext, struct D2UnitStrc * pUnit);
// Server skill handler for Conviction - reduces enemy resistances in area of effect
BOOL __fastcall SrvDoFuncConviction(::SGAMEDATA * pGame, struct D2UnitStrc * pCaster, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncCharge(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
int32_t __fastcall GetAttackFrameIndex(struct D2UnitStrc * pUnit);
BOOL __fastcall SrvDoFuncCharge(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncVengeance(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncBlessedHammer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncHolyShield(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall OnConversionExpire(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
BOOL __fastcall SrvDoFuncConversion(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncFistOfTheHeavens(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall OnFreezeExpire(struct D2UnitStrc * pUnit, eD2States eState, uint32_t dwUnused);
uint32_t __fastcall HitTargetApplyDamageAndShatter(struct D2SkillCallbackContextStrc * pContext, struct D2UnitStrc * pUnit);
BOOL __fastcall SrvDoFuncHolyFreeze(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall ApplyRedemptionEffect(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCorpse, eD2Skills eSkill, int32_t nSkillLvl, int32_t bSkipChanceRoll);
uint32_t __fastcall AuraCallbackRedemption(struct D2SkillCallbackContextStrc * pContext, struct D2UnitStrc * pUnit);
BOOL __fastcall SrvDoFuncRedemption(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
// 2 internal functions (defined in .cpp)

} // namespace D2Game::SKILLS::SkillPal