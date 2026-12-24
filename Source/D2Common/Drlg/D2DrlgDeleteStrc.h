#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
typedef uint32_t eD2UnitType;

#ifndef D2_DEFINED_D2DrlgDeleteStrc
#define D2_DEFINED_D2DrlgDeleteStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgDeleteStrc {
    eD2UnitType eUnitType;
    int nUnitGUID;
    struct D2DrlgDeleteStrc * pNext;
}; D2_PACKED_END

#endif // D2_DEFINED_D2DrlgDeleteStrc