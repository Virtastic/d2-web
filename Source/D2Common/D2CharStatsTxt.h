#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2CharItemStrc
#define D2_DEFINED_D2CharItemStrc
struct D2CharItemStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    int dwItemCode;
    char nBodyLoc;
    uint8_t nItemCount;
    uint8_t field_0x6;
    uint8_t field_0x7;
};

#endif // D2_DEFINED_D2CharItemStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2CharStatsTxt {
    uint16_t wszClass[16];
    char szClass[16];
    uint8_t str;
    uint8_t dex;
    uint8_t _int;
    uint8_t vit;
    char stamina;
    uint8_t hpadd;
    char PercentStr;
    char PercentInt;
    char PercentDex;
    char PercentVit;
    uint8_t ManaRegen;
    uint8_t pad0x3B; // alignment padding before dwToHitFactor (no column binds)
    int ToHitFactor;
    uint8_t WalkVelocity;
    uint8_t RunVelocity;
    uint8_t RunDrain;
    uint8_t LifePerLevel;
    uint8_t StaminaPerLevel;
    uint8_t ManaPerLevel;
    uint8_t LifePerVitality;
    uint8_t StaminaPerVitality;
    uint8_t ManaPerMagic;
    uint8_t BlockFactor;
    uint16_t pad0x4A; // alignment padding before dwBaseWClass (no column binds); merges 0x4A-0x4B
    char basewclass[4];
    char StatPerLevel;
    uint8_t pad0x51; // alignment padding before wStrAllSkills (no column binds)
    uint16_t StrAllSkills;
    uint16_t StrSkillTab1;
    uint16_t StrSkillTab2;
    uint16_t StrSkillTab3;
    uint16_t StrClassOnly;
    D2CharItemStrc sItem[10];
    short StartSkill;
    short Skill[10];
    uint16_t pad0xC2; // padding
}; D2_PACKED_END
