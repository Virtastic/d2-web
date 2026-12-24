#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
typedef uint32_t eD2UnitType;

#ifndef D2_DEFINED_D2CreateMonsterUnitStrc
#define D2_DEFINED_D2CreateMonsterUnitStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2CreateMonsterUnitStrc {
    int32_t nUnitGUID;
    int32_t nMonstatId;
    int32_t nX;
    int32_t nY;
    int32_t eMonsterType;
    int32_t nOwnerGUID;
    eD2UnitType eUnitType;
}; D2_PACKED_END

#endif // D2_DEFINED_D2CreateMonsterUnitStrc