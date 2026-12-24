#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SeedStrc;

namespace D2Game::Archive {

int32_t __fastcall RollRandomSeed(struct D2SeedStrc * pSeed);

} // namespace D2Game::Archive