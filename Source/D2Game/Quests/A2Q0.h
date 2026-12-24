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

namespace D2Game::Quests::QUESTS::A2Q0 {

// A2Q0 (slot 0) = QUEST_SpokeToJerhyn
// — Act2 "Spoke to Jerhyn" pseudo-quest gating Act3 travel. State-handler 0x0b (gossip-complete). NPC
// 0xc9=Jerhyn: when his completion dialog (msg 0xfd) fires, mark SpokeToJerhyn done on this difficulty's
// QuestRecord and flag JustCompleted (triggers Warriv->Act3 travel). NPC 0xf4=Meshif (boat to Act3): on msg
// 0x7d add this player's GUID (or -1 if none) to the A2Q0 quest-GUID player list (tracks who heard the boat
// offer).
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
// A2Q0 QUEST_SpokeToJerhyn — fpStatusFilter. Always returns false: this pseudo-quest has no journal/status entry to filter.
bool __fastcall StatusFilter(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2BitBufferStrc * pBitBufferEx, BYTE * pbyStatusCode);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);

} // namespace D2Game::Quests::QUESTS::A2Q0