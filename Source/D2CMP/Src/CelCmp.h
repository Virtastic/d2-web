#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2CodecBitStateStrc;
struct D2GfxDataStrc;
struct DC6;
struct DC6Block;
struct EHExceptionRecord;
struct EHRegistrationNode;
typedef int _EXCEPTION_DISPOSITION;
struct _CONTEXT;
#ifndef D2_DEFINED_FN_pfnLruFreeEntry
#define D2_DEFINED_FN_pfnLruFreeEntry
typedef void (__fastcall *pfnLruFreeEntry)(void * pEntry);
#endif
#ifndef D2_DEFINED_FN_pfnTilecmpPixelCallback
#define D2_DEFINED_FN_pfnTilecmpPixelCallback
typedef void (__stdcall *pfnTilecmpPixelCallback)(uint32_t dwPixel);
#endif

namespace D2CMP::SRC::CelCmp {

uint32_t __stdcall GetPaletteShiftValue(uint32_t nPaletteIndex, uint32_t nBitsPerPixel, int32_t nSrcBitsPerPixel, int32_t bIsHigherPalette);
uint32_t __stdcall GetFrameDecodeHandlerReverse(uint32_t nGameDirection, uint32_t nLevelOfRotation);
void __stdcall FixupPointersAndPrepare(struct DC6 * pDC6, struct DC6 * * ppDC6Out, char * szFile, int32_t nLine, int32_t nExpectedFormat, char * szName);
void __stdcall DrawCelFrame(struct D2GfxDataStrc * pGfxData, int32_t nDrawX, int32_t nDrawY, int32_t nClipLeft, int32_t nClipRight, BYTE * pDstBits, int32_t nDstHeight, uint32_t nDstPitch, BYTE * pShadeTable, BYTE * pBlendTable, BYTE * pPalette);
void __stdcall DrawCelFrameFromGfxData(struct D2GfxDataStrc * pGfxData, int32_t nDrawX, int32_t nDrawY, int32_t nClipLeft, int32_t nClipRight, BYTE * pDstBits, int32_t nViewportHeight, uint32_t nDstPitch, uint8_t * pLookupTable1, uint8_t * pBlendTable, int32_t nClipTop, int32_t nClipBottom, uint8_t * pLookupTable2);
void __stdcall DrawCelFrameCentered(struct D2GfxDataStrc * pGfxData, int32_t nDrawX, int32_t nDrawY, int32_t nClipLeft, int32_t nClipRight, BYTE * pDstBits, int32_t nDstHeight, int32_t nDstPitch, BYTE * pBlendTable, uint8_t byBlendColor);
extern "C" struct DC6Block * __stdcall GetDC6BlockFromGfxData(struct D2GfxDataStrc * pGfxData);
extern "C" int32_t __stdcall GetDC6Width(struct DC6Block * pDC6Block);
extern "C" int32_t __stdcall GetDC6Height(struct DC6Block * pDC6Block);
int32_t __stdcall GetDC6OffsetX(struct DC6Block * pDC6Block);
int32_t __stdcall GetDC6OffsetY(struct DC6Block * pDC6Block);
int32_t __stdcall ImageGetFramesCount(struct DC6 * pDC6);
BOOL __stdcall DeleteCellFile(struct DC6 * pDC6);
uint8_t * __stdcall GetDC6BlockPixelData(struct DC6Block * pDC6Block);
uint32_t __stdcall GetDirectionFrameTableIndex(int32_t nFrameIndex, uint32_t dwDirectionMask);
BOOL __stdcall CanConvertFormat(int32_t nSrcFormat, int32_t nDstFormat);
uint32_t __stdcall GetFrameDecodeHandlerForward(uint32_t nGameDirection, uint32_t nLevelOfRotation);
uint32_t __stdcall AllocDecodedCelFile(struct DC6 * pFile, struct DC6 * * ppDecodedOut, uint8_t * pPaletteRemapFunc, uint32_t dwColorKey);
// Walk every frame in the DC6 sprite and apply palette colour-key conversion; asserts bit 2 of nFlags is set (indexed/ready format)
void __stdcall ApplyPaletteToAllFrames(struct DC6 * pDCC, pfnTilecmpPixelCallback pPalette);
void __stdcall InvokeFormatSpecificCleanup(struct DC6 * pDC6, BYTE * pPaletteRemap);
BOOL __stdcall CopyCelDataToBuffer(struct DC6 * pDC6, int32_t nDirection, int32_t nFrame, void * pDstBuffer);
uint32_t __stdcall CheckGfxDataIndexInRange(struct D2GfxDataStrc * pGfxData);
intptr_t __stdcall GetDC6BlockDataPointer(intptr_t pFrameBlock);
int32_t __stdcall GetDC6DirectionCount(struct DC6 * pDC6);
void Unknown1();
uint32_t __stdcall RoundUpToMultiple(uint32_t nValue, uint32_t nMultiple);
void __stdcall FreeCelFileAndData(struct DC6 * pDC6);
void __stdcall AddCelFrameToCache(uint32_t nCelListKey, uint32_t * pSrcPixels, uint32_t dwImageByteStride, uint32_t nHeight, uint32_t dwPixelWidth, uint32_t nOffsetX, uint32_t nOffsetY, uint32_t nFlip);
void __stdcall FreeCachedCelFrame(uint32_t dwHashVal);
uint32_t __stdcall CreateCelFileFromCache(uint32_t nCelListKey, struct DC6 * * ppCelFileOut);
uint32_t __stdcall RoundUpToMultiple2(uint32_t nValue, uint32_t nMultiple);
uint8_t * __fastcall BitStreamGetByteOffset(struct D2CodecBitStateStrc * pBitState);
void __thiscall BitStreamAdvanceBits(struct D2CodecBitStateStrc * pThis, int32_t nBitCount);
void __stdcall GfxInitGlobalCriticalSection();
void __stdcall GfxFreeGlobalCriticalSection();
void __fastcall ApplyColorKeyToAllPixels(void * pFrameData, pfnTilecmpPixelCallback pfnPixelCallback, uint32_t dwColorKey);
// 2 internal functions (defined in .cpp)

} // namespace D2CMP::SRC::CelCmp