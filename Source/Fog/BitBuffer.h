#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BitBufferStrc;

namespace Fog::BitBuffer {

void __stdcall SetBitAtOffset(char * pBuffer, uint32_t nOffset);
BOOL __stdcall CheckBitAtOffset(char * pBuffer, int32_t nOffset);
void __stdcall UnsetBitAtOffset(char * pBuffer, int32_t nOffset);
void __stdcall InitBitBuffer(struct D2BitBufferStrc * pBitBuffer, uint8_t * pBytes, uint32_t nSize);
int32_t __stdcall GetNextPositon(struct D2BitBufferStrc * pBitBuffer);
void __stdcall WriteValueToBitBuffer(struct D2BitBufferStrc * pBitBuffer, int32_t nValue, int32_t nSizeInBits);
uint32_t __stdcall ReadUnsigned(struct D2BitBufferStrc * pBitBuffer, int32_t nSize);
int32_t __stdcall ReadSigned(struct D2BitBufferStrc * pBitBuffer, int32_t nSize);
void __stdcall BitBufferEndCurrentByte(struct D2BitBufferStrc * pBitBuffer);
void __stdcall XorBitAtOffset(char * pBuffer, int32_t nOffset);
void __stdcall AndBuffers(uint32_t * pBufferA, uint32_t * pBufferB, uint32_t * pDest, int32_t nBitCount);
void __stdcall OrBuffers(uint8_t * pBufferA, uint32_t * pBufferB, uint8_t * pDest, int32_t nBitCount);
void __stdcall NotBuffer(uint8_t * pSrc, uint32_t * pDest, int32_t nBitCount);
void __stdcall XorBuffers(uint8_t * pBufferA, uint32_t * pBufferB, uint8_t * pDest, int32_t nBitCount);
int32_t __stdcall Read(struct D2BitBufferStrc * pBitBuffer, int32_t nSize);
void __stdcall WriteDwordPair(struct D2BitBufferStrc * pBitBuffer, int32_t * nValue, int32_t nSize);
int32_t __stdcall ReadHuffmanValue(struct D2BitBufferStrc * pBitBuffer, int32_t * pHuffmanTree);

} // namespace Fog::BitBuffer