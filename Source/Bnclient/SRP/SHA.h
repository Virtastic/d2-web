#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct BigData;

namespace Bnclient::SHA {

uint8_t * __fastcall HashWideString(uint8_t * pHashOut, char * pWideStr, int32_t nLength);
struct BigData * __fastcall BigIntFromUnsigned(uint32_t nValue);
struct BigData * __fastcall FromBigIntBytes(void * pData, uint32_t nByteCount);
uint32_t __fastcall ToBigIntBytes(struct BigData * pBigNum, uint8_t * pOutBuf, uint32_t nBufSize);
int32_t __fastcall CompareBigInt(struct BigData * pBigA, struct BigData * pBigB);
int32_t __fastcall BigIntCompareValue(struct BigData * pBigInt, uint32_t dwValue);
void __fastcall BigIntAdd(struct BigData * pResult, struct BigData * pBigA, struct BigData * pBigB);
void __fastcall BigIntSub(struct BigData * pResult, struct BigData * pBigIntA, struct BigData * pBigIntB);
void __fastcall BigIntMulValue(struct BigData * pResult, struct BigData * pBigA, uint32_t dwValue);
void __fastcall BigIntPowMod(struct BigData * pResult, struct BigData * pBase, struct BigData * pExponent, struct BigData * pModulus);
void __fastcall BigIntFree(struct BigData * pBigData);

} // namespace Bnclient::SHA