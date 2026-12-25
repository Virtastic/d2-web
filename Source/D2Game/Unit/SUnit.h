#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2DamageStrc;
struct D2LvlWarpTxt;
struct D2PresetUnitStrc;
struct D2QServerUnitRecordStrc;
struct D2RoomStrc;
struct D2SeedStrc;
struct D2TimerStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2Skills;
typedef uint32_t eD2TimerTypeDWORD;
typedef uint32_t eD2UnitType;
#ifndef D2_DEFINED_FN_fpExecuteOnUnitFunction
#define D2_DEFINED_FN_fpExecuteOnUnitFunction
typedef BOOL (__fastcall *fpExecuteOnUnitFunction)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
#endif
#ifndef D2_DEFINED_FN_fpSUnitIterateCallback
#define D2_DEFINED_FN_fpSUnitIterateCallback
typedef void (__fastcall *fpSUnitIterateCallback)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArgs);
#endif

struct D2SUnitStairs {
    uint32_t nX;
    uint32_t nY;
    struct D2LvlWarpTxt * pRoomEx;
    struct D2RoomStrc * pRoom;
    struct SGAMEDATA * pGame;
};

namespace D2Game::UNIT::SUnit {

struct D2UnitStrc * __fastcall GetNextUnit(struct D2UnitStrc * pUnit);
void __fastcall SetSeed(struct D2UnitStrc * pUnit, struct D2SeedStrc * pSeed);
void __fastcall SetItemSeeds(struct D2UnitStrc * pUnit, struct D2SeedStrc * pSeed);
// Increments and returns pGame->anUnitGuidCounters[eUnitType], skipping -1.
uint32_t __fastcall IncrementUnitGUIDCounter(::SGAMEDATA * pGame, eD2UnitType eUnitType);
uint32_t __fastcall MaskLow7Bits(uint32_t nValue);
// Finds a unit by type and GUID in the game's unit hash tables. Walks the unit linked list (pNext) matching dwUnitId.
struct D2UnitStrc * __fastcall FindUnitFromTable(::SGAMEDATA * pGame, eD2UnitType eUnitType, uint32_t nUnitGUID);
// Returns the owner unit (parent) of the given unit. Checks eUnitFlagsEx bit 10 (has owner flag), then looks up eOwnerType/nOwnerGUID via FindUnitFromTable.
struct D2UnitStrc * __fastcall GetOwnerUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
struct D2UnitStrc * __fastcall GetKillerUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall InsertUnitIntoHashTable(struct D2UnitStrc * pUnit, ::SGAMEDATA * pGame);
void __fastcall SetClient(struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient);
struct D2ClientStrc * __fastcall UnitGetClient(struct D2UnitStrc * pUnit, char * szFile, int32_t nLine);
void __fastcall ClearUpdateData(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall InitUpdateEventAttachEventSound(struct D2UnitStrc * pUnit, eD2TimerTypeDWORD nUpdateType, struct D2UnitStrc * pUpdateUnit);
void __fastcall InitAnimFrame(struct D2UnitStrc * pUnit);
void __fastcall GetTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
struct D2UnitStrc * __stdcall GetTargetEx(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall FreeCombatAndChangeAnimMode(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD dwMode);
void __fastcall LinkPortalCoords(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
struct D2UnitStrc * __fastcall FindPortalOwnerUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
struct D2UnitStrc * __fastcall IteratePlayerOrMonsterUnits(::SGAMEDATA * pGame, int eUnitType, void * pCallbackArg, ::fpExecuteOnUnitFunction pfnCallback);
void __fastcall IterateAllUnits(::SGAMEDATA * pGame, fpSUnitIterateCallback fpFunction, void * pArgs);
void __fastcall SetTimerListIfUnitExists(struct D2UnitStrc * pUnit, struct D2TimerStrc * pTimer);
struct D2TimerStrc * __fastcall GetTimerList(struct D2UnitStrc * pUnit);
void __fastcall ClearAnimTimerEvents(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall InitAnimTimerEvents(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall InitAnimTimerEventsFromPercent(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nPercent);
void __fastcall InitAnimTimerEventsWithDelay(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nDelay);
void __fastcall InitAnimTimerEventsFromFrame(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nFrame);
void __fastcall ClearAnimAndTriggerEndAnim(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall GetTypeAndMode(struct D2UnitStrc * pUnit, struct D2QServerUnitRecordStrc * pOutRecord);
::SGAMEDATA * __fastcall GetGamePointer(struct D2UnitStrc * pUnit);
void __fastcall SetNecroPet(struct D2UnitStrc * pUnit, uint32_t nNecroPetGUID);
int32_t __fastcall GetNecroPet(struct D2UnitStrc * pUnit);
void __fastcall SetSparklyChestFlag(struct D2UnitStrc * pUnit, uint8_t bIsSparklyChest);
uint8_t __fastcall GetSparklyChestFlag(struct D2UnitStrc * pUnit);
BOOL __stdcall GetInteractInfo(struct D2UnitStrc * pUnit, eD2UnitType * peUnitType, uint32_t * pnUnitGUID);
void __stdcall SetInteractInfo(struct D2UnitStrc * pUnit, eD2UnitType eInteractUnitType, uint32_t dwInteractGUID);
void __stdcall ClearInteractInfo(struct D2UnitStrc * pUnit);
BOOL __fastcall CheckForModeZeroDeath(struct D2UnitStrc * pUnit);
uint32_t __fastcall CheckIfCanAttackTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall CheckSkillTargetAlignment(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, eD2Skills eSkill);
void __fastcall SetAlignment(struct D2UnitStrc * pUnit, uint8_t nAlignment, int32_t nOldAlignment);
void __fastcall SetUninterruptableState(struct D2UnitStrc * pUnit, int32_t bSet);
BOOL __fastcall PlayerCancelMapReveal(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2TimerTypeDWORD eTimerType, int32_t dwUnused2, int32_t dwUnused3);
struct D2RoomStrc * __fastcall GetTargetRoom(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
uint16_t __fastcall GetPartyId(struct D2UnitStrc * pUnit);
BOOL __fastcall SetDamageHitClass(struct D2DamageStrc * pEvent, uint32_t dwHitClass);
void __fastcall UpdateRoomClientVisibility(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom);
void __fastcall PlaceUnitInRoom(struct D2UnitStrc * pUnit, int32_t nX, int32_t nY, ::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nInitMode);
void __fastcall RelocateUnitToRoom(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY);
int32_t __fastcall ProcessUnitMovement(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
struct D2UnitStrc * __fastcall GetInteractedNpc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
uint32_t __fastcall CanUseSkillOnTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, eD2Skills eSkill);
BOOL __fastcall SkillCanUnitTargetAlly(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOther);
BOOL __fastcall RelocateUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom, uint32_t nX, uint32_t nY, int32_t bFindFreeSpace, int32_t nRelocMode);
void __fastcall TakeStairs(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pObject);
struct D2UnitStrc * __fastcall CreateUnit(eD2UnitType eUnitType, int32_t nClassId, int32_t nPosX, int32_t nPosY, ::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t bPlaceInRoom, int32_t nInitialMode, uint32_t pMonsterData);
void __fastcall UnlinkUnitFromRoom(struct D2UnitStrc * pUnit, ::SGAMEDATA * pGame, int32_t bDisallowNotify);
void __fastcall FreeServerUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall FreeWarpUnits(::SGAMEDATA * pGame);
struct D2UnitStrc * __fastcall SpawnUnitByType(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, eD2UnitType eUnitType, int nClassId, int32_t nX, int32_t nY, int32_t bInitItem, uint32_t dwUnitFlags);
void __fastcall SpawnPresetUnit(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, struct D2PresetUnitStrc * pPresetUnit);
void __fastcall SpawnPresetUnitsForRoom(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom);
void __fastcall FreeInventoryItems(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall Clear(struct D2UnitStrc * pUnit, eD2TimerTypeDWORD nUpdateType);
void StaticInitGnSeedCounter();
// 5 internal functions (defined in .cpp)

} // namespace D2Game::UNIT::SUnit