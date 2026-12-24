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

namespace D2Game::Quests::QUESTS::A3Q4 {

// ActiveFilter -- The Golden Bird (internal Q21; public Act3 Q1, despite A3Q4 namespace).
// ActiveFilter: decides whether a given NPC/target should currently engage in this quest's dialog.
// Returns false outright once the quest is Completed or RewardAwaits.
// Otherwise gates on which quest item the player holds and the step state:
//   target 0xfe = Alkor (alchemist): active if player carries the Golden Bird ("g34"=0x20343367) or RewardAwaits.
//   target 0x108 = bird/jade interact obj: active if player carries Jade Figurine ("j34"=0x2034336a).
//   target 0xf5 = Meshif: active if holds Jade and NOT yet Step0x02, OR holds Golden Bird and NOT yet Step0x04.
// Quest items: j34=Jade Figurine, g34=Golden Bird. Reward (later) xyz=Potion of Life.
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
BOOL __fastcall PlayerNotifyCompleted(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall StatusFilter(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2BitBufferStrc * pBitBufferEx, BYTE * pbyStatusCode);
void __fastcall PlayerSetGoldenBirdQuestState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ItemPickedUpCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
// Q21_Callback_10 -- Golden Bird quest event 10 handler (registered as fpQuestStateHandler[10] in InitData).
// Calls the shared implementation.
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerDroppedWithQuestItemCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerJoinedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
void __fastcall MonsterKilledCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);

} // namespace D2Game::Quests::QUESTS::A3Q4