#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2StatListExStrc;
struct D2UnitStrc;
typedef uint32_t eD2Skills;
typedef uint32_t eD2States;
typedef uint32_t eD2UnitStat;
#ifndef D2_DEFINED_FN_PFN_StatExpireCallback
#define D2_DEFINED_FN_PFN_StatExpireCallback
typedef void (__fastcall *PFN_StatExpireCallback)(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
#endif

#ifndef D2_DEFINED_D2StateExArgStrc
#define D2_DEFINED_D2StateExArgStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2StateExArgStrc {
    struct D2UnitStrc * pUnit;
    struct D2UnitStrc * pTarget;
    eD2Skills eSkill;
    int32_t nSkillLvl;
    int32_t nDurationInFrames;
    eD2UnitStat eStat;
    int32_t nSkillCalc;
    eD2States eAuraState;
    void (__fastcall *pFunction)(struct D2UnitStrc *, eD2States, struct D2StatListExStrc *);
}; D2_PACKED_END

#endif // D2_DEFINED_D2StateExArgStrc