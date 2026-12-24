#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DamageStrc;
struct D2InventoryStrc;
struct D2MonStatsTxt;
struct D2MonsterRegionFieldStrc;
struct D2MonsterRegionStrc;
struct D2RoomStrc;
struct D2SeedStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2Skills;

namespace D2Game::SKILLS::SkillItem {

// Seed-deterministically rolls up to 3
// unique monster GFX-component sets ("champion pack" members) into a D2MonsterRegionFieldStrc. Looks up the
// monster's MonStats2 to get the per-component variant counts; clamps the requested champion count to the
// free slots (max 3 minus existing pad count). Seeds an initial component set if none exists, picks one or
// two eligible components (those with >1 variant) at random, then for each new champion fills all 16
// component-variant bytes from the seed RNG (power-of-two counts use a mask, others use modulo), comparing
// against existing slots (16-byte memcmp) and retrying up to 3 times to avoid duplicate appearances. Advances
// *pSeed in place; increments pMonData->pad per added member. Stack-guarded; halts via Fog ErrorManager on
// null pSeed/pMonData.
void __stdcall SeedRollChampionPack(struct D2SeedStrc * pSeed, struct D2MonsterRegionFieldStrc * pMonData, int32_t nNumChampions);
int32_t __fastcall MonRegionRollRandomMonsterType(::SGAMEDATA * pGame, struct D2MonsterRegionStrc * pMonsterRegion, struct D2RoomStrc * pRoom, struct D2MonStatsTxt * * ppMonStatLine, uint8_t byBaseClassChance, int32_t bUseUMon);
int * __fastcall RollRoomSeed(struct D2RoomStrc * pRoom);
int32_t __fastcall MonsterRegionCheckSpawnDensity(struct D2MonsterRegionStrc * pMonterRegion, struct D2RoomStrc * pRoom);
BOOL __fastcall ItemSpellInitUseStackable(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, struct D2UnitStrc * pTarget, int nX, int nY, eD2Skills eSkill);
BOOL __fastcall IdentifyScrollSpell(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, struct D2UnitStrc * pTarget, int nX, int nY, eD2Skills eSkill);
BOOL __fastcall TownPortalScrollSpell(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, struct D2UnitStrc * pTarget, int nX, int nY, eD2Skills eSkill);
BOOL __fastcall ItemApplyConsumableEffects(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, struct D2UnitStrc * pTarget, int nX, int nY, eD2Skills eSkill);
BOOL __fastcall ItemApplyConsumableEffectsSimple(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, struct D2UnitStrc * pTarget, int nX, int nY, eD2Skills eSkill);
BOOL __fastcall ItemApplyPercentRestoration(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, struct D2UnitStrc * pTarget, int nX, int nY, eD2Skills eSkill);
BOOL __fastcall ItemApplyTimedBuffStats(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, struct D2UnitStrc * pTarget, int nX, int nY, eD2Skills eSkill);
BOOL __fastcall ItemRefreshBuffStates(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, struct D2UnitStrc * pTarget, int nX, int nY, eD2Skills eSkill);
BOOL __fastcall PSpell08AddItemValueToStat(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, struct D2UnitStrc * pTarget, int nX, int nY, eD2Skills eSkill);
BOOL __fastcall PSpell07OpenCube(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, struct D2UnitStrc * pTarget, int nX, int nY, eD2Skills eSkill);
BOOL __fastcall ItemCastFireballOnTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, struct D2UnitStrc * pTarget, int nX, int nY, eD2Skills eSkill);
BOOL __fastcall CastExplosivePotionSkill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, struct D2UnitStrc * pTarget, int nX, int nY, eD2Skills eSkill);
int32_t __fastcall DispatchItemSpell(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, struct D2UnitStrc * pTarget, int32_t nX, int32_t nY);
BOOL __fastcall SrvDoFuncUseScrollOrBook(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall ProcessPeriodicAuraTick(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nOwnerGUID, eD2Skills eSkill, int32_t nSkillLvl);
void __fastcall DeactivateAura(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nOwnerGUID, eD2Skills eSkill);
BOOL __fastcall ItemEventPhysDamageOnAttacked(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventLightningDamageOnAttacked(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventFireDamageOnAttacked(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventColdDamageWithFreezeLength(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventKnockback(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventChanceToFear(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventChanceToDimVision(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventDamageToMana(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventFreezeTarget(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
int32_t __fastcall CalcOpenWoundsHpRegen(int32_t nLevel, int * pValues);
BOOL __fastcall ItemEventOpenWounds(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventCrushingBlow(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventReplenishManaFlat(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventReplenishLifeFlat(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventLifeDrainDemon(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventSlowTarget(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventCastOnAttack(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventSkillOnGetHit(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventCastOnDeath(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventSetRestInPeace(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall ReanimateMonsterCallback(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pAttacker, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, int32_t nMonsterClassId, int32_t nOwnerGUID);
// Takes the address of a function whose signature changed in the 1167 issue batch.
BOOL __fastcall ItemEventReviveMonster(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, uint32_t eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventLaunchMissileOnOwner(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventApplyFreezeDamage(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, eD2Skills eSkill, int32_t nSkillLvl);
BOOL __fastcall ItemEventApplyHitDamage(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, eD2Skills eSkill, int32_t nSkillLvl);
// 2 internal functions (defined in .cpp)

} // namespace D2Game::SKILLS::SkillItem