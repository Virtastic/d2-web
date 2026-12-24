#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_DC6Block
#define D2_DEFINED_DC6Block
D2_PACKED_BEGIN struct __attribute__((packed)) DC6Block {
    int nFlip;
    int nWidth;
    int nHeight;
    int nOffsetX;
    int nOffsetY;
    int nAllocSize;
    intptr_t nNextBlock; // on disk a 32-bit field; after load the frame's 0x2c-byte renderer record (GetDC6BlockPixelData), so pointer-sized in memory
    int nLength;
    char data[0];
}; D2_PACKED_END

#endif // D2_DEFINED_DC6Block