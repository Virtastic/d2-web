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
struct D2QuestDataA5Q3Strc;
struct D2QuestDataStrc;
struct D2UnitStrc;
struct SGAMEDATA;

struct D2PathPosStrc;

#ifndef D2_DEFINED_D2MapAIStrc
#define D2_DEFINED_D2MapAIStrc
struct D2MapAIStrc {
    int nSize;
    struct D2PathPosStrc * pPosition;
};

#endif // D2_DEFINED_D2MapAIStrc
#ifndef D2_DEFINED_D2PathPosStrc
#define D2_DEFINED_D2PathPosStrc
struct D2PathPosStrc {
    int nDirection;
    int nXpos;
    int nYpos;
};

#endif // D2_DEFINED_D2PathPosStrc
namespace D2Game::Quests::QUESTS::A5Q3 {

// A5Q3 / QUEST_PrisonOfIce (public Act5 "Prison of Ice": rescue Anya, kill Frozenstein, Malah gives Scroll of Resistance).
// NotifyQuestState: per-player completion broadcaster passed to SetStateAndBroadcast.
// Pushes log update (0x21) to a player ONLY when the quest is genuinely freshly done:
// (Completed || FinishedInPreviousGame) && !JustCompleted && !CannotCompleteQuestInGame. Otherwise no-op.
BOOL __fastcall NotifyQuestState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall UpdateQuestStep(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall SendQuestStatePacket(struct D2UnitStrc * pUnit);
BOOL __fastcall OnFrozenAnyaKilled(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
void __fastcall KillAnyaMonsterTimer(::SGAMEDATA * pGame, struct D2UnitStrc * pObject);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall PropagateCompleteToParty(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall SetCannotComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
void __fastcall AddBonusResistances(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t nBonusValue);
void __fastcall CalcBonusResistances(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerJoinedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall CheckPlayerHasScrollOfResistance(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
bool __fastcall StatusFilter(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2BitBufferStrc * pBitBufferEx, BYTE * pbyStatusCode);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
void __fastcall SpawnFrozenAnya(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall InitFuncDrehyaStartOutsideTown(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncNihlathakStartInTown(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncNihlathakStartOutsideTown(struct D2ObjectInitFnArg * pInitArg);
void __fastcall AnyaTimerCallback(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit);
BOOL __thiscall GetAnyaCoordinates(::SGAMEDATA * pGame, int32_t * pOutCoords);
BOOL __fastcall SpawnPortalNearAnya(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall GetAnyaOrPortalCoords(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, POINT * pPoint);
BOOL __fastcall StoreAnyaPosition(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall StartAnyaRescuePhase(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
// SetAnyaCanRun (PrisonOfIce): sets pA5Q3->bAnyaCanRun=1 so the escort animation switches Anya to Run.
void __fastcall SetAnyaCanRun(::SGAMEDATA * pGame);
// IsAnyaInTown (PrisonOfIce): returns pA5Q3->bAnyaInTown — whether the rescued Anya has reached Harrogath/town.
BOOL __fastcall IsAnyaInTown(::SGAMEDATA * pGame);
uint32_t __fastcall IsFrozenAnyaAlive(::SGAMEDATA * pGame);
void __fastcall OnNpcNotifyPlayers(::SGAMEDATA * pGame);
void __fastcall InitFuncFrozenAnya(struct D2ObjectInitFnArg * pInitArg);
uint8_t __fastcall TransformFrozenAnya(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData);
BOOL __fastcall OperateFuncRescueAnyaFromPortal(struct D2ObjectOperateFnArg * pOperation);
void __fastcall OnPresetObjectLoad1(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2MapAIStrc * pMapAI);
void __fastcall OnPresetObjectLoad2(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2MapAIStrc * pMapAI);
// 4 internal functions (defined in .cpp)

} // namespace D2Game::Quests::QUESTS::A5Q3