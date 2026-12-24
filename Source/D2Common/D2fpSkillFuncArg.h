#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2RoomStrc;
struct D2UnitStrc;
typedef uint32_t eD2Skills;
typedef uint32_t eMissilesId;

struct D2fpSkillFuncSub;

#ifndef D2_DEFINED_D2fpSkillFuncArg
#define D2_DEFINED_D2fpSkillFuncArg
struct D2fpSkillFuncArg {
    struct D2UnitStrc * pUnit;
    int32_t nSize;
    struct D2fpSkillFuncSub * pSub;
};

#endif // D2_DEFINED_D2fpSkillFuncArg
#ifndef D2_DEFINED_D2fpSkillFuncSub
#define D2_DEFINED_D2fpSkillFuncSub
D2_PACKED_BEGIN struct __attribute__((packed)) D2fpSkillFuncSub {
    struct D2UnitStrc * pOwner;
    struct D2UnitStrc * pMissile;
    eD2Skills eSkillNo;
    int32_t nSkillLevel;
    int nTargetLimit; // missile callbacks: hit limit (MISSILE_CltHitFn25 sets it from cHitPar2, clamped to >= 1; CreateAtTarget compares it with the hit count)
    eMissilesId nMissileTxtNo;
}; D2_PACKED_END

#endif // D2_DEFINED_D2fpSkillFuncSub