#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2CelDecodeStateStrc;
struct D2CelFileCacheEntryStrc;
struct D2PoolManagerStrc;
struct DC6Block;

struct D2CodecFrameComponentStrc;

union CODEC_DecompressAllFrames_Slotm338 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint32_t * pnDirSizeOut;
    int32_t nFrameIndex;
};

#ifndef D2_DEFINED_D2CodecBitStateStrc
#define D2_DEFINED_D2CodecBitStateStrc
struct D2CodecBitStateStrc {
    uint32_t * pStreamStart; // first 32-bit word of the bit stream; the bit position is ((pCurWord - pStreamStart) << 5) + nBitOffset
    uint32_t * pCurWord; // pointer to current 32-bit word in bit stream
    uint32_t nReserved08; // field at +8 (not directly accessed by bit-reader fns)
    int nBitOffset; // bit offset within current 32-bit word (0..31)
};

#endif // D2_DEFINED_D2CodecBitStateStrc
struct D2CodecFrameBoundsStrc {
    uint32_t * pFrameData; // frame header this bounds set was computed from
    struct D2CodecFrameComponentStrc * pFrameArray; // base of the D2CodecFrameComponentStrc array
    int32_t nMinX; // smallest nXOffset across the frame components
    int32_t nMinY;
    int32_t nWidth; // nMaxX - nMinX; the decode stride
    int32_t nHeight; // nMaxYExtent - nMinY
    int32_t nMaxXAccum; // widest nXOffset + nWidth seen while scanning the components
    int32_t nFrameCount;
    int32_t nIterSteps; // counted by sInitFrameIterator
    int32_t nBlockCount; // ((h+3)/4)*((w+3)/4); one 20-byte decode record per block
    int32_t nBlockStride; // (w+3)/4
};

#ifndef D2_DEFINED_D2CodecFrameComponentStrc
#define D2_DEFINED_D2CodecFrameComponentStrc
struct D2CodecFrameComponentStrc {
    uint32_t nXOffset;
    int32_t nYOffset;
    int32_t nWidth;
    uint32_t nHeight;
    uint32_t nXOffset2;
    uint32_t nDataOffset;
    uint8_t * pData; // decoded data pointer for this component (set from nDataOffset)
    uint32_t nEncSize;
    uint8_t * pSrcRow;
    int32_t nStrideValue0;
    uint32_t nStride;
};

#endif // D2_DEFINED_D2CodecFrameComponentStrc
#ifndef D2_DEFINED_D2CodecFrameIterStrc
#define D2_DEFINED_D2CodecFrameIterStrc
struct D2CodecFrameIterStrc {
    int32_t nFrameIndex; // index of the component being walked
    int32_t nYOffset; // nYOffset of the current component
    int32_t nEntryWidth; // nWidth of the current component
    int32_t nXStart; // first column of the component, before the 4x4 block split
    int32_t nYStart; // first row of the component, before the 4x4 block split
    uint8_t * pSrcRow; // source row pointer of the current component
    int32_t nStride; // nStrideValue0 of the current component
    int32_t nBlockIndexBase; // block index at the start of the current block row
    int32_t nBlockIndex; // block index of the current 4x4 block
    int32_t nColumnPos; // columns already covered in the current block row
    int32_t nRowPos; // rows already covered in the current component
    int32_t nRowBase; // pixel offset of the current block row
    int32_t nRowOffset; // pixel offset of the current block
    int32_t nBlockWidth; // columns in the current block (1..4)
    int32_t nBlockHeight; // rows in the current block (1..4)
};

#endif // D2_DEFINED_D2CodecFrameIterStrc
#ifndef D2_DEFINED_D2CodecPixelBufferEntryStrc
#define D2_DEFINED_D2CodecPixelBufferEntryStrc
struct D2CodecPixelBufferEntryStrc {
    uint8_t * pPrevPixels; // previous-block pixel pointer
    uint8_t * nDstPixelAddress;
    int nPitch;
    int nWidth;
    int nHeight;
};

#endif // D2_DEFINED_D2CodecPixelBufferEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DccFileHeaderStrc {
    char nSignature; // 0x74 't'; the load is refused if this does not match
    uint8_t nVersion;
    uint8_t nDirections; // clamped to 32; that many dword offsets follow the header
    uint32_t nFramesPerDir; // unaligned by one - the header is packed on disk
    uint32_t nTag;
    uint32_t nFinalDc6Size;
}; D2_PACKED_END

namespace D2CMP::SRC::Codec {

struct D2CodecPaletteMapStrc;
void __stdcall DecompressFrameData(struct D2CodecFrameBoundsStrc * nCodecState, struct D2CodecPixelBufferEntryStrc * pBitState1, struct D2CodecBitStateStrc * nBits1, struct D2CodecBitStateStrc * pBitState2, struct D2CodecBitStateStrc * nBits2, struct D2CodecBitStateStrc * pBitState3, struct D2CodecBitStateStrc * pBitOffsets, uint8_t * * ppOutBuffer, int * pBitsRead);
BOOL __fastcall EncodeRLE(struct D2CodecFrameComponentStrc * pSrcImage, struct DC6Block * pFrameHeader, uint8_t * pOutBuf);
int __fastcall LoadPaletteFromFile(char * szText, struct D2CelFileCacheEntryStrc * pCelEntry);
void * __fastcall DecompressAllFrames(uint32_t * pdwCompressedData, struct D2PoolManagerStrc * pMemory, int32_t nReadSize, uint8_t * pCelHeader, struct D2CelDecodeStateStrc * pDecodeState, int32_t nStartFrame, int32_t nFrameCount, size_t * pnSize, char * szFileName);
// 7 internal functions (defined in .cpp)

} // namespace D2CMP::SRC::Codec