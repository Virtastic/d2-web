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
struct D2QuestDataA4Q1Strc;
struct D2QuestDataA4Q2Strc;
struct D2QuestDataStrc;
struct D2RoomStrc;
struct D2UnitStrc;
struct SGAMEDATA;

#ifndef D2_DEFINED_D2SCmdQuestAlertStrc
#define D2_DEFINED_D2SCmdQuestAlertStrc
struct D2SCmdQuestAlertStrc {
    uint8_t nPacketId; // 0x5D
    uint8_t nQuestId;
    uint8_t nAlertFlags;
    uint8_t nFilterStatus;
    int16_t nExtra;
};

#endif // D2_DEFINED_D2SCmdQuestAlertStrc
namespace D2Game::Quests::QUESTS::A4Q2 {

// [A4Q3 Terror's End — kill Diablo]
// Q26 Izual-kill notify (shared A4Q1 helper reused here): on Izual death, if The Fallen Angel quest is in
// intro state and step<2, advance its internal nStateFlag to 2 and broadcast via PlayerNotifyCompleted. NOTE:
// Q26_* belong to A4Q1 (Izual); they live here because A4Q2.cpp bundles the Act4 Diablo questline.
void __fastcall NotifyIzualKilledToPlayers(::SGAMEDATA * pGame);
void __fastcall CheckIzualProximity(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2QuestDataA4Q1Strc * pQuestSpecificData);
BOOL __fastcall CheckIzualNearPlayer(::SGAMEDATA * pGame, struct D2UnitStrc * pIzual);
// [A4Q1 Izual helper] Plays the Izual-complete sound to every player/monster unit in the game.
void __fastcall PlayIzualCompleteSoundToAll(::SGAMEDATA * pGame);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
BOOL __fastcall PlayerUpdateTerrorsEndState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall PartyMemberSetCannotComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PlayerCheckCompletionSendState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PlayerEnterGame(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
struct D2UnitStrc * __fastcall SpawnDiablo(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int nX, int nY, struct D2QuestDataA4Q2Strc * pQuestData);
uint8_t __fastcall QuitGameAfterDia(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData);
void __fastcall PartyMemberSetCompleted(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PropagateCompletionToParty(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall PlayerNotifyCompleted(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __stdcall EnableHarrogathWaypoint(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall PlayerJoinedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall PlayerCheckNearDiablo(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
// [A4Q3 Terror's End] Getter: returns the "all five Chaos Sanctuary seals activated" flag (bAllSealsActivated) from the A4Q2 quest-specific struct.
BOOL __fastcall GetAllSealsActivated(::SGAMEDATA * pGame);
void __fastcall KillHandlerCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
void __fastcall InitFuncDiabloStartPoint(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncSeal(struct D2ObjectInitFnArg * pInitArg);
BOOL __fastcall OperateFuncDiabloSealActivateKillChaos(struct D2ObjectOperateFnArg * pOperation);
// [A4Q3 Terror's End] Getter: returns the "Diablo currently spawned" flag (bDiabloKilledBroadcast) from the A4Q2 quest-specific struct.
uint8_t __fastcall IsDiabloSpawned(::SGAMEDATA * pGame);
BOOL __fastcall OperateFuncPandemoniumFortressGate(struct D2ObjectOperateFnArg * pOperation);
// 4 internal functions (defined in .cpp)

} // namespace D2Game::Quests::QUESTS::A4Q2