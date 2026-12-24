#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2MissilesTxt;
struct D2RoomStrc;
struct D2SkillArgStrc;
struct D2UnitStrc;
struct D2fpSkillFuncArg;
typedef uint32_t eD2Skills;
#ifndef D2_DEFINED_FN_fpMissileSrvDoFuncData
#define D2_DEFINED_FN_fpMissileSrvDoFuncData
typedef int (__fastcall *fpMissileSrvDoFuncData)(struct D2UnitStrc * pUnit, void * pContext);
#endif

#ifndef D2_DEFINED_D2Missile031SpreadStrc
#define D2_DEFINED_D2Missile031SpreadStrc
struct D2Missile031SpreadStrc {
    int nOffsetX;
    int nOffsetY;
    int nDirection; // read as a byte
};

#endif // D2_DEFINED_D2Missile031SpreadStrc
#ifndef D2_DEFINED_D2Missile032SpreadStrc
#define D2_DEFINED_D2Missile032SpreadStrc
struct D2Missile032SpreadStrc {
    int nFrameThreshold;
    int nModulus; // idiv divisor
    int nTargetX;
};

#endif // D2_DEFINED_D2Missile032SpreadStrc
#ifndef D2_DEFINED_D2Missile036SpreadStrc
#define D2_DEFINED_D2Missile036SpreadStrc
struct D2Missile036SpreadStrc {
    int nFrameThreshold;
    int nSparkInterval; // spawn an Explodingarrowexp spark when frame % nSparkInterval == 0
    int nRockInterval; // spawn a Durieldeathrock when frame % nRockInterval == 0
};

#endif // D2_DEFINED_D2Missile036SpreadStrc
struct D2MissileCltCollideCtxStrc {
    struct D2UnitStrc * pMissile;
    struct D2UnitStrc * pOwner; // MissileGetOwnerUnit(pMissile)
    struct D2MissilesTxt * pMissileTxt;
};

#ifndef D2_DEFINED_D2MissileSrvDoFuncData
#define D2_DEFINED_D2MissileSrvDoFuncData
struct D2MissileSrvDoFuncData {
    int (__fastcall *pFunction)(struct D2UnitStrc *, void *);
    int nFlags;
};

#endif // D2_DEFINED_D2MissileSrvDoFuncData
namespace D2Client::UNIT::Missile {

void __fastcall InitVisual(struct D2UnitStrc * pUnit, intptr_t pSourceUnit);
int32_t __fastcall CltHitFuncProgOverlay(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncHoming(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncMephistoDoNotDraw(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
void __fastcall SetPathFromTotalFramesForCatapultChargedBall(struct D2UnitStrc * pUnit, intptr_t nUnused);
int32_t __fastcall CltHitFuncCatapultChargedBall(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncLightTrailJavelin(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncWorldStoneShake(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
void __fastcall LightMapSetQualityLevel(int nQualityLastCheck);
int __stdcall GetQualityLevel();
int32_t __fastcall SrvDoFuncData02(struct D2UnitStrc * pUnit, struct D2MissileCltCollideCtxStrc * pCtx);
int32_t __fastcall SrvDoFuncData01(struct D2UnitStrc * pUnit, struct D2MissileCltCollideCtxStrc * pCtx);
int32_t __fastcall SrvDoFuncData03(struct D2UnitStrc * pUnit, struct D2MissileCltCollideCtxStrc * pCtx);
int32_t __fastcall SrvDoFuncData07(struct D2UnitStrc * pUnit, struct D2MissileCltCollideCtxStrc * pCtx);
void __fastcall InitMissileUnit(struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, uint32_t nFlags);
void __fastcall FreeClientMissile(struct D2UnitStrc * pUnit);
int32_t __fastcall CltHitFuncHealingBolt(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
void __fastcall RemoveClientSide(struct D2UnitStrc * pUnit);
struct D2UnitStrc * __fastcall CreateMissile(struct D2SkillArgStrc * pSkillArg);
struct D2UnitStrc * __fastcall CastAttack(struct D2UnitStrc * pUnit, eMissilesId nMissileId, int32_t nX, int32_t nY, eD2Skills eSkill, int32_t nSkillLevel);
struct D2UnitStrc * __fastcall CreateMissileAtXY(struct D2UnitStrc * pUnit, eMissilesId neMissilesId, int32_t nX, int32_t nY, eD2Skills eSkill, int32_t nSkillLevel);
struct D2UnitStrc * __fastcall CreateFromUnitWithOffset(struct D2UnitStrc * pUnit, eMissilesId nMissileId, int32_t nOffsetX, int32_t nOffsetY, uint32_t nTargetX, uint32_t nTargetY, eD2Skills eSkill, int32_t nSkillLevel, int32_t nParticleParam);
struct D2UnitStrc * __fastcall CreateAtOwnerCoords(struct D2UnitStrc * pUnit, eMissilesId nMissileId, eD2Skills eSkill, int32_t nSkillLevel);
void __fastcall SpawnAreaOfEffect(struct D2UnitStrc * pUnit, int32_t * pMissileIds, uint32_t nMissileArraySize, int32_t nRadius, int32_t nChanceDivisor, int32_t nChanceThreshold);
void __fastcall CreateTrailMissile(struct D2UnitStrc * pUnit, eMissilesId nMissileId, int32_t nTotalFrames, int32_t nSubLoopParam);
void __fastcall SpawnRandomScatter(struct D2UnitStrc * pUnit, uint32_t nSpawnInterval, int32_t nCount, int32_t nRadius, eMissilesId nMissileId);
struct D2UnitStrc * __fastcall CreatePeriodicTrail(struct D2UnitStrc * pUnit, int32_t nRadius, int32_t nInterval, eMissilesId nMissileId);
void __fastcall InitFallingZPos(struct D2UnitStrc * pUnit);
void __fastcall InitDescentAnim(struct D2UnitStrc * pUnit);
void __fastcall CreateMultiShatter(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, eMissilesId nMissileId, int32_t nCount);
void __fastcall CreateSubWithSound(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, eMissilesId nMissileId, int nGameFrame, int32_t nLevel);
void __fastcall CreateRandomSubInRadius(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, int32_t nMissileId, int32_t nRadius);
void __fastcall CreatePeriodicAreaSub(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, eMissilesId nMissileId, uint32_t nGameFrame);
void __fastcall CreateDirectionalSub(struct D2UnitStrc * pUnit, eMissilesId nMissileId);
void __fastcall SpawnMissilesInArea(struct D2UnitStrc * pUnit, int32_t nCenterX, int32_t nCenterY, int32_t nRadius, eMissilesId nMissileId, eD2Skills eSkill, int32_t nSkillLevel, int32_t nChance, int32_t nStep);
void __fastcall CreatePatternAtUnitPos(struct D2UnitStrc * pUnit, int32_t nRadius, eMissilesId nMissileId, eD2Skills eSkill, int32_t nSkillLevel, uint32_t nChance, int32_t nStep);
void __fastcall CreateRadialBurst(struct D2UnitStrc * pUnit, eMissilesId nMissileId, int32_t nSecondaryCount, int32_t nStep, int32_t nSubLoopMult);
int32_t __fastcall CltHitFuncSubMissileFan(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncFireExplosion(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncGasCloud(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncPotionExplode(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncHolyBolt(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncImmolationArrow(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncIceShatter(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncChainLightning(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncMeteorCenter(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncRandomSubMissile(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncBoneSpear(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SkillFuncCreateAtTarget(struct D2fpSkillFuncArg * pArg, struct D2UnitStrc * pUnit);
int32_t __fastcall CltHitFuncLightningFury(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall SkillFuncCreateAtTargetB(struct D2fpSkillFuncArg * pArg, struct D2UnitStrc * pUnit);
int32_t __fastcall CltHitFuncFistOfHeavensDelay(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
uint32_t __fastcall Create8DirectionalClient(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, eMissilesId nMissileId, eD2Skills eSkill, int32_t nSkillLevel, int32_t nStep);
int32_t __fastcall CltHitFuncPantherPotGreen(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncGrimWard(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncFrozenOrb(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncSubMissileBurst(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncFireHead(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncMephistoFlyingRocks(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncHellMeteorDown(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncInAirLanding(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncCatapultSpikeBall(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncCatapultMeteorBall(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncMoltenBoulder(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncMoltenBoulderEmerge(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncVinesTrail(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncFallingRock(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncRecyclerVine(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncBaalSpawnMonsters(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncNihlithak(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncIceBreak(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
void __thiscall CreateTowardObject(int32_t nObjectId, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
int32_t __fastcall CltHitFuncHfFragment1(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncHfFragment2(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncRadamentHandOfGod(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncTaintedSunFlash(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncQueenDeathGlob(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncDurielDeathRock(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
void __fastcall CltDoFuncWorldStoneShake(struct D2UnitStrc * pUnit);
int32_t __fastcall CltHitFuncCatapultColdBall(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncBaalTauntLightning(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __fastcall CltHitFuncBaalTauntPoison(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
void __fastcall ClientFrameUpdate(struct D2UnitStrc * pUnit);
struct D2UnitStrc * __fastcall ClientHitExplode(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, int32_t bForceExplode);
void __fastcall CltDoFuncFollowOwner(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncBasicMissile(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncGroundSplat(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncTrailOnStep(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncPoisonCloud(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncFireWall(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncFireWallMaker(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncHoming(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncLightningTrail(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncMeteorCenter(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncMonBlizzCenter(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncDieAtAnimEnd(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncScreenShake(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncTimedSubMissiles(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncBlizzard(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncSteerToTarget(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncFingerMageSpider(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncDiabWallMaker(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncCurseCenter(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncBoneSpear(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncFrozenOrb(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncFrozenOrbNova(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncBrDeathControl(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncBrDeathLightningBolt(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncDenOfEvilLight(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncCairnStones(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncMist(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncMephistoDeathControl(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncBossFireWallMaker(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncMephistoDoNotDraw(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncAndyControl(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncTowerChestSpawner(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncDistraction(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncDistractionFog(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncLightningTrailingJavelin(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncSucFireball(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncMoltenBoulder(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncEruptionCenter(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncVines(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncVolcano(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncRecyclerDelay(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncWakeMaker(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncTigerFury(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncBaalTauntControl(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncBladeShield(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncRoyalStrikeChaosIce(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncDiabloAppears(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncHfSpirit(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncHfFragment3(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncHfFragment(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncHfControl(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncIzualControl(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncHoradricStaff(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncRadamentDeath(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncTaintedSunControl(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncTaintedSunBall(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncQueenDeathCenter(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncDurielDeathControl(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncOverseerControl(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncNehlithakControl(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncNehlithakOrbit(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncBaalFxControl(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncBaalFxSpirit(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncWorldStoneChip(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncAnyaCenter(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncAncientDeathCenter(struct D2UnitStrc * pUnit);
void __fastcall CltDoFuncHurricane(struct D2UnitStrc * pUnit);
// 19 internal functions (defined in .cpp)

} // namespace D2Client::UNIT::Missile