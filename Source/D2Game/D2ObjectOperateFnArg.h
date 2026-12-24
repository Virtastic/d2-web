#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SeedStrc;
struct D2UnitStrc;
struct SGAMEDATA;

#ifndef D2_DEFINED_D2ObjectModeArg
#define D2_DEFINED_D2ObjectModeArg
struct D2ObjectModeArg {
    struct SGAMEDATA * pGame;
    struct D2UnitStrc * pVictim;
};

#endif // D2_DEFINED_D2ObjectModeArg
#ifndef D2_DEFINED_D2ObjectOperateFnArg
#define D2_DEFINED_D2ObjectOperateFnArg
D2_PACKED_BEGIN struct __attribute__((packed)) D2ObjectOperateFnArg {
    D2ObjectModeArg sArg;
    struct D2UnitStrc * pAttacker;
    struct D2SeedStrc * pSeed;
    int nObjectClassId;
}; D2_PACKED_END

#endif // D2_DEFINED_D2ObjectOperateFnArg