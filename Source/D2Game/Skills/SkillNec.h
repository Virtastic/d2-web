#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DamageStrc;
struct D2SkillCallbackContextStrc;
struct D2SkillsTxt;
struct D2StatListExStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2Skills;
typedef uint32_t eD2States;
typedef uint32_t eD2UnitStat;

struct D2CorpseExplosionArgStrc {
    struct D2DamageStrc * pDamage;
    int32_t nX;
    int32_t nY;
    int32_t nRadiusSq;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2CorpseSkillEventArgStrc {
    struct SGAMEDATA * pGame;
    struct D2UnitStrc * pUnit;
    eD2Skills eSkill;
    int32_t nSkillLvl;
    uint8_t nCorpseUnitType;
    uint8_t field_0x11;
    uint8_t field_0x12;
    uint8_t field_0x13;
    int nCorpseGUID;
    int32_t nDuration;
}; D2_PACKED_END

struct D2MonsterCastPetHeadStrc {
    uint32_t nFlags;
    struct D2UnitStrc * pPlayer;
    int32_t classId;
    int32_t nFunctionId;
    uint32_t nMode;
    uint32_t nX;
    uint32_t nY2;
    uint32_t nType;
    uint32_t nSkillCalc;
};

#ifndef D2_DEFINED_D2MonsterCastPetStrc
#define D2_DEFINED_D2MonsterCastPetStrc
struct D2MonsterCastPetStrc {
    uint32_t nFlags;
    struct D2UnitStrc * pPlayer;
    int32_t classId;
    int32_t nFunctionId; // value: the summon skills store 0/ids here
    uint32_t nMode;
    uint32_t nX;
    uint32_t nY2;
    uint32_t nType;
    uint32_t nSkillCalc;
};

#endif // D2_DEFINED_D2MonsterCastPetStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2NecroSkillArgStrc {
    struct SGAMEDATA * pGame;
    struct D2UnitStrc * pUnit;
    int32_t bRegisterExpireCallback; // Nonzero: curse applies to monsters only, validates attackable non-good target + corpse-consume gate, registers OnCurseExpire AI callback. Read as full int32 by consumers.
    int32_t bUpdateAnimSpeed; // Nonzero: calls UpdateAnimSpeed on cursed unit (Decrepify slow). Read as full int32.
    eD2Skills eSkill;
    int32_t nSkillLvl;
    int32_t nDurationInFrames;
    eD2UnitStat eStat[6];
    int32_t aSkillCalc[6];
    eD2States eAuraState;
    int32_t nAuraEvent[3]; // Aura unit-event ids [3]; reader passes (byte)nAuraEvent[i] as event id to D2SetAuraEvent. Active when nAuraEvent[0]>=0 && nAuraEventFunc[0]>0.
    int32_t nAuraEventFunc[3]; // Aura-event function ids [3]; reader reads nAuraEvent[i+3] i.e. this[i], passed as the func arg to D2SetAuraEvent.
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2SkillAuraCtxStrc {
    struct SGAMEDATA * pGame;
    struct D2UnitStrc * pCaster;
    int32_t field_0x08; // skill-specific; SkillMonst uses it as a stat count
    int32_t bUpdateAnimRate;
    eD2Skills eSkill;
    int32_t nSkillLvl;
    int32_t nDurationInFrames;
    int32_t anStatIds[6];
    int32_t anStatValues[6];
    int32_t eAuraState;
    int32_t anExtra[6]; // skill-specific tail; SkillMonst keeps two more stat/value pairs here
}; D2_PACKED_END

union Skills_SrvDoFunc_030_CastCurseAoE_Slotmc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    int32_t nCurseDuration;
    int * pAuraStatCalc;
};

namespace D2Game::SKILLS::SkillNec {

void __fastcall ApplyBloodCost(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t nSkillId, uint32_t nSkillLvl);
BOOL __fastcall SrvStFuncIsConsumableCorpseOutsideTown(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncApplyHitAndDamage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncIsSelectableCorpseOutsideTown(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
uint32_t __fastcall CheckCorpseTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCorpse);
BOOL __fastcall SrvStFuncAlwaysAllow(::SGAMEDATA * pGame, struct D2UnitStrc * pAttacker, eD2Skills eD2Skill, int nSkillLvl);
BOOL __fastcall SrvStFuncIsTargetOutsideTown(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncIsGroundItemForIronGolem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncIsRevivableCorpse(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall OnCurseExpire(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
int __fastcall MapThreeValuesToSmallCodes(int nValue);
uint32_t __fastcall IsReviveOrRaiseSkeleton(eD2Skills eSkill);
uint32_t __fastcall CheckAttackableTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
void __fastcall AssignCurseAiBehavior(::SGAMEDATA * pGame, struct D2UnitStrc * pCaster, struct D2UnitStrc * pUnit, int32_t nSkillId, int32_t nSkillLvl);
int32_t __fastcall ClampResistPenalty(struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat, int32_t nValue);
int32_t __fastcall ApplyCurseToUnit(struct D2UnitStrc * pUnit, struct D2NecroSkillArgStrc * pNecroSkillArg);
BOOL __fastcall SrvDoFuncCastCurseAoE(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall ApplyDimVision(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, int32_t nSkillLvl);
void __fastcall NecroShredAlignmentCallback(struct D2UnitStrc * pUnit, eD2States eAlignmentState, struct D2StatListExStrc * pStatListEx);
BOOL __fastcall CorpseTargetCheckAndScheduleEvent(struct D2UnitStrc * pUnit, struct D2CorpseSkillEventArgStrc * pSkillData);
BOOL __fastcall SrvDoFuncCastCorpseSkill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
uint32_t __fastcall CheckReviveTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCorpse);
void __fastcall OnConvertExpire(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
int32_t __fastcall ApplyConvertToUnit(struct D2UnitStrc * pUnit, struct D2SkillAuraCtxStrc * pCtx);
BOOL __fastcall SrvDoFuncCastConvertAoE(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall ApplySummonResistPassive(struct D2UnitStrc * pUnit, struct D2UnitStrc * pSummon);
void __fastcall DispatchSummonMastery(struct D2UnitStrc * pUnit, int * pSummon, int32_t nSkillLevel, int32_t nSkillLvl2);
BOOL __fastcall ApplySummonBuffs(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pSummonStatList, eD2Skills eSkill, int32_t nSkillLvl, int32_t nItemLevel);
BOOL __fastcall SetSummonBaseStats(::SGAMEDATA * pGame, struct D2UnitStrc * pOwner, struct D2UnitStrc * pPet, int32_t nLevel, int32_t nLevelOffset);
BOOL __fastcall SrvDoFuncRaiseSkeletonFromCorpse(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncApplyDirectDamage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
uint32_t __fastcall ApplyCorpseExplosionToUnit(struct D2SkillCallbackContextStrc * pContext, struct D2UnitStrc * pUnit);
// Necromancer Corpse Explosion - detonate corpse with explosion damage at location
BOOL __fastcall SrvDoFuncCorpseExplosion(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
// Thin dispatch wrapper for Corpse Explosion; not directly in the SKILLSRVDOFUNCS table. Delegates to SrvDoFuncCorpseExplosion.
BOOL __fastcall CorpseExplosionDispatch(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall InitSummon(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pSummon, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncSummonGolem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncIronGolem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncReviveCorpseCheck(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncSummonBoneWall(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncBonePrison(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncPoisonExplosion(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventAuraThornsWithLifeSteal(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventAuraHealTarget(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pSkillLvlCast, struct D2DamageStrc * pDamage, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventBoneArmorAbsorb(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventBloodGolemLifeSteal(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventBloodGolemShareDamage(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventItemSlowTarget(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, eD2Skills eSkill, int32_t nSkillLvl);
int32_t __fastcall BloodGolemLifeLeech(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nHealAmount);
// 9 internal functions (defined in .cpp)

} // namespace D2Game::SKILLS::SkillNec