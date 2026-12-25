#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DamageStrc;
struct D2MissilesTxt;
struct D2RoomStrc;
struct D2SkillCallbackContextStrc;
struct D2StatListExStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2LevelId;
typedef uint32_t eD2Skills;
typedef uint32_t eD2States;
typedef uint32_t eD2UnitStat;
typedef uint32_t eMissilesId;

D2_PACKED_BEGIN struct __attribute__((packed)) D2SubMissileAreaArgStrc {
    struct D2UnitStrc * pOwner; // copied to D2SkillArgStrc.pOwner
    struct D2UnitStrc * pMissile; // the exploding missile; copied to D2SkillArgStrc.pMissile
    eD2Skills eSkill; // copied to D2SkillArgStrc.eSkillNo
    int nSkillLevel; // the builders store the skill level; copied to D2SkillArgStrc.nSkillLevel
    int nMaxCount; // sub-missile cap; the callback returns 0 once D2SkillCallbackContextStrc.nHitCount reaches it
    int nSubMissileId; // MissilesTxt HitSubMissile1; copied to D2SkillArgStrc.nMissileTxtNo
}; D2_PACKED_END

union MISSMODE_SrvDoFn01_BasicMissile_Slotmc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct D2MissilesTxt * pMissileTxt;
    int32_t nPathCoordIdx;
};

namespace D2Game::MISSILES::MissilesMode {

void __fastcall SetDamage(::SGAMEDATA * pGame, struct D2UnitStrc * pOwner, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage);
int32_t __fastcall CalcElementalDamage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage);
void __fastcall SetDamageByElementType(::SGAMEDATA * pGame, struct D2UnitStrc * pMissile, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamageStruct, int nDuration);
void __fastcall SetElementalDamageField(int32_t nMissileUnit, struct D2UnitStrc * pMissile, int32_t nUnused, struct D2DamageStrc * pDamageStruct, int32_t nDamage);
int __fastcall GetElementalDamageField(int32_t nUnused1, struct D2UnitStrc * pMissile, int32_t nUnused2, struct D2DamageStrc * pDamageStruct, int32_t nUnused3);
void __fastcall ClearDamageStruct(::SGAMEDATA * pGameStrc, struct D2UnitStrc * nMissileId, struct D2DamageStrc * pDamage);
void __fastcall AddElementalDamageBonus(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, int32_t nBonusDamage);
BOOL __fastcall SpawnRadialPattern(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, eMissilesId nMissileId, eD2Skills eSkill, int32_t nSkillLevel, int32_t nRing2Step, int32_t nRing1Step, int32_t nSubLoopMult);
void __fastcall SpawnAreaPattern(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nRadiusParam, eMissilesId nMissileId, int32_t nTotalFrames);
void __fastcall SpawnSubMissileAlongPath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eMissilesId eMissileId, int32_t nTotalFrames, int32_t nSubLoopMult);
void __fastcall SpawnPortal(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2LevelId eLevel);
BOOL __fastcall SrvHitFuncAreaElementalDamageExplosion(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncAreaPhysicalDamageExplosion(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncSpawnRadialSubMissiles(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncAreaSplashDamage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncWallHitDelegateToAreaDamage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncHealTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncBlockSelfHitByState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncSpawnMonsterAtHit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncAreaDamageWithSpawnPattern(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncPierceOrExplodeOnWall(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncChainPierceWithBounce(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncAreaDamageWithDurationMod(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncAreaDamageAndRadialBurst(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncSpawnStationarySubMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncApplyAuraStateToTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncApplyTerrorToMonster(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncApplyWarCryBuff(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncApplyTimedAuraState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
uint32_t __fastcall CreateSubMissileAtFrame(struct D2SkillCallbackContextStrc * pContext, struct D2UnitStrc * pTargetUnit);
BOOL __fastcall SrvHitFuncSpawnSubMissileAtFrameInArea(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncApplyTimedAuraStateFiltered(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
uint32_t __fastcall CreateSubMissileInvertFrame(struct D2SkillCallbackContextStrc * pContext, struct D2UnitStrc * pTargetUnit);
BOOL __fastcall CreateDirectionalMissiles(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit, eMissilesId eMissileId, eD2Skills eSkill, int32_t nSkillLevel, int32_t nStride);
BOOL __fastcall SrvHitFuncSpawnDirectionalSubMissiles(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncSpawnStationarySubMissileAtPos(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncReturnTrue(::SGAMEDATA * pGame, struct D2UnitStrc * pMissile, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncApplyTerrorNearMinion(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncSpawnSpreadSubMissilesOnFirstFrame(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncSpawnSpreadSubMissiles(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncLeechHpToOwner(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncSpawnPortalOnWallHit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncSetRoomPortalFlag(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncActivateObjectOnWallHit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncSpawnSubMissileAtWallHit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall SrvHitFuncAlwaysPierce(::SGAMEDATA * pGame, struct D2UnitStrc * pMissile, struct D2UnitStrc * pTarget);
void __fastcall SetPathFromTotalFramesCallback(struct D2UnitStrc * pMissile, intptr_t nUnused);
BOOL __fastcall SrvHitFuncSpawnMissileStarPattern(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncSpawnRandomMonsterAtHit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncCastScatterMissiles(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncHealTargetRandom(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncSpawnFixedMissileStar(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncAreaDamageLargeMonstersAndRadialBurst(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncSpawnSubMissileAtDirectionPoint(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncBlockHitUntilFrame(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncSpawnUpToThreeSubMissiles(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncSpawnEightDirectionSubMissiles(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncApplyDruidAuraWithMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncSpawnMonsterFromSkillParam(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncDrainTargetManaPercent(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncAreaDamageAndSpawnSubMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncSpawnRandomOffsetSubMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncSpawnDualRadialSubMissiles(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncDispatchSrvDoFunc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
void __fastcall SrvDmgFuncPhysToElementalByCalc1(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage);
void __fastcall SrvDmgFuncRecalcElementalWithClear(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage);
void __fastcall SrvDmgFuncFreezeLengthFromColdLengthPct(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage);
void __fastcall SrvDmgFuncRollChanceFlagBlessedAim(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage);
void __fastcall SrvDmgFuncConvertColdLengthToFreezeLength(::SGAMEDATA * pGame, struct D2UnitStrc * pMissile, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage);
void __fastcall SrvDmgFuncCopyColdLengthToFreezeLength(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage);
void __fastcall SrvDmgFuncElementalBonusVsUndeadDemon(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage);
void __fastcall SrvDmgFuncSetTargetNotControlled(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage);
void __fastcall SrvDmgFuncSetStunLengthFromParam1(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage);
void __fastcall SrvDmgFuncApplyProgOverlayToTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage);
void __fastcall SrvDmgFuncSetStunLengthFromSkillParam(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage);
void __fastcall SrvDmgFuncSynergyCappedPoisonLength(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage);
void __fastcall SrvDmgFuncScaleByDamagePctThenElemBonus(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage);
void __fastcall SrvDmgFuncRollMonsterSizeKnockbackChance(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage);
void __fastcall ApplyMissileHitDamage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pEvent);
BOOL __fastcall RedemptionHitNoMana(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, int nEvent, uint32_t dwReserved);
BOOL __fastcall RedemptionHitWithMana(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, int nEvent, uint32_t dwReserved);
BOOL __fastcall SrvHitFuncSpawnTyraelAndOpenPortal(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
void __fastcall ExpireAndFree(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t bOnExpire);
void __fastcall StatExpireCallbackClearState(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
void __fastcall DefaultCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nIndex);
BOOL __fastcall SrvHitFuncSpawnSubMissileInvertFrameInArea(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int __fastcall Hits(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, int32_t bForceHit);
int __fastcall SrvDoFuncBasicMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncPoisonTrail(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncStationaryCloud(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncFireWall(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncFireWallMaker(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncGuidedMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncMonBlizzCenter(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncBatLightningBolt(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncBlizzardCenter(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncFingerMageSpider(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncDiabWallMaker(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncBoneWallMaker(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncGrimWard(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncFrozenOrb(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncFrozenOrbNova(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncCairnStones(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncTowerChestSpawner(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncBladeCreeper(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncDistraction(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncLightningTrailingJavelin(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncSubMissileTrail(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncEruptionCenter(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncVines(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncTornado(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncVolcano(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncRecyclerDelay(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncVineRecyclerDelay(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncRabiesPlague(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncTwinWaveMaker(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncTigerFury(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncBaalTauntControl(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncRoyalStrikeChaosIce(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall SrvHitFuncSpawnHitSubMissilesAndHit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SrvHitFuncSpawnHitSubMissiles(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int __fastcall SrvDoFuncRadamentDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncBaalFxControl(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncTimedSubMissiles(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall SrvDoFuncBasicMissileThunk(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
// 13 internal functions (defined in .cpp)

} // namespace D2Game::MISSILES::MissilesMode