#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdCreateMissileStrc
#define D2_DEFINED_D2SCmdCreateMissileStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdCreateMissileStrc {
    uint8_t nPacketId;
    int nUnused;
    short nMissileClassId;
    int nMissileX;
    int nMissileY;
    int nTargetX;
    int nTargetY;
    short nCurrentFrame;
    uint8_t nOwnerType;
    int nOwnerGUID;
    uint8_t nSkillLevel;
    uint8_t nPierceIdxValue;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdCreateMissileStrc