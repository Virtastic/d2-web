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

namespace D2Game::Quests::QUESTS::A3Q2 {

// Broadcast callback run per-player
// when quest enters RewardAwaits. If this player hasn't Completed it and didn't finish it in a previous game,
// pushes quest-update event 0x10 (Khalim's Will turn-in) to their client. Reads quest state only; no
// transitions.
BOOL __fastcall PlayerNotifyKhalimsWill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
// Q19_Callback_10 (Khalim's Will). State-10 handler slot; empty. No quest-state transitions.
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
void __fastcall ItemPickedUpCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall OperateFuncUseStairDirect(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall IsKhalimsWillNotComplete(::SGAMEDATA * pGame);
BOOL __fastcall OperateFuncPullSewerLever(struct D2ObjectOperateFnArg * pOperation);
void __fastcall UpdateSewerStairsObject(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pMonster);
void __fastcall InitFuncSewerStairs(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncSewerLever(struct D2ObjectInitFnArg * pInitArg);
void __fastcall OnPlayerCubeKhalimsWill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall LacksKhalimsWill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall CheckPlayerHasKhalimsEye(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall CheckPlayerHasKhalimsBrain(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall CheckPlayerHasKhalimsHeart(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall OperateFuncKhalimsRelicPortalDrop1(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncKhalimsRelicPortalDrop2(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncKhalimsRelicPortalDrop3(struct D2ObjectOperateFnArg * pOperation);
void __fastcall UpdateOrbCount(::SGAMEDATA * pGame, int nCountDelta);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall StatusFilter(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2BitBufferStrc * pBitBufferEx, BYTE * pbyStatusCode);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
void __fastcall PlayerLeavesGameCallback2(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
// 1 internal function (defined in .cpp)

} // namespace D2Game::Quests::QUESTS::A3Q2