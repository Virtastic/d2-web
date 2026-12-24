#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DamageStrc;
struct D2InventoryStrc;
struct D2MonsterCastPetStrc;
struct D2RoomStrc;
struct D2SUnitEventStrc;
struct D2SkillArgStrc;
struct D2SkillCallbackContextStrc;
struct D2SkillStrc;
struct D2SkillsTxt;
struct D2StatListExStrc;
struct D2StatListStrc;
struct D2StateExArgStrc;
struct D2UnitFindDataStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2ItemQuality;
typedef uint32_t eD2LevelId;
typedef uint32_t eD2Skills;
typedef uint32_t eD2States;
typedef uint32_t eD2UnitStat;
typedef uint32_t eMissilesId;
typedef uint32_t eSkillEType;
struct D2UnitFindArgStrc;
#ifndef D2_DEFINED_FN_PFN_AreaEffectCallback
#define D2_DEFINED_FN_PFN_AreaEffectCallback
typedef uint32_t (__fastcall *PFN_AreaEffectCallback)(struct D2SkillCallbackContextStrc * pContext, struct D2UnitStrc * pTargetUnit);
#endif
#ifndef D2_DEFINED_FN_PFN_StatExpireCallback
#define D2_DEFINED_FN_PFN_StatExpireCallback
typedef void (__fastcall *PFN_StatExpireCallback)(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
#endif
#ifndef D2_DEFINED_FN_UNITFINDTEST
#define D2_DEFINED_FN_UNITFINDTEST
typedef int (__fastcall *UNITFINDTEST)(struct D2UnitStrc * pUnit, struct D2UnitFindArgStrc * pUnitFindArg);
#endif
#ifndef D2_DEFINED_FN_fnSkillUnitProc
#define D2_DEFINED_FN_fnSkillUnitProc
typedef void (__fastcall *fnSkillUnitProc)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pAttacker, int nDuration);
#endif
#ifndef D2_DEFINED_FN_fpAreaHitUnitFilter
#define D2_DEFINED_FN_fpAreaHitUnitFilter
typedef BOOL (__fastcall *fpAreaHitUnitFilter)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
#endif
#ifndef D2_DEFINED_FN_fpBaalWaveFunction
#define D2_DEFINED_FN_fpBaalWaveFunction
typedef BOOL (__fastcall *fpBaalWaveFunction)(::SGAMEDATA * pGame, struct D2UnitStrc * pAttacker, struct D2UnitStrc * pTarget, int nSkillLvl, uint32_t nCallbackArg);
#endif
#ifndef D2_DEFINED_FN_pfnSkillNoTargetCb
#define D2_DEFINED_FN_pfnSkillNoTargetCb
typedef int (__fastcall *pfnSkillNoTargetCb)(struct D2SkillCallbackContextStrc * pContext, struct D2UnitStrc * pUnit);
#endif
#ifndef D2_DEFINED_FN_pfnSkillRangeCb
#define D2_DEFINED_FN_pfnSkillRangeCb
typedef void (__fastcall *pfnSkillRangeCb)(struct D2UnitStrc * pUnit, void * pCtx);
#endif

struct D2AreaHitNearestCtx {
    struct D2UnitStrc * pNearest;
    int32_t nBestDistSq; // starts at 0x7fffffff
    int32_t nX;
    int32_t nY;
    BOOL (__fastcall *pfnFilter)(::SGAMEDATA *, struct D2UnitStrc *); // ApplyAreaHitAtUnit's 4th argument
};

struct D2AreaHitNextGUIDCtx {
    struct D2UnitStrc * pNext; // unit with the smallest GUID above nAfterGUID;
    uint32_t nNextGUID; // GUID of pNext, starts 0xffffffff; unsigned compare (JNC)
    struct D2UnitStrc * pLowest; // wrap-around fallback: unit with the smallest GUID <= nAfterGUID;
    uint32_t nLowestGUID; // GUID of pLowest, starts at nAfterGUID;
    uint32_t nAfterGUID; // search starts after this GUID (-1 = from the lowest);
    int32_t nCount; // units visited, written to *pnUnitCount;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2BaalWaveParamStrc {
    int nUnitFindFlags;
    struct D2UnitStrc * pAttacker;
    eD2Skills eSkillId;
    int nX;
    int nY;
    int nDistance;
    int nSkillLevel;
    int nCallbackArg;
    BOOL (__fastcall *fpFunction)(::SGAMEDATA *, struct D2UnitStrc *, struct D2UnitStrc *, int, uint32_t);
}; D2_PACKED_END

#ifndef D2_DEFINED_D2UnitFindArgStrc
#define D2_DEFINED_D2UnitFindArgStrc
struct D2UnitFindArgStrc {
    int nFlags;
    int nPad04; // Unused; zeroed.
    struct D2UnitStrc * pAttacker;
    int nX;
    int nY;
    int nDistance;
    int nMaxArrayEntries;
    int nIndex;
    POINT * pCoords;
    int (__fastcall *fpUnitTest)(struct D2UnitStrc *, struct D2UnitFindArgStrc *);
    int nReserved28; // Unused; zeroed.
    int nReserved2c; // Unused; zeroed.
    int nReserved30; // Unused; zeroed.
    int nReserved34; // Unused; zeroed.
};

#endif // D2_DEFINED_D2UnitFindArgStrc
namespace D2Game::SKILLS::SkillsServer {

// Tests whether candidate unit pUnit2
// is a valid target for caster pUnit under the skill's nTargetFlags bitmask. Returns 1 if all selected
// conditions pass, else 0. First gates on unit type (player/monster/object/missile/item via bits
// 1/2/0x10/8/0x20) and animation mode (alive vs dead/dying, with 0x1000 requiring a dead/corpse target). Then
// applies optional filters: undead-only (4), boss-exclude (0x4000), monstat-flag (0x40000), corpse/selectable
// flags, not-in-town (0x100), can-target-ally (0x10000, also rejecting NPCs), can-attack-enemy (0x8000),
// in-melee-range (0x20000), just-hit state (0x80000), and line-of-sight wall check (0x200). For missile
// casters it resolves the missile's owner before alliance/attack checks.
uint32_t __fastcall CheckTargetFlags(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, uint32_t nTargetFlags);
void __fastcall ClampHpManaStamina(struct D2UnitStrc * pUnit);
void __fastcall InvokeCallbackNoTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, pfnSkillNoTargetCb pfnCallback, void * pCallbackArg);
void __fastcall ApplyAreaEffect(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nX, int32_t nY, int32_t nRadius, uint32_t dwTargetFlags, PFN_AreaEffectCallback pfnCallback, void * pCallbackArg, int32_t bSkipNoAuraMonsters, char * szFile, int32_t nLine);
void __fastcall ApplyDamageToTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit, struct D2DamageStrc * pDamage, uint32_t dwUnused);
uint32_t __fastcall ApplyDamageCallback(struct D2SkillCallbackContextStrc * pContext, struct D2UnitStrc * pUnit);
BOOL __fastcall ApplyAreaDamage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nX, int32_t nY, int32_t nRadius, struct D2DamageStrc * pDamage, uint32_t nCollisionFlags);
uint32_t __fastcall AreaEffectFindNearestUnit(struct D2SkillCallbackContextStrc * pContext, struct D2UnitStrc * pTargetUnit);
struct D2UnitStrc * __fastcall ApplyAreaHitAtUnit(::SGAMEDATA * nGame, struct D2UnitStrc * pUnit, int32_t nRange, fpAreaHitUnitFilter nSkillLevel);
uint32_t __fastcall AreaEffectIncrementHitCount(struct D2SkillCallbackContextStrc * pContext, struct D2UnitStrc * pTargetUnit);
eD2MissileHitFlags __fastcall ApplyAreaHitAtPos(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nX, int32_t nY, int32_t nRadius, uint32_t nCollisionFlags);
uint32_t __fastcall AreaEffectTrackBestUnitByUnitId(struct D2SkillCallbackContextStrc * pContext, struct D2UnitStrc * pTargetUnit);
struct D2UnitStrc * __fastcall FindNextUnitInAreaByGUID(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nX, int32_t nY, int32_t nRadius, uint32_t nCollisionFlags, uint32_t nAfterGUID, int * pnUnitCount);
void __fastcall UpdatePetMax(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nSkillId);
BOOL __fastcall CalcManaUse(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLevel);
BOOL __fastcall DeductManaCost(struct D2UnitStrc * pUnit, int32_t nManaCost);
uint32_t __fastcall CheckManaForCast(struct D2UnitStrc * pUnit);
struct D2UnitFindDataStrc * __fastcall FindUnitsInRange(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nRange, int32_t nX, int32_t nY);
void __fastcall FreeUnitFindData(::SGAMEDATA * nGame, struct D2UnitFindDataStrc * pUnitFindData);
BOOL __fastcall SetSrvDoFuncAndAttackTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused);
int32_t __fastcall BowDecreaseQuantity(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
int32_t __fastcall RemoveQuanityOnUse(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall CheckThrowableAmmo(struct D2UnitStrc * pUnit);
void __fastcall ApplySkillToHitAndDamage(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2UnitStrc * pWeapon);
void __fastcall Transmorgify(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
uint32_t __fastcall IsSkillBoundToClass(struct D2UnitStrc * pUnit, int32_t nSkillId);
BOOL __fastcall D2UpdateState(struct D2UnitStrc * pUnit, eD2States eState, int32_t bRemoveOnly);
// Sets skill data by entry type.
void __fastcall SetSkillDataByEType(struct D2UnitStrc * pUnitStrc, struct D2DamageStrc * nUnitLow, uint32_t dwValue, uint32_t nSkillId);
void __fastcall AppendDamageToUnitEvent(struct D2UnitStrc * pUnit, struct D2DamageStrc * pEvent, eSkillEType eSkillType, int32_t randomizeValue, int32_t nDuration, uint32_t * pdwHitSfxOut, int * pnSkillETypeOut);
BOOL __fastcall SrvStFuncAttack(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncThrow(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncKick(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncUnsummon(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncRemovePetBySkillParam(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
int32_t __fastcall CalcPerDelayInterval(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2SkillsTxt * pSkillData, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SetPeriodicSkillTimer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLevel, int32_t bReset);
int32_t __fastcall SetPeriodicStatOrSkillTimer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nStatId, eD2Skills eSkill, int32_t nSkillLvl, int32_t bPeriodicSkill);
struct D2UnitStrc * __fastcall LinkPortal(::SGAMEDATA * pGame, struct D2UnitStrc * pOwner, struct D2UnitStrc * pUnit, eD2LevelId eLevel, eD2LevelId nLevelId2);
BOOL __fastcall SpawnPortal(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eD2LevelId eLevel, struct D2UnitStrc * * ppPortal, int32_t nClassId, BOOL bIgnoreFindSpawnLocationMaybe);
BOOL __fastcall GetTargetOrCursorPos(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t * pnOutX, uint32_t * pnOutY);
void __fastcall NormalizeDirectionMin(int * pnDx, int * pnDy);
void __fastcall NormalizeDirectionPerp(int * pnDx, int * pnDy);
void __fastcall CreateMissileRing(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit, eMissilesId eMissileId, eD2Skills eSkill, int32_t nSkillLevel, int32_t nVelocity);
void __fastcall CreateMissileStar(::SGAMEDATA * pGame, int32_t nMissileCount, struct D2SkillArgStrc * pSkillArg);
int32_t __fastcall SpawnWeaponForHand(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwItemCode);
void __fastcall DispatchStateActiveFunc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nSkillId, int32_t nSkillLvl);
void __fastcall DispatchSrvDoFunc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t nSrvDoFuncIdx, eD2Skills eSkill, int32_t nSkillLvl);
struct D2UnitStrc * __fastcall CreateSummon(::SGAMEDATA * pGame, struct D2MonsterCastPetStrc * pPetCreation);
struct D2UnitStrc * __fastcall DropItemByCode(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t szItemCode, eD2ItemQuality eQuality);
void __fastcall ForEachUnitInRangeCallback(::SGAMEDATA * pGame, int32_t nUnitFindFlags, struct D2UnitStrc * pUnit, int32_t nSkillLevel, int32_t nDistance, fnSkillUnitProc ppfnProc);
void __fastcall ForEachUnitBaalWave(::SGAMEDATA * pGame, struct D2BaalWaveParamStrc * pBaalWaveParam);
void __fastcall InitBaalWaveParams(::SGAMEDATA * pGame, int32_t nUnitFindFlags, int32_t nX, int32_t nY, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLevel, ::fpBaalWaveFunction pfnBaalWave);
void __fastcall UpdatePassivesAndPets(struct D2UnitStrc * pUnit);
struct D2SkillStrc * __fastcall AllocSkillAndUpdatePassives(struct D2UnitStrc * pUnit, eD2Skills eSkill);
void __fastcall SetSkill(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLevel, BOOL bBool);
void __fastcall FreeSkillAndUpdatePassives(struct D2UnitStrc * pUnit, eD2Skills eSkill);
BOOL __fastcall IsSkillEquipped(struct D2UnitStrc * pUnit, eD2Skills eSkill);
void __fastcall ApplyAllPassiveStates(struct D2UnitStrc * pUnit);
void __thiscall CalcPetSkillDamage(struct D2UnitStrc * pThis, int * pnDamageOut);
int32_t __fastcall SetDamageOnEvent(struct D2UnitStrc * pUnit, struct D2DamageStrc * pEvent, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall AddRandomSkillDamage(struct D2UnitStrc * pUnit, int32_t * pDamageAccum, eD2Skills eSkill, int32_t nSkillLevel);
void __fastcall InitAnimTimerPercent(struct D2UnitStrc * pUnit, int32_t nPercent);
BOOL __fastcall ForceAttackTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall CanSwitchAi(struct D2UnitStrc * pUnit, int32_t nAiSpecialState);
int32_t __fastcall UnitFindTestCallback(struct D2UnitStrc * pUnit, struct D2UnitFindArgStrc * pSkillParam);
struct D2UnitStrc * __fastcall FindNearbyCorpse(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, int32_t nUnused, int32_t nMaxCorpses);
uint32_t __fastcall CheckMissileCollision(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t nMissileId);
int32_t __fastcall GetMeleeRangePlusFour(struct D2UnitStrc * pUnit);
void __fastcall ApplyAttackRateBuff(struct D2UnitStrc * pUnit, int32_t nAttackRate);
void __fastcall FreeMonsterMinions(struct D2UnitStrc * pUnit);
int32_t __fastcall GetUnitWalkVelocity(struct D2UnitStrc * pUnit);
int32_t __fastcall GetSummonMonsterClassId(struct D2UnitStrc * pUnit, int32_t bUseMonsterSpawnData, int32_t nSkillId, int32_t nSummonParam, int * pPtr, int * pnSpawnX, int * pnSpawnY);
uint16_t __fastcall CalcToHitAndApply(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillId, int32_t nSkillLvl, struct D2DamageStrc * pDamage, int32_t nExtraRange);
uint16_t __fastcall CalcMissileToHit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit2, struct D2UnitStrc * pUnit, uint32_t dwResultFlags, int32_t nToHitBonusExtra, struct D2DamageStrc * pDamage, int32_t nExtraRange);
struct D2SUnitEventStrc * __fastcall D2SetAuraEvent(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nUnitEvent, eD2Skills eSkill, int32_t nSkillLevel, uint32_t nItemEventFuncId, int32_t nQueueNo, int32_t nOwnerKey);
uint32_t __fastcall ApplyEffectToUnitsInRange(::SGAMEDATA * pGame, uint32_t nTargetFlags, struct D2UnitStrc * pUnit, int32_t nRadius, pfnSkillRangeCb fpCallback, void * pCallbackCtx);
void __fastcall DefaultExpireFunc(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
struct D2StatListExStrc * __fastcall SetStateWithExpiryTime(struct D2StateExArgStrc * pStateExArg);
void __fastcall SetStateWithCurse(struct D2UnitStrc * pUnitStrc, struct D2UnitStrc * pTarget, eD2Skills eSkill, int32_t nSkillLvl, eD2UnitStat eStat, eD2States eAuraState, PFN_StatExpireCallback pFunction);
struct D2UnitStrc * __fastcall CreatingAMissile(::SGAMEDATA * pGame, eMissilesId nSrvMissle, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl, int32_t nOffsetX, int32_t nOffsetY, int32_t nTargetX, int32_t nTargetY, int32_t bConsumeAmmo);
struct D2UnitStrc * __fastcall CreateMissileAtTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl, eMissilesId nMissileId, uint32_t nX, uint32_t nY);
struct D2UnitStrc * __fastcall CreateMissileFromUnit(::SGAMEDATA * pGame, eMissilesId nMissileId, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl, int32_t nOffsetX, int32_t nOffsetY, int32_t nTargetX, int32_t nTargetY, int32_t bConsumeAmmo);
void __fastcall ApplySkillDelay(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncShootArrow(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncGenericMeleeHit(::SGAMEDATA * pGame, struct D2UnitStrc * pAttacker, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncThrow(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncLeftHandThrow(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStartSkill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl, int32_t bSkipManaCost);
int32_t __fastcall SpawnMissileFunc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl, int32_t bApplyCastCost, int32_t bItemCast, int32_t bUseItemEffect);
int32_t __fastcall StartCurrentSkill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall PeriodicSkillSpawnAndTimer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall PeriodicSkillsCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nSkillId, int32_t nUnused);
void __fastcall PeriodicStatsCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nOwnerGUID, int32_t nSkillId);
BOOL __fastcall AllocSkillPoint(struct D2UnitStrc * pUnit, eD2Skills eSkill);
void __fastcall SelectSkill(struct D2UnitStrc * pUnit, int32_t leftOrRight, eD2Skills eSkill, uint32_t ownerId);
void __fastcall ClearSkills(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ApplyStunState(::SGAMEDATA * pGame, struct D2UnitStrc * pAttacker, struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall StunExpireAndRestoreAi(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatListEx);
struct D2StatListStrc * __fastcall CreateTimedAuraStatList(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit, eD2States eState, eD2Skills eSkill, int32_t nSkillLvl);
// 9 internal functions (defined in .cpp)

} // namespace D2Game::SKILLS::SkillsServer