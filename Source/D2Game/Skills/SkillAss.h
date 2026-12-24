#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DamageStrc;
struct D2MonEquipTxt;
struct D2SkillCallbackContextStrc;
struct D2SkillsTxt;
struct D2StatListExStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2States;
typedef uint32_t eD2UnitStat;
typedef uint32_t eMissilesId;

struct D2MindBlastArgStrc {
    struct D2DamageStrc * pDamage;
    int32_t nConvertChance;
    int32_t nConvertLength;
    int32_t nConvertLengthRange;
};

struct D2SkillAreaDamageArgStrc {
    struct D2DamageStrc * pDamage;
    int32_t nToHit;
    uint16_t wResultFlags;
    uint16_t _pad0A;
    uint32_t dwHitFlags;
    uint8_t nSrcDam;
    uint8_t _pad11;
    uint8_t _pad12;
    uint8_t _pad13;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2SkillCurseArgStrc {
    eD2Skills eSkill;
    int32_t nSkillLvl;
    int32_t nDurationFrames;
    eD2States eTargetState;
    int32_t anStatIds[6];
    int32_t anStatValues[6];
}; D2_PACKED_END

union Skills_SrvDoFunc_047_CloakOfShadows_Slotm14 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    int32_t nPassiveStatsLeft;
    short * pAuraStat;
};

namespace D2Game::SKILLS::SkillAss {

struct D2MonEquipTxt * __fastcall GetVelocityAndSpreadForMissile(int32_t nMonStatsId);
BOOL __fastcall SrvStFuncPsychicHammer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncPsychicHammer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncMartialArtsCharge(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncChargeUpStackMelee(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncElementalChargeRelease(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __stdcall ApplyChargeUpDamage(struct D2UnitStrc * pUnit, struct D2StatListExStrc * pStatList, struct D2DamageStrc * pDamage);
void __fastcall ApplyProgressiveDamageToTarget(struct D2UnitStrc * pUnit, struct D2DamageStrc * pDamage);
void __fastcall DispatchChargeUpDamage(struct D2UnitStrc * pUnit, struct D2DamageStrc * pDamage);
uint32_t __fastcall AreaCallbackApplyCopiedDamage(struct D2SkillCallbackContextStrc * pContext, struct D2UnitStrc * pUnit);
int32_t __fastcall GetChargeUpMissile(struct D2UnitStrc * pUnit, int32_t nSkillId);
uint32_t __fastcall GetChargeUpCalcValue(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncChargeReleaseAreaExplosion(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncChargeReleaseCircleSpawn(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall InitMissilePath(struct D2UnitStrc * pUnit, intptr_t nInitSeed);
void __fastcall BuildSpiralMissilePath(struct D2UnitStrc * pUnit, intptr_t nSeed);
BOOL __fastcall SrvDoFuncChargeReleaseMissileRing(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncChargeReleaseMultiElementScatter(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncChargeReleaseGroundStrike(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncChargeReleaseSingleMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncChargeReleaseRandomMissileBurst(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall ReleaseChargeUpAttack(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2DamageStrc * pDamage);
BOOL __fastcall SrvStFuncDragonTalon(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncDragonTalon(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall CastScatterMissiles(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOwner, eMissilesId pMissileTxtId, int32_t nMissileCount, int32_t nSpread, eD2Skills eSkill, int32_t nSkillLevel);
BOOL __fastcall SrvDoFuncChargeReleaseScatterMissiles(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
struct D2UnitStrc * __fastcall CreateSummon(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t nX, uint32_t nSpawnY, struct D2SkillsTxt * pSkillsTxt, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncSummonBladeSentinel(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncSummonTrapSentry(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncDragonClaw(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncDragonClaw(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall ClearAllChargeUpStates(struct D2UnitStrc * pUnit);
uint32_t __fastcall ApplyTimedStateWithCurseExpiry(struct D2SkillCallbackContextStrc * pContext, struct D2UnitStrc * pUnit);
BOOL __fastcall SrvDoFuncCloakOfShadows(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncBladeFury(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall StatExpireCallbackClearStateSetFlag(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
BOOL __fastcall SrvStFuncBladeFury(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall EquipSummonItems(::SGAMEDATA * pGame, struct D2UnitStrc * pOwner, struct D2UnitStrc * pUnit, uint32_t eSkill, int32_t nLevel, int32_t nItemLevel, int32_t bOnInit);
BOOL __fastcall SrvDoFuncSummonShadowClone(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncDragonTail(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncDragonTailFireExplosion(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall OnConversionExpire(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pConversionStats);
uint32_t __fastcall AuraCallbackMindBlast(struct D2SkillCallbackContextStrc * pContext, struct D2UnitStrc * pUnit);
BOOL __fastcall SrvDoFuncMindBlast(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncDragonFlight(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvStFuncBladeShield(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncVenomBladeShieldAreaPulse(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
uint32_t __fastcall AuraCallbackAreaDamage(struct D2SkillCallbackContextStrc * pContext, struct D2UnitStrc * pUnit);
BOOL __fastcall SrvDoFuncBladeShieldSpinDamage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall SrvDoFuncBladeShieldActivate(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
// 9 internal functions (defined in .cpp)

} // namespace D2Game::SKILLS::SkillAss