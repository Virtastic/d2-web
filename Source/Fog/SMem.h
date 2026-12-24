#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

namespace Fog::SMem {

int32_t __stdcall GetLowestSetBitIndex(uint32_t dwBits);
DWORD __stdcall SMemGetTickCount();
uint16_t __stdcall HashForName(char * szText);
void __stdcall InitPerfCounters();

} // namespace Fog::SMem