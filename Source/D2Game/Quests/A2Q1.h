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

namespace D2Game::Quests::QUESTS::A2Q1 {

// A2Q1: send the act-2 "quest update"
// UI/log notification (event 8) to a player, but only when the quest is in a finished-ish state that hasn't
// yet been surfaced. Fires only if (Completed OR FinishedInPreviousGame) AND NOT JustCompleted AND NOT
// CannotCompleteQuestInGame. Otherwise returns without notifying. Used as the broadcast callback when
// transitioning to Completed/RewardAwaits.
BOOL __fastcall NotifyRadamentComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
// A2Q1 callback[0xa]: registered in the state-handler table (handler[10]). No A2Q1-specific
// logic of its own; forwards to the shared quest handler. Present so slot 0xa is non-null in the dispatch
// table.
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall UpdateQuestRecord(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall SetRadamentRewardOnPartyMember(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall SetCannotComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall CheckRadamentKillAndReward(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
uint8_t __fastcall OnEndCallback(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData);
BOOL __fastcall CheckBookOfSkillAndSound(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall MonsterKilledCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall OnPlayerJoin(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);

} // namespace D2Game::Quests::QUESTS::A2Q1