#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2WinProgressBar;

namespace D2Win::Src::D2WinProgressBar {

BOOL __fastcall Draw(::D2WinProgressBar * pProgressBar);
::D2WinProgressBar * __fastcall D2WinProgressBar(int32_t dwPosX, int32_t dwPosY, int32_t dwSizeX, int32_t dwSizeY);
BOOL __fastcall FormsFreeD2WinProgressBar(::D2WinProgressBar * pProgressBar);

} // namespace D2Win::Src::D2WinProgressBar