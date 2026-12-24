#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;
typedef uint32_t eD2Skills;
typedef uint32_t eMissilesId;

#ifndef D2_DEFINED_D2SkillArgStrc
#define D2_DEFINED_D2SkillArgStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SkillArgStrc {
    int nFlags;
    struct D2UnitStrc * pOwner;
    struct D2UnitStrc * pMissile;
    struct D2UnitStrc * pTarget; // target unit; MakeMissile/CreatingMissile pass it to GetXPos/GetYPosFromDynamicPathUnit
    eMissilesId nMissileTxtNo;
    int nX;
    int nY;
    int nUnitX;
    int nUnitY;
    uint32_t nParticleParam;
    int nVelocityOverride;
    eD2Skills eSkillNo;
    int32_t nSkillLevel; // skill/missile level: CreatingMissile scales VelLev and LevRange by it, calls Missile::SetLevel and sEvalDamageAndSetStats with it; NET 0x73 fills it from nSkillLevel
    uint32_t nSubLoopMult;
    uint32_t nLightOverride;
    uint32_t field_0x3c;
    uint32_t nStartFrame;
    uint32_t nActivateFrame;
    uint32_t nAttBonus; // monster tohit stat, used when nFlags & 0x1000 (CreatingAMissile)
    uint32_t nTotalFrames;
    uint32_t nLightRadius; // unused
    void (__fastcall *fpFunction)(struct D2UnitStrc *, intptr_t);
    intptr_t nFunctionParam; // second argument of fpFunction (fpMissileInitFunction nFunctionParam): a missile index, quadrant offset, revive count or a unit pointer depending on the caller; MakeMissile passes it through as int32_t
}; D2_PACKED_END

#endif // D2_DEFINED_D2SkillArgStrc