#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct CELLIST;
struct DC6;
struct DC6Block;
#ifndef D2_DEFINED_FN_pfnRGBToPaletteIndex
#define D2_DEFINED_FN_pfnRGBToPaletteIndex
typedef uint8_t (__stdcall *pfnRGBToPaletteIndex)(uint8_t nRed, uint8_t nGreen, uint8_t nBlue);
#endif

namespace D2CMP::SRC::FastCmp {

void __stdcall DrawDebugFillRect(uint8_t * nRowStart, int32_t nRowStride);
// Remap the palette indices of one already-decoded DC6 frame
// in place, walking the frame's RLE stream from +0x20 for nHeight rows and translating each pixel byte
// through the caller-supplied 256-byte remap table
void __fastcall RemapFramePaletteIndices(struct DC6Block * pFrame, BYTE * pPaletteRemap);
// Convert a DC6 sprite from RGB pixel data to palette-indexed RLE format using a caller-supplied colour-mapping callback
void __fastcall ConvertDCCWithPaletteRemap(struct DC6 * pDCC, struct DC6 * pDCCDest, pfnRGBToPaletteIndex pfnPaletteRemap, uint32_t dwColorKey);
uint8_t * __fastcall SkipRLERows(uint8_t * pbRLEData, int32_t nRowsToSkip);
void __fastcall DecompressRLE(uint8_t * pImageHeader, uint8_t * pbDstBuffer, int32_t nRowCount, int32_t nDstPitch);
void __fastcall DecompressRLEWithClip(uint8_t * pImageHeader, uint8_t * nDstPitch, int32_t nRowCount, int32_t pbDstBuffer, int32_t nDrawStartX, int32_t nDrawEndX, int32_t nImageWidth);
void __fastcall DecompressRLEWithBlend(uint8_t * pbSrcStream, uint8_t * pbDst, int32_t nRows, int32_t nStride, uint8_t * nBlendTableBase, uint8_t * nBlendTableOffset);
void __fastcall DecompressRLEWithBlendAndClip(uint8_t * pRLEData, uint8_t * nDstBase, int32_t nRows, int32_t nStride, int32_t nClipStartX, int32_t nDrawStartX, int32_t nDrawEndX, uint8_t * pPaletteTrans, uint8_t * nBlendTableOffset);
void __fastcall DecompressRLEWithLookup2(uint8_t * pbSrcStream, uint8_t * pDst, int32_t nRowCount, int32_t nDstPitch, uint8_t * pLookupTable1, uint8_t * pLookupTable2);
void __fastcall DecompressRLEWithLookup2AndClip(uint8_t * pbSrcStream, uint8_t * pDstBuffer, int32_t nRowCount, int32_t nDstPitch, int32_t nDrawX, int32_t nClipLeft, int32_t nClipRight, uint8_t * pLookupTable1, uint8_t * pLookupTable2);
void __fastcall DecompressRLEWithLookup1(uint8_t * pbSrcStream, uint8_t * pDst, int32_t nRowCount, int32_t nDstPitch, uint8_t * pLookupTable);
void __fastcall DecompressRLEWithLookup1AndClip(uint8_t * pbSrcStream, uint8_t * pDstBuffer, int32_t nRowCount, int32_t nDstPitch, int32_t nDrawX, int32_t nClipLeft, int32_t nClipRight, uint8_t * pLookupTable);
void __fastcall DecompressRLEWithBlend2(uint8_t * pbSrcStream, uint8_t * pbDst, int32_t nRowCount, int32_t nDstPitch, uint8_t * pLookupTable, uint8_t * pBlendTable);
void __fastcall DecompressRLEWithBlend2AndClip(uint8_t * pbSrcStream, uint8_t * pDstBuffer, int32_t nRowCount, int32_t nDstPitch, int32_t nDrawX, int32_t nClipLeft, int32_t nClipRight, uint8_t * pLookupTable, uint8_t * pBlendTable);
void __fastcall DecompressRLEWithLookup1V2(uint8_t * pbSrcStream, uint8_t * pDst, int32_t nRowCount, int32_t nDstPitch, uint8_t * pLookupTable);
void __fastcall DecompressRLEWithLookup1AndClipV2(uint8_t * pbSrcStream, uint8_t * pDstBuffer, int32_t nRowCount, int32_t nDstPitch, int32_t nDrawX, int32_t nClipLeft, int32_t nClipRight, uint8_t * pLookupTable);
void __fastcall DecompressRLEWithBlend3(uint8_t * pbSrcStream, uint8_t * pbDst, int32_t nRowCount, int32_t nDstPitch, uint8_t * pBlendTable);
void __fastcall DecompressRLEWithBlend3AndClip(uint8_t * pbSrcStream, uint8_t * pDstBuffer, int32_t nRowCount, int32_t nDstPitch, int32_t nDrawX, int32_t nClipLeft, int32_t nClipRight, uint8_t * pBlendTable);
BOOL __stdcall ToggleLowQuality();
// Decompress RLE image data - dispatcher to choose optimal decompression path
void __fastcall DecompressRLEDispatcher(uint8_t * pImageHeader, uint8_t * pbDecompressedOutput, int32_t nDrawX, int32_t nClipLeft, int32_t nClipRight, uint32_t nDstPitch, int32_t nStartRow, int32_t nRowCount, uint8_t * pLookupTable1, uint8_t * pBlendTable, uint8_t * pLookupTable2);
// Decompresses RLE-compressed image data with radial effect mapping for circular/radial patterns
void __fastcall DecompressRLEWithEffect(int32_t nStride);
void __fastcall DecompressRLEWithAlpha(struct DC6Block * pFrameBlock, BYTE * pDst, int32_t nDrawX, int32_t nClipLeft, int32_t nClipRight, uint32_t nDstPitch, int32_t nSkipRows, int32_t nRowCount, BYTE * pBlendTable, uint8_t byBlendColor);
// Decompress indexed RLE frames from a source DCC linked-list and write palette-converted DC6Block frames into a destination DC6 sprite
void __fastcall DecompressRLEWithPaletteConversion(::CELLIST * pDCCSrc, struct DC6 * pDCCDest);
// 1 internal function (defined in .cpp)

} // namespace D2CMP::SRC::FastCmp