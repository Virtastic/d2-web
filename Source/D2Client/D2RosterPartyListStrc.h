#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2RosterStrc;

#ifndef D2_DEFINED_D2RosterPartyListStrc
#define D2_DEFINED_D2RosterPartyListStrc
struct D2RosterPartyListStrc {
    uint16_t nPartyId;
    uint8_t field_0x2;
    uint8_t field_0x3;
    struct D2RosterStrc * pOwner;
    struct D2RosterPartyListStrc * pNext;
};

#endif // D2_DEFINED_D2RosterPartyListStrc