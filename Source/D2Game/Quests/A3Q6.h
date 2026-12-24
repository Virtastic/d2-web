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

union Q23_Callback08_MonsterKilled_Slotm8 {
    operator uintptr_t() const { return *reinterpret_cast<const uintptr_t*>(this); }

    struct SGAMEDATA * pGameDifficulty;
    struct D2UnitStrc * pBridgeObject;
};

namespace D2Game::Quests::QUESTS::A3Q6 {

// [The Guardian / kill Mephisto - QUEST_TheGuardian (Q23)]
// NOTE: file/ns is A3Q6/Q23 but the REAL quest is "The Guardian" (Act3 q6, kill Mephisto, opens Act4).
// Helper: returns true (1) if the Blackened Temple (Travincal) quest is NOT yet finished, i.e. Jerhyn/Khalim
// AI not yet active for the prior quest chain (predicate used to gate Mephisto-quest progression).
uint8_t __fastcall IsBlackenedTempleNotDone(::SGAMEDATA * pGame);
uint32_t __fastcall CheckDuranceOfHateLevel2(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
BOOL __fastcall PlayerUpdateGuardianSteps(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PlayerCheckDuranceLevel3Complete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PlayerNotifyCompleted(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
// [The Guardian (Q23)] Quest-state handler slot[3]: main progression driver for the Cain/Ormus dialog
// chain that leads to Mephisto. On dialog event 0x4b (1<nStateFlag<4 & quest not done) advances the
// shared state via SetStateAndBroadcast(2) and writes a nStateFlag (4 or 5 depending on whether
// Lam Esen's Tome quest is done) then re-syncs all players (PlayerUpdateGuardianSteps). Other event
// ids: >0x61 arms the slot[2] accept callback; 100/0x66 broadcast states 3/4. Branches pick journal
// string ids (0x16c/0x170/0x194/0x1aa/0x1ae) by Lam Esen completion.
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
uint8_t __fastcall QuestUpdate(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData);
void __fastcall PartyMemberSetCompleted(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PropagateCompletionToParty(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PartyMemberSetCannotComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PartyMemberPlayCompleteSound(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall MonsterKilledCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall TimerCallbackMephistoApproach(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit);
void __fastcall InitFuncMephistoBridge(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncHellGatePortal(struct D2ObjectInitFnArg * pInitArg);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
// 1 internal function (defined in .cpp)

} // namespace D2Game::Quests::QUESTS::A3Q6