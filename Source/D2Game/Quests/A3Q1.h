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
struct D2ObjectOperateFnArg;
struct D2QuestArgStrc;
struct D2QuestDataStrc;
struct D2UnitStrc;
struct SGAMEDATA;

namespace D2Game::Quests::QUESTS::A3Q1 {

// Objects_InitFn49 — object-init for
// the QUEST_SpokeToHratli (Q17) helper monster, NOT Lam Esen. NOTE: despite the A3Q1 namespace this whole
// file is Lam Esen's Tome (QUEST_LamEsensTome / publicly "A3Q2"); only the first few fns (InitFn49/50, Q17_*)
// belong to SpokeToHratli and merely share this file. Role: if SpokeToHratli quest data exists and its record
// state 0xd (JustCompleted) is NOT yet set, lazily spawn the unique Q17 monster (monstats 0xfd, Neutral) and
// cache its GUID in the quest-specific struct so it is only spawned once.
void __fastcall InitFuncHratliStart(struct D2ObjectInitFnArg * pInitArg);
BOOL __fastcall GetHratliCoords(::SGAMEDATA * pGame, int32_t * pnCoords);
void __fastcall InitFuncHratliEnd(struct D2ObjectInitFnArg * pInitArg);
void __thiscall InitHratliMapAi(void * pThis, struct D2MapAIStrc * pMapAI);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
void __fastcall InitObjectMode(struct D2QuestDataStrc * pQuestData, struct D2ObjectInitFnArg * pObjectInitFnArg);
BOOL __fastcall PlayerNotifyCompleted(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PlayerUpdateTomeState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall CompleteQuestStates(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall RewardStatPoints(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall LockCompletingQuest(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall StateHandlerPlayTomeHandInSound(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ItemPickedUpCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ItemDroppedCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall OperateFuncActivateLamEsensTome(struct D2ObjectOperateFnArg * pOperation);
void __fastcall PlayerDroppedWithQuestItemCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerJoinedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
void __fastcall CheckPlayerHasTome(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
bool __fastcall StatusFilter(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2BitBufferStrc * pBitBufferEx, BYTE * pbyStatusCode);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);

} // namespace D2Game::Quests::QUESTS::A3Q1