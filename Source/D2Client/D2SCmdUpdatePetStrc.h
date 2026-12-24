#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdUpdatePetStrc
#define D2_DEFINED_D2SCmdUpdatePetStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUpdatePetStrc {
    uint8_t nPacketId;
    uint8_t nAction;
    uint8_t nPetType;
    short wClassId;
    int nPlayerGUID;
    int nSummonGUID;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdUpdatePetStrc