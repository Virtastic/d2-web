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
struct D2QuestDataA5Q5Strc;
struct D2QuestDataStrc;
struct D2UnitStrc;
struct SGAMEDATA;

namespace D2Game::Quests::QUESTS::A5Q5 {

// A5Q5 (Rite of Passage) quest timer
// callback. Re-animates the three Ancient altar statues to anim mode 2 when the Ancients fight is abandoned
// or reset. Looks up each statue unit by GUID, schedules the re-animate event (FrameCnt-based delay), clears
// alive flags, and sets statue mode to 2. Returns success only when all three statues are found; no
// quest-state writes.
uint8_t __fastcall ResetAncientsStatues(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData);
BOOL __fastcall NotifyQuestState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __stdcall PrepareAncientsForBattle(struct D2QuestDataStrc * pQuestData, struct D2QuestDataA5Q5Strc * pQuestDataA5Q5);
void __fastcall SpawnAncientTimer(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit);
BOOL __fastcall UpdateQuestStep(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall SetCompleteForPartyMember(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall SetCannotComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall OnAncientsDefeated(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall MonsterKilledCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
void __fastcall OnPlayerDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall OnPlayerLeaveArreatSummit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall GetQuestDataAncients(::SGAMEDATA * pGame);
// [A5Q5 = Rite of Passage] GetAncientsState: returns the on-summit player count (aPlayerGUID[3]). No quest-state writes.
int __fastcall GetAncientsState(::SGAMEDATA * pGame);
// [A5Q5 = Rite of Passage] OnUniqueMonsterSpawned: empty stub.
void __fastcall OnUniqueMonsterSpawned(::SGAMEDATA * pGame, D2UnitStrc * pUnit);
// [A5Q5 = Rite of Passage] IsAncientsActive: returns 1 if the Ancients fight is currently engaged (bAncientsFightStarted). No quest-state writes.
BOOL __fastcall IsAncientsActive(::SGAMEDATA * pGame);
// [A5Q5 = Rite of Passage] AreAncientsReadyToFight: returns 1 if Ancients were spawned but none remain alive (i.e. all defeated). No quest-state writes.
BOOL __fastcall AreAncientsReadyToFight(::SGAMEDATA * pGame);
// [A5Q5 = Rite of Passage] FindAncientByClassId: looks up a live spawned Ancient unit by classId among the tracked GUIDs. No quest-state writes.
struct D2UnitStrc * __fastcall FindAncientByClassId(::SGAMEDATA * pGame, int32_t nClassId);
// No quest-state writes.
BOOL __fastcall CheckQuestNotStarted(::SGAMEDATA * pGame, struct D2UnitStrc * pUnitStrc, uint32_t dwUnused);
void __fastcall InitFuncAncientStatue2(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncAncientStatue3(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncAncientStatue1(struct D2ObjectInitFnArg * pInitArg);
// [A5Q5 = Rite of Passage] OperateFuncAncientsTriggerSound1: object-operate stub that plays the "locked" sound (event 0x13) on the altar. No quest-state writes.
BOOL __fastcall OperateFuncAncientsTriggerSound1(struct D2ObjectOperateFnArg * pOperation);
// [A5Q5 = Rite of Passage] OperateFuncAncientsTriggerSound2: object-operate stub that plays the "locked" sound (event 0x13). No quest-state writes.
BOOL __fastcall OperateFuncAncientsTriggerSound2(struct D2ObjectOperateFnArg * pOperation);
// [A5Q5 = Rite of Passage] OperateFuncAncientsTriggerSound3: object-operate stub that plays the "locked" sound (event 0x13). No quest-state writes.
BOOL __fastcall OperateFuncAncientsTriggerSound3(struct D2ObjectOperateFnArg * pOperation);
// [A5Q5 = Rite of Passage] Objects_InitFn72: object init for the Ancients altar (records GUID slot 0x14, applies stored anim flag). No quest-state writes.
void __fastcall InitFuncAncientsAltar(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncAncientsDoor(struct D2ObjectInitFnArg * pInitArg);
BOOL __fastcall BootPlayerFromSummit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall BootAllPlayersFromSummit(::SGAMEDATA * pGame);
BOOL __fastcall OperateFuncAncientsAltarActivate(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncWorldstonePortalActivate(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall CountLivingPlayersOnSummit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall OnPlayerLeavesSummit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall OperateFuncAncientsQuestStateQuery(struct D2ObjectOperateFnArg * pOperation);
void __fastcall InitFuncSummitDoor(struct D2ObjectInitFnArg * pInitArg);
BOOL __fastcall OperateFuncWorldstoneStairPortal(struct D2ObjectOperateFnArg * pOperation);
// 5 internal functions (defined in .cpp)

} // namespace D2Game::Quests::QUESTS::A5Q5