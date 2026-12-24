#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2CoordStrc;
struct D2ObjectInitFnArg;
struct D2ObjectOperateFnArg;
struct D2QuestArgStrc;
struct D2QuestDataA2Q4Strc;
struct D2QuestDataStrc;
struct D2RoomStrc;
struct D2UnitStrc;
struct SGAMEDATA;

namespace D2Game::Quests::QUESTS::A2Q4 {

// A2Q4 "The Arcane Sanctuary" -
// ActiveFilter. Decides whether an NPC (target classId) currently has a quest-active gossip option for this
// player. Returns false if Sanctuary already Completed(0). For Drognan(0x14b): blocked if RewardAwaits(1);
// offers Step0x07 if portal not yet placed, or Step0x08 once portal exists (sSub.bHaremBlockerNeutral). For
// Atma/Cain (0xb1 stateFlag==1, 0xc9 stateFlag==2): offers Completed path unless RewardAwaits set. Filtered
// out if the chosen quest-record state bit is already set.
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall NotifyArcaneComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall UpdateQuestRecord(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall CheckJournalState(::SGAMEDATA * pGame);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArg);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall SetCannotComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall CheckArcaneAndReward(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall OnHoradricStaffAssembled(::SGAMEDATA * pGame);
// A2Q4 - StubNoop1. Empty quest-table slot stub (returns nothing). No quest-state effect.
void __fastcall OnJerhynCreated(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY);
// A2Q4 - StubNoop2. Empty quest-table slot stub. No quest-state effect.
void __fastcall OnAct2Guard2Created(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY);
BOOL __fastcall CheckJerhynGateOpen(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall BlockHaremRoomForPlayerAccess(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit);
void __fastcall InitFuncHaremBlocker(struct D2ObjectInitFnArg * pInitArg);
BOOL __fastcall CheckDistanceToHaremBlocker(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall IsSanctuaryComplete(::SGAMEDATA * pGame);
BOOL __fastcall GetSummonerCoords(::SGAMEDATA * pGame, struct D2CoordStrc * pCoord);
BOOL __fastcall CheckJustCompleted(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall OperateFuncReadHorazonsJournal(struct D2ObjectOperateFnArg * pOperation);
void __fastcall InitFuncArcaneSanctuaryPortal(struct D2ObjectInitFnArg * pInitArg);
void __fastcall SetObjectOperateState(::SGAMEDATA * pGame, int32_t nFromLevelId);
// 2 internal functions (defined in .cpp)

} // namespace D2Game::Quests::QUESTS::A2Q4