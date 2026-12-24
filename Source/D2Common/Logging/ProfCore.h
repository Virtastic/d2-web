#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2ProfilingDumpFrequency
#define D2_DEFINED_D2ProfilingDumpFrequency
D2_PACKED_BEGIN struct __attribute__((packed)) D2ProfilingDumpFrequency {
    char szFunction[104]; // profiled function's display name
    LARGE_INTEGER liTime; // accumulated QueryPerformanceCounter ticks
    int nCount; // number of AccumulateTime calls
    int nUnused; // never accessed
}; D2_PACKED_END

#endif // D2_DEFINED_D2ProfilingDumpFrequency
namespace D2Common::Logging::ProfCore {

void __stdcall CloseProfCore();
void __stdcall D2ProfileDump();

} // namespace D2Common::Logging::ProfCore