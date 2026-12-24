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

namespace D2Game::Quests::QUESTS::A1Q0 {

// Q00_Callback_11
// (QUEST_SpokeToWarriv, state-handler slot 0x0b). On a dialog/gossip event from Warriv (NPC class 0x9b) with
// msg index 0 or 1, marks the "spoke to Warriv" flag SET. Sets QUESTSTATE_Completed on QUEST_SpokeToWarriv
// (used here as a one-shot "already greeted" bit, not a real player-quest completion). Pseudo-quest: Act 1
// intro greeting, no reward/journal.
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
// StatusFilter (QUEST_SpokeToWarriv). Always returns false — this pseudo-quest has no status/journal entry to display. Stub.
bool __fastcall StatusFilter(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2BitBufferStrc * pBitBufferEx, BYTE * pbyStatusCode);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);

} // namespace D2Game::Quests::QUESTS::A1Q0