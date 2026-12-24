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

namespace D2Game::Quests::QUESTS::A4Q4 {

// Q30_Callback_00 — gossip handler for Tyrael (MonStats 0x198) in Act 4 Pandemonium Fortress.
// This file is the internal Q30 "Spoke to Malachai" pseudo-quest (nQuestIdReal=QUEST_SpokeToMalachai),
// the hidden 4th Act-4 slot beyond the 3 public quests; it drives Tyrael's Act4->Act5 transition dialog.
// Flow: only fires when the talk target is Tyrael (0x198). Gates on Hell's Forge (Act4 Q3, QUEST id 0x1b):
// if Hell's Forge is NOT yet Completed/RewardAwaits/JustCompleted -> show pre-forge gossip line (idx 0).
// Otherwise, once forge is done, if Terror's End (Act4 Q4 / Diablo kill, QUESTINT_TerrorsEnd) quest-data is
// missing or its per-game flag bDiabloKilledBroadcast==0 (Diablo not yet slain / portal-to-Harrogath not opened) ->
// show the post-forge "go kill Diablo / move to Act 5" gossip line (idx 1). Reads only; no state writes.
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall StatusFilter(struct D2QuestDataStrc * pQuestData, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2BitBufferStrc * pBitBufferEx, BYTE * pbyStatusCode);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);

} // namespace D2Game::Quests::QUESTS::A4Q4