#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2PetStrc;

#ifndef D2_DEFINED_D2PetListStrc
#define D2_DEFINED_D2PetListStrc
struct D2PetListStrc {
    struct D2PetStrc * pPets;
    int nPets2;
    int nMax;
};

#endif // D2_DEFINED_D2PetListStrc