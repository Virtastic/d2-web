#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2ObjectInitFnArg;
struct D2QuestArgStrc;
struct D2QuestDataStrc;
struct D2UnitStrc;
struct SGAMEDATA;

namespace D2Game::Quests::QUESTS::A5Q2 {

// NotifyQuestState (A5Q2 = Rescue on Mount Arreat / free the barbarian prisoners, NPC Qual-Kehk=0x203).
// Quest-state-change notifier passed to SetStateAndBroadcast. Guard: only sends the 0x20 quest
// update packet to the player when the quest has reached a terminal-ish state -- i.e. is Completed(0)
// OR FinishedInPreviousGame(0xf), AND is NOT in the transient JustCompleted(0xd)/CannotComplete(0xe)
// states. Otherwise no-op. Reads QuestRecord bits for QUEST_RescueOnMountArreat.
BOOL __fastcall NotifyQuestState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall UpdateQuestStep(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall SetCompleteForPartyMember(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall SetCannotComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
int32_t __fastcall FindBarricadeGroup(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit);
void __fastcall MonsterKilledCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
void __fastcall PlayerJoinedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
int32_t __fastcall SpawnBarricadePrisoners(struct D2QuestDataStrc * pQuestData, struct D2ObjectInitFnArg * nBarricadeObjPtr, int32_t nBarricadeGroupIdx);
void __fastcall InitFuncCagedWussie(struct D2ObjectInitFnArg * pInitArg);
BOOL __fastcall PropagateCompleteToParty(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PlayCompletionSound(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall CheckWussieBarricade(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall IncrementWussieKillCount(::SGAMEDATA * pGame, int32_t nUnused, struct D2UnitStrc * pUnit);
void __fastcall OnBarricadeDestroyed(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pBarricadeUnit);
int32_t __fastcall GetRemainingPrisonersCount(struct D2QuestDataStrc * pQuestData);
void __fastcall PrisonerTimerCallback(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit);
BOOL __fastcall FindBarricadePortal(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * * ppPortalOut);
void __fastcall OnWussieAllPrisonersFreed(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit1, struct D2UnitStrc * pUnit2);

} // namespace D2Game::Quests::QUESTS::A5Q2