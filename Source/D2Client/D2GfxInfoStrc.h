#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2ParticleOffset3DVectorStrc
#define D2_DEFINED_D2ParticleOffset3DVectorStrc
struct D2ParticleOffset3DVectorStrc {
    int nOffsetX;
    int nOffsetY;
    int nOffsetZ;
};

#endif // D2_DEFINED_D2ParticleOffset3DVectorStrc
#ifndef D2_DEFINED_D2ParticleStrc
#define D2_DEFINED_D2ParticleStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ParticleStrc {
    int nFlags;
    int nPosX;
    int nPosY;
    int nPosZ;
    D2ParticleOffset3DVectorStrc pOffsets[3];
    int32_t nX;
    int32_t nY;
    int nScreenOffsetZ; // Screen Z offset; negated nPosZ>>0xb, also used as sprite Y offset
    int nDurationFrames; // Frame countdown; decremented each tick, set via PARTICLE_SetBounce
    int nZAnimScale; // Z animation divisor; scales arc height (multiplied by delta Z)
    int nBounceCount; // Bounce counter; minimum 1, decremented per bounce
}; D2_PACKED_END

#endif // D2_DEFINED_D2ParticleStrc