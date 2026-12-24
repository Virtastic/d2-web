#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Game/D2DamageStrc.h"
#include "Source/D2Headers/D2MaxPlayers.h"

// Forward declarations
struct D2StatListExStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2Skills;
typedef uint32_t eD2States;
typedef uint32_t eD2UnitStat;
typedef uint32_t eD2UnitType;
#ifndef D2_DEFINED_FN_pfnAoEDamageFilter
#define D2_DEFINED_FN_pfnAoEDamageFilter
typedef int32_t (__fastcall *pfnAoEDamageFilter)(::SGAMEDATA * pGame, struct D2UnitStrc * pSrcUnit, struct D2UnitStrc * pTargetUnit);
#endif

struct D2DifficultyLevelsTxt;

D2_PACKED_BEGIN struct __attribute__((packed)) D2CombatEntryStrc {
    struct SGAMEDATA * field_0; // owning game, written on insert and never read
    eD2UnitType eAttackerType; // attacker unit type
    int nAttackerGUID; // attacker GUID
    eD2UnitType eDefenderType; // defender unit type
    int nDefenderGUID; // defender GUID
    D2DamageStrc sDamage; // queued damage block (0x70)
    struct D2CombatEntryStrc * pNext; // next combat entry in list
}; D2_PACKED_END

struct D2DamageContext {
    struct SGAMEDATA * pGame; // caller game ptr
    struct D2DifficultyLevelsTxt * pDiffLevels; // difficulty levels txt
    struct D2UnitStrc * pAttacker; // source/attacker unit
    struct D2UnitStrc * pDefender; // target/victim unit
    int bAttackerIsMonster; // attacker is non-merc monster
    int bDefenderIsMonster; // defender is non-merc monster
    struct D2DamageStrc * pDamage; // damage result struct
    int anDamageReduction[3]; // indexed by D2ResistTableEntry.nDisplayIndex: [0]=0, [1]=normal damage reduction<<8 after pierce, [2]=magic damage reduction<<8 after pierce
};

#ifndef D2_DEFINED_D2DifficultyLevelsTxt
#define D2_DEFINED_D2DifficultyLevelsTxt
struct D2DifficultyLevelsTxt {
    int ResistPenalty;
    int DeathExpPenalty;
    int UberCodeOddsNormal;
    int UberCodeOddsGood;
    int MonsterSkillBonus;
    int MonsterFreezeDivisor;
    int MonsterColdDivisor;
    int AiCurseDivisor;
    int UltraCodeOddsNormal;
    int UltraCodeOddsGood;
    int LifeStealDivisor;
    int ManaStealDivisor;
    int UniqueDamageBonus;
    int ChampionDamageBonus;
    int HireableBossDamagePercent;
    int MonsterCEDamagePercent;
    int StaticFieldMin;
    int GambleRare;
    int GambleSet;
    int GambleUnique;
    int GambleUber;
    int GambleUltra;
};

#endif // D2_DEFINED_D2DifficultyLevelsTxt
struct D2PartyExperienceStrc {
    struct D2UnitStrc * pVictim;
    struct D2UnitStrc * pPlayers[D2_MAX_PLAYERS];
    int nPlayerLevels[D2_MAX_PLAYERS];
    int nPlayers; // the offsets from here are those of D2_MAX_PLAYERS 8
    int nPlayerLevelSum;
};

#ifndef D2_DEFINED_D2ResistTableEntry
#define D2_DEFINED_D2ResistTableEntry
D2_PACKED_BEGIN struct __attribute__((packed)) D2ResistTableEntry {
    int nDamageFieldOffset; // byte offset of dmg field in D2DamageStrc
    eD2UnitStat eResistStat; // resistance stat
    eD2UnitStat eMaxResistStat; // max-resist stat
    eD2UnitStat ePierceStat; // pierce/-resist stat
    eD2UnitStat eAbsorbPctStat; // absorb-percent stat
    eD2UnitStat eAbsorbFlatStat; // absorb-flat stat
    int nDisplayIndex; // element/display index
    int nFlag7; // skip-when-attacker-monster flag
    int nEnabled; // entry-enabled flag
    char * nEventId; // log/event id
    int field_28; // byte flag (low byte used)
}; D2_PACKED_END

#endif // D2_DEFINED_D2ResistTableEntry
namespace D2Game::UNIT::SUnitDmg {

uint32_t __fastcall DamageCheckMonsterTypeVsMonsterType(uint32_t nMonTypeA, int32_t nMonTypeB);
void __fastcall DamageOnColdExpire(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
int32_t __fastcall DamageGetMonsterColdEffect(::SGAMEDATA * pGame, struct D2UnitStrc * pMonster);
void __fastcall StatExpireCallbackResumeAI(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
uint32_t __fastcall DamageCalcPhysicalDamage(struct D2UnitStrc * pUnit, int32_t bUseWeaponStats, struct D2UnitStrc * pWeapon, int32_t nMinDmg, int32_t nMaxDmg, int32_t nBonusPercent, uint32_t nFlatDamage, uint8_t byScale);
void __fastcall DamageCalcOffensiveDamage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDmgStrc, int32_t bResetWeaponStats, uint8_t byScale);
void __fastcall DamageApplyDefensiveReduction(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit2, struct D2UnitStrc * pUnit, struct D2DamageStrc * pBypassFlags);
void __fastcall DamageApplyDamageToUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pVictim, int32_t bApplyDefenseReduction, struct D2DamageStrc * pDamage);
void __fastcall FreeCombat(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall DamageRemoveDamageListEntry(::SGAMEDATA * pGame, struct D2UnitStrc * pAttacker, struct D2UnitStrc * pUnit2);
void __fastcall KillMonster(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pAttacker, BOOL bRemoveFromOwner);
void __fastcall GetHitCalculation(::SGAMEDATA * pGameIn, struct D2UnitStrc * pUnit, struct D2UnitStrc * pVictim, struct D2DamageStrc * pDamage);
void __fastcall DamageProcessCombatQueueEntry(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pVictim, uint32_t dwUnused);
struct D2DamageStrc * __fastcall DamageFindCombatEntry(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
uint32_t __stdcall DamageRollMinMaxDamageRange(struct D2UnitStrc * pUnit, uint32_t * pnMinDamage, uint32_t * pnMaxDamage);
BOOL __fastcall DamageRollAttackHit(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, int32_t nToHitBonusExtra, int32_t bIsRangedAttack);
void __fastcall DamageCalcAndApplyDamage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pVictim, struct D2DamageStrc * pDamage, uint8_t byScale);
uint32_t __fastcall DamageCheckBlockAndEvasion(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pDefUnit, int32_t bIsMissile, int32_t bRollBlock);
BOOL __fastcall DamageApplyAreaOfEffectDamage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nCenterX, int32_t nCenterY, int32_t nRadius, struct D2DamageStrc * pDamage, BOOL bHitOwner, BOOL bHitOwnerOwner, pfnAoEDamageFilter pfnProc, int32_t nUnitFlags);
void __fastcall DamageAddSkillBonusDamage(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLevel, struct D2DamageStrc * pDamage);
void __fastcall SkillCalcDamageForEvent(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, eD2Skills eSkill, int32_t nSkillLevel, struct D2DamageStrc * pDamage);
int32_t __fastcall DamageSafeShiftMultiply(int32_t nMultiplicand, int32_t nMultiplier, int32_t nShiftBits);
// Iterator callback used when distributing kill experience to nearby party members. For each candidate player
// unit (pUnit), checks if dead (early-return), then tests whether the unit is within range of the victim
// (squared-distance threshold 0x1900). If in range, appends the unit and its level into the pPartyExp
// accumulator struct (max 8 players); halts fatally if the party array is full.
void __fastcall ExperienceLoopOverPlayers(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2PartyExperienceStrc * pPartyExp);
void __fastcall KillExperience(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pVictim);
void __fastcall DamageAwardKillExperience(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nXpGain);
void __fastcall DamageSetUnitToLevel(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nTargetLevel);
uint16_t __fastcall DamageCalcHitCheck(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, int32_t nToHitBonusExtra, int32_t nExtraRange);
// 36 internal functions (defined in .cpp)

} // namespace D2Game::UNIT::SUnitDmg