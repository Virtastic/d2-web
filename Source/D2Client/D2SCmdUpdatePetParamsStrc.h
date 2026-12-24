#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdUpdatePetParamsStrc
#define D2_DEFINED_D2SCmdUpdatePetParamsStrc
struct D2SCmdUpdatePetParamsStrc {
    uint8_t nPacketId;
    uint8_t nSkillId;
    short nRosterType;
    int nOwnerGUID;
    int nMercGUID;
    int nSeed2;
    int nInitSeed;
};

#endif // D2_DEFINED_D2SCmdUpdatePetParamsStrc