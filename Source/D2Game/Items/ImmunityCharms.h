#pragma once

// Charms that break a monster's immunity (their rows: D2Common/Items/ImmunityCharmRows.h). An addition;
// the original has none, and off by default. The host (od2_server_config.immunity_charms) or, in single
// player, D2_IMMUNITY_CHARMS turns it on. Off, none drops and one that is there breaks nothing; what it
// takes from its carrier's resistance is on the item and stays.
//
// The later game this is known from has the rules kept here:
// - a resistance of 100 or more counts as 95, before curses, auras and "-% to enemy resistance". Those then
//   work: curses and auras at the fifth the game gives them against an immune monster in any case, Cold
//   Mastery at a fifth as well, "-% to enemy resistance" on items in full. A monster that is not immune is
//   hit as ever;
// - it is for the damage the game reckons as the carrier's own, which is all that "-% to enemy resistance"
//   works for too: not a party's, a mercenary's or a minion's. Never is he worse off than without it;
// - in Hell, champions, uniques, super uniques and bosses drop them: those of a terror zone
//   (Game/TerrorZones.h), and here, which that game has not, of the areas of level 85, the hardest ones.

struct D2UnitStrc;
struct SGAMEDATA;

namespace D2Game::ITEMS::ImmunityCharms {

void Configure(bool bOn);
bool On();

// One kill in so many of those that may drops one. The later game's own chance is not known; this is about
// one in forty runs to Baal.
constexpr int kOneIn = 400;
// The chance, for a test; 0 puts kOneIn back.
void SetOneIn(int nOneIn);

// The monster's resistance to the attacker once a charm of his has broken the immunity, "-% to enemy
// resistance" taken off (ePierceStat, -1 for none); nUsual, what it is without one, when he has none.
int Resistance(D2UnitStrc * pAttacker, D2UnitStrc * pMonster, int eResistStat, int ePierceStat, int nUsual);

// After the monster's own drops.
void DropFrom(SGAMEDATA * pGame, D2UnitStrc * pMonster);

} // namespace D2Game::ITEMS::ImmunityCharms
