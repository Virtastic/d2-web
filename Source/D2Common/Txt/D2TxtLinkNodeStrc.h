#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2TxtLinkNodeStrc
#define D2_DEFINED_D2TxtLinkNodeStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TxtLinkNodeStrc {
    char szText[32];
    int nLinkIndex;
    struct D2TxtLinkNodeStrc * pPrevious;
    struct D2TxtLinkNodeStrc * pNext;
}; D2_PACKED_END

#endif // D2_DEFINED_D2TxtLinkNodeStrc