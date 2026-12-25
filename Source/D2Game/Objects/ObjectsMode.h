#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2ObjectModeArg;
struct D2ObjectOperateFnArg;
struct D2ObjectsTxt;
struct D2RoomStrc;
struct D2ShrinesTxt;
struct D2SkillStrc;
struct D2StatListExStrc;
struct D2UnitFindArgStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2ItemQuality;
typedef uint32_t eD2ItemTypes;
typedef uint32_t eD2LevelId;
typedef uint32_t eD2MonsterAnimMode;
typedef uint32_t eD2States;
typedef uint32_t eD2TimerTypeDWORD;
typedef uint32_t eD2UnitStat;
#ifndef D2_DEFINED_FN_PFN_StatExpireCallback
#define D2_DEFINED_FN_PFN_StatExpireCallback
typedef void (__fastcall *PFN_StatExpireCallback)(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
#endif

union Shrines_StormShrineFunction_Slotm8 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct D2ShrinesTxt * pTxtShrinesLocal;
    int32_t nNegRingOffset;
};

union Shrines_StormShrineFunction_Slotmc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct D2RoomStrc * pRoom;
    int32_t nRingOffset;
};

namespace D2Game::Objects::ObjectsMode {

// Drives day/night state transitions
// for ambient objects (e.g. torches, braziers). For class 399 objects, advances their animation frame using a
// seeded RNG and schedules the next frame event. For all others, queries the current period-of-day from the
// act environment: period 0 (night) activates the object and schedules re-check in 1000 frames; periods 1-2
// (day transitions) schedule re-check in 600 frames; day period deactivates the object. Called per-game-tick
// by the object-mode update path.
void __fastcall ObjmodeUpdateDayNightState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ObjmodeCreateRedPortal(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ObjmodeOpenObject(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ObjmodeDeactivateShrine(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ObjmodeUpdateFillProgress(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ObjmodeUpdateHoverTextExpiry(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ObjmodeUpdateTrapObject(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ObjmodeDispatchChestType(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ObjmodeUpdateProximityStateMachine(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall QuestDispatchObjectActivation(::SGAMEDATA * pGame, struct D2UnitStrc * pObject);
void __fastcall SendStateToClient(struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient);
void __fastcall PacketUpdateForClient(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient);
BOOL __fastcall OperateFuncUseTeleportPad(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncExplodingTrap(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncToggleDoor(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncUseStairway(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncUseWaygate(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncOpenTimedDoor(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncUseStairAlias(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncOpenSlimeDoor(struct D2ObjectOperateFnArg * pOperation);
void __fastcall ObjmodeSpawnRandomMonsters(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ObjmodeSpawnCompanionChests(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ObjmodeSpawnSiegeMonsterA(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ObjmodeSpawnSiegeMonsterB(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ObjmodeSpawnSiegeMonsterC(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ObjmodeSpawnSiegeMonsterD(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall OperateFuncUseObelisk(struct D2ObjectOperateFnArg * pOperation);
uint32_t __fastcall UnitIsAlive(struct D2UnitStrc * pUnit, struct D2UnitFindArgStrc * pUnitFindArg);
uint32_t __fastcall CanTargetMonster(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
struct D2StatListExStrc * __fastcall ApplyShrineBonus(struct D2UnitStrc * pUnit, struct D2UnitStrc * pAttacker, uint32_t nDurationInFrames, int32_t nSkillCalc, eD2UnitStat eStat, eD2States eAuraState, PFN_StatExpireCallback pFunction);
void __fastcall ShrinesHealthBoostFunc(struct D2ObjectOperateFnArg * pArguments, struct D2ShrinesTxt * pTxtShrines);
void __fastcall ShrinesManaBoostFunc(struct D2ObjectOperateFnArg * pArguments, struct D2ShrinesTxt * pTxtShrines);
void __fastcall ShrinesRefillFunc(struct D2ObjectOperateFnArg * pArguments, struct D2ShrinesTxt * pTxtShrines);
void __fastcall ShrinesHealthExchangeFunc(struct D2ObjectOperateFnArg * pArguments, struct D2ShrinesTxt * pTxtShrines);
void __fastcall ShrinesManaExchangeFunc(struct D2ObjectOperateFnArg * pArguments, struct D2ShrinesTxt * pTxtShrines);
void __fastcall ShrinesShrineOfEnirhsFunc(struct D2ObjectOperateFnArg * pArguments, struct D2ShrinesTxt * pTxtShrines);
void __fastcall ShrinesPortalShrineFunc(struct D2ObjectOperateFnArg * pArguments, struct D2ShrinesTxt * pTxtShrines);
void __fastcall ShrinesGemShrineFunc(struct D2ObjectOperateFnArg * pArguments, struct D2ShrinesTxt * pTxtShrines);
void __fastcall ShrinesStormShrineFunc(struct D2ObjectOperateFnArg * pArguments, struct D2ShrinesTxt * pTxtShrines);
void __fastcall ShrinesWarpingShrineFunc(struct D2ObjectOperateFnArg * pArguments, struct D2ShrinesTxt * pTxtShrines);
void __fastcall ShrinesExplodingShrineFunc(struct D2ObjectOperateFnArg * pArguments, struct D2ShrinesTxt * pTxtShrines);
void __fastcall ShrinesPoisonShrineFunc(struct D2ObjectOperateFnArg * pArguments, struct D2ShrinesTxt * pTxtShrines);
void __fastcall ShrinesCombatBoostFunc(struct D2ObjectOperateFnArg * pArguments, struct D2ShrinesTxt * pTxtShrines);
void __fastcall ShrineOnStaminaExpire(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
void __fastcall ShrinesStaminaBoostFunc(struct D2ObjectOperateFnArg * pArguments, struct D2ShrinesTxt * pTxtShrines);
void __fastcall ShrinesStatBoostFunc(struct D2ObjectOperateFnArg * pArguments, struct D2ShrinesTxt * pTxtShrines);
void __fastcall ShrineOnSkillExpire(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
void __fastcall ShrinesSkillBoostFunc(struct D2ObjectOperateFnArg * pArguments, struct D2ShrinesTxt * pTxtShrines);
BOOL __fastcall OperateFuncActivateShrine(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncSpawnRewardItem(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncTimedDestructible(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncOpenSecretDoor(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncSearchBookshelf(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncSpawnArmorDrop(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncSpawnWeaponDrop(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncDetonateExplosiveBarrel(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncActivateSimple(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncToggleAnimMode(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall InteractWithObject(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint16_t nUnitId, DWORD pUId, int * pTxt);
::SGAMEDATA * __fastcall Interact(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t nObjectType, DWORD nGid);
void __fastcall UpdateCollisionOnModeChange(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, DWORD nGid);
BOOL __fastcall OperateFuncA2Q4ArcaneSanctuaryPortal(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncPortalToAct4(struct D2ObjectOperateFnArg * pOperation);
void __fastcall ObjmodeClearObjectUnitLink(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pObject);
BOOL __fastcall OperateFuncPortal(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncActivatePortalObject(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncActivateWaypoint(struct D2ObjectOperateFnArg * pOperation);
void __fastcall TakeWaypoint(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nwpId, uint16_t nWaypointMasks);
uint32_t __fastcall ObjmodeShrineManaRefill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nBoostAmount);
uint32_t __fastcall ObjmodeShrineEnergyBoost(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nBoostAmount);
uint32_t __fastcall ObjmodeShrineDexterityBoost(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nBoostAmount);
uint32_t __fastcall ObjmodeShrineVitalityBoost(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nBoostAmount);
uint32_t __fastcall ObjmodeShrineStrengthBoost(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nBoostAmount);
uint32_t __fastcall ObjmodeShrineHealthRefill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nBoostAmount);
uint32_t __fastcall ObjmodeShrineSkillPointBoost(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nBoostAmount);
int __fastcall ReceiveItemToObject(::SGAMEDATA * pGame, DWORD dwPlayerGUID, DWORD dwObjectGUID, DWORD dwItemGUID, uint16_t nBoostValue);
void __fastcall ObjmodeHandleObjectDeactivation(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pObject);
void __fastcall ObjmodeOnWaypointFinish(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit);
void __fastcall ObjmodeFinalizePortalLink(::SGAMEDATA * pGame, struct D2UnitStrc * pOwner, DWORD dwBluePortalGUID, eD2LevelId eLevel);
void __fastcall HandleUnitRevival(::SGAMEDATA * pGame, struct D2UnitStrc * pOwner, struct D2UnitStrc * pUnit, bool * pbRevived);
BOOL __fastcall OperateFuncActivateHealingWell(struct D2ObjectOperateFnArg * pOperation);
struct D2UnitStrc * __fastcall SpawnDrop(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t sCode, eD2ItemQuality eItemQuality);
struct D2UnitStrc * __fastcall ObjmodeDropItemAtPosition(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nItemClassId, eD2ItemTypes eItemType);
struct D2UnitStrc * * __fastcall RollChestDrops(struct D2ObjectOperateFnArg * pUnitKill, eD2ItemQuality eQuality);
void __fastcall KillUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall MissleKilled(struct D2ObjectOperateFnArg * pKill);
BOOL __fastcall OperateFuncOpenSparklyChest(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncOpenChestSpawnMonster(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncOpenBossChestSpawnUniques(struct D2ObjectOperateFnArg * pOperation);
struct D2UnitStrc * * __fastcall ObjmodeRollChestDrops(struct D2ObjectOperateFnArg * pOperateArg);
BOOL __fastcall OperateFuncOpenChestNoMonster(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncOpenContainer(struct D2ObjectOperateFnArg * pOperation);
void __fastcall ObjmodeRollChestLoot(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall OperateFuncOpenTrapChestSkillTrigger(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncOpenUnlockedChest(struct D2ObjectOperateFnArg * pOperation);
void __fastcall DefaultCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2TimerTypeDWORD eTimerType);
// 13 internal functions (defined in .cpp)

} // namespace D2Game::Objects::ObjectsMode