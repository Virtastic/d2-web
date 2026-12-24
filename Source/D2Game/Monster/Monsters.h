#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DamageStrc;
struct D2MonLvlTxt;
struct D2MonUModTxt;
struct D2MonsterAiSubStrc;
struct D2RoomCoordListStrc;
struct D2RoomStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2MonsterAnimMode;
typedef uint32_t eD2UnitStat;

struct D2MonsterPathParamStrc;

#ifndef D2_DEFINED_D2MonsterAiStrc
#define D2_DEFINED_D2MonsterAiStrc
struct D2MonsterAiStrc {
    struct D2MonsterAiSubStrc * pAiSub;
};

#endif // D2_DEFINED_D2MonsterAiStrc
#ifndef D2_DEFINED_D2MonsterPathParamOrNameUnion
#define D2_DEFINED_D2MonsterPathParamOrNameUnion
union D2MonsterPathParamOrNameUnion {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint16_t * wszMonsterName; // client/common: super-unique name buffer (SetSuperUniqueName), freed by D2Client FreeMonster
    struct D2MonsterPathParamStrc * pPathParam; // server: AllocAiParam block
};

#endif // D2_DEFINED_D2MonsterPathParamOrNameUnion
#ifndef D2_DEFINED_D2MonsterPathParamStrc
#define D2_DEFINED_D2MonsterPathParamStrc
struct D2MonsterPathParamStrc {
    uint8_t bPathFlag0; // cleared when the cached target changes or a path is found (GetPathCount)
    uint8_t bPathFlag1;
    uint8_t field_0x2;
    uint8_t field_0x3;
    struct D2UnitStrc * pLastTarget; // DynamicPath target unit cached by GetPathCount
    int32_t nLastTargetX;
    int32_t nLastTargetY;
    int32_t nVelocity; // applied as UNITSTAT_velocitypercent by sSetVelocityPercent
    int32_t nDistanceToTarget;
    int32_t nPathTypeOverride; // one-shot override consumed and cleared by AddGamePathCount
    int32_t nVelocityOverride; // one-shot; ApplyCombatAndMonStats halts unless -126..126
    uint8_t nStepsOverride; // one-shot; clamped to 0x4D by SetCombatAndMonStats
    uint8_t field_0x21;
    uint8_t field_0x22;
    uint8_t field_0x23;
};

#endif // D2_DEFINED_D2MonsterPathParamStrc
namespace D2Game::Monsters {

struct D2MonLvlTxt * __fastcall GetMonLvlTxt(int32_t nMonLvlId);
struct D2MonUModTxt * __fastcall GetMonUModTxtLine(int nIndex);
uint32_t __fastcall CheckMonTypeHasFlag(struct D2UnitStrc * pUnit, int32_t nMonTypeFlag);
int32_t __fastcall GetUmodConstant(int32_t nUmodId);
uint8_t * __fastcall GetMonUModList(struct D2UnitStrc * pUnit);
uint16_t __fastcall GetNameSeed(struct D2UnitStrc * pUnit);
uint32_t __fastcall CheckMonsterType(struct D2UnitStrc * pUnit, uint16_t eMonsterType);
void __fastcall SetMonsterDataFlags(struct D2UnitStrc * pUnit, uint16_t nFlagMask, int32_t nFlagValue);
int16_t __fastcall GetBossNo(struct D2UnitStrc * pUnit);
void __fastcall SetBossNo(struct D2UnitStrc * pUnit, int16_t nBossNo);
int32_t __fastcall CountActiveUMods(uint8_t * pUModList);
uint32_t __fastcall CheckMonUModList(struct D2UnitStrc * pUnit);
int32_t __fastcall GetBossNo2(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
// Rolls and assigns unique-modifier (UMod) enchantments to a newly spawned monster. If bResult is set, first
// rolls against the champion threshold (MonUMod.txt constants row 0) to potentially make the monster a
// champion instead; if champion, calls sSelectChampionMod and returns. Otherwise rolls 1+difficulty extra
// UMod slots, calls sMonumodRollRandomModifier up to that count (avoiding already-assigned mods via a local
// dedup table), and appends each selected UMod ID to pUnitDataMonster->MonUModList.
static void __stdcall RollAndAssignUMods(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, BOOL bResult);
void __fastcall UmodDispatchInitFunc(struct D2UnitStrc * pUnit, int32_t nUModId, BOOL bApply);
void __fastcall ApplyAmplifyDamageCurse(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, int32_t nSkillLevel);
void __fastcall CastAmplifyDamageOnHit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t bShouldTrigger);
void __fastcall OnDeathScheduleDelayed(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t bShouldTrigger);
void __fastcall CorpseExplode(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t nUnused1, int32_t nUnused2);
void __fastcall CorpseExplodeFixed(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t nUModId, int32_t bUnique);
void __fastcall ShadowDeathNova(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t bShouldTrigger);
void __fastcall CastLightningUniqueBolts(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t bShouldTrigger);
void __fastcall CastLightningUniqueBoltsIfNotGetHit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t bShouldTrigger);
void __fastcall DeathMissileRing(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t bShouldTrigger);
void __fastcall DeathPoisonCloud(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t nUModId, int32_t bUnique);
void __fastcall KillWithMinions(struct D2UnitStrc * pUnit, ::SGAMEDATA * pGame, void * pUnused);
void __fastcall OnDeathKillOwnerAndMinions(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t dwUnused2);
void __fastcall UmodAddBaseDamageBonus(::SGAMEDATA * dwUnused1, struct D2UnitStrc * pUnit, uint32_t dwUnused2, int32_t dwUnused3);
void __fastcall ScaleMissileDamageByOwner(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t dwUnused2);
void __fastcall BugLightningDeathBolts(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t dwUnused2);
void __fastcall UmodSetRandomElementalDamage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t bShouldTrigger);
void __fastcall UmodSetRandomElementalForMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t bShouldTrigger);
void __fastcall StealPotionFromBelt(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t bShouldTrigger);
void __fastcall DispatchSpecialDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t dwUnused2);
void __fastcall QueenPoisonCloudDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t dwUnused2);
void __fastcall MissileSplitOnHit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, uint32_t nTargetX);
void __fastcall LightningEnchantedModeChange(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t bShouldTrigger);
void __fastcall ScheduleDeathEvent(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nEventId, int32_t bShouldTrigger);
void __fastcall OnDeathTryScheduleRevive(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t dwUnused2);
void __fastcall SelfResurrect(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t dwUnused2);
// MonUMod handler, only reached through g_MonsterUModHandlerTable row 35. On death (or no unit) sets STATE_shatter.
void __fastcall ShatterOnDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t nUModId, int32_t nUnused);
void __fastcall HandleMinionDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t dwUnused2);
void __fastcall UmodSetLevelAndAttackRating(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t dwUnused2);
void __fastcall AoEPhysicalDamage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t dwUnused2);
void __fastcall HandleModeTransition(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused1, int32_t dwUnused2);
void __fastcall SuicideExplosion(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t nUnused1, uint32_t nUnused2);
// MonUMod handler, only reached through g_MonsterUModHandlerTable row 40. On death (or no unit) spawns monster 0x227 and sets STATE_corpse_nodraw.
void __fastcall SpawnWormOnDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t nUModId, int32_t bUnique);
// MonUMod handler, only reached through g_MonsterUModHandlerTable row 41. While alive: MONSTERAI_TriggerMageThink, then event 7 in 75 frames.
void __fastcall MonumodUpdateAlwaysRunAi(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t nUModId, int32_t bUnique);
void __fastcall DispatchUModModeStart(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall DispatchUModModeChange(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall DispatchUModEvent(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nUnused, int32_t nUnused2);
void __fastcall DispatchUModOnAttack(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall DispatchUModDamaged(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall DispatchUModMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pMissile);
struct D2UnitStrc * __fastcall SpawnUniquePack(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, struct D2RoomCoordListStrc * pCoordList, uint32_t nClassId, BOOL bMostOfTimesTrue, uint16_t nX, uint16_t nY, BOOL bSetOrNotUnknown);
struct D2UnitStrc * __fastcall SpawnMonster(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, int32_t nClassId, int32_t nGUID, uint16_t nSeed, BOOL bIsChampion, BOOL bIsSuperUnique, int16_t nSuperUniqueId, char * mods);
struct D2UnitStrc * __fastcall SpawnWithUniqueModifiers(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nPosX, int32_t nPosY, int32_t nClassId, int32_t nUnitGUID, uint8_t * pUModListSrc);
void __fastcall InitUmods(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bInitType);
void __fastcall AddUniqueModifier(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, char uMod);
void __fastcall PromoteToUnique(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
struct D2UnitStrc * __fastcall SpawnUniqueMonster(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nPosX, int32_t nPosY, int nClassId);
int32_t __fastcall IsMonsterUnit(struct D2UnitStrc * pUnit);
void __fastcall AwardKillExperience(struct D2UnitStrc * pUnit, struct D2UnitStrc * pVictim, ::SGAMEDATA * pGame);
int32_t __fastcall CalcCorpseBombDamage(::SGAMEDATA * pGame, int32_t nPlayerCount);
void __fastcall RecalculateCombatStats(struct D2UnitStrc * pUnit, int32_t eMode);
void __fastcall AttackTarget(struct D2UnitStrc * pUnit, ::SGAMEDATA * pGame);
void __fastcall SetSandLeaperHitResultFlag(::SGAMEDATA * pGame, struct D2UnitStrc * pAttacker, struct D2UnitStrc * pUnit, struct D2DamageStrc * pDamage);
void __fastcall ApplyDamageCritical(struct D2UnitStrc * pAttacker, struct D2UnitStrc * pUnit, struct D2DamageStrc * pEvent);
uint8_t __fastcall GetHpPercent128(struct D2UnitStrc * pUnit);
// 12 internal functions (defined in .cpp)

} // namespace D2Game::Monsters