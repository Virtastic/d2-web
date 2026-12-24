#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitPartyControlSubSub;

#ifndef D2_DEFINED_D2UnitPartyControlSub
#define D2_DEFINED_D2UnitPartyControlSub
struct D2UnitPartyControlSub {
    uint16_t nPartyId;
    struct D2UnitPartyControlSubSub * pSub;
    struct D2UnitPartyControlSub * pPrev;
};

#endif // D2_DEFINED_D2UnitPartyControlSub