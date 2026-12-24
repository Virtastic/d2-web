#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2ObjectInitFnArg;
struct D2ObjectOperateFnArg;
struct D2QuestArgStrc;
struct D2QuestDataStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef int32_t eD2MonsterClassId;

namespace D2Game::Quests::QUESTS::A2Q6 {

// a2q5.cpp - AI callback for The Summoner. When Summoner is killed, advances quest state and notifies players.
void __fastcall AICallbackSummoner(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall OnPlayerJoin(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall NotifySevenTombsComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall UpdateQuestRecordStep(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PlayCompletionSound(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall PlayCompletionSoundAll(::SGAMEDATA * pGame);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall CheckDurielLairAndComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall SetDurielCompleteOnPartyMember(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PropagateRewardToParty(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall SetCannotComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
bool __fastcall StatusFilter(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2BitBufferStrc * pBitBufferEx, BYTE * pbyStatusCode);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
uint8_t __fastcall OnEndCallback(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData);
void __fastcall SetTombEntryOnPartyMember(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall CheckTombEntryAndPropagate(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall MonsterKilledCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, eD2MonsterClassId nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
void __fastcall PlayerJoinedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
void __fastcall SendTombLevelInfo(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
uint32_t __fastcall GetNextFalseTombPortalClassId(struct D2QuestDataStrc * pQuestData);
uint32_t __fastcall GetNextFalseTombPortalClassIdForGame(::SGAMEDATA * pGame);
uint8_t __fastcall TimerCreatePortal(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData);
// Q14 helper: scans the victim object's room for any UNIT_WARP and walks the operating player through it (SUnit::TakeStairs). Used by the tomb-stairs operate fn.
void __fastcall TakeStairs(struct D2ObjectOperateFnArg * pOperateArg);
uint32_t __fastcall OperateStairsToTombs(struct D2ObjectOperateFnArg * pOperateArg);
void __fastcall InitFuncTombChamberObject(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncTyraelsDoor(struct D2ObjectInitFnArg * pInitArg);
// Q14 predicate: true if The Seven Tombs is introduced AND the Duriel/town portal has NOT yet been created (!bPortalCreated). Inverse of GetPortalCreatedFlag.
BOOL __fastcall IsPortalNotCreated(::SGAMEDATA * pGame);
void __fastcall InitFuncHoradricOrifice(struct D2ObjectInitFnArg * pInitArg);
void __fastcall CompleteHoradricStaffOnPartyMember(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall OperateFuncUseHoradricOrifice(struct D2ObjectOperateFnArg * pOperation);
void __fastcall OnStaffUsedInOrifice(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
// 1 internal function (defined in .cpp)

} // namespace D2Game::Quests::QUESTS::A2Q6