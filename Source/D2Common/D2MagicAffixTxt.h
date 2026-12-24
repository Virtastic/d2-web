#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Items/ItemMods.h"

#ifndef D2_DEFINED_D2MagicAffixTxt
#define D2_DEFINED_D2MagicAffixTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2MagicAffixTxt {
    char name[32];
    uint16_t wNameStr; // string table ID for affix name (GetLocaleString index)
    short version;
    D2MagixAffixModStrc mod[3];
    bool spawnable;
    uint8_t pad0x55; // alignment padding after spawnable
    uint8_t transformcolor;
    uint8_t pad0x57; // alignment padding after transformcolor
    int level;
    int group;
    int maxlevel;
    bool rare;
    uint8_t levelreq;
    char classspecific;
    uint8_t class_;
    uint8_t classlevelreq;
    uint8_t pad0x69; // alignment padding after classlevelreq
    short include_type[7];
    short exclude_type[5];
    uint8_t frequency;
    uint8_t pad0x83; // alignment padding after frequency
    int divide;
    int multiply;
    int add;
}; D2_PACKED_END

#endif // D2_DEFINED_D2MagicAffixTxt