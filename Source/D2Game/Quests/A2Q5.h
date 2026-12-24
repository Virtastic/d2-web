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

namespace D2Game::Quests::QUESTS::A2Q5 {

// A2Q5 "The Summoner" -
// fpActiveFilter. Returns true only when the target monster is one of the Arcane Sanctuary gossip
// NPCs/spirits (classIds 0xaf,0xb0,0xb1,0xb2,0xc7,0xc8,0xc9,0xca,0xd2,0xf4 - 199/200) AND this player's quest
// record has RewardAwaits set, i.e. the Summoner is already dead and the journal reward is pending. Gates
// whether the quest is "active" for monster-gossip purposes.
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall NotifySummonerComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall UpdateQuestRecord(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall CheckSummonerKillAndReward(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall PlayCompletionSound(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
uint8_t __fastcall OnEndCallbackAndNotify(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData);
void __fastcall SetSummonerRewardOnPartyMember(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PropagateRewardToParty(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall SetCannotComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall MonsterKilledCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);

} // namespace D2Game::Quests::QUESTS::A2Q5