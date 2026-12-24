#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2GambleTxt
#define D2_DEFINED_D2GambleTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2GambleTxt {
    char szCode[4];
    int nLevel;
    int nItemClassId;
}; D2_PACKED_END

#endif // D2_DEFINED_D2GambleTxt