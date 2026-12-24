#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct DC6Block;

#ifndef D2_DEFINED_DC6
#define D2_DEFINED_DC6
D2_PACKED_BEGIN struct __attribute__((packed)) DC6 {
    int nVersion;
    int nFlags;
    int nFormat;
    union {
        char nTerm[4]; // frame terminator bytes of the file header
        void * pRawData; // raw-data cel file (flags & 4): the source pixel data it was built from
    };
    int nDirections;
    int nFrames;
    struct DC6Block * pBlocks[0];
}; D2_PACKED_END

#endif // D2_DEFINED_DC6