#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2CoordStrc;
struct D2MapAIStrc;
struct D2ObjectInitFnArg;
struct D2QuestArgStrc;
struct D2QuestDataStrc;
struct D2UnitStrc;
struct SGAMEDATA;

namespace D2Game::Quests::QUESTS::A3Q7 {

// A3Q7 (a3q7.cpp) = Act3 internal
// quest slot #20 QUESTINT_TheGuardian (= ext QUEST_TheGuardian, Mephisto/Durance). Act3 has 6 player quests;
// this "Q7" file is the engine's slot-20 logic + the Mephisto->Act4 transition (Dark Wanderer + red town
// portals). Objects_InitFn52: object init-fn for The Guardian. Lazily spawns/keeps a guardian-type monster
// (classId 0x129) and copies its DRLG map AI into quest-specific data. Guarded by: only runs while the quest
// is NOT already JustCompleted.
void __fastcall InitFuncNatalyaStart(struct D2ObjectInitFnArg * pInitArg);
void __fastcall NotifyGuardianStateToPlayers(::SGAMEDATA * pGame, char bRestorePrevState);
void __fastcall HandleKhalimsWillCompletion(::SGAMEDATA * pGame, struct D2UnitStrc * nEventCode);
void __thiscall InitDarkWandererMapAi(void * pThis, struct D2MapAIStrc * pMapAI);
bool __fastcall StatusFilter(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2BitBufferStrc * pBitBufferEx, BYTE * pbyStatusCode);
// A3Q7 / slot QUESTINT_TheGuardian. ActiveFilter: quest active/monster filter callback (installed by InitData into fpActiveFilter). Stub - always returns false.
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
// Uses the A3Q7 data of quest slot QUESTINT_UnknownDuplicate1 (D2QuestDataA3Q7Strc).
// Returns 0 if that quest data is missing or bHasSpawnCoords (+0) is false. Otherwise writes
// tDarkWandererCoords (+4) to *pCoords. On the first call (bCoordsAdjusted, +2, false) it sets bCoordsAdjusted and
// probes TestCollisionByCoordinates(mask 0x3C01) at (X, Y-0x14), then (X, Y-0xB), (X+2, Y-0xB),
// (X-2, Y-0xB), then (X, Y-8); it takes the first free point, and if (X, Y-8) is blocked stores
// (X, Y-3) without probing it. The chosen point is stored back in tDarkWandererCoords. Returns 1. Only caller: ThinkDarkWanderer.
BOOL __fastcall GetDarkWandererSpawnCoords(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CoordStrc * pCoords);
void __fastcall InitFuncDarkWanderer(struct D2ObjectInitFnArg * pInitArg);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
uint8_t __fastcall TimerCallbackSpawnPortals(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData);
void __fastcall StartDarkWandererPortalTimer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);

} // namespace D2Game::Quests::QUESTS::A3Q7