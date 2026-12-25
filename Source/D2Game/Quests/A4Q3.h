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

namespace D2Game::Quests::QUESTS::A4Q3 {

// A4Q3 / TerrorsEnd — spawns the
// Chaos Sanctuary seal boss for whichever of the three seals (Infector of Souls 0x24, Lord De Seis 0x25,
// Grand Vizier of Chaos 0x26) the triggering unit is standing on, matching the unit's coordinates against the
// three cached seal-boss spawn points in the TerrorsEnd quest-specific data. On spawn failure schedules a
// retry event 10 frames later. No quest-state writes.
void __fastcall SpawnSealBoss(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall IsClassicGameCompleted(::SGAMEDATA * pGame);
void __fastcall InitFuncLastLastPortal(struct D2ObjectInitFnArg * pInitArg);
BOOL __fastcall PlayerNotifyCompletedForge(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall InitFuncHellForge(struct D2ObjectInitFnArg * pInitArg);
void __fastcall ItemPickedUpCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerCompleteForgeInAct4(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PartyMemberSetCannotComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall OperateFuncHellforgeSmash(struct D2ObjectOperateFnArg * pOperation);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
BOOL __fastcall PlayerUpdateForgeState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall DecrementHellforgeWeaponCount(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall CheckIfGotHammerCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall MonsterKilledCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
void __fastcall TimerCallbackDropForgeRunes(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit);
// A4Q3 Hell's Forge — NoOpSoulstoneCount: no-op state-handler stub (placeholder for an unused quest state-function slot).
void __fastcall NoOpSoulstoneCount(::SGAMEDATA * pGame, int32_t nSoulstoneCount);

} // namespace D2Game::Quests::QUESTS::A4Q3