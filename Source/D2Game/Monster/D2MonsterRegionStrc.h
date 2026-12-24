#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Game/Monster/MonsterRegion.h"

#ifndef D2_DEFINED_D2MonsterRegionFieldStrc
#define D2_DEFINED_D2MonsterRegionFieldStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2MonsterRegionFieldStrc {
    int16_t nClassId; // Monster class ID from MonStats.txt
    uint8_t nRarity; // Rarity from MonStats.txt
    uint8_t pad;
    D2MonsterRegionFieldSubStrc aArray[3]; // Shuffled by SeedRollChampionPack
}; D2_PACKED_END

#endif // D2_DEFINED_D2MonsterRegionFieldStrc