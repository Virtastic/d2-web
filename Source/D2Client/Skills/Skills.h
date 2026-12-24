#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2CUnitEventStrc;
struct D2RoomStrc;
struct D2SkillArgStrc;
struct D2StatListExStrc;
struct D2UnitStrc;
struct D2fpSkillFuncArg;
typedef uint32_t eD2Skills;
typedef uint32_t eMissilesId;
#ifndef D2_DEFINED_FN_fpSkillsFunc
#define D2_DEFINED_FN_fpSkillsFunc
typedef BOOL (__fastcall *fpSkillsFunc)(struct D2fpSkillFuncArg * pArg, struct D2UnitStrc * pUnit);
#endif

struct D2SkillNextTargetSearchStrc {
    struct D2UnitStrc * pNextUnit; // unit with the smallest GUID above nExcludeGUID (result)
    uint32_t nNextGUID; // its GUID; starts at 0xffffffff
    struct D2UnitStrc * pWrapUnit; // unit with the smallest GUID at or below the start GUID (wrap-around result)
    uint32_t nWrapGUID; // its GUID; starts at nExcludeGUID
    uint32_t nExcludeGUID; // GUID of the current target; the next one must be greater
    uint32_t nCount; // units visited
};

union SKILL_ExecuteClientProgressWithAura_Slotm8 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct D2UnitStrc * pUnitArg2Saved;
    int16_t * pnCltPrgFunc;
    int32_t nMissileX;
};

namespace D2Client::SKILLS::Skills {

// Computes a world-tile coordinate one
// step in front of pUnit based on its facing direction. Reads the 3-bit direction (GetDirection >> 3),
// applies precomputed cos/sin offset tables (8 directions), and writes result to *pX/*pY. Handles both
// dynamic-path and static-path units (objects/missiles). Falls back to (0, offsetY) if pDynamicPath is null.
void __fastcall GetPositionNextToPlayerDirection(struct D2UnitStrc * pUnit, int32_t * pX, int32_t * pY);
BOOL __fastcall GetCooordinates(struct D2UnitStrc * pUnit, int32_t * pX, int32_t * pY);
void __fastcall ScaleUpVelocityVector(int * pVX, int * pVY);
void __fastcall CalcPerpendicularUnitVector(int * pVX, int * pVY);
struct D2UnitStrc * __fastcall CreateMissileAtSkillTarget(struct D2UnitStrc * pUnit, eMissilesId neMissilesId, eD2Skills eSkill, int32_t nSkillLevel);
struct D2UnitStrc * __fastcall CastAttackWithDistanceCheck(struct D2UnitStrc * pUnit, eMissilesId neMissilesId, eD2Skills eSkill, int32_t nSkillLevel);
BOOL __fastcall CltCheckThrowableAmmo(struct D2UnitStrc * pUnit);
void __fastcall AssignProperLight(struct D2UnitStrc * pUnit, int32_t nMissileId);
struct D2UnitStrc * __fastcall CreateMissile(eMissilesId neMissilesId, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLevel, int32_t nOffsetX, int32_t nOffsetY, int32_t nX, int32_t nY);
uint32_t __fastcall GetTargetTypeForSkill(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit);
uint32_t __fastcall CheckTarget(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, uint32_t nTargetFlags);
void __fastcall ForEachUnitInRadius(struct D2UnitStrc * pUnit, int32_t nCenterX, int32_t nCenterY, int32_t nRadius, uint32_t nTargetFlags, fpSkillsFunc fpCallback, void * pCallbackData, int32_t bExcludeAuraImmune);
BOOL __fastcall RadiusCallbackIncrementCounter(struct D2fpSkillFuncArg * pFuncArg, struct D2UnitStrc * pUnit);
int32_t __fastcall FindClosestTarget(struct D2UnitStrc * pUnit, int32_t nCenterX, int32_t nCenterY, int32_t nRadius, uint32_t nTargetFlags);
BOOL __fastcall RadiusCallbackFindMinMaxGUID(struct D2fpSkillFuncArg * pFuncArg, struct D2UnitStrc * pUnit);
struct D2UnitStrc * __fastcall FindClosestTargetWithStats(struct D2UnitStrc * pUnit, int32_t nCenterX, int32_t nCenterY, int32_t nRadius, uint32_t nTargetFlags, int nExcludeGUID, uint32_t * pdwResultCount);
BOOL __fastcall CltStFuncCheckThrowableAmmoOrWeapon(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncCheckThrowableAmmoAndWeapon(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncCheckTargetIsPetWithFlag(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltStFuncAlwaysAllow(struct D2UnitStrc * pUnit, eD2Skills eD2Skill, int nSkillLvl);
BOOL __fastcall CltDoFuncBowShootArrow(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CltDoFuncBowThrowItem(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
int32_t __fastcall CastSkillClientArgsReversed(struct D2UnitStrc * pUnit, eD2Skills eSkill, uint32_t nSkillLevel, int32_t nOwnerGUID);
uint32_t __fastcall ExecuteClientDoFunc(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLevel, int32_t bHasTarget);
uint32_t __fastcall CltSetSkillFromCurrent(struct D2UnitStrc * pUnit);
void __fastcall ExecuteClientProgressFunc(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, eD2Skills eSkill, int32_t nSkillLevel, int32_t nTargetX, int32_t nTargetY, uint8_t bDirection);
void __fastcall ExecuteClientProgressWithAura(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, eD2Skills eSkill, int32_t nSkillLevel, int32_t nTargetX, int32_t nTargetY, int32_t nProgressIndex);
int32_t __fastcall CltStartSkillCast(struct D2UnitStrc * pUnit, int * pnCastArgs);
int32_t __fastcall ProcessCastFromPacket(struct D2UnitStrc * pUnit, int * pnCastArgs);
void __fastcall SpawnMissilesAtTarget(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, eMissilesId neMissilesId, eMissilesId eMissilesId2, eD2Skills eSkill, int32_t nSkillLevel, int32_t nVelocity);
void __fastcall CreateMissileSpiralGrid(int32_t nSkillLevel, struct D2SkillArgStrc * pSkillArg);
void __fastcall ProcessActiveStateEffects(struct D2UnitStrc * pUnit);
void __fastcall SetMissileDirectionCallback(struct D2UnitStrc * pUnit, intptr_t nDirection);
void __fastcall CreateMissileScatter(struct D2UnitStrc * pUnit, struct D2SkillArgStrc * pSkillArg, int32_t nRadius, int32_t nCount);
BOOL __fastcall StartNormalAttackOnTarget(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit);
void __fastcall ApplyDamageReduction(struct D2UnitStrc * pUnit, int32_t nReductionPercent);
uint32_t __fastcall SpawnRandomMissilesInArea(struct D2UnitStrc * pUnit, eMissilesId pMissileId, int32_t nCount, int32_t nRadius, eD2Skills eSkill, int32_t nSkillLevel);
void __fastcall CltProcessActiveSkill(struct D2UnitStrc * pUnit, eD2Skills eExpiredSkill, struct D2StatListExStrc * nExpiredSkillLevel);
void __fastcall CreateActiveSkillStatList(struct D2UnitStrc * pUnit);
void __fastcall CltAdjustSkillTabBonuses(struct D2UnitStrc * pUnit, int32_t nBonusDelta, uint32_t neSkillEType, uint8_t nSkillPage);
uint32_t __fastcall CheckMissileCollisionAtTarget(struct D2UnitStrc * pUnit, int32_t nMissileId);
int32_t __fastcall GetMeleeRangePlusFour(struct D2UnitStrc * pUnit);
void __fastcall CltAllocStatListForSkill(struct D2UnitStrc * pUnit, int32_t nAttackRate);
struct D2CUnitEventStrc * __fastcall AttachClientStateHandler(struct D2UnitStrc * pUnit, int nClientEvent, int32_t nSkillId, int32_t nSkillLevel, uint32_t nHandlerIdx, int32_t nEventType, int32_t nEventState);
// 6 internal functions (defined in .cpp)

} // namespace D2Client::SKILLS::Skills