#pragma once

// The player's loot settings, which the page keeps (web/loot.mjs): the filter of the names of things lying
// on the ground (LootRules.h has its language), and whether gold is picked up by walking over it
// (D2Game/Player/AutoGold.h). Not in the original game; without a filter nothing here changes anything.
//
// The filter only chooses which names Alt shows where they do not all fit on the screen (ShowItems.cpp).
// Where they do, every name is there. A name is always the game's own, in its own colour, and every item
// can be picked by the mouse. Quest items are never left out.

#include <stdint.h>

struct D2UnitStrc;

namespace D2Client::UI::LootFilter {

// Once a tick in the game: takes up what the page has changed.
void Poll();
// Another game may be on a server that does not pick up gold.
void Reset();
// The server has said that it does.
void OnGoldOffer();

// Whether the item's name gives way where there is no room for all.
bool Hides(D2UnitStrc * pItem);

int RuleCount();
// For a script's checks (Win32Posix/ScriptGame.cpp).
bool GoldOffered();

} // namespace D2Client::UI::LootFilter
