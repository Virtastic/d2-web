#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SeedStrc
#define D2_DEFINED_D2SeedStrc
struct D2SeedStrc {
    D2SeedStrc() = default;
    D2SeedStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2SeedStrc(uint32_t nLow, uint32_t nHigh) : nSeedLow(nLow), nSeedHigh(nHigh) {}

    uint32_t nSeedLow;
    uint32_t nSeedHigh;
};

#endif // D2_DEFINED_D2SeedStrc