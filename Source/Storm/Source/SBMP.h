#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2MPQFileStrc;

struct BITMAPFILEHEADER {
    WORD bfType;
    DWORD bfSize;
    WORD bfReserved1;
    WORD bfReserved2;
    DWORD bfOffBits;
};

struct D2GifLzwEncoderStrc {
    int32_t nCodeSize;
    int32_t nMaxCode;
    int32_t nInitCodeSize;
    int32_t nBitAccum;
    int32_t nBitCount;
    int32_t nLastCode;
    BOOL bFirst;
    int32_t nClearCode;
    int32_t nEOFCode;
    int32_t nNextCode;
    int32_t * pHashTable; // 0x4e2c bytes cleared by ClearBlock
    uint32_t * pCodeTable;
    int32_t nBlockLen;
    uint8_t abBlock[256]; // [0]=length byte, data from [1]
};

#include "Source/Storm/Source/SBMPPcx.h"
D2_PACKED_BEGIN struct __attribute__((packed)) D2TgaHeaderStrc {
    uint8_t byIdLength;
    uint8_t byColorMapType;
    uint8_t byImageType; // >=9 means RLE (unsigned JC)
    uint16_t wColorMapFirst;
    uint16_t wColorMapLength;
    uint8_t byColorMapEntrySize;
    uint16_t wXOrigin;
    uint16_t wYOrigin;
    uint16_t wWidth;
    uint16_t wHeight;
    uint8_t byPixelDepth;
    uint8_t nAttributeBits : 4; // alpha bits per pixel (8 for 32bpp)
    uint8_t bRightToLeft : 1;
    uint8_t bTopToBottom : 1;
    uint8_t nInterleave : 2;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) TGAHeaderStrc {
    uint8_t nIdLength;
    uint8_t nColorMapType;
    uint8_t nImageType;
    uint16_t nCMapFirst;
    uint16_t nCMapLength;
    uint8_t nCMapEntrySize;
    uint16_t nXOrigin;
    uint16_t nYOrigin;
    uint16_t nWidth;
    uint16_t nHeight;
    uint8_t nPixelDepth;
    uint8_t nDescriptor;
}; D2_PACKED_END

namespace Storm::Source::SBMP {

// Decodes an image already held in memory. With nFormat 0 it sniffs the first two bytes
// via SBMP_DetectFormat, then dispatches to SBMP_LoadBMPFromMemory / SBMP_LoadGIFFromMemory / LoadFromMemory
// (TGA). Returns BOOL. Selectors 1, 2 and 3 dispatch to the BMP, PCX and TGA memory decoders. The selector-2
// branch calls DecodePcxMem.
BOOL __stdcall SBmpDecodeImage(int nFormat, void * pData, uint32_t nDataSize, void * pPalette, uint8_t * pbPixels, int nPixelBufSize, uint32_t * pnWidth, uint32_t * pnHeight, uint32_t * pnBpp);
// 21 internal functions (defined in .cpp)

} // namespace Storm::Source::SBMP