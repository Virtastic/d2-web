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

namespace D2Game::Quests::QUESTS::A3Q5 {

// CheckGoldenBirdDropConditions
// (GOLDEN BIRD helper, Q1/internal Q21) — gate that arms the Jade Figurine drop on a boss/Council kill.
// Returns 1 if the bird drop should be armed: requires bIsNotIntroduction, bBirdDropEnabled, bCanDropBird,
// AND that the "Blade of the Old Religion" (Gidbinn) quest has NOT failed its Tainted-Sun start. On success:
// attaches the Golden Bird quest to the killed unit, installs Q21_Callback_08 as handler[8], clears
// bCanDropBird, sets bBossKillTracking, records killer GUID. No GetQuestState/SetQuestState here.
BOOL __fastcall CheckGoldenBirdDropConditions(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit);
void __fastcall OnCouncilMemberKilled(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pKillerUnit);
BOOL __fastcall IsGoldenBirdQuestActive(::SGAMEDATA * pGame);
// Q22_ClearGoldenBirdQuestFlag — clears the Golden Bird quest's in-memory flag (bBloodRavenKilled alias). Cross-quest reset helper; no quest-record state calls.
void __fastcall ClearGoldenBirdQuestFlag(::SGAMEDATA * pGame);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
BOOL __fastcall PlayerUpdateBlackenedTempleState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PlayerCheckNearTravincal(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PlayerNotifyCompleted(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
// Q22_Callback_10 (BLACKENED TEMPLE) — quest-state[10] handler (installed by InitData). Thin wrapper that
// calls SetRewardAndFinishFlags / QUEST_TrackPlayerParticipation to record that this player took part in the
// quest (used later by participation gates, e.g. Q22_Callback_00). No direct quest-record state calls.
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall TrackCouncilKill(::SGAMEDATA * pGame, struct D2UnitStrc * pKillerUnit);
void __fastcall PartyMemberSetCompleted(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PropagateCompletionToParty(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PartyMemberSetCannotComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PartyMemberPlayCompleteSound(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PlayerCheckKhalimsWillItems(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall PlayerCompleteKhalimsWill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall OperateFuncSmashCompellingOrb(struct D2ObjectOperateFnArg * pOperation);
void __fastcall InitFuncMephistoDoor(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncCompellingOrb(struct D2ObjectInitFnArg * pInitArg);
void __fastcall MonsterKilledCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __thiscall StatusFilter(struct D2QuestDataStrc * pThis, uint32_t nUnused, struct D2BitBufferStrc * pBitBuffer, char * szText);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);

} // namespace D2Game::Quests::QUESTS::A3Q5