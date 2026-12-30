#pragma once

// The items the tables mark for the ladder alone (uniqueitems.txt "ladder", cubemain.txt "ladder",
// runes.txt "server"), had in every game. An addition; in the original a realm's game outside the ladder
// drops no such unique, refuses such a recipe and makes no such runeword, and single player lacks the
// runewords only: its uniques and recipes were never held back. Off unless the host
// (od2_server_config.ladder_items) or, in single player, D2_LADDER_ITEMS turns it on.
//
// Only what can be made and found from then on: an item there already is kept either way, as in the
// original game, whose single player takes a ladder runeword that was made elsewhere.

namespace D2Game::ITEMS::LadderItems {

void Configure(bool bEverywhere);
bool Everywhere();

} // namespace D2Game::ITEMS::LadderItems
