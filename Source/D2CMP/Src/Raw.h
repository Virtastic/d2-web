#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct CELLIST;
struct DC6;

namespace D2CMP::SRC::Raw {

void __fastcall CreateCelFrames(::CELLIST * pRawFile, struct DC6 * pCelFile);

} // namespace D2CMP::SRC::Raw