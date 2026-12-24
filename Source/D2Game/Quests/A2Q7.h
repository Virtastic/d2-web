#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2QuestArgStrc;
struct D2QuestDataA2Q6Strc;
struct D2QuestDataStrc;
struct D2RoomStrc;
struct D2UnitStrc;
struct SGAMEDATA;

namespace D2Game::Quests::QUESTS::A2Q7 {

// Q14 predicate (used as a
// quest-display/state filter): true if The Seven Tombs is NOT yet started (no quest record, or introduced and
// stateFlag < 2). nStateFlag<2 == still in step 0/1.
uint8_t __fastcall IsSevenTombsNotStarted(::SGAMEDATA * pGame);
// Q14 predicate: true if The Seven Tombs is introduced and stateFlag != 0 (any progress made).
uint8_t __fastcall IsSevenTombsAtState1(::SGAMEDATA * pGame);
// Effectively: true (1) only if quest data missing or not introduced. Used as a "not active yet" gate.
bool __fastcall IsSevenTombsProgressed(::SGAMEDATA * pGame);
uint8_t __fastcall GetPortalCreatedFlag(struct D2QuestArgStrc * pQuestArgs);
void __fastcall CheckUnitDistanceToTyrael(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2QuestDataA2Q6Strc * pA2Q6Data);
BOOL __fastcall IsNpcStationary(::SGAMEDATA * pGame, struct D2UnitStrc * pNpc);
// Q14 predicate: true if The Seven Tombs is introduced and stateFlag < 4 (not yet at the Duriel-killed/Tyrael step).
bool __fastcall IsSevenTombsLessThanState4(::SGAMEDATA * pGame);
BOOL __fastcall GetTyraelSpawnCoords(::SGAMEDATA * pGame, POINT * pPoint, struct D2RoomStrc * * ppSpawnRoom);
void __fastcall SetTyraelState(struct D2QuestDataStrc * pQuestData, char bClear);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
// Q15 (Act2Guard4Gossip) state-8 handler: empty stub. No behavior.
void __fastcall MonsterKilledCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
// Q15 (Act2Guard4Gossip) status filter: always returns false. The Jerhyn gossip pseudo-quest never shows in the quest-log status pass.
bool __fastcall StatusFilter(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2BitBufferStrc * pBitBufferEx, BYTE * pbyStatusCode);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);

} // namespace D2Game::Quests::QUESTS::A2Q7