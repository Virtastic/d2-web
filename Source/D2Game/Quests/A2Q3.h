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

namespace D2Game::Quests::QUESTS::A2Q3 {

// A2Q3 "The Tainted Sun" - per-player notify callback (passed to SetStateAndBroadcast).
// Re-pushes quest-update msg 10 to a player if the quest is finished (Completed OR FinishedInPreviousGame)
// but NOT yet flagged JustCompleted and NOT flagged CannotComplete. Used to keep clients' quest UI in sync.
// No state transitions written here - read-only gate, then SendQuestUpdateToPlayer(game,unit,10).
BOOL __fastcall NotifyTaintedSunComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall SetCannotComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PropagateRewardToParty(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall SendDarknessPacket(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall SendSunRestoredPacket(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall OnViperAmuletInit(struct D2QuestDataStrc * pQuestData, struct D2ObjectInitFnArg * pInitArg);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
BOOL __fastcall UpdateQuestRecord(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall CheckViperAmuletRoomComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PlayCompletionSound(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall CountPlayersNeedingViperAmulet(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall OperateFuncActivateTaintedSunAltar(struct D2ObjectOperateFnArg * pOperation);
bool __fastcall IsTaintedSunComplete(::SGAMEDATA * pGame);
void __fastcall InitTaintedSunForAct(::SGAMEDATA * pGame, char nActNo);
uint8_t __fastcall GetTaintedSunFlag(struct D2QuestDataStrc * pCallerQuestData);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
uint8_t __fastcall TimerCheckDarkness(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
// 4 internal functions (defined in .cpp)

} // namespace D2Game::Quests::QUESTS::A2Q3