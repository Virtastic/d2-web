#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2DamageStrc
#define D2_DEFINED_D2DamageStrc
struct D2DamageStrc {
    int dwHitFlags;
    uint16_t wResultFlags;
    short wExtra;
    int dwPhysDamage;
    int dwEnDmgPct;
    int dwFireDmg;
    int dwBurnDmg;
    int dwBurnLen;
    int dwLtngDamage;
    int dwMagDamage;
    int dwColdDmg;
    int dwPoisDamage;
    int dwPoisLength;
    int dwColdLength;
    int dwFrzLength;
    int dwLifeLeech;
    int dwManaLeech;
    int dwStamLeech;
    int dwStunLen;
    int dwAbsLife;
    int dwDmgTotal;
    int dwAuraStatValue2;
    int dwPiercePct;
    int dwDamageRate;
    int dwAuraStatValue5;
    int dwHitClass;
    uint8_t nHitClassActiveSet;
    uint8_t nConvType;
    uint8_t nReserved66;
    uint8_t nReserved67;
    int dwConvPct;
    int nOverlay;
};

#endif // D2_DEFINED_D2DamageStrc