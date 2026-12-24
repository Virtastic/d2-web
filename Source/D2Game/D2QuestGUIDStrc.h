#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2QuestGUIDStrc
#define D2_DEFINED_D2QuestGUIDStrc
struct D2QuestGUIDStrc {
    int aPlayerGUID[32];
    uint16_t nPlayerCount; // Number of valid aPlayerGUID entries
    short field2_0x82;
};

#endif // D2_DEFINED_D2QuestGUIDStrc