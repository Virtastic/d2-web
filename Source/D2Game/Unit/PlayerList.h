#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;
struct SGAMEDATA;

#ifndef D2_DEFINED_D2UnitPlayerListStrc
#define D2_DEFINED_D2UnitPlayerListStrc
struct D2UnitPlayerListStrc {
    int32_t nUnitGUID;
    int32_t nRelationshipFlags; // Bitmask: 0x2=Muted, 0x4=Squelched, 0x8=Hostile
    int32_t nHostileDelay; // Timestamp for 10s waypoint/portal block after going hostile
    BOOL bIsPartied; // True if in same party
    struct D2UnitPlayerListStrc * pNext;
};

#endif // D2_DEFINED_D2UnitPlayerListStrc
namespace D2Game::UNIT::PlayerList {

void __fastcall AddPlayerEntry(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit1, struct D2UnitStrc * pUnit2);
void __fastcall RemoveFromList(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOtherPlayer);
void __fastcall SendRelationshipStatus(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit, uint32_t dwFlagMask, int32_t bSet);
uint32_t __fastcall GetFlagsMasked(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, uint32_t nMaskFlags);
uint16_t __fastcall GetFlags(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
void __fastcall SetPlayerRelationship(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, int32_t nRelationship);
uint16_t __fastcall IsPartied(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
void __fastcall SendRelationshipStatus2(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
void __fastcall PartySendRelationshipForPlayer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOtherUnit);
void __fastcall AddBothWays(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOtherPlayer);
void __fastcall PartyBroadcastPlayerToAllUnits(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall PartyRefreshPlayerListRelationships(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
DWORD __fastcall GetHostileDelay(struct D2UnitStrc * pUnit, struct D2UnitStrc * pPlayer);
void __fastcall SetHostileDelay(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, int32_t nDelayFrames);
void __fastcall RemoveFromListCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
void __fastcall PlayerDataFreePlayerList(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
// 1 internal function (defined in .cpp)

} // namespace D2Game::UNIT::PlayerList