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

namespace D2Game::Quests::QUESTS::A2Q2 {

// AICallbackGreaterMummy (A2Q2 file, but services A2Q0 Radament's Lair).
// Radament's death/AI tick handler. If quest active and player is in Sewers Lvl3,
// advances Radament internal quest-data state: sets nStateFlag=3, and if first
// kill (nStateFlagPrev<2) flips to broadcast state 2 (saves Cain flag) + notifies
// all players. Uses the internal D2QuestDataStrc state machine, NOT QuestRecord bits.
void __fastcall AICallbackGreaterMummy(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
bool __fastcall IsRadamentCompleted(::SGAMEDATA * pGame);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
BOOL __fastcall CountPlayersNeedingScroll(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall CountPlayersNeedingStaff(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall CountPlayersNeedingCube(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
// Q10_Callback_08. Empty quest state-handler slot (handler[8]); no-op stub.
void __fastcall MonsterKilledCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ItemPickedUpCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ItemDroppedCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall AdjustStaffPieceCount(struct D2QuestDataStrc * pQuestArg, int nCountDelta);
BOOL __fastcall LacksHoradricStaff(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall OperateFuncOpenHoradricScrollChest(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncOpenStaffOfKingsChest(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncOpenHoradricCubeChest(struct D2ObjectOperateFnArg * pOperation);
// InitFuncHoradricCubeChest. Empty object init fn (no-op stub) for an A2Q2 quest object.
void __fastcall InitFuncHoradricCubeChest(struct D2ObjectInitFnArg * pInitArg);
// InitFuncStaffOfKingsChest. Empty object init fn (no-op stub) for an A2Q2 quest object.
void __fastcall InitFuncStaffOfKingsChest(struct D2ObjectInitFnArg * pInitArg);
// Objects_InitFn32. Empty object init fn (no-op stub) for an A2Q2 quest object.
void __fastcall InitFuncHoradricScrollChest(struct D2ObjectInitFnArg * pInitArg);
void __fastcall GetQuestInfo(::SGAMEDATA * pGame, uint32_t * pdwBoxCount, bool * pbInfoPresent);
void __fastcall OnStaffAssembledViaCube(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
bool __fastcall StatusFilter(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2BitBufferStrc * pBitBufferEx, BYTE * pbyStatusCode);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerJoinedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerDroppedWithQuestItemCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
// 3 internal functions (defined in .cpp)

} // namespace D2Game::Quests::QUESTS::A2Q2