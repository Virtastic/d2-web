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
struct D2QuestDataA3Q3Strc;
struct D2QuestDataStrc;
struct D2RoomStrc;
struct D2UnitStrc;
struct SGAMEDATA;

namespace D2Game::Quests::QUESTS::A3Q3 {

// A3Q3 "Khalim's Will" (internal QUEST_BladeOfTheOldReligion) — per-player log refresh.
// Iterated over every player to recompute their quest-log step from the bitbuffer.
// Skips if quest Completed(0) or Step0x06 (Khalim's Will assembled/orb-ready) already set.
// Else, with quest active: if player holds the quest item (0x20333367) -> set Step0x05 (has Will/parts).
// Otherwise drive step from quest progress flags:
//  - boss(council) not yet killed & nStateFlag==2 -> Step0x03;
//  - boss killed -> Step0x04, and if Step0x03 not yet set also set Step0x02.
// States: 2/3/4 = log sub-steps shown to player; 5 = has quest item; 6 = Will done.
BOOL __fastcall PlayerUpdateBladeState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PlayerNotifyCompleted(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall StatusFilter(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2BitBufferStrc * pBitBufferEx, BYTE * pbyStatusCode);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall PlayerCheckBladeQuestCannotComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall PlayerCheckInAct3SetStep06(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ItemPickedUpCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
void __fastcall PlayerJoinedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerDroppedWithQuestItemCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
// Already documented.
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
uint8_t __fastcall GetBladeHasBeenGiven(::SGAMEDATA * pGame);
void __fastcall MonsterKilledCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
uint8_t __fastcall QuestUpdate(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData);
void __fastcall InitFuncGidbinn(struct D2ObjectInitFnArg * pInitArg);
BOOL __fastcall OperateFuncActivateGidbinn(struct D2ObjectOperateFnArg * pOperation);
bool __fastcall GetSerpentKillerGUID(::SGAMEDATA * pGame, int * pnPlayerGUID);
void __fastcall ClearNoticeForListedPlayer(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit);
// A3Q3 "Khalim's Will" — accessor: when the serpent/orb-object "pending" flag (bAltarCanBeActivated) is set,
// returns its location (nAltarX) and GUID into pdwOut[0..1] and 1; else 0. Read-only.
BOOL __fastcall GetSerpentLocation(::SGAMEDATA * pGame, uint32_t * pdwOut);
void __fastcall ActivateSerpentObject(::SGAMEDATA * pGame);
void __fastcall InitFuncGidbinnAltar(struct D2ObjectInitFnArg * pInitArg);
// 1 internal function (defined in .cpp)

} // namespace D2Game::Quests::QUESTS::A3Q3