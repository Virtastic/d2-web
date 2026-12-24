#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2CharStatsTxt;
struct D2ClientStrc;
struct D2LevelPlayerCountArgStrc;
struct D2RoomStrc;
struct D2UnitDataPlayerStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2LevelId;

#ifndef D2_DEFINED_D2CharItemStrc
#define D2_DEFINED_D2CharItemStrc
struct D2CharItemStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    int dwItemCode;
    char nBodyLoc;
    uint8_t nItemCount;
    uint8_t field_0x6;
    uint8_t field_0x7;
};

#endif // D2_DEFINED_D2CharItemStrc
#ifndef D2_DEFINED_D2PartyDataStrc
#define D2_DEFINED_D2PartyDataStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2PartyDataStrc {
    uint32_t nUnitGUID;
    uint32_t nLifePercent;
    eD2LevelId eLevelId;
    uint8_t nSkippedUpdates;
    uint8_t field_0xd;
    uint8_t field_0xe;
    uint8_t field_0xf;
    struct D2PartyDataStrc * pPrev;
}; D2_PACKED_END

#endif // D2_DEFINED_D2PartyDataStrc
struct D2PlayerHostileCheckArgStrc {
    BOOL bHostile;
    struct D2UnitStrc * pPlayer;
};

namespace D2Game::PLAYER::Player {

void __fastcall CommandPlayersX(DWORD count);
void __fastcall AllocPlayerInteractedArray(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall FreeInteractions(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall FillPlayerUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t dwUnitGUID);
void __fastcall FreeAllResources(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall FreePlayers(::SGAMEDATA * pGame);
void __fastcall ClearTargetIfMatch(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit);
void __fastcall MoveToLocationWithTimeout(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nTargetX, int32_t nTargetY);
void __fastcall CreateStarterItems(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CharStatsTxt * pCharStatsTxt, int32_t nItemIndex, struct D2CharItemStrc * pCharItem);
void __fastcall CreateAllStarterItems(struct D2UnitStrc * pUnit, ::SGAMEDATA * pGame, uint8_t byAct);
void __fastcall SendAllItemsToClient(struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient);
int32_t __fastcall GetPlayerTradeTickOrBusy(struct D2UnitStrc * pPlayer);
void __fastcall ClearCutsceneFlag(struct D2UnitStrc * pUnit);
void __fastcall EndInteraction(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall CancelInteraction(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall PlaceCorpse(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, DWORD dwPlayerId, POINT * pPoint);
void __fastcall SetUniqueId(struct D2UnitStrc * pUnit, uint32_t dwUniqueId);
uint32_t __fastcall GetPlayerUniqueId(struct D2UnitStrc * pUnit);
void __fastcall DestroyPortalPair(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall GoldDropGoldFromInventory(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD dwRequesterId, int32_t nGoldAmount);
uint32_t __fastcall CheckItemMovePermission(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
int32_t __fastcall SetHotkey(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nHotkey, uint16_t wSkillId, int32_t byHand, int32_t nItemGUID);
void __fastcall CountLivingPlayerInLevelCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2LevelPlayerCountArgStrc * pArgs);
int32_t __fastcall CountLivingPlayersInLevel(::SGAMEDATA * pGame, eD2LevelId eLevelId);
void __fastcall CountLivingPlayersCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD * pnAlivePlayerCount);
int32_t __fastcall CountPlayers(::SGAMEDATA * pGame);
void __fastcall HandleDeathPenalties(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pKillerUnit);
void __fastcall CheckIsHostileToPlayer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2PlayerHostileCheckArgStrc * pbHostile);
BOOL __fastcall HasHostilePlayer(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer);
void __fastcall CheckPlayerIsHostileToThis(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2PlayerHostileCheckArgStrc * pbHostile);
DWORD __fastcall CountPlayersWithFilter2(::SGAMEDATA * pGame, struct D2UnitStrc * pnFilter);
struct D2UnitStrc * __fastcall GetActiveWeaponForSkill(struct D2UnitStrc * pUnit);
void __fastcall EquipmentRecalcDualWieldWeaponStats(struct D2UnitStrc * pUnit, int32_t bResetWeaponStats);
void __fastcall WeaponApplyEquippedWeaponStats(struct D2UnitStrc * pUnit, int32_t bResetWeaponStats);
// 8 internal functions (defined in .cpp)

} // namespace D2Game::PLAYER::Player