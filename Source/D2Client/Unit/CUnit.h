#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2CreateMonsterUnitStrc;
struct D2GfxInfoStrc;
struct D2ObjectsTxt;
struct D2RoomStrc;
struct D2ServerCmdStrc;
struct D2SkillStrc;
struct D2UnitStrc;
typedef uint32_t eD2Skills;
typedef uint32_t eD2UnitType;
typedef uint32_t eOverlayId;
#ifndef D2_DEFINED_FN_fnUnitIterCallback
#define D2_DEFINED_FN_fnUnitIterCallback
typedef void (__fastcall *fnUnitIterCallback)(void * pUnit);
#endif

namespace D2Client::UNIT::CUnit {

struct D2UnitStrc * __fastcall UnitGetFromId(int32_t nUnitGUID, eD2UnitType eUnitType);
struct D2UnitStrc * __fastcall FindServerSideUnit(int32_t nUnitGUID, eD2UnitType eUnitType);
struct D2UnitStrc * __fastcall MissileGetOwnerUnit(struct D2UnitStrc * pUnit);
void __fastcall ClearChangedStatFlagsThunk(struct D2UnitStrc * pUnit);
struct D2GfxInfoStrc * __fastcall GetGfxInfo(struct D2UnitStrc * pUnit);
void __fastcall SetGfxSequenceData(struct D2UnitStrc * pUnit, DWORD dwCofDataFlags);
int32_t __fastcall GetGfxSequenceData(struct D2UnitStrc * pUnit);
void __fastcall SetPalShiftIndex(struct D2UnitStrc * pUnit, int32_t nPalShiftIndex);
int32_t __fastcall GetPalShiftIndex(struct D2UnitStrc * pUnit);
BOOL __fastcall WarpIsPointInClickArea(struct D2UnitStrc * pUnit, int32_t nClickX, int32_t nClickY);
uint32_t __fastcall IsSelected(struct D2UnitStrc * pUnit);
void __fastcall SetTargetByTypeAndGUID(struct D2UnitStrc * pUnit, eD2UnitType eUnitType, int32_t nTargetGUID);
void __fastcall FacePlayer(struct D2UnitStrc * pUnit);
void __fastcall TurnPlayerToFaceUnit(struct D2UnitStrc * pUnit);
BOOL __fastcall PlayerCanBeInterrupted(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill);
struct D2RoomStrc * __stdcall GetCurrentRoom();
// On period-of-day change, refresh object auto-light state across object lists.
void __stdcall UpdateObjectAutoLightOnPeriodChange();
struct D2ServerCmdStrc * __fastcall GetServerCmd(struct D2UnitStrc * pUnit);
void __fastcall SetServerCmd(struct D2UnitStrc * pUnit, struct D2ServerCmdStrc * pServerCmd);
void __fastcall ClearDeadSetAttackable(struct D2UnitStrc * pUnit);
void __fastcall SetDeadFlag(struct D2UnitStrc * pUnit);
int __fastcall IsActive(struct D2UnitStrc * pUnit);
int32_t __fastcall IsAlive(struct D2UnitStrc * pUnit);
struct D2UnitStrc * __fastcall GetConfirmedTargetUnit(struct D2UnitStrc * pUnit);
void __fastcall FreeLightMap(struct D2UnitStrc * pUnit);
void __fastcall IterateServerUnitsWithCallback(fnUnitIterCallback pfnCallback);
void __fastcall IterateMissilesWithCallback(fnUnitIterCallback pfnCallback);
void __fastcall IterateItemsWithCallback(fnUnitIterCallback pfnCallback);
uint16_t * __fastcall RoomGetWarpDestinationName(struct D2RoomStrc * pRoom, struct D2UnitStrc * pWarpUnit);
// Returns the localized display name (WCHAR*) of a unit by its type. Monsters: returns the player-owner
// override name if set, else the monstats NameStr locale string. Items: the items.txt wNameStr locale string.
// Objects: for open-warp objects walks the current and adjacent rooms to find the linked warp unit and
// returns its destination name; for shrines returns the shrine name string, for lockable/locked objects a
// generic locked string, doors map their anim mode to closed/open/destroyed strings, otherwise the
// objects.txt NameWideString. Halts (unrecoverable error) if pUnit is NULL; returns NULL for unknown unit
// types.
uint16_t * __fastcall GetName(struct D2UnitStrc * pUnit);
uint32_t __fastcall DecrementGfxTimer(struct D2UnitStrc * pUnit);
void __fastcall SetUnitFlag3(struct D2UnitStrc * pUnit);
void __fastcall SetLightRadius(struct D2UnitStrc * pUnit, int32_t nLightRadiusX);
void __fastcall UnitDoOverlay(struct D2UnitStrc * pUnit, eOverlayId eOverlay, uint32_t nDuration);
uint32_t __fastcall SkillIsTargetOwnedPet(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
uint32_t __fastcall SkillIsTargetAlliedUnit(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
void __fastcall SyncPathFromServer(struct D2UnitStrc * pDynamicPath);
int16_t __fastcall GetPlayerUnitPartyId(struct D2UnitStrc * pUnit);
struct D2RoomStrc * __fastcall FindRoom(int32_t nX, int32_t nY);
void __fastcall TeleportUnitToPosition(struct D2UnitStrc * pUnit, int32_t nX, int32_t nY, int32_t bWarpFade);
void __stdcall FreeAllUnits();
void __stdcall UpdateUnitGfxState();
void __fastcall FaceTarget(struct D2UnitStrc * pUnit, int32_t bImmediate);
uint32_t __fastcall CanInteractWith(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
void __fastcall RemoveObjectFromServerObjectTable(uint32_t nUnitGUID, eD2UnitType eUnitType);
void __fastcall RemoveFromClientHashTable(uint32_t dwUnitGUID, int32_t nUnitType);
struct D2UnitStrc * __fastcall CreateWarp(int32_t nUnitGUID, int32_t nClassId, int32_t nX, int32_t nY, eD2UnitType eUnitType, int32_t nItemAnimMode);
struct D2UnitStrc * __fastcall CreatePlayer(int32_t nUnitGuid, int32_t nClassId, int32_t nX, int32_t nY, char * szName);
struct D2UnitStrc * __fastcall CreateObject(int32_t nUnitGUID, int32_t nClassId, int32_t nX, int32_t nY, eD2UnitType eUnitType, int32_t nUnused, int32_t nState, uint8_t nInteraction);
struct D2UnitStrc * __fastcall CreateMonster(struct D2CreateMonsterUnitStrc * pCreateData, uint8_t * pItemSeed, uint8_t * pMonUModList, uint16_t nNameSeed, int16_t nBossId, int32_t bClientUnit);
struct D2UnitStrc * __fastcall CreateMissileOrMonster(int32_t nMonstatId, int32_t nX, int32_t nY, eD2UnitType eUnitType, int32_t nItemAnimMode);
void __fastcall CreateUnitsForMissiles(struct D2RoomStrc * pRoom);
uint32_t __fastcall HitTestScreen(struct D2UnitStrc * pUnit, int32_t nClickX, int32_t nClickY, struct D2ObjectsTxt * pObjectsTxt);
void __fastcall FreeInventory(struct D2UnitStrc * pUnit, int32_t bCheckInventory);
// 18 internal functions (defined in .cpp)

} // namespace D2Client::UNIT::CUnit