#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2QuestArgStrc;
struct D2QuestDataStrc;
struct D2UnitStrc;
struct SGAMEDATA;

namespace D2Game::Quests::QUESTS::A1Q1 {

// A1Q1 (Den of Evil) -- "should I push
// the quest log/journal update to this player?" predicate, run via SetStateAndBroadcast. Reads the player's
// QUEST_DenOfEvil record. Returns 0 (suppress the per-player journal/state broadcast) when the quest is
// already fully resolved for that player: i.e. when (Completed OR FinishedInPreviousGame) AND NOT
// JustCompleted AND NOT CannotCompleteQuestInGame. Otherwise it calls SendQuestUpdateToPlayer to refresh that
// client's quest log. This is the broadcast-filter handed to every SetStateAndBroadcast call in this file.
BOOL __fastcall MarkCompleteQuest(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall SyncQuestStepToPlayer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall RespecGrantRespecReward(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall DeactivateRespecQuest(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall SetCannotCompleteInGame(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PlayCompletionSound(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall SetPartyMemberRewardStates(::SGAMEDATA * pIterGame, struct D2UnitStrc * pUnit, ::SGAMEDATA * pGame);
BOOL __fastcall PropagateRewardToParty(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
uint32_t __fastcall GetDenMonstersLeftToKillCount(struct D2QuestDataStrc * pQuestData);
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
uint8_t __fastcall TimerNotifyCompletion(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData);
void __fastcall MonsterKilledCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);

} // namespace D2Game::Quests::QUESTS::A1Q1