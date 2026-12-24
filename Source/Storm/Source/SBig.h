#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct BigData;
struct BigStack;
struct EHExceptionRecord;
struct EHRegistrationNode;
struct TSGrowableArray_Uc;
typedef int _EXCEPTION_DISPOSITION;
struct _CONTEXT;

#ifndef D2_DEFINED_BigBuffer
#define D2_DEFINED_BigBuffer
struct BigBuffer {
    uint32_t nCapacity; // m_alloc - allocated element count
    uint32_t nCount; // m_count - used element count
    uint32_t * pData; // m_data - element array
    uint32_t nGrowStep; // m_chunk - chunk granularity, capped at 256/sizeof(element); written by TSGrowableArray_*_CalcChunkSize
    uint32_t nStartWord;

    BigBuffer();
    ~BigBuffer();
};

#endif // D2_DEFINED_BigBuffer
struct TSGrowableArray_Ui {
    uint32_t nCapacity;
    uint32_t nLen;
    uint32_t * pData;
    uint32_t nGrowStep;
};

typedef BigBuffer D2SbigArrayStrc;

namespace Storm::Source::SBig {

int32_t __stdcall CompareBigBuffersForSha1(struct BigData * pBigA, struct BigData * pBigB);
void __stdcall SBigAdd(struct BigData * pResult, struct BigData * pBigA, struct BigData * pBigB);
void __stdcall SBigFromBinary(struct BigData * pDstBignum, void * pSrcBytes, uint32_t nByteCount);
void __stdcall SBigFromUnsigned(struct BigData * pDstBignum, uint32_t dwValue);
void __stdcall SBigNew(struct BigData * * ppBigData);
void __stdcall SBigShl(struct BigData * pnDst, struct BigData * pnSrc, uint32_t nShift);
void __stdcall SBigSub(struct BigData * pResult, struct BigData * pBigA, struct BigData * pBigB);
void __stdcall SBigToBinaryBuffer(struct BigData * pBigData, void * pDest, uint32_t nMaxBytes, uint32_t * pnSize);
void __stdcall SBigDel(struct BigData * pBigData);
void __stdcall SBigDiv(struct BigData * pResult, struct BigData * pBigA, struct BigData * pBigB);
void __stdcall SBigMod(struct BigData * pResult, struct BigData * pBigA, struct BigData * pBigB);
void __stdcall SBigMul(struct BigData * pResult, struct BigData * pBigA, struct BigData * pBigB);
void __stdcall SBigPowMod(struct BigData * pResult, struct BigData * pBase, struct BigData * pExponent, struct BigData * pModulus);
BOOL __stdcall SBigIsPrime(struct BigData * pBigNum);
uint32_t * __thiscall TSBaseArrayUiSubscript(struct TSGrowableArray_Ui * pThis, int32_t nIndex);
uint32_t * __fastcall TSBaseArrayUiTop(struct BigBuffer * pArray);
uint8_t * __thiscall TSBaseArrayUcSubscript(struct TSGrowableArray_Uc * pThis, int32_t nOffset);
uint32_t * __fastcall BigBufferGetDataPtr(struct BigBuffer * pBitSet);
struct BigBuffer * __fastcall TSBaseArrayUcConstructor(struct BigBuffer * pBitSet);
struct BigBuffer * __fastcall TSBaseArrayUcAltConstructor(struct BigBuffer * pBitSet);
void __fastcall ConstructCopyUc(uint8_t * pDst, uint8_t * pSrc);
void __fastcall ConstructCopyUc2(uint8_t * pDst, uint8_t * pSrc);
uint32_t __stdcall TSGrowableArrayUiRoundToChunk(uint32_t nValue, uint32_t nMultiple);
void __thiscall DynArrayResize(struct TSGrowableArray_Ui * pArray, int32_t nNewCount);
uint32_t * __fastcall BigBufferGetDataPtr2(struct BigBuffer * pBitSet);
uint32_t __thiscall TSGrowableArrayUcCalcChunkSize(struct BigBuffer * pThis, uint32_t nValue);
uint32_t __stdcall TSGrowableArrayUcRoundToChunk(uint32_t nValue, uint32_t nMultiple);
void __thiscall TSFixedArrayUcReallocData(struct TSGrowableArray_Uc * pBuffer, uint32_t nNewSize);
uint32_t __thiscall TSGrowableArrayUcAltCalcChunkSize(struct BigBuffer * pThis, uint32_t nValue);
uint32_t __stdcall TSGrowableArrayUcAltRoundToChunk(uint32_t nValue, uint32_t nMultiple);
void __fastcall ConstructCopyUi(uint32_t * pDst, uint32_t * pSrc);
void __fastcall SwapUc(uint8_t * pA, uint8_t * pB);
uint32_t __thiscall BigBufferGetWord(struct BigBuffer * pThis, int32_t nOffset);
int32_t __stdcall BigBufferCompare(struct BigBuffer * pBitSetA, struct BigBuffer * pBitSetB);
int32_t __stdcall BigBufferFindHighestBit(struct BigBuffer * pBitSet);
int32_t __stdcall BigBufferFindLowestBit(struct BigBuffer * pBitSet);
BOOL __thiscall BigBufferIsLowestBitClearThunk(uint32_t pThis, struct BigBuffer * pBigNum);
void __thiscall ArrayDwordReadAtCursor(uint32_t dwUnused, struct BigBuffer * pBigNum, uint32_t * pOutWord);
void __fastcall TSFixedArrayUiDestructor(struct TSGrowableArray_Ui * pArray);
void __fastcall TSFixedArrayUiDestructor2(struct TSGrowableArray_Ui * pArray);
uint32_t * __fastcall BigBufferGetDataPtr3(struct BigBuffer * pBitSet);
void __thiscall TSBaseArrayUiCopy(struct TSGrowableArray_Ui * pArray, uint32_t nCount, uint32_t * pSrc);
void __thiscall TSGrowableArrayUcReserve(struct TSGrowableArray_Uc * pArray, uint32_t nAdditional, int32_t bAlignToGranularity);
void __thiscall ArrayByteSetCapacity(struct TSGrowableArray_Uc * pArray, int32_t nCapacity);
void __thiscall ArrayByteAltSetCapacity(struct TSGrowableArray_Uc * pArray, int32_t nCapacity);
void __thiscall TSFixedArrayUiReallocData(struct BigBuffer * pArray, uint32_t nCapacity);
void __thiscall TSFixedArrayUcAltReallocData(struct TSGrowableArray_Uc * pArray, uint32_t nCapacity);
void __fastcall TSFixedArrayUiDestructor3(struct TSGrowableArray_Ui * pArray);
void __fastcall TSGrowableArrayUiDestructor(struct TSGrowableArray_Ui * pArray);
TSGrowableArray_Ui * __fastcall TSGrowableArrayUiConstructor(TSGrowableArray_Ui * pArray);
void * __thiscall TSFixedArrayUiAssign(uint32_t * pArray, void * pSrcArray);
TSGrowableArray_Ui * __fastcall TSGrowableArrayUiConstructor2(TSGrowableArray_Ui * pArray);
int32_t __thiscall ArrayByteAppendData(struct TSGrowableArray_Uc * pArray, uint32_t nCount, uint8_t * pSrc);
uint8_t * __fastcall TSGrowableArrayUcNew(struct TSGrowableArray_Uc * pArray);
void __thiscall TSGrowableArrayUcSetCount(struct TSGrowableArray_Uc * pArray, uint32_t nNewCount);
// Thunk onto ArrayByteAppendData.
void __thiscall ArrayByteAppendByte(uint32_t * pArray, uint8_t * pByte);
void __thiscall TSBaseArrayUcCopy(struct TSGrowableArray_Uc * pArray, uint32_t nCount, uint8_t * pSrc);
void __thiscall TSBaseArrayUcAltCopy(struct TSGrowableArray_Uc * pArray, uint32_t nCount, uint8_t * pSrc);
void __thiscall TSGrowableArrayUiReserve(struct TSGrowableArray_Ui * pArray, uint32_t nAdditional, int32_t bAlignToGranularity);
void __thiscall TSGrowableArrayUcAltReserve(struct TSGrowableArray_Uc * pArray, uint32_t nAdditional, int32_t bAlignToGranularity);
void * __thiscall TSGrowableArrayUiAssign(struct TSGrowableArray_Ui * pDest, struct TSGrowableArray_Ui * pSource);
void __thiscall EnsureCapacity(struct BigBuffer * pDwordArray, uint32_t nIndex, int32_t bZeroFill);
void __thiscall TSGrowableArrayUiSetCount(struct BigBuffer * pDwordArray, uint32_t nNewLen);
int32_t __thiscall AppendBytes(struct TSGrowableArray_Uc * pByteArray, uint32_t nByteCount, uint8_t * pSrcBytes);
void __thiscall GrowToIndex(struct BigBuffer * pDwordArray, int32_t nIndex);
uint32_t * __thiscall GetPtrAtOffset(struct BigBuffer * pBigNum, int32_t nIndex);
void __fastcall TrimToOffset(struct BigBuffer * pDwordArray);
void __thiscall GrowToIndexNoZero(struct BigBuffer * pDwordArray, int32_t nIndex);
void __thiscall SetOffset(struct BigBuffer * pBigNum, int32_t nOffset);
void __fastcall TrimLeadingZeros(struct BigBuffer * pDwordArray);
void * __thiscall CopyAssign(struct BigBuffer * pDest, struct BigBuffer * pSource);
void __stdcall SBigAnd(struct BigData * pResult, struct BigData * pBigA, struct BigData * pBigB);
void __stdcall SBigCopy(struct BigData * pDst, struct BigData * pSrc);
void __stdcall SBigDec(struct BigData * pDstBignum, struct BigData * pSrcBignum);
void * __thiscall Destructor(struct BigData * pBigData, uint8_t byDeleteFlags);
void __stdcall SBigFromStr(struct BigData * pDstBignum, char * szText);
void __stdcall SBigFromStream(struct BigData * pDstBignum, uint8_t * pSrc, uint32_t nMaxLen, int * pnBytesRead);
void __stdcall SBigInc(struct BigData * pDstBignum, struct BigData * pSrcBignum);
BOOL __stdcall SBigIsOdd(struct BigData * pBigNum);
BOOL __stdcall SBigIsOne(struct BigData * pBigNum);
BOOL __stdcall SBigIsZero(struct BigData * pBigNum);
void __stdcall SBigNot(struct BigData * pResult, struct BigData * pBigSrc);
void __stdcall SBigOr(struct BigData * pResult, struct BigData * pBigA, struct BigData * pBigB);
void __stdcall SBigSet2Exp(struct BigData * pResult, uint32_t nBitIndex);
void __stdcall SBigSetOne(struct BigData * pResult);
void __stdcall SBigSetZero(struct BigData * pResult);
void __stdcall SBigShr(struct BigData * pnDst, struct BigData * pnSrc, uint32_t nShift);
void __stdcall SBigToBinaryArray(struct BigData * pBigData, void * pDestArray, int32_t bAppend);
void __stdcall SBigToBinaryPtr(struct BigData * pBigData, uint8_t * * ppBufferOut, uint32_t * pnSizeOut);
void __stdcall SBigToStrArray(struct BigData * pBigData, void * pDestArray, int32_t bAppend);
void __stdcall SBigToStrBuffer(struct BigData * pBigData, char * szText, int32_t nDestLen);
void __stdcall SBigToStrPtr(struct BigData * pBigData, uint8_t * * ppStringOut);
void __stdcall SBigToStreamArray(struct BigData * pBigData, void * pDestArray, int32_t bAppend);
void __stdcall SBigToStreamBuffer(struct BigData * pBigData, void * pDest, uint32_t nMaxBytes, size_t * pnSize);
void __stdcall SBigToStreamPtr(struct BigData * pBigData, uint8_t * * ppBufferOut, uint32_t * pnSizeOut);
void __stdcall SBigXor(struct BigData * pResult, struct BigData * pBigA, struct BigData * pBigB);
void __thiscall CopyBigNumToTemp(struct BigStack * pStack, struct BigBuffer * pDest, struct BigBuffer * pSrc);
void __stdcall BigBufferMul(struct BigBuffer * pnResult, struct BigBuffer * pnA, struct BigBuffer * pnB, struct BigStack * pStack);
void __stdcall BigBufferRand(struct BigBuffer * pnResult, struct BigBuffer * pnModulus, struct BigBuffer * pnInput, struct BigStack * pStack);
void __stdcall BigBufferSquare(struct BigBuffer * pnResult, struct BigBuffer * pnInput, struct BigStack * pStack);
void __stdcall SBigGcd(struct BigData * pResult, struct BigData * pBigA, struct BigData * pBigB);
void __stdcall SBigMulMod(struct BigData * pResult, struct BigData * pBigA, struct BigData * pBigB, struct BigData * pModulus);
void __stdcall SBigPow(struct BigData * pResult, struct BigData * pBigBase, uint32_t nExponent);
void __stdcall SBigRand(struct BigData * pResult, struct BigData * pModulus, struct BigData * pInput);
void __stdcall SBigSquare(struct BigData * pResult, struct BigData * pBigSrc);
void __stdcall SBigInvMod(struct BigData * pResult, struct BigData * pInput, struct BigData * pModulus);
void __stdcall SBigFindPrime(struct BigData * pResult, int32_t nBitLength, struct BigData * pLowerBound, struct BigData * pCoprimeWith);
struct BigBuffer * __fastcall TSBaseArrayUcAltConstructor2(struct BigBuffer * pBitSet);
struct BigBuffer * __fastcall TSBaseArrayUcAltConstructor3(struct BigBuffer * pBitSet);
struct BigBuffer * __fastcall TSBaseArrayUcAltConstructor4(struct BigBuffer * pBitSet);
struct BigBuffer * __fastcall TSBaseArrayUcAltConstructor5(struct BigBuffer * pBitSet);
struct BigBuffer * __fastcall TSBaseArrayUcAltConstructor6(struct BigBuffer * pBitSet);
struct BigBuffer * __fastcall TSBaseArrayUcAltConstructor7(struct BigBuffer * pBitSet);
struct BigBuffer * __fastcall TSBaseArrayUcAltConstructor8(struct BigBuffer * pBitSet);
struct BigBuffer * __fastcall TSBaseArrayUcAltConstructor9(struct BigBuffer * pBitSet);
// 41 internal functions (defined in .cpp)

} // namespace Storm::Source::SBig