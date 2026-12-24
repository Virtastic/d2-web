#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2QuestArgStrc;
struct D2QuestDataStrc;
struct D2UnitStrc;

namespace D2Game::Quests::QUESTS::A1Q7 {

// A1Q7 (hidden slot,
// nQuestIdReal=QUEST_UnknownDuplicate2): SpokeTo-Akara gossip pseudo-quest, NOT the Cow Level.
// Q07_Callback_00 = idle-gossip handler (state index 0). Target must be Akara (nClassId 0x10a). Drives
// Akara's chatter that is gated on the Den of Evil (Q1) progress: if Q1 not yet
// Completed/JustCompleted/RewardAwaits for this player AND not flagged JustCompleted-in-game AND Q1 is past
// its intro -> emit a seeded gossip line (modulo-2 variant). Otherwise advance player RNG seed and emit a
// different seeded gossip line (modulo-3 +2). No quest state is ever WRITTEN here; this slot only reads Q1
// state to pick flavor text. Sets no rewards, spawns nothing.
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall MonsterKilledCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall StatusFilter(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2BitBufferStrc * pBitBufferEx, BYTE * pbyStatusCode);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);

} // namespace D2Game::Quests::QUESTS::A1Q7