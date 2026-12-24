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

namespace D2Game::Quests::QUESTS::A5Q4 {

// NotifyQuestState (Betrayal of
// Harrogath / kill Nihlathak). Quest-update callback passed to SetStateAndBroadcast. Sends quest-log update
// (msg 0x22) to the player only when the quest is in a finished/just-completed/cannot-complete terminal state
// (Completed | FinishedInPreviousGame), but NOT yet acknowledged via JustCompleted/CannotComplete. Gates
// client log refresh on real completion.
int __fastcall NotifyQuestState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
bool __fastcall StatusFilter(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2BitBufferStrc * pBitBufferEx, BYTE * pbyStatusCode);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall UpdateQuestStep(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall CheckNearNihlathak(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall SetCompleteForPartyMember(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PropagateCompleteToParty(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall SetCannotComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PlayCompletionSound(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
uint8_t __fastcall OnNihlathakSpeak(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData);
void __fastcall MonsterKilledCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
void __fastcall SetAnyaTimerEvent(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall SpawnNihlathakPortalTimer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
void __fastcall ClaimReward(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall OnNihlathakAI(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall NpcSpawnPortalInAct5(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
// 1 internal function (defined in .cpp)

} // namespace D2Game::Quests::QUESTS::A5Q4