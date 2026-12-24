#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
typedef uint8_t eTCFlags;

#ifndef D2_DEFINED_D2ParsedTreasureClassEntriesStrc
#define D2_DEFINED_D2ParsedTreasureClassEntriesStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ParsedTreasureClassEntriesStrc {
    int32_t nCumulativeWeightClassic; // Cumulative weight for Classic linear scan
    int32_t nCumulativeWeightExpansion; // Cumulative weight for Expansion binary search
    int16_t nItemClassId; // Item class ID or nested TC ID
    int16_t nItemLinkNodeId; // Multiplier for gold/quiver quantity
    eTCFlags nFlags; // 0x01=gold, 0x02=quiver, 0x04=nested TC, 0x80=expansion
    uint8_t pad13; // padding
    uint16_t aQualityMods[6]; // Quality modifiers of the entry: cm (magic), cr (rare), cs (set), cu (unique), ce, cg
    uint8_t pad26[2]; // padding to 28 bytes
}; D2_PACKED_END

#endif // D2_DEFINED_D2ParsedTreasureClassEntriesStrc
#ifndef D2_DEFINED_D2ParsedTreasureClassStrc
#define D2_DEFINED_D2ParsedTreasureClassStrc
struct D2ParsedTreasureClassStrc {
    int16_t nGroup;
    int16_t nLevel;
    int32_t nEntriesCount;
    int32_t nTotalWeightClassic; // Sum of all entry weights (Classic mode)
    int32_t nTotalWeightExpansion; // Sum of all entry weights (Expansion mode)
    int32_t nProb; // Picks per roll (negative = pick once)
    int32_t nNoDrop; // NoDrop weight (party scaling)
    uint8_t pad24[2];
    int16_t nMagic; // Magic quality modifier
    int16_t nRare; // Rare quality modifier
    int16_t nSet; // Set quality modifier
    int16_t nUnique; // Unique quality modifier
    int16_t nFromTCOffset0x30;
    int16_t nFromTCOffset0x32;
    uint8_t pad38[2];
    struct D2ParsedTreasureClassEntriesStrc * pEntries;
};

#endif // D2_DEFINED_D2ParsedTreasureClassStrc