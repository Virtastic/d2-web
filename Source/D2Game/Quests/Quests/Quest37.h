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

namespace D2Game::Quests::QUESTS::Quest37 {

// Quest 37 (Anya rescue / Prison of
// Ice) NPC-gossip callback. When a specific NPC (monster stats IDs 0x93, 0x94, 0x96, or 0x9a — Act V town
// NPCs) delivers one of two expected message indices, marks that NPC as spoken-with via SetSpokenWithNPC to
// advance the intro-dialogue tracking.
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall StatusFilter(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2BitBufferStrc * pBitBufferEx, BYTE * pbyStatusCode);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);

} // namespace D2Game::Quests::QUESTS::Quest37