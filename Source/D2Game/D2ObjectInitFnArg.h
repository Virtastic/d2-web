#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ObjectsTxt;
struct D2RoomStrc;
struct D2SeedStrc;
struct D2UnitStrc;
struct SGAMEDATA;

#ifndef D2_DEFINED_D2ObjectInitFnArg
#define D2_DEFINED_D2ObjectInitFnArg
struct D2ObjectInitFnArg {
    struct SGAMEDATA * pGame;
    struct D2UnitStrc * pObject;
    struct D2RoomStrc * pRoom;
    struct D2SeedStrc * pSeed;
    struct D2ObjectsTxt * pObjectTxt;
    int32_t nX; // spawn/placement X coord (used by SpawnMonster/BlockCollisionPath in init fns)
    int32_t nY; // spawn/placement Y coord
};

#endif // D2_DEFINED_D2ObjectInitFnArg