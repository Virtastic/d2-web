#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2MapAIStrc;
struct D2ObjectInitFnArg;
struct D2QuestArgStrc;
struct D2QuestDataStrc;
struct D2UnitStrc;
struct SGAMEDATA;

namespace D2Game::Quests::QUESTS::A5Q1 {

// A5Q1 (Siege on Harrogath) NPC-gossip
// refresh hook. Iterated per player after a state change; if the quest is Completed/FinishedInPreviousGame
// but NOT JustCompleted and NOT CannotComplete, pushes a fresh quest log update (id 0x1f=31) to that player
// so the journal/Larzuk dialog state stays in sync. Returns 0 to continue iteration.
BOOL __fastcall NpcGossipHandler(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
bool __fastcall StatusFilter(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2BitBufferStrc * pBitBufferEx, BYTE * pbyIconFlag);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall SyncQuestProgress(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
// A5Q1 state-10 (player-left) handler: removes the player's GUID from this quest's participant list. No quest-state bit changes.
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall CheckNearShenk(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall SetCompleteForPartyMember(::SGAMEDATA * pGameRaw, struct D2UnitStrc * pUnit, ::SGAMEDATA * pGame);
// A5Q1: if this player just completed the quest (JustCompleted 0xd) and is in a party, propagate completion to every party member via SetCompleteForPartyMember.
BOOL __fastcall PropagateCompleteToParty(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall SetCannotComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
// A5Q1: per-player, if JustCompleted(0xd) play the quest-complete sound/event (SetupUpdateEvent 0x50). Iterator cb after Shenk's death.
BOOL __fastcall PlayCompletionSound(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall MonsterKilledCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
void __fastcall AdvanceStateFromZeroToOne(struct D2QuestDataStrc * pQuestData);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
void __fastcall ClaimReward(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
// A5Q1 object init fn 70: empty stub (no-op). Placeholder object initializer slot.
void __fastcall InitFuncLarzukGreeting(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncLarzukStandard(struct D2ObjectInitFnArg * pInitArg);
void __fastcall OnOverseerDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall OnPresetObjectLoad(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2MapAIStrc * pMapAI);
// 1 internal function (defined in .cpp)

} // namespace D2Game::Quests::QUESTS::A5Q1