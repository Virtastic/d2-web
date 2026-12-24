#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2ServerIncomingStatus;

struct D2PartyJoinArgsStrc {
    struct D2UnitStrc * pInvitee;
    struct D2UnitStrc * pInviter;
    uint16_t nPartyId;
    uint8_t field_0xa;
    uint8_t field_0xb;
};

namespace D2Game::PLAYER::PlayerScreen {

// Builds and sends a 0x5A
// event-message packet to a client. Zeroes a D2SCmdSystemMsgStrc, fills packet ID 0x5A, message type 0x07,
// the target unit GID, and maps nPartyEventCode (event subtype 1-11) to a color code. Dispatches via
// NET_D2GS_SERVER_Send_0x5A_EventMessages. Used for party/relationship notifications.
void __thiscall SendPlayerEvent(struct D2ClientStrc * pThis, uint32_t pUnitGid, uint8_t nPartyEventCode);
void __fastcall PartyScreenSetCorpseLootPermission(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, uint32_t bNewState, int * pnError);
void __fastcall PartyScreenUpdateMuteRelation(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, uint32_t bNewState, int * pnError);
void __fastcall PartyScreenUpdateSquelchRelation(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, uint32_t bNewState, int * pnError);
void __fastcall AssignPlayerToParty(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2PartyJoinArgsStrc * pPartyJoinArgs);
void __fastcall PartyScreenAcceptPartyInvite(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pInvitee, uint32_t dwUnused1, int * pnError);
void __fastcall PartyScreenCancelPartyInvite(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pInvitee, uint32_t dwUnused1, int * pnError);
void __fastcall PartyScreenSendPartyInvite(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, uint32_t dwUnused1, int * pnError);
void __fastcall PartySendPlayerLeftEvent(::SGAMEDATA * dwUnused, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOther);
void __fastcall SendPlayerPartyInfo(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
void __fastcall PartyScreenLeaveParty(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, uint32_t bOn, int * pnError);
void __fastcall PartyScreenSetHostileForPlayer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
void __fastcall PartyScreenToggleHostile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, uint32_t bWantHostile, int * pnError);
void __fastcall SendAllPlayersPartyInfo(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
eD2ServerIncomingStatus __fastcall PartyScreenDispatchAction(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int nActionIndex, uint32_t dwTargetUnitId, uint32_t bOn);
int __fastcall PartyScreenClearHostileRelation(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
void __fastcall PartyScreenSetHostileRelation(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
uint32_t __fastcall CheckUnitsCanSeeEachOther(uint32_t dwUnused, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOtherUnit);
// 3 internal functions (defined in .cpp)

} // namespace D2Game::PLAYER::PlayerScreen