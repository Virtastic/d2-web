#pragma once

// Six grand charms the original game lacks, one for each kind of damage: whoever carries one gets through
// monsters immune to that damage and has a worse resistance to it himself. What they do and where they drop
// is D2Game/Items/ImmunityCharms.h, off by default. Here is what makes them items: six rows after the last
// one of uniqueitems.txt. The rows are there with the setting off too, so that a charm somebody has stays
// what it is; they are not "enabled", so the game's own rolls never make one.

#include <stdint.h>

struct D2UnitStrc;

namespace D2Common::ITEMS::ImmunityCharmRows {

constexpr int kKinds = 6;

struct Kind {
    const char * szName;      // of the charm
    const char * szImmunity;  // its line in the charm's description
    int32_t nResistStat;      // the monster's immunity, and what the charm takes from its carrier
    int32_t nWorst;           // what it puts on the carrier's stat, rolled between the two, in per cent
    int32_t nBest;
    int32_t nWeight;          // how often it is this one that drops
};
extern const Kind gaKinds[kKinds];

// Puts the rows after the table's, which has nRows; answers how many there are then. Without the grand
// charm of 1.14d's table to go by it adds none.
int32_t Append(void ** ppUniqueItems, int32_t nRows);

// The row of a kind, and the kind of a row; -1 for none.
int32_t RowOf(int nKind);
int KindOf(int32_t nRow);
// The kind of an identified charm; -1 for any other item.
int KindOfItem(D2UnitStrc * pItem);

// What is added to a stat of the item before it is written in the table's number of bits: the table's own,
// except that a resistance on one of these charms is further below zero than that leaves room for.
int32_t SaveAdd(D2UnitStrc * pItem, int32_t nStat, int32_t nTableSaveAdd);

} // namespace D2Common::ITEMS::ImmunityCharmRows
