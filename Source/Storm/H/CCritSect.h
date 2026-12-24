#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_CCritSect
#define D2_DEFINED_CCritSect
class CCritSect {
public:
    CRITICAL_SECTION m_critsect;
};

#endif // D2_DEFINED_CCritSect