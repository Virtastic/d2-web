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
struct D2QuestDataA1Q5Strc;
struct D2QuestDataStrc;
struct D2QuestGUIDStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2Quests;

namespace D2Game::Quests::QUESTS::A1Q5 {

BOOL __fastcall NotifyQuestStateToPlayer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall SyncQuestStepToPlayer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall SetObjectMode3ForClosedQuest(struct D2QuestDataStrc * pQuestData, struct D2ObjectInitFnArg * pInitArg);
BOOL __fastcall SetRewardForPlayersInTower(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall OperateFuncReadTowerTome(struct D2ObjectOperateFnArg * pOperation);
// A1Q5 (Forgotten Tower) per-player completion iterator callback (invoked from OnTowerComplete for each
// player). Skips players already Completed. If the player is in LEVEL_TowerCellarLevel5: sets
// JustCompleted+Completed, clears RewardAwaits, fires attach-sound event 0x25, and appends the player GUID
// into the quest's bounded reward-GUID array (capacity 0xc). Players outside the tower level receive
// QUESTSTATE_CannotCompleteQuestInGame instead.
BOOL __fastcall MarkCompleteForPlayersInTower(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall CheckAndUpdateOnAreaEntry(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nAreaFlag);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
BOOL __fastcall SetCannotCompleteInGame(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall SetPartyMemberRewardStates(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PropagateRewardToParty(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall SetCompletionForTrackedPlayers(::SGAMEDATA * pGame, struct D2QuestGUIDStrc * pQuestGUIDBase, eD2Quests eQuest, int32_t nSoundId);
uint8_t __fastcall TimerNotifyCompletion(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData);
void __stdcall SpawnCountessDeathEffect(struct D2QuestDataStrc * pQuestData, struct D2QuestDataA1Q5Strc * pA1Q5Data);
void __fastcall TriggerCountessDeathEffect(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit);
void __fastcall MonsterKilledCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
// A1Q5 (The Forgotten Tower) per-game quest registration. Zeroes the state-handler table then wires the
// per-state callbacks: [0]=Callback_00 (gossip), [3]=Callback_03 (area/tower entry), [8]=Callback_08
// (Countess/clear), [0xa]=Callback_10 (player left), [0xb]=Callback_11 (Akara dialog/turn-in),
// [0xd]=Callback_13 (reload). Sets nQuestIdReal=QUEST_ForgottenTower, installs the NPC gossip table
// (aNpcGossipData), fpActiveFilter=ActiveFilter, fpSequenceFilter=SequenceFilter,
// nSequenceQuestId=QUEST_ToolsOfTheTrade (next quest), nInitNo=4, fpStatusFilter=null. Allocates the
// 0x120-byte A1Q5-specific data from the game memory pool, zeroes it, and inits its GUID player-count list
// (SetPlayerCountToZero). Pure registration; no quest-record state I/O.
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
void __fastcall InitFuncTowerTome(struct D2ObjectInitFnArg * pInitArg);
// 3 internal functions (defined in .cpp)

} // namespace D2Game::Quests::QUESTS::A1Q5