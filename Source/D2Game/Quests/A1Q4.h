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
struct D2QuestDataA1Q4Strc;
struct D2QuestDataStrc;
struct D2RoomStrc;
struct D2UnitStrc;
struct SGAMEDATA;

namespace D2Game::Quests::QUESTS::A1Q4 {

// A1Q4 "The Search for Cain" — UpdateCainNpcAnimState.
// Object/anim init helper for Deckard Cain's NPC unit: sets the active flag,
// captures the target unit's GUID into the anim-state block, and pushes the
// update flag so the client re-renders Cain. No quest-state transitions.
void __fastcall UpdateCainNpcAnimState(struct D2QuestDataStrc * pCainUnit, struct D2UnitStrc * * pTargetUnit);
BOOL __fastcall NotifyQuestStateToPlayer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall SyncQuestStepToPlayer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall SendQuestStatePacket(struct D2UnitStrc * pUnit);
BOOL __fastcall RemoveCainFromTristram(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall MarkCannotComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall PlayerJoinedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerDroppedWithQuestItemCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
uint8_t __fastcall SpawnTristramPortal(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData);
void __fastcall ItemPickedUpCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall DeactivateCairnStonesCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall RollStonesOrder(struct D2QuestDataStrc * pQuestData);
void __fastcall SetRescueTrigger(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
void __fastcall AutoCompleteForActIPlayer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall CompleteOnEnterTristram(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall SetQuestCannotComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall RegisterTristramVisitor(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
uint8_t __fastcall TimerRemoveCainFromTristram(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData);
void __fastcall CreateTownPortalFromScroolTree(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall OperateFuncOpenCainGibbet(struct D2ObjectOperateFnArg * pOperation);
void __fastcall InitFuncCairnStone(struct D2ObjectInitFnArg * pInitArg);
void __fastcall HandleNpcInteraction(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall OperateFuncActivateCairnStone(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncActivateInifussTree(struct D2ObjectOperateFnArg * pOperation);
void __fastcall SendStonesOrderToClient(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
void __fastcall SetCainRescuedFlag(::SGAMEDATA * pGame);
BOOL __fastcall SetSecretCowLevelDiscovered(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall MonsterKilledCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall SetScrollActivatedFlag(::SGAMEDATA * pGame);
int __fastcall GetPortalCreatedFlag(::SGAMEDATA * pGame);
void __fastcall InitFuncInifussTree(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncInvisibleObject(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitCainGibbetObject(struct D2QuestDataStrc * pQuestData, struct D2ObjectInitFnArg * pInitArg);
void __fastcall RemovePlayerFromList(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall InitFuncCainStartPosition(struct D2ObjectInitFnArg * pInitArg);
BOOL __fastcall CubeSpecialOutputCowPortal(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer);
BOOL __fastcall CubeSpecialOutputQuest(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
// A1Q4 — CubeSpecialOutputQuest2: unused cube-recipe stub, always returns 0.
BOOL __fastcall CubeSpecialOutputQuest2(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall InitFuncCainPortal(struct D2ObjectInitFnArg * pInitArg);
// Q33_UpdateFrozenAnyaNpcState: drives the frozen-Anya NPC animation state in Rogue Encampment (counts
// arrivals, flips to thawed anim once enough players present). No A1Q4 quest-state transitions.
void __fastcall UpdateCainPortalInTown(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit);
BOOL __fastcall GetCainPortalCoordinates(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t * pOutCoords);
BOOL __fastcall SpawnCainCage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall GetCainPosition(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, POINT * pPoint);
BOOL __fastcall StoreCairnStonesPosition(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall InitTristramObjects(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall SetTristramActiveFlag(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
uint32_t __fastcall IsTristramActive(::SGAMEDATA * pGame);
void __fastcall DropShieldRewards(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit);
void __thiscall SetCainUnitGUID(::SGAMEDATA * pThis, int32_t nCainGUID);
void __fastcall ForceStartQuestProgression(::SGAMEDATA * pGame);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
void __fastcall ForceStartQuest(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
// 4 internal functions (defined in .cpp)

} // namespace D2Game::Quests::QUESTS::A1Q4