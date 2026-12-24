#include "Source/Storm/Source/SBig.h"
#include "Source/Storm/D2Srp.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Source/SSystem.h"
#include <new>
static_assert(offsetof(TSGrowableArray_Ui, pData) == offsetof(BigBuffer, pData) && offsetof(TSGrowableArray_Ui, nGrowStep) == offsetof(BigBuffer, nGrowStep), "BigBuffer begins with its digit array on every target");

static char gszTypeNameUInt[4] = { '.', 'I', '\x00', '\x00' };
static char gszTypeNameUChar[4] = { '.', 'E', '\x00', '\x00' };
static char gszTypeNameChar[4] = { '.', 'D', '\x00', '\x00' };

// The containers' constructors and destructors, inline.
inline BigBuffer::BigBuffer() {
    nCapacity = 0;
    nCount = 0;
    pData = 0;
    nGrowStep = 0;
    nStartWord = 0;
}

inline BigBuffer::~BigBuffer() {
    if (pData) {
      Storm::Source::SMem::SMemFree(pData, gszTypeNameUInt, -2, 0);
    }
}

inline TSGrowableArray_Uc::TSGrowableArray_Uc() {
    nCapacity = 0;
    nLen = 0;
    pData = 0;
    nGrowStep = 0;
}

inline TSGrowableArray_Uc::~TSGrowableArray_Uc() {
    if (pData) {
      Storm::Source::SMem::SMemFree(pData, gszTypeNameUChar, -2, 0);
    }
}

inline BigStack::BigStack() {
    nUsed = 0;
}

namespace Storm::Source::SBig {

__attribute__((noinline)) static uint32_t __stdcall AccumulatorAddWithCarry(ULONGLONG ullAddend, uint64_t * pnAccum) {
    *pnAccum += ullAddend;
    const uint64_t ullCarry = *pnAccum < ullAddend ? 1ULL : 0ULL;
    const uint32_t uLow = (uint32_t)*pnAccum;
    *pnAccum >>= 32;
    *pnAccum += ullCarry * 0x100000000ULL;
    return uLow;
}

static void BigBufferDecodeDataBytes(uint32_t nBufferLen, uint32_t * pnReadPos, uint32_t * pnValue, uint8_t * pBuffer) {
    *pnValue = 0;
    *pnReadPos = 0;
    while (*pnReadPos < nBufferLen) {
      uint32_t nByte = pBuffer[(*pnReadPos)++];
      if (nByte == 0xff) {
        break;
      }

      *pnValue = *pnValue * 0xff + nByte;
    }

    *pnValue = *pnValue < nBufferLen - *pnReadPos ? *pnValue : nBufferLen - *pnReadPos;
}

uint32_t * __thiscall TSBaseArrayUiSubscript(TSGrowableArray_Ui * pThis, int32_t nIndex) {
    return pThis->pData + nIndex;
}

uint32_t * __fastcall TSBaseArrayUiTop(BigBuffer * pArray) {
    if (pArray->nCount) {
      return pArray->pData + (pArray->nCount - 1);
    }

    return nullptr;
}

uint8_t * __thiscall TSBaseArrayUcSubscript(TSGrowableArray_Uc * pThis, int32_t nOffset) {
    return pThis->pData + nOffset;
}

uint32_t * __fastcall BigBufferGetDataPtr(BigBuffer * pBitSet) {
    return pBitSet->pData;
}

BigBuffer * __fastcall TSBaseArrayUcConstructor(BigBuffer * pBitSet) {
    pBitSet->nCapacity = 0;
    pBitSet->nCount = 0;
    pBitSet->pData = 0;
    return pBitSet;
}

BigBuffer * __fastcall TSBaseArrayUcAltConstructor(BigBuffer * pBitSet) {
    pBitSet->nCapacity = 0;
    pBitSet->nCount = 0;
    pBitSet->pData = 0;
    return pBitSet;
}

void __fastcall ConstructCopyUc(uint8_t * pDst, uint8_t * pSrc) {
    if (!pDst) {
      return;
    }

    *pDst = *pSrc;
}

void __fastcall ConstructCopyUc2(uint8_t * pDst, uint8_t * pSrc) {
    if (!pDst) {
      return;
    }

    *pDst = *pSrc;
}

// Storm's TSGrowableArray<T>, the growable half of its array templates. The chunk is capped at 256 bytes of
// elements.
template<class T>
struct TSGrowableArray {
    uint32_t nCapacity;
    uint32_t nLen;
    T * pData;
    uint32_t nGrowStep;

    uint32_t CalcChunkSize(uint32_t nValue);
};

template<class T>
uint32_t TSGrowableArray<T>::CalcChunkSize(uint32_t nValue) {
    if (nValue < 0x100 / sizeof(T)) {
      while (nValue & nValue - 1) {
        nValue &= nValue - 1;
      }

      if (nValue < 1) {
        return 1;
      }
    } else {
      nGrowStep = 0x100 / sizeof(T);
      nValue = 0x100 / sizeof(T);
    }

    return nValue;
}

static inline uint32_t D2_RoundUp(uint32_t n, uint32_t g) {
    if (n % g) {
        n = g - n % g + n;
    }
    return n;
}

static inline uint32_t BigBuffer_Count(BigBuffer * pBig) {
    return pBig->nCount - pBig->nStartWord;
}
// BigData's scratch stack.
BigStack * __thiscall GetBigDataStack(BigData * pBigData) {
    return &pBigData->sStack;
}

BigStack * __thiscall GetBigDataStack2(BigData * pBigData) {
    return &pBigData->sStack;
}

// BigData's byte output buffer.
TSGrowableArray_Uc * __thiscall GetBigDataOutBuffer(BigData * pBigData) {
    return &pBigData->sOutBuffer;
}

// The low limb of a 64-bit accumulator, leaving the carry in it.
static inline uint32_t ExtractLowPart(uint64_t * pnAccum) {
    uint32_t nLow = (uint32_t)*pnAccum;
    *pnAccum >>= 32;
    return nLow;
}
// The same for a borrow: the remaining high part is sign-extended.
static inline uint32_t ExtractLowPartSigned(uint64_t * pnAccum) {
    uint32_t nLow = (uint32_t)*pnAccum;
    *pnAccum >>= 32;
    if (*pnAccum >= 0x80000000) {
      *pnAccum |= 0xFFFFFFFF00000000ULL;
    }
    return nLow;
}
static inline BOOL BigBuffer_IsUsed(BigBuffer * pBig, uint32_t nIndex) {
    return nIndex + pBig->nStartWord < pBig->nCount;
}
static inline uint32_t BigBuffer_Get(BigBuffer * pBig, uint32_t nIndex) {
    return BigBuffer_IsUsed(pBig, nIndex) ? pBig->pData[pBig->nStartWord + nIndex] : 0;
}
static inline void BigBuffer_Reserve(BigBuffer * pBig, uint32_t nAdditional) {
    nAdditional += pBig->nCount;
    if (nAdditional > pBig->nCapacity) {
      uint32_t nChunk = pBig->nGrowStep ? pBig->nGrowStep : ((TSGrowableArray<uint32_t>*)pBig)->CalcChunkSize(nAdditional);
      TSFixedArrayUiReallocData(pBig, D2_RoundUp(nAdditional, nChunk));
    }
}
static inline void BigBuffer_GrowToFit(BigBuffer * pBig, uint32_t nIndex) {
    if (nIndex < pBig->nCount) {
      return;
    }
    BigBuffer_Reserve(pBig, nIndex - pBig->nCount + 1);
    SMem::SMemZero(&pBig->pData[pBig->nCount], (nIndex - pBig->nCount + 1) * sizeof(uint32_t));
    pBig->nCount = nIndex + 1;
}
static inline uint32_t * BigBuffer_At(BigBuffer * pBig, uint32_t nIndex) {
    BigBuffer_GrowToFit(pBig, pBig->nStartWord + nIndex);
    return &pBig->pData[pBig->nStartWord + nIndex];
}
// The array's own SetCount: grow (rounded to the chunk) when needed, then set the used length.
static inline void BigBuffer_SetLength(BigBuffer * pBig, uint32_t nLength) {
    if (nLength > pBig->nCount) {
      BigBuffer_Reserve(pBig, nLength - pBig->nCount);
    }
    pBig->nCount = nLength;
}
// SetCount counts limbs from the offset.
static inline void BigBuffer_SetCount(BigBuffer * pBig, uint32_t nCount) {
    BigBuffer_SetLength(pBig, pBig->nStartWord + nCount);
}

uint32_t __stdcall TSGrowableArrayUiRoundToChunk(uint32_t nValue, uint32_t nMultiple) {
    if (nValue % nMultiple) {
      nValue += nMultiple - nValue % nMultiple;
    }

    return nValue;
}

void __thiscall DynArrayResize(TSGrowableArray_Ui * pArray, int32_t nNewCount) {
    pArray->nCapacity = nNewCount;
    if (!(pArray->pData || nNewCount)) {
      return;
    }

    uint32_t* pNewBuffer = (uint32_t*)SMem::SMemReAlloc(pArray->pData, nNewCount * sizeof(*pArray->pData), gszTypeNameUInt, -2, 0);
    pArray->pData = pNewBuffer;
}

uint32_t * __fastcall BigBufferGetDataPtr2(BigBuffer * pBitSet) {
    return pBitSet->pData;
}

uint32_t __thiscall TSGrowableArrayUcCalcChunkSize(BigBuffer * pThis, uint32_t nValue) {
    if (nValue < 0x100) {
      while (nValue & nValue - 1) {
        nValue &= nValue - 1;
      }

      if (nValue < 1) {
        return 1;
      }
    } else {
      pThis->nGrowStep = 0x100;
      nValue = 0x100;
    }

    return nValue;
}

uint32_t __stdcall TSGrowableArrayUcRoundToChunk(uint32_t nValue, uint32_t nMultiple) {
    if (nValue % nMultiple) {
      nValue += nMultiple - nValue % nMultiple;
    }

    return nValue;
}

// TSFixedArray<unsigned char>::ReallocData: sets pBuffer->nCapacity = nNewSize and SMemReAllocs the byte data
// in place (flag 0x10); if that fails, SMemAllocs a new block, copies min(nLen, nNewSize) bytes and frees the
// old one.
void __thiscall TSFixedArrayUcReallocData(TSGrowableArray_Uc * pBuffer, uint32_t nNewSize) {
    uint32_t uCopyIdx;
    uint8_t* pOldBuffer = pBuffer->pData;
    pBuffer->nCapacity = nNewSize;
    uint8_t* pReallocated = (uint8_t*)SMem::SMemReAlloc((uint32_t*)pOldBuffer, nNewSize, gszTypeNameUChar, -2, 0x10);
    pBuffer->pData = pReallocated;
    if (pReallocated) {
      return;
    }

    uint8_t* pAllocated = (uint8_t*)SMem::SMemAlloc(nNewSize, gszTypeNameUChar, -2, 0);
    pBuffer->pData = pAllocated;
    if (!pOldBuffer) {
      return;
    }
    if (nNewSize >= pBuffer->nLen) {
      nNewSize = pBuffer->nLen;
    }

    for (uCopyIdx = 0; uCopyIdx < nNewSize; uCopyIdx++) {
      if (pBuffer->pData + uCopyIdx) {
        pBuffer->pData[uCopyIdx] = pOldBuffer[uCopyIdx];
      }
    }

    SMem::SMemFree(pOldBuffer, gszTypeNameUChar, -2, 0);
}

uint32_t __thiscall TSGrowableArrayUcAltCalcChunkSize(BigBuffer * pThis, uint32_t nValue) {
    if (nValue < 0x100) {
      while (nValue & nValue - 1) {
        nValue &= nValue - 1;
      }

      if (nValue < 1) {
        return 1;
      }
    } else {
      pThis->nGrowStep = 0x100;
      nValue = 0x100;
    }

    return nValue;
}

uint32_t __stdcall TSGrowableArrayUcAltRoundToChunk(uint32_t nValue, uint32_t nMultiple) {
    if (nValue % nMultiple) {
      nValue += nMultiple - nValue % nMultiple;
    }

    return nValue;
}

void __fastcall ConstructCopyUi(uint32_t * pDst, uint32_t * pSrc) {
    if (!pDst) {
      return;
    }

    *pDst = *pSrc;
}

void __fastcall SwapUc(uint8_t * pA, uint8_t * pB) {
    uint8_t byTemp = *pA;
    *pA = *pB;
    *pB = byTemp;
}

int32_t __stdcall BigBufferCompare(BigBuffer * pBitSetA, BigBuffer * pBitSetB) {
    int32_t nResult = 0;
    for (uint32_t i = 0; BigBuffer_IsUsed(pBitSetA, i) || BigBuffer_IsUsed(pBitSetB, i); i++) {
      if (BigBuffer_Get(pBitSetA, i) != BigBuffer_Get(pBitSetB, i)) {
        nResult = BigBuffer_Get(pBitSetA, i) > BigBuffer_Get(pBitSetB, i) ? 1 : -1;
      }
    }
    return nResult;
}

int32_t __stdcall BigBufferFindHighestBit(BigBuffer * pBitSet) {
    uint32_t nCount = pBitSet->nCount;
    uint32_t nStart = pBitSet->nStartWord;
    uint32_t nWords = nCount - nStart;
    for (uint32_t nWordIndex = nWords; nWordIndex != 0;) {
      nWordIndex--;
      if (nStart + nWordIndex < nCount && pBitSet->pData[nStart + nWordIndex]) {
        uint32_t uMask = 0x80000000;
        for (uint32_t nBit = 0x20; nBit != 0;) {
          nBit--;
          if (BigBufferGetWord(pBitSet, nWordIndex) & uMask) {
            return nWordIndex * 0x20 + nBit;
          }

          uMask >>= 1;
        }
      }
    }

    return 0;
}

static BOOL __fastcall BigBufferIsLowestBitClear(BigBuffer * pBitSet) {
    return !BigBuffer_Count(pBitSet) || !(BigBuffer_Get(pBitSet, 0) & 1);
}

int32_t __stdcall BigBufferFindLowestBit(BigBuffer * pBitSet) {
    uint32_t nStart = pBitSet->nStartWord;
    uint32_t nWord = 0;
    uint32_t nWords = BigBuffer_Count(pBitSet);
    uint32_t nCount = pBitSet->nCount;
    if (nWords) {
      uint32_t nPos = nStart;
      do {
        if (nPos < nCount && pBitSet->pData[nStart + nWord]) {
          uint32_t uMask = 1;
          for (uint32_t nBit = 0; nBit < 32; nBit++, uMask <<= 1) {
            if (BigBufferGetWord(pBitSet, nWord) & uMask) {
              return nWord * 32 + nBit;
            }
          }
        }

        nWord++;
        nPos++;
      } while (nWord < nWords);
    }

    return 0;
}

static void BigBufferGetFirstWord(uint32_t * pOutWord, BigBuffer * pBitSet) {
    *pOutWord = 0;
    *pOutWord = pBitSet->nStartWord < pBitSet->nCount ? pBitSet->pData[pBitSet->nStartWord] : 0;
}

int32_t __stdcall CompareBigBuffersForSha1(BigData * pBigA, BigData * pBigB) {
    int32_t nCmp = BigBufferCompare(&pBigA->sPrimary, &pBigB->sPrimary);
    return nCmp;
}

BOOL __thiscall BigBufferIsLowestBitClearThunk(uint32_t pThis, BigBuffer * pBigNum) {
    BOOL bResult = BigBufferIsLowestBitClear(pBigNum);
    return bResult;
}

void __thiscall ArrayDwordReadAtCursor(uint32_t dwUnused, BigBuffer * pBigNum, uint32_t * pOutWord) {
    BigBufferGetFirstWord(pOutWord, pBigNum);
}

void __fastcall TSFixedArrayUiDestructor(TSGrowableArray_Ui * pArray) {
    if (!pArray->pData) {
      return;
    }

    SMem::SMemFree(pArray->pData, gszTypeNameUInt, -2, 0);
}

void __fastcall TSFixedArrayUiDestructor2(TSGrowableArray_Ui * pArray) {
    if (!pArray->pData) {
      return;
    }

    SMem::SMemFree(pArray->pData, gszTypeNameUChar, -2, 0);
}

uint32_t * __fastcall BigBufferGetDataPtr3(BigBuffer * pBitSet) {
    return pBitSet->pData;
}

void __thiscall TSBaseArrayUiCopy(TSGrowableArray_Ui * pArray, uint32_t nCount, uint32_t * pSrc) {
    pArray->nCapacity = nCount;
    if (pArray->pData || nCount) {
      uint32_t* pNewBuffer;
      pNewBuffer = (uint32_t*)SMem::SMemReAlloc(pArray->pData, nCount * sizeof(*pArray->pData), gszTypeNameUInt, -2, 0);
      pArray->pData = pNewBuffer;
    }

    uint32_t nIndex = 0;
    if (nCount > 0) {
      do {
        if (pArray->pData + nIndex) {
          pArray->pData[nIndex] = *pSrc;
        }

        nIndex++;
        pSrc++;
      } while (nIndex < nCount);
    }

    pArray->nLen = nCount;
}

// BigBuffer assignment, as the bignum routines inline it: the limbs (skipped for self-assignment),
// then the chunk size and the offset.
static inline void BigBuffer_Assign(BigBuffer * pDest, BigBuffer * pSrc) {
    if (pDest != pSrc) {
      TSBaseArrayUiCopy((TSGrowableArray_Ui*)pDest, pSrc->nCount, pSrc->pData);
    }
    pDest->nGrowStep = pSrc->nGrowStep;
    pDest->nStartWord = pSrc->nStartWord;
}

// The same assignment with the source limbs read into a {data, count} view first, which frees the
// source pointer's register for the count.
static inline void BigBuffer_AssignView(BigBuffer * pDest, BigBuffer * pSrc) {
    if (pDest != pSrc) {
      uint32_t* const pData = *(uint32_t* const volatile*)&pSrc->pData;
      const uint32_t nCount = *(const volatile uint32_t*)&pSrc->nCount;
      TSBaseArrayUiCopy((TSGrowableArray_Ui*)pDest, nCount, pData);
    }
    pDest->nGrowStep = pSrc->nGrowStep;
    pDest->nStartWord = pSrc->nStartWord;
}

void __thiscall TSGrowableArrayUcReserve(TSGrowableArray_Uc * pArray, uint32_t nAdditional, int32_t bAlignToGranularity) {
    nAdditional = nAdditional + pArray->nLen;
    if (nAdditional <= pArray->nCapacity) {
      return;
    }
    if (bAlignToGranularity) {
      uint32_t nGranularity;
      nGranularity = pArray->nGrowStep;
      if (!nGranularity) {
        nGranularity = TSGrowableArrayUcCalcChunkSize((BigBuffer*)pArray, nAdditional);
      }

      nAdditional = D2_RoundUp(nAdditional, nGranularity);
    }

    TSFixedArrayUcReallocData(pArray, nAdditional);
}

void __thiscall ArrayByteSetCapacity(TSGrowableArray_Uc * pArray, int32_t nCapacity) {
    pArray->nCapacity = nCapacity;
    if (!((uint32_t*)pArray->pData || nCapacity)) {
      return;
    }

    uint32_t* pNewBuffer = (uint32_t*)SMem::SMemReAlloc((uint32_t*)pArray->pData, nCapacity, gszTypeNameUChar, -2, 0);
    pArray->pData = (uint8_t*)pNewBuffer;
}

void __thiscall ArrayByteAltSetCapacity(TSGrowableArray_Uc * pArray, int32_t nCapacity) {
    pArray->nCapacity = nCapacity;
    if (!((uint32_t*)pArray->pData || nCapacity)) {
      return;
    }

    uint32_t* pRealloced = (uint32_t*)SMem::SMemReAlloc((uint32_t*)pArray->pData, nCapacity, gszTypeNameChar, -2, 0);
    pArray->pData = (uint8_t*)pRealloced;
}

void __thiscall TSFixedArrayUiReallocData(BigBuffer * pArray, uint32_t nCapacity) {
    uint32_t* pOldBuffer = pArray->pData;
    pArray->nCapacity = nCapacity;
    uint32_t* pNewBuffer = (uint32_t*)SMem::SMemReAlloc(pOldBuffer, nCapacity * sizeof(*pOldBuffer), gszTypeNameUInt, -2, 0x10);
    pArray->pData = pNewBuffer;
    if (pNewBuffer) {
      return;
    }

    uint32_t* pFallbackBuffer = (uint32_t*)SMem::SMemAlloc(nCapacity * sizeof(uint32_t), gszTypeNameUInt, -2, 0);
    pArray->pData = pFallbackBuffer;
    if (!pOldBuffer) {
      return;
    }
    if (nCapacity >= pArray->nCount) {
      nCapacity = pArray->nCount;
    }

    for (uint32_t i = 0; i < nCapacity; i++) {
      uint32_t* pSlot = &pArray->pData[i];
      if (pSlot) {
        *pSlot = pOldBuffer[i];
      }
    }

    SMem::SMemFree(pOldBuffer, gszTypeNameUInt, -2, 0);
}

void __thiscall TSFixedArrayUcAltReallocData(TSGrowableArray_Uc * pArray, uint32_t nCapacity) {
    uint32_t nIndex;
    uint8_t* pOldBuffer = pArray->pData;
    pArray->nCapacity = nCapacity;
    uint32_t* pNewBuffer = (uint32_t*)SMem::SMemReAlloc((uint32_t*)pOldBuffer, nCapacity, gszTypeNameChar, -2, 0x10);
    pArray->pData = (uint8_t*)pNewBuffer;
    if (pNewBuffer) {
      return;
    }

    uint8_t* pFallbackBuffer = (uint8_t*)SMem::SMemAlloc(nCapacity, gszTypeNameChar, -2, 0);
    pArray->pData = pFallbackBuffer;
    if (!pOldBuffer) {
      return;
    }
    if (nCapacity >= pArray->nLen) {
      nCapacity = pArray->nLen;
    }

    for (nIndex = 0; nIndex < nCapacity; nIndex++) {
      if (pArray->pData + nIndex) {
        pArray->pData[nIndex] = pOldBuffer[nIndex];
      }
    }

    SMem::SMemFree(pOldBuffer, gszTypeNameChar, -2, 0);
}

void __fastcall TSFixedArrayUiDestructor3(TSGrowableArray_Ui * pArray) {
    if (!pArray->pData) {
      return;
    }

    SMem::SMemFree(pArray->pData, gszTypeNameUInt, -2, 0);
}

void __fastcall TSGrowableArrayUiDestructor(TSGrowableArray_Ui * pArray) {
    if (!pArray->pData) {
      return;
    }

    SMem::SMemFree(pArray->pData, gszTypeNameUChar, -2, 0);
}

TSGrowableArray_Ui * __fastcall TSGrowableArrayUiConstructor(TSGrowableArray_Ui * pArray) {
    pArray->nCapacity = 0;
    pArray->nLen = 0;
    pArray->pData = nullptr;
    pArray->nGrowStep = 0;
    return pArray;
}

void * __thiscall TSFixedArrayUiAssign(uint32_t * pArray, void * pSrcArray) {
    if (pArray != (unsigned int*)pSrcArray) {
      TSBaseArrayUiCopy((TSGrowableArray_Ui*)pArray, ((TSGrowableArray_Ui*)pSrcArray)->nLen, ((TSGrowableArray_Ui*)pSrcArray)->pData);
    }

    return pArray;
}

TSGrowableArray_Ui * __fastcall TSGrowableArrayUiConstructor2(TSGrowableArray_Ui * pArray) {
    pArray->nCapacity = 0;
    pArray->nLen = 0;
    pArray->pData = nullptr;
    pArray->nGrowStep = 0;
    return pArray;
}

int32_t __thiscall ArrayByteAppendData(TSGrowableArray_Uc * pArray, uint32_t nCount, uint8_t * pSrc) {
    uint32_t nNewCount = pArray->nLen + nCount;
    if (nNewCount > pArray->nCapacity) {
      uint32_t nGranularity = pArray->nGrowStep;
      if (!nGranularity) {
        nGranularity = TSGrowableArrayUcCalcChunkSize((BigBuffer*)pArray, nNewCount);
      }

      uint32_t nNewCapacity = nNewCount;
      if (nNewCount % nGranularity) {
        nNewCapacity = nGranularity - nNewCount % nGranularity + nNewCount;
      }

      TSFixedArrayUcReallocData(pArray, nNewCapacity);
    }

    for (uint32_t i = 0; i < nCount; i++) {
      uint8_t* pSlot = &pArray->pData[pArray->nLen + i];
      if (pSlot) {
        *pSlot = *pSrc;
      }

      pSrc++;
    }

    pArray->nLen += nCount;
    return pArray->nLen - nCount;
}

uint8_t * __fastcall TSGrowableArrayUcNew(TSGrowableArray_Uc * pArray) {
    uint32_t nNewCount = pArray->nLen + 1;
    if (nNewCount > pArray->nCapacity) {
      uint32_t nGranularity = pArray->nGrowStep;
      if (!nGranularity) {
        nGranularity = TSGrowableArrayUcCalcChunkSize((BigBuffer*)pArray, nNewCount);
      }

      uint32_t nNewCapacity = nNewCount;
      if (nNewCount % nGranularity) {
        nNewCapacity = nGranularity - nNewCount % nGranularity + nNewCount;
      }

      TSFixedArrayUcReallocData(pArray, nNewCapacity);
    }

    return pArray->pData + pArray->nLen++;
}

void __thiscall TSGrowableArrayUcSetCount(TSGrowableArray_Uc * pArray, uint32_t nNewCount) {
    uint32_t nNewSize;
    if (nNewCount > pArray->nLen && nNewCount > pArray->nCapacity) {
      uint32_t nGranularity;
      nGranularity = pArray->nGrowStep;
      if (!nGranularity) {
        nGranularity = TSGrowableArrayUcCalcChunkSize((BigBuffer*)pArray, nNewCount);
      }

      nNewSize = nNewCount;
      if (nNewCount % nGranularity) {
        nNewSize = nGranularity - nNewCount % nGranularity + nNewCount;
      }

      TSFixedArrayUcReallocData(pArray, nNewSize);
    }

    pArray->nLen = nNewCount;
}

// Thunk onto ArrayByteAppendData.
void __thiscall ArrayByteAppendByte(uint32_t * pArray, uint8_t * pByte) {
    ArrayByteAppendData((TSGrowableArray_Uc*)pArray, 1, pByte);
}

void __thiscall TSBaseArrayUcCopy(TSGrowableArray_Uc * pArray, uint32_t nCount, uint8_t * pSrc) {
    pArray->nCapacity = nCount;
    if (pArray->pData || nCount) {
      uint32_t* pNewBuffer;
      pNewBuffer = (uint32_t*)SMem::SMemReAlloc((uint32_t*)pArray->pData, nCount, gszTypeNameUChar, -2, 0);
      pArray->pData = (uint8_t*)pNewBuffer;
    }

    for (uint32_t nIndex = 0; nIndex < nCount; ++nIndex, ++pSrc) {
      if (uint8_t* pDst = pArray->pData + nIndex) {
        *pDst = *pSrc;
      }
    }

    pArray->nLen = nCount;
}

void __thiscall TSBaseArrayUcAltCopy(TSGrowableArray_Uc * pArray, uint32_t nCount, uint8_t * pSrc) {
    pArray->nCapacity = nCount;
    if (pArray->pData || nCount) {
      uint32_t* pNewBuffer;
      pNewBuffer = (uint32_t*)SMem::SMemReAlloc((uint32_t*)pArray->pData, nCount, gszTypeNameChar, -2, 0);
      pArray->pData = (uint8_t*)pNewBuffer;
    }

    for (uint32_t nIndex = 0; nIndex < nCount; ++nIndex, ++pSrc) {
      if (uint8_t* pDst = pArray->pData + nIndex) {
        *pDst = *pSrc;
      }
    }

    pArray->nLen = nCount;
}

void __thiscall TSGrowableArrayUiReserve(TSGrowableArray_Ui * pArray, uint32_t nAdditional, int32_t bAlignToGranularity) {
    nAdditional = nAdditional + pArray->nLen;
    if (nAdditional <= pArray->nCapacity) {
      return;
    }
    if (bAlignToGranularity) {
      uint32_t nGranularity;
      nGranularity = pArray->nGrowStep;
      if (!nGranularity) {
        nGranularity = ((TSGrowableArray<uint32_t>*)pArray)->CalcChunkSize(nAdditional);
      }

      nAdditional = D2_RoundUp(nAdditional, nGranularity);
    }

    TSFixedArrayUiReallocData((BigBuffer*)pArray, nAdditional);
}

void __thiscall TSGrowableArrayUcAltReserve(TSGrowableArray_Uc * pArray, uint32_t nAdditional, int32_t bAlignToGranularity) {
    nAdditional = nAdditional + pArray->nLen;
    if (nAdditional <= pArray->nCapacity) {
      return;
    }
    if (bAlignToGranularity) {
      uint32_t nGranularity;
      nGranularity = pArray->nGrowStep;
      if (!nGranularity) {
        nGranularity = TSGrowableArrayUcAltCalcChunkSize((BigBuffer*)pArray, nAdditional);
      }

      nAdditional = D2_RoundUp(nAdditional, nGranularity);
    }

    TSFixedArrayUcAltReallocData(pArray, nAdditional);
}

void * __thiscall TSGrowableArrayUiAssign(TSGrowableArray_Ui * pDest, TSGrowableArray_Ui * pSource) {
    if (pDest != pSource) {
      TSBaseArrayUiCopy(pDest, pSource->nLen, pSource->pData);
    }

    pDest->nGrowStep = pSource->nGrowStep;
    return pDest;
}

// The digit array and BigBuffer as ToBinaryAppend reads them, and the byte array it appends to,
// with the containers' members inline.
D2_PACKED_BEGIN struct __attribute__((packed)) SBigBinDigits {
    uint32_t nCapacity;
    uint32_t nCount;
    uint32_t * pData;
    uint32_t nGrowStep;

    uint32_t Count() const {
        return nCount;
    }
}; D2_PACKED_END

struct SBigBinNum {
    SBigBinDigits tDigits;
    uint32_t nStart;

    uint32_t Count() const {
        return tDigits.Count() - nStart;
    }
    uint32_t operator[](uint32_t nIndex) const {
        nIndex += nStart;
        return nIndex < tDigits.Count() ? tDigits.pData[nIndex] : 0;
    }
};
// the digit array is packed so that a 64-bit target adds no tail padding before the start offset
static_assert(sizeof(SBigBinNum) == sizeof(BigBuffer) && offsetof(SBigBinNum, nStart) == offsetof(BigBuffer, nStartWord), "SBigBinNum is a view of BigBuffer");

struct SBigBinBytes {
    uint32_t nCapacity;
    uint32_t nLen;
    uint8_t * pData;
    uint32_t nGrowStep;

    uint32_t RoundUp(uint32_t nValue, uint32_t nChunk) {
        uint32_t nRemainder = nValue % nChunk;
        if (nRemainder) {
          nValue += nChunk - nRemainder;
        }
        return nValue;
    }
    void Reserve(uint32_t nCount, BOOL bRound) {
        nCount += nLen;
        if (nCount > nCapacity) {
          if (bRound) {
            uint32_t nChunk = nGrowStep;
            if (!nChunk) {
              nChunk = TSGrowableArrayUcCalcChunkSize((BigBuffer*)this, nCount);
            }
            nCount = RoundUp(nCount, nChunk);
          }
          TSFixedArrayUcReallocData((TSGrowableArray_Uc*)this, nCount);
        }
    }
    uint8_t * New() {
        Reserve(1, TRUE);
        return &pData[nLen++];
    }
};

struct SBigLenBytes {
    uint32_t nCapacity;
    uint32_t nLen;
    uint8_t * pData;
    uint32_t nGrowStep;

    uint32_t CalcChunkSize(uint32_t nCount) {
        if (nCount < 0x100) {
          while (nCount & (nCount - 1)) {
            nCount &= nCount - 1;
          }
          return nCount < 1 ? 1 : nCount;
        }
        nGrowStep = 0x100;
        return 0x100;
    }
    uint32_t RoundUp(uint32_t nValue, uint32_t nChunk) {
        uint32_t nRemainder = nValue % nChunk;
        if (nRemainder) {
          nValue += nChunk - nRemainder;
        }
        return nValue;
    }
    void Reserve(uint32_t nCount, BOOL bRound) {
        nCount += nLen;
        if (nCount > nCapacity) {
          if (bRound) {
            uint32_t nChunk = nGrowStep;
            if (!nChunk) {
              nChunk = CalcChunkSize(nCount);
            }
            nCount = RoundUp(nCount, nChunk);
          }
          TSFixedArrayUcReallocData((TSGrowableArray_Uc*)this, nCount);
        }
    }
    uint8_t * New() {
        Reserve(1, TRUE);
        return &pData[nLen++];
    }
};

static void BigBufferEncodeDataBytes(uint32_t nValue, TSGrowableArray_Uc * pByteBuffer) {
    SBigLenBytes * pOut = (SBigLenBytes*)pByteBuffer;
    while (nValue) {
      *pOut->New() = (uint8_t)(nValue % 0xff);
      nValue /= 0xff;
    }
    *pOut->New() = 0xff;
}

static void __stdcall BigBufferToBinaryAppend(TSGrowableArray_Uc * pByteBuffer, BigBuffer * pBignum) {
    SBigBinBytes * pOut = (SBigBinBytes*)pByteBuffer;
    const SBigBinNum * pIn = (const SBigBinNum*)pBignum;
    for (uint32_t nByteIndex = 0; nByteIndex < 4 * pIn->Count(); ++nByteIndex) {
      uint32_t nDigit = nByteIndex / 4;
      uint32_t nShift = nByteIndex % 4;
      uint32_t nValue = (*pIn)[nDigit] >> (8 * nShift);
      if (nValue || nDigit + 1 < pIn->Count()) {
        *pOut->New() = (uint8_t)nValue;
      }
    }
}

void __thiscall EnsureCapacity(BigBuffer * pDwordArray, uint32_t nIndex, int32_t bZeroFill) {
    uint32_t nNewCapacity;
    if (nIndex < pDwordArray->nCount) {
      return;
    }

    uint32_t nValue = nIndex + 1;
    if (nValue > pDwordArray->nCapacity) {
      uint32_t nGranularity;
      nGranularity = pDwordArray->nGrowStep;
      if (!nGranularity) {
        nGranularity = ((TSGrowableArray<uint32_t>*)pDwordArray)->CalcChunkSize(nValue);
      }

      nNewCapacity = nValue;
      if (nValue % nGranularity) {
        nNewCapacity = nGranularity - nValue % nGranularity + nValue;
      }

      TSFixedArrayUiReallocData(pDwordArray, nNewCapacity);
    }
    if (bZeroFill) {
      SMem::SMemZero(pDwordArray->pData + pDwordArray->nCount, (nIndex + 1 - pDwordArray->nCount) * sizeof(*pDwordArray->pData));
    }

    pDwordArray->nCount = nValue;
}

void __thiscall TSGrowableArrayUiSetCount(BigBuffer * pDwordArray, uint32_t nNewLen) {
    uint32_t nNewCapacity;
    if (nNewLen > pDwordArray->nCount && nNewLen > pDwordArray->nCapacity) {
      uint32_t nGranularity;
      nGranularity = pDwordArray->nGrowStep;
      if (!nGranularity) {
        nGranularity = ((TSGrowableArray<uint32_t>*)pDwordArray)->CalcChunkSize(nNewLen);
      }

      nNewCapacity = nNewLen;
      if (nNewLen % nGranularity) {
        nNewCapacity = nGranularity - nNewLen % nGranularity + nNewLen;
      }

      TSFixedArrayUiReallocData(pDwordArray, nNewCapacity);
    }

    pDwordArray->nCount = nNewLen;
}

int32_t __thiscall AppendBytes(TSGrowableArray_Uc * pByteArray, uint32_t nByteCount, uint8_t * pSrcBytes) {
    uint32_t nNewLen = pByteArray->nLen + nByteCount;
    if (nNewLen > pByteArray->nCapacity) {
      uint32_t nGranularity = pByteArray->nGrowStep;
      if (!nGranularity) {
        nGranularity = TSGrowableArrayUcAltCalcChunkSize((BigBuffer*)pByteArray, nNewLen);
      }

      uint32_t nNewCapacity = nNewLen;
      if (nNewLen % nGranularity) {
        nNewCapacity = nGranularity - nNewLen % nGranularity + nNewLen;
      }

      TSFixedArrayUcAltReallocData(pByteArray, nNewCapacity);
    }

    for (uint32_t i = 0; i < nByteCount; i++) {
      uint8_t* pSlot = &pByteArray->pData[pByteArray->nLen + i];
      if (pSlot) {
        *pSlot = *pSrcBytes;
      }

      pSrcBytes++;
    }

    pByteArray->nLen += nByteCount;
    return pByteArray->nLen - nByteCount;
}

void __thiscall GrowToIndex(BigBuffer * pDwordArray, int32_t nIndex) {
    uint32_t nNewCapacity;
    uint32_t nTargetIndex = pDwordArray->nStartWord + nIndex;
    if (nTargetIndex < pDwordArray->nCount) {
      return;
    }

    uint32_t nNewLen = nTargetIndex + 1;
    if (nNewLen > pDwordArray->nCapacity) {
      uint32_t nGranularity;
      nGranularity = pDwordArray->nGrowStep;
      if (!nGranularity) {
        nGranularity = ((TSGrowableArray<uint32_t>*)pDwordArray)->CalcChunkSize(nNewLen);
      }

      nNewCapacity = nNewLen;
      if (nNewLen % nGranularity) {
        nNewCapacity = nGranularity - nNewLen % nGranularity + nNewLen;
      }

      TSFixedArrayUiReallocData(pDwordArray, nNewCapacity);
    }

    SMem::SMemZero(pDwordArray->pData + pDwordArray->nCount, (nTargetIndex + 1 - pDwordArray->nCount) * sizeof(*pDwordArray->pData));
    pDwordArray->nCount = nNewLen;
}

uint32_t * __thiscall GetPtrAtOffset(BigBuffer * pBigNum, int32_t nIndex) {
    GrowToIndex(pBigNum, nIndex);
    return pBigNum->pData + pBigNum->nStartWord + nIndex;
}

void __fastcall TrimToOffset(BigBuffer * pDwordArray) {
    uint32_t nNewCapacity;
    uint32_t nNewLen = pDwordArray->nStartWord;
    if (nNewLen > pDwordArray->nCount && nNewLen > pDwordArray->nCapacity) {
      uint32_t nGranularity;
      nGranularity = pDwordArray->nGrowStep;
      if (!nGranularity) {
        nGranularity = ((TSGrowableArray<uint32_t>*)pDwordArray)->CalcChunkSize(nNewLen);
      }

      nNewCapacity = nNewLen;
      if (nNewLen % nGranularity) {
        nNewCapacity = nGranularity - nNewLen % nGranularity + nNewLen;
      }

      TSFixedArrayUiReallocData(pDwordArray, nNewCapacity);
    }

    pDwordArray->nCount = nNewLen;
}

void __thiscall GrowToIndexNoZero(BigBuffer * pDwordArray, int32_t nIndex) {
    BigBuffer_SetCount(pDwordArray, nIndex);
}

void __thiscall SetOffset(BigBuffer * pBigNum, int32_t nOffset) {
    pBigNum->nStartWord = nOffset;
    if (!nOffset) {
      return;
    }

    GrowToIndex(pBigNum, -1);
}

void __fastcall TrimLeadingZeros(BigBuffer * pDwordArray) {
    while (pDwordArray->nCount - pDwordArray->nStartWord != 0) {
      if (*TSBaseArrayUiTop(pDwordArray)) {
        return;
      }

      uint32_t nNewLen = pDwordArray->nCount - 1;
      if (nNewLen > pDwordArray->nCount && nNewLen > pDwordArray->nCapacity) {
        uint32_t nGranularity = pDwordArray->nGrowStep;
        if (!nGranularity) {
          nGranularity = ((TSGrowableArray<uint32_t>*)pDwordArray)->CalcChunkSize(nNewLen);
        }

        uint32_t nNewCapacity = nNewLen;
        if (nNewLen % nGranularity) {
          nNewCapacity = nGranularity - nNewLen % nGranularity + nNewLen;
        }

        TSFixedArrayUiReallocData(pDwordArray, nNewCapacity);
      }

      pDwordArray->nCount = nNewLen;
    }
}

void * __thiscall CopyAssign(BigBuffer * pDest, BigBuffer * pSource) {
    if (pDest != pSource) {
      TSBaseArrayUiCopy((TSGrowableArray_Ui*)pDest, pSource->nCount, pSource->pData);
    }

    pDest->nGrowStep = pSource->nGrowStep;
    pDest->nStartWord = pSource->nStartWord;
    return pDest;
}

static void __stdcall BigBufferAddUi(BigBuffer * pDest, BigBuffer * pSource, uint32_t nValue) {
    uint64_t nCarry = nValue;
    uint32_t i = 0;
    for (; nCarry || BigBuffer_IsUsed(pSource, i); i++) {
      nCarry += BigBuffer_Get(pSource, i);
      *BigBuffer_At(pDest, i) = ExtractLowPart(&nCarry);
    }
    BigBuffer_SetCount(pDest, i);
}

static void __stdcall BigBufferAdd(BigBuffer * pSourceA, BigBuffer * pSourceB, BigBuffer * pDest) {
    uint64_t nCarry = 0;
    uint32_t i = 0;
    for (; nCarry || BigBuffer_IsUsed(pSourceA, i) || BigBuffer_IsUsed(pSourceB, i); i++) {
      nCarry += (uint64_t)BigBuffer_Get(pSourceA, i) + BigBuffer_Get(pSourceB, i);
      *BigBuffer_At(pDest, i) = ExtractLowPart(&nCarry);
    }

    uint32_t nNewCount = pDest->nStartWord + i;
    if (nNewCount > pDest->nCount && nNewCount > pDest->nCapacity) {
      uint32_t nGranularity = pDest->nGrowStep;
      if (!nGranularity) {
        nGranularity = ((TSGrowableArray<uint32_t>*)pDest)->CalcChunkSize(nNewCount);
      }

      uint32_t nNewCapacity = nNewCount;
      if (nNewCount % nGranularity) {
        nNewCapacity = nGranularity - nNewCount % nGranularity + nNewCount;
      }

      TSFixedArrayUiReallocData(pDest, nNewCapacity);
    }

    pDest->nCount = nNewCount;
}

static void __stdcall BigBufferAnd(BigBuffer * pSourceA, BigBuffer * pSourceB, BigBuffer * pDest) {
    uint32_t i;
    for (i = 0; pSourceA->nStartWord + i < pSourceA->nCount || pSourceB->nStartWord + i < pSourceB->nCount; i++) {
      uint32_t nWordIndex = pSourceA->nStartWord + i;
      uint32_t nWordA = nWordIndex < pSourceA->nCount ? pSourceA->pData[nWordIndex] : 0;
      nWordIndex = pSourceB->nStartWord + i;
      uint32_t nWordB = nWordIndex < pSourceB->nCount ? pSourceB->pData[nWordIndex] : 0;
      nWordIndex = pDest->nStartWord + i;
      if (nWordIndex >= pDest->nCount) {
        uint32_t nNewLen = nWordIndex + 1;
        if (nNewLen > pDest->nCapacity) {
          uint32_t nGranularity = pDest->nGrowStep;
          if (!nGranularity) {
            nGranularity = ((TSGrowableArray<uint32_t>*)pDest)->CalcChunkSize(nNewLen);
          }

          uint32_t nNewCapacity = nNewLen;
          if (nNewLen % nGranularity) {
            nNewCapacity = nGranularity - nNewLen % nGranularity + nNewLen;
          }

          TSFixedArrayUiReallocData(pDest, nNewCapacity);
        }

        SMem::SMemZero(pDest->pData + pDest->nCount, (nWordIndex + 1 - pDest->nCount) * sizeof(*pDest->pData));
        pDest->nCount = nNewLen;
      }

      pDest->pData[pDest->nStartWord + i] = nWordB & nWordA;
    }

    uint32_t nNewCount = pDest->nStartWord + i;
    if (nNewCount > pDest->nCount && nNewCount > pDest->nCapacity) {
      uint32_t nGranularity = pDest->nGrowStep;
      if (!nGranularity) {
        nGranularity = ((TSGrowableArray<uint32_t>*)pDest)->CalcChunkSize(nNewCount);
      }

      uint32_t nNewCapacity = nNewCount;
      if (nNewCount % nGranularity) {
        nNewCapacity = nGranularity - nNewCount % nGranularity + nNewCount;
      }

      TSFixedArrayUiReallocData(pDest, nNewCapacity);
    }

    pDest->nCount = nNewCount;
}

// Compare big integer array against scalar value
static int32_t __stdcall BigBufferCompareUi(uint32_t nValue, BigBuffer * pBigIntArray) {
    TrimLeadingZeros(pBigIntArray);
    uint32_t nStartWord = pBigIntArray->nStartWord;
    if (pBigIntArray->nCount - nStartWord > 1) {
      return 1;
    }
    if (nStartWord < pBigIntArray->nCount && pBigIntArray->pData[nStartWord]) {
      return nValue < pBigIntArray->pData[nStartWord] ? 0x1 : -0x1;
    }

    return 0;
}

static void __stdcall BigBufferDivUx(uint32_t * pRemainderOut, BigBuffer * pDividend, uint64_t nDivisor, BigBuffer * pQuotient) {
    BigBuffer_SetLength(pQuotient, (int)pQuotient->nStartWord - (int)pDividend->nStartWord + pDividend->nCount);
    uint64_t nRem = 0;
    uint32_t nWordIndex = BigBuffer_Count(pDividend);
    while (nWordIndex) {
      nWordIndex--;
      nRem = nRem * 0x100000000ULL + BigBuffer_Get(pDividend, nWordIndex);
      *BigBuffer_At(pQuotient, nWordIndex) = (uint32_t)(nRem / nDivisor);
      nRem %= nDivisor;
    }

    TrimLeadingZeros(pQuotient);
    *pRemainderOut = (uint32_t)nRem;
}

static BOOL BigBufferIsOdd(BigBuffer * pBignum) {
    TrimLeadingZeros(pBignum);
    uint32_t nLowWord = pBignum->nStartWord;
    if (pBignum->nCount - nLowWord >= 1) {
      if (nLowWord < pBignum->nCount) {
        nLowWord = pBignum->pData[nLowWord];
      } else {
        nLowWord = 0;
      }
      if (nLowWord & 1) {
        return 1;
      }
    }

    return 0;
}

static BOOL BigBufferIsOne(BigBuffer * pBignum) {
    TrimLeadingZeros(pBignum);
    uint32_t nStartWord = pBignum->nStartWord;
    if (pBignum->nCount - nStartWord == 1 && nStartWord < pBignum->nCount && pBignum->pData[nStartWord] == 1) {
      return 1;
    }

    return 0;
}

static uint32_t BigBufferIsZero(BigBuffer * pBignum) {
    TrimLeadingZeros(pBignum);
    return pBignum->nCount - pBignum->nStartWord == 0;
}

static void __stdcall BigBufferMulUx(BigBuffer * pDest, BigBuffer * pSource, uint64_t nMultiplier) {
    uint64_t nCarry = 0;
    uint32_t i = 0;
    for (; nCarry || BigBuffer_IsUsed(pSource, i); i++) {
      nCarry += BigBuffer_Get(pSource, i) * nMultiplier;
      *BigBuffer_At(pDest, i) = ExtractLowPart(&nCarry);
    }
    BigBuffer_SetCount(pDest, i);
}

static void __stdcall BigBufferNot(BigBuffer * pSource, BigBuffer * pDest) {
    uint32_t i;
    for (i = 0; pSource->nStartWord + i < pSource->nCount; i++) {
      uint32_t nWordIndex = pSource->nStartWord + i;
      uint32_t nWord = nWordIndex < pSource->nCount ? pSource->pData[nWordIndex] : 0;
      nWordIndex = pDest->nStartWord + i;
      if (nWordIndex >= pDest->nCount) {
        uint32_t nNewLen = nWordIndex + 1;
        if (nNewLen > pDest->nCapacity) {
          uint32_t nGranularity = pDest->nGrowStep;
          if (!nGranularity) {
            nGranularity = ((TSGrowableArray<uint32_t>*)pDest)->CalcChunkSize(nNewLen);
          }

          uint32_t nNewCapacity = nNewLen;
          if (nNewLen % nGranularity) {
            nNewCapacity = nGranularity - nNewLen % nGranularity + nNewLen;
          }

          TSFixedArrayUiReallocData(pDest, nNewCapacity);
        }

        SMem::SMemZero(pDest->pData + pDest->nCount, (nWordIndex + 1 - pDest->nCount) * sizeof(*pDest->pData));
        pDest->nCount = nNewLen;
      }

      pDest->pData[pDest->nStartWord + i] = ~nWord;
    }

    uint32_t nNewCount = pDest->nStartWord + i;
    if (nNewCount > pDest->nCount && nNewCount > pDest->nCapacity) {
      uint32_t nGranularity = pDest->nGrowStep;
      if (!nGranularity) {
        nGranularity = ((TSGrowableArray<uint32_t>*)pDest)->CalcChunkSize(nNewCount);
      }

      uint32_t nNewCapacity = nNewCount;
      if (nNewCount % nGranularity) {
        nNewCapacity = nGranularity - nNewCount % nGranularity + nNewCount;
      }

      TSFixedArrayUiReallocData(pDest, nNewCapacity);
    }

    pDest->nCount = nNewCount;
}

static void __stdcall BigBufferOr(BigBuffer * pLhs, BigBuffer * pRhs, BigBuffer * pResult) {
    uint32_t i;
    for (i = 0; pLhs->nStartWord + i < pLhs->nCount || pRhs->nStartWord + i < pRhs->nCount; i++) {
      uint32_t nWordIndex = pLhs->nStartWord + i;
      uint32_t dwLhsWord = nWordIndex < pLhs->nCount ? pLhs->pData[nWordIndex] : 0;
      nWordIndex = pRhs->nStartWord + i;
      uint32_t dwRhsWord = nWordIndex < pRhs->nCount ? pRhs->pData[nWordIndex] : 0;
      nWordIndex = pResult->nStartWord + i;
      if (nWordIndex >= pResult->nCount) {
        uint32_t nNewLen = nWordIndex + 1;
        if (nNewLen > pResult->nCapacity) {
          uint32_t nGranularity = pResult->nGrowStep;
          if (!nGranularity) {
            nGranularity = ((TSGrowableArray<uint32_t>*)pResult)->CalcChunkSize(nNewLen);
          }

          uint32_t nNewCapacity = nNewLen;
          if (nNewLen % nGranularity) {
            nNewCapacity = nGranularity - nNewLen % nGranularity + nNewLen;
          }

          TSFixedArrayUiReallocData(pResult, nNewCapacity);
        }

        SMem::SMemZero(pResult->pData + pResult->nCount, (nWordIndex + 1 - pResult->nCount) * sizeof(*pResult->pData));
        pResult->nCount = nNewLen;
      }

      pResult->pData[pResult->nStartWord + i] = dwRhsWord | dwLhsWord;
    }

    uint32_t nNewCount = pResult->nStartWord + i;
    if (nNewCount > pResult->nCount && nNewCount > pResult->nCapacity) {
      uint32_t nGranularity = pResult->nGrowStep;
      if (!nGranularity) {
        nGranularity = ((TSGrowableArray<uint32_t>*)pResult)->CalcChunkSize(nNewCount);
      }

      uint32_t nNewCapacity = nNewCount;
      if (nNewCount % nGranularity) {
        nNewCapacity = nGranularity - nNewCount % nGranularity + nNewCount;
      }

      TSFixedArrayUiReallocData(pResult, nNewCapacity);
    }

    pResult->nCount = nNewCount;
}

static void __stdcall BigBufferSet2Exp(uint32_t nBitPos, BigBuffer * pResult) {
    uint32_t i;
    for (i = 0; i < nBitPos >> 5; i++) {
      uint32_t nWordIndex = pResult->nStartWord + i;
      if (nWordIndex >= pResult->nCount) {
        uint32_t nNewLen = nWordIndex + 1;
        if (nNewLen > pResult->nCapacity) {
          uint32_t nGranularity = pResult->nGrowStep;
          if (!nGranularity) {
            nGranularity = ((TSGrowableArray<uint32_t>*)pResult)->CalcChunkSize(nNewLen);
          }

          uint32_t nNewCapacity = nNewLen;
          if (nNewLen % nGranularity) {
            nNewCapacity = nGranularity - nNewLen % nGranularity + nNewLen;
          }

          TSFixedArrayUiReallocData(pResult, nNewCapacity);
        }

        SMem::SMemZero(pResult->pData + pResult->nCount, (nWordIndex + 1 - pResult->nCount) * sizeof(*pResult->pData));
        pResult->nCount = nNewLen;
      }

      pResult->pData[pResult->nStartWord + i] = 0;
    }

    uint32_t nWordIndex = pResult->nStartWord + i;
    if (nWordIndex >= pResult->nCount) {
      uint32_t nNewLen = nWordIndex + 1;
      if (nNewLen > pResult->nCapacity) {
        uint32_t nGranularity = pResult->nGrowStep;
        if (!nGranularity) {
          nGranularity = ((TSGrowableArray<uint32_t>*)pResult)->CalcChunkSize(nNewLen);
        }

        uint32_t nNewCapacity = nNewLen;
        if (nNewLen % nGranularity) {
          nNewCapacity = nGranularity - nNewLen % nGranularity + nNewLen;
        }

        TSFixedArrayUiReallocData(pResult, nNewCapacity);
      }

      SMem::SMemZero(pResult->pData + pResult->nCount, (nWordIndex + 1 - pResult->nCount) * sizeof(*pResult->pData));
      pResult->nCount = nNewLen;
    }

    pResult->pData[pResult->nStartWord + i] = 1 << (nBitPos & 0x1f);
    uint32_t nNewCount = pResult->nStartWord + i + 1;
    if (nNewCount > pResult->nCount && nNewCount > pResult->nCapacity) {
      uint32_t nGranularity = pResult->nGrowStep;
      if (!nGranularity) {
        nGranularity = ((TSGrowableArray<uint32_t>*)pResult)->CalcChunkSize(nNewCount);
      }

      uint32_t nNewCapacity = nNewCount;
      if (nNewCount % nGranularity) {
        nNewCapacity = nGranularity - nNewCount % nGranularity + nNewCount;
      }

      TSFixedArrayUiReallocData(pResult, nNewCapacity);
    }

    pResult->nCount = nNewCount;
}

static void BigBufferSetOne(BigBuffer * pResult) {
    uint32_t nAlignedCount;
    uint32_t nNeededCount = pResult->nStartWord + 1;
    if (nNeededCount > pResult->nCount && nNeededCount > pResult->nCapacity) {
      uint32_t nChunkSize;
      nChunkSize = pResult->nGrowStep;
      if (!nChunkSize) {
        nChunkSize = ((TSGrowableArray<uint32_t>*)pResult)->CalcChunkSize(nNeededCount);
      }

      nAlignedCount = nNeededCount;
      if (nNeededCount % nChunkSize) {
        nAlignedCount = nChunkSize - nNeededCount % nChunkSize + nNeededCount;
      }

      TSFixedArrayUiReallocData(pResult, nAlignedCount);
    }

    pResult->nCount = nNeededCount;
    GrowToIndex(pResult, 0);
    pResult->pData[pResult->nStartWord] = 1;
}

static void BigBufferSetZero(BigBuffer * pResult) {
    uint32_t nAlignedCount;
    uint32_t nValue = pResult->nStartWord;
    if (nValue > pResult->nCount && nValue > pResult->nCapacity) {
      uint32_t nChunkSize;
      nChunkSize = pResult->nGrowStep;
      if (!nChunkSize) {
        nChunkSize = ((TSGrowableArray<uint32_t>*)pResult)->CalcChunkSize(nValue);
      }

      nAlignedCount = nValue;
      if (nValue % nChunkSize) {
        nAlignedCount = nChunkSize - nValue % nChunkSize + nValue;
      }

      TSFixedArrayUiReallocData(pResult, nAlignedCount);
    }

    pResult->nCount = nValue;
}

static void __stdcall BigBufferShl(BigBuffer * pResult, BigBuffer * pSrc, uint32_t nShiftBits) {
    uint32_t nWordShift = nShiftBits / 32;
    uint32_t nBitShift = nShiftBits % 32;
    uint32_t nResultCount = BigBuffer_Count(pSrc) + nWordShift + 1;
    uint32_t i = nResultCount;
    while (i) {
      i--;
      uint32_t dwWord = 0;
      if (i >= nWordShift) {
        dwWord = BigBuffer_Get(pSrc, i - nWordShift) << nBitShift;
      }
      if (i > nWordShift && nBitShift) {
        dwWord += BigBuffer_Get(pSrc, i - nWordShift - 1) >> (32 - nBitShift);
      }
      *BigBuffer_At(pResult, i) = dwWord;
    }
    BigBuffer_SetCount(pResult, nResultCount);
    TrimLeadingZeros(pResult);
}

static void __stdcall BigBufferShr(BigBuffer * pResult, BigBuffer * pSrc, uint32_t nShiftBits) {
    uint32_t nWordShift = nShiftBits / 32;
    uint32_t nBitShift = nShiftBits % 32;
    uint32_t i = 0;
    for (; BigBuffer_IsUsed(pSrc, i + nWordShift); i++) {
      uint32_t dwWord = BigBuffer_Get(pSrc, i + nWordShift) >> nBitShift;
      if (nBitShift) {
        dwWord += BigBuffer_Get(pSrc, i + nWordShift + 1) << (32 - nBitShift);
      }
      *BigBuffer_At(pResult, i) = dwWord;
    }
    BigBuffer_SetCount(pResult, i);
}

static void __stdcall BigBufferSubUi(BigBuffer * pResult, BigBuffer * pSrc, uint32_t nSubtrahend) {
    uint64_t nAccum = ~(uint64_t)nSubtrahend + 1;
    uint32_t i = 0;
    uint32_t nSrcCount;
    while (nSrcCount = pSrc->nCount, pSrc->nStartWord + i < nSrcCount) {
      uint32_t nSrcIndex = pSrc->nStartWord + i;
      uint32_t nSrcWord = nSrcIndex < nSrcCount ? pSrc->pData[nSrcIndex] : 0;
      nAccum += nSrcWord;
      uint32_t nResultWord = ExtractLowPartSigned(&nAccum);

      uint32_t nDstIndex = pResult->nStartWord + i;
      if (nDstIndex >= pResult->nCount) {
        uint32_t nNewCount = nDstIndex + 1;
        if (nNewCount > pResult->nCapacity) {
          uint32_t nChunkSize = pResult->nGrowStep;
          if (!nChunkSize) {
            nChunkSize = ((TSGrowableArray<uint32_t>*)pResult)->CalcChunkSize(nNewCount);
          }

          uint32_t nAlignedCount = nNewCount;
          uint32_t nRem = nNewCount % nChunkSize;
          if (nRem) {
            nAlignedCount = nNewCount + (nChunkSize - nRem);
          }

          TSFixedArrayUiReallocData(pResult, nAlignedCount);
        }

        SMem::SMemZero(pResult->pData + pResult->nCount, (nDstIndex - pResult->nCount) * sizeof(*pResult->pData) + sizeof(*pResult->pData));
        pResult->nCount = nNewCount;
      }

      pResult->pData[pResult->nStartWord + i] = nResultWord;
      i++;
    }

    uint32_t nEnd = pResult->nStartWord + i;
    if (nEnd > pResult->nCount && nEnd > pResult->nCapacity) {
      uint32_t nChunkSize = pResult->nGrowStep;
      if (!nChunkSize) {
        nChunkSize = ((TSGrowableArray<uint32_t>*)pResult)->CalcChunkSize(nEnd);
      }

      uint32_t nAlignedCount = nEnd;
      uint32_t nRem = nEnd % nChunkSize;
      if (nRem) {
        nAlignedCount = nEnd + (nChunkSize - nRem);
      }

      TSFixedArrayUiReallocData(pResult, nAlignedCount);
    }

    pResult->nCount = nEnd;
}

// BigBuffer as Sub sees it: the digit array {alloc, count, data, chunk} with the count a one-field
// struct, then the start offset, and the container members inline.
struct SBigSubCount {
    uint32_t n;
};

D2_PACKED_BEGIN struct __attribute__((packed)) SBigSubDigits {
    uint32_t nCapacity;
    SBigSubCount tCount;
    uint32_t * pData;
    uint32_t nGrowStep;

    static uint32_t __stdcall RoundToChunk(uint32_t nValue, uint32_t nChunk) {
        uint32_t nRemainder = nValue % nChunk;
        if (nRemainder) {
          nValue += nChunk - nRemainder;
        }
        return nValue;
    }
    void Reserve(uint32_t nCount, BOOL bRound) {
        nCount += tCount.n;
        if (nCount > nCapacity) {
          if (bRound) {
            uint32_t nChunk = nGrowStep;
            if (!nChunk) {
              nChunk = ((TSGrowableArray<uint32_t>*)this)->CalcChunkSize(nCount);
            }
            nCount = RoundToChunk(nCount, nChunk);
          }
          TSFixedArrayUiReallocData((BigBuffer*)this, nCount);
        }
    }
    void SetCount(uint32_t nCount) {
        if (nCount > tCount.n) {
          Reserve(nCount - tCount.n, TRUE);
        }
        tCount.n = nCount;
    }
    void GrowToFit(uint32_t nIndex, BOOL bZero) {
        if (nIndex < tCount.n) {
          return;
        }
        Reserve(nIndex - tCount.n + 1, TRUE);
        if (bZero) {
          SMem::SMemZero(&pData[tCount.n], (nIndex - tCount.n + 1) * sizeof(uint32_t));
        }
        tCount.n = nIndex + 1;
    }
}; D2_PACKED_END

struct SBigSubNum {
    SBigSubDigits tDigits;
    uint32_t nStart;

    BOOL IsUsed(uint32_t nIndex) const {
        const SBigSubCount tCount = tDigits.tCount;
        return nIndex + nStart < tCount.n;
    }
    uint32_t operator[](uint32_t nIndex) const {
        return nIndex + nStart < tDigits.tCount.n ? tDigits.pData[nStart + nIndex] : 0;
    }
    D2_FORCEINLINE uint32_t & operator[](uint32_t nIndex) {
        tDigits.GrowToFit(nStart + nIndex, TRUE);
        return tDigits.pData[nStart + nIndex];
    }
    void SetCount(uint32_t nCount) {
        tDigits.SetCount(nStart + nCount);
    }
};

// the digit array is packed so that a 64-bit target adds no tail padding before the start offset
static_assert(sizeof(SBigSubNum) == sizeof(BigBuffer) && offsetof(SBigSubNum, nStart) == offsetof(BigBuffer, nStartWord), "SBigSubNum is a view of BigBuffer");

// The low limb of a borrow accumulator, the remaining high part sign-extended.
static inline uint32_t SBigSubLowPart(uint64_t & nBorrow) {
    uint32_t nLow = (uint32_t)nBorrow;
    nBorrow >>= 32;
    if (nBorrow >= 0x80000000) {
      nBorrow |= 0xFFFFFFFF00000000ULL;
    }
    return nLow;
}

static void __stdcall BigBufferSub(BigBuffer * pResult, BigBuffer * pLhs, BigBuffer * pRhs) {
    SBigSubNum & tResult = *(SBigSubNum*)pResult;
    const SBigSubNum & tLhs = *(const SBigSubNum*)pLhs;
    const SBigSubNum & tRhs = *(const SBigSubNum*)pRhs;
    uint64_t nBorrow = 0;
    uint32_t i = 0;
    for (; tLhs.IsUsed(i) || tRhs.IsUsed(i); i++) {
      nBorrow += (uint64_t)tLhs[i] - tRhs[i];
      tResult[i] = SBigSubLowPart(nBorrow);
    }
    tResult.SetCount(i);
}

static void __stdcall BigBufferXor(BigBuffer * pLhs, BigBuffer * pRhs, BigBuffer * pResult) {
    uint32_t i;
    for (i = 0; pLhs->nStartWord + i < pLhs->nCount || pRhs->nStartWord + i < pRhs->nCount; i++) {
      uint32_t nWordIndex = pLhs->nStartWord + i;
      uint32_t dwLhsWord = nWordIndex < pLhs->nCount ? pLhs->pData[nWordIndex] : 0;
      nWordIndex = pRhs->nStartWord + i;
      uint32_t dwRhsWord = nWordIndex < pRhs->nCount ? pRhs->pData[nWordIndex] : 0;
      nWordIndex = pResult->nStartWord + i;
      if (nWordIndex >= pResult->nCount) {
        uint32_t nNewLen = nWordIndex + 1;
        if (nNewLen > pResult->nCapacity) {
          uint32_t nGranularity = pResult->nGrowStep;
          if (!nGranularity) {
            nGranularity = ((TSGrowableArray<uint32_t>*)pResult)->CalcChunkSize(nNewLen);
          }

          uint32_t nNewCapacity = nNewLen;
          if (nNewLen % nGranularity) {
            nNewCapacity = nGranularity - nNewLen % nGranularity + nNewLen;
          }

          TSFixedArrayUiReallocData(pResult, nNewCapacity);
        }

        SMem::SMemZero(pResult->pData + pResult->nCount, (nWordIndex + 1 - pResult->nCount) * sizeof(*pResult->pData));
        pResult->nCount = nNewLen;
      }

      pResult->pData[pResult->nStartWord + i] = dwRhsWord ^ dwLhsWord;
    }

    uint32_t nNewCount = pResult->nStartWord + i;
    if (nNewCount > pResult->nCount && nNewCount > pResult->nCapacity) {
      uint32_t nGranularity = pResult->nGrowStep;
      if (!nGranularity) {
        nGranularity = ((TSGrowableArray<uint32_t>*)pResult)->CalcChunkSize(nNewCount);
      }

      uint32_t nNewCapacity = nNewCount;
      if (nNewCount % nGranularity) {
        nNewCapacity = nGranularity - nNewCount % nGranularity + nNewCount;
      }

      TSFixedArrayUiReallocData(pResult, nNewCapacity);
    }

    pResult->nCount = nNewCount;
}

static void __stdcall BigBufferFromBinary(void * pSrcBytes, uint32_t nByteCount, BigBuffer * pResult) {
    uint32_t nNewCount = pResult->nStartWord;
    if (nNewCount > pResult->nCount && nNewCount > pResult->nCapacity) {
      uint32_t nGranularity = pResult->nGrowStep;
      if (!nGranularity) {
        nGranularity = ((TSGrowableArray<uint32_t>*)pResult)->CalcChunkSize(nNewCount);
      }

      uint32_t nNewCapacity = nNewCount;
      if (nNewCount % nGranularity) {
        nNewCapacity = nGranularity - nNewCount % nGranularity + nNewCount;
      }

      TSFixedArrayUiReallocData(pResult, nNewCapacity);
    }

    pResult->nCount = nNewCount;
    for (uint32_t i = 0; i < nByteCount; i++) {
      uint32_t nWordIndex = i >> 2;
      uint32_t nByteInWord = i & 3;
      uint32_t nByte = ((uint8_t*)pSrcBytes)[i];
      uint32_t dwCurWord;
      if (nByteInWord) {
        GrowToIndex(pResult, nWordIndex);
        dwCurWord = pResult->pData[pResult->nStartWord + nWordIndex];
      } else {
        dwCurWord = 0;
      }

      uint32_t nDestIndex = pResult->nStartWord + nWordIndex;
      if (nDestIndex >= pResult->nCount) {
        uint32_t nNewLen = nDestIndex + 1;
        if (nNewLen > pResult->nCapacity) {
          uint32_t nGranularity = pResult->nGrowStep;
          if (!nGranularity) {
            nGranularity = ((TSGrowableArray<uint32_t>*)pResult)->CalcChunkSize(nNewLen);
          }

          uint32_t nNewCapacity = nNewLen;
          if (nNewLen % nGranularity) {
            nNewCapacity = nGranularity - nNewLen % nGranularity + nNewLen;
          }

          TSFixedArrayUiReallocData(pResult, nNewCapacity);
        }

        SMem::SMemZero(pResult->pData + pResult->nCount, (nDestIndex + 1 - pResult->nCount) * sizeof(*pResult->pData));
        pResult->nCount = nNewLen;
      }

      pResult->pData[pResult->nStartWord + nWordIndex] = (nByte << nByteInWord * 8) + dwCurWord;
    }
}

static void BigBufferFromStr(BigBuffer * pResult, char * szText) {
    BigBufferSetZero(pResult);
    char cDigit = *szText;
    while (cDigit != '\0') {
      BigBufferMulUx(pResult, pResult, 10);
      BigBufferAddUi(pResult, pResult, (int)*szText - 0x30);
      szText++;
      cDigit = *szText;
    }
}

static void __stdcall BigBufferFromStream(BigBuffer * pResult, int * pnBytesRead, uint32_t nMaxLen, uint8_t * pSrc) {
    uint32_t nPayloadLen;
    uint32_t nHeaderLen;
    BigBufferDecodeDataBytes(nMaxLen, &nHeaderLen, &nPayloadLen, pSrc);
    BigBufferFromBinary(pSrc + nHeaderLen, nPayloadLen, pResult);
    if (!pnBytesRead) {
      return;
    }

    *pnBytesRead = nHeaderLen + nPayloadLen;
}

static void __stdcall BigBufferFromUnsigned(uint32_t dwValue, BigBuffer * pResult) {
    uint32_t nChunkSize;
    uint32_t nNeededCount;
    uint32_t nIndex = pResult->nStartWord;
    if (nIndex >= pResult->nCount) {
      uint32_t nAlignedCount;
      nNeededCount = nIndex + 1;
      if (nNeededCount > pResult->nCapacity) {
        nChunkSize = pResult->nGrowStep;
        if (!nChunkSize) {
          nChunkSize = ((TSGrowableArray<uint32_t>*)pResult)->CalcChunkSize(nNeededCount);
        }

        nAlignedCount = nNeededCount;
        if (nNeededCount % nChunkSize) {
          nAlignedCount = nChunkSize - nNeededCount % nChunkSize + nNeededCount;
        }

        TSFixedArrayUiReallocData(pResult, nAlignedCount);
      }

      SMem::SMemZero(pResult->pData + pResult->nCount, (nIndex + 1 - pResult->nCount) * sizeof(*pResult->pData));
      pResult->nCount = nNeededCount;
    }

    pResult->pData[pResult->nStartWord] = dwValue;
    nIndex = pResult->nStartWord + 1;
    if (nIndex > pResult->nCount && nIndex > pResult->nCapacity) {
      nNeededCount = pResult->nGrowStep;
      if (!nNeededCount) {
        nNeededCount = ((TSGrowableArray<uint32_t>*)pResult)->CalcChunkSize(nIndex);
      }

      nChunkSize = nIndex;
      if (nIndex % nNeededCount) {
        nChunkSize = nNeededCount - nIndex % nNeededCount + nIndex;
      }

      TSFixedArrayUiReallocData(pResult, nChunkSize);
    }

    pResult->nCount = nIndex;
}

static void BigBufferToBinary(BigBuffer * pBigNum, TSGrowableArray_Uc * pOutBuffer) {
    pOutBuffer->nLen = 0;
    BigBufferToBinaryAppend(pOutBuffer, pBigNum);
}

static __forceinline uint32_t DigitBuffer_ChunkFor(TSGrowableArray_Uc * pArray, uint32_t nCount) {
    if (nCount < 0x100) {
      while (nCount & (nCount - 1)) {
        nCount &= nCount - 1;
      }

      return nCount < 1 ? 1 : nCount;
    }

    pArray->nGrowStep = 0x100;
    return 0x100;
}

static __forceinline uint32_t DigitBuffer_RoundUp(uint32_t nValue, uint32_t nChunk) {
    const uint32_t nRemainder = nValue % nChunk;
    if (nRemainder) {
      nValue += nChunk - nRemainder;
    }

    return nValue;
}

static __forceinline void DigitBuffer_Append(TSGrowableArray_Uc * pArray, uint32_t nCount, const uint8_t * pSrc) {
    uint32_t nNeeded = nCount + pArray->nLen;
    if (nNeeded > pArray->nCapacity) {
      const uint32_t nChunk = pArray->nGrowStep ? pArray->nGrowStep : DigitBuffer_ChunkFor(pArray, nNeeded);
      nNeeded = DigitBuffer_RoundUp(nNeeded, nChunk);
      TSFixedArrayUcReallocData(pArray, nNeeded);
    }

    for (uint32_t nIndex = 0; nIndex < nCount; nIndex++, pSrc++) {
      uint8_t* pSlot = &pArray->pData[pArray->nLen + nIndex];
      if (pSlot) {
        *pSlot = *pSrc;
      }
    }

    pArray->nLen += nCount;
}

static __forceinline uint8_t * DigitBuffer_New(TSGrowableArray_Uc * pArray) {
    uint32_t nNeeded = pArray->nLen + 1;
    if (nNeeded > pArray->nCapacity) {
      const uint32_t nChunk = pArray->nGrowStep ? pArray->nGrowStep : TSGrowableArrayUcCalcChunkSize((BigBuffer*)pArray, nNeeded);
      nNeeded = DigitBuffer_RoundUp(nNeeded, nChunk);
      TSFixedArrayUcReallocData(pArray, nNeeded);
    }

    return &pArray->pData[pArray->nLen++];
}

static void __stdcall BigBufferToStr(BigStack * pStack, BigBuffer * pValue, TSGrowableArray_Uc * pOutBuffer) {
    BigBuffer* pDividend = &pStack->aBuffers[pStack->nUsed++];
    if (pDividend != pValue) {
      struct { uint32_t* pData; uint32_t nCount; } tView;
      tView.pData = pValue->pData;
      tView.nCount = pValue->nCount;
      TSBaseArrayUiCopy((TSGrowableArray_Ui*)pDividend, tView.nCount, tView.pData);
    }
    pDividend->nGrowStep = pValue->nGrowStep;
    pDividend->nStartWord = pValue->nStartWord;
    pOutBuffer->nLen = 0;
    do {
      uint32_t nDigit;
      BigBufferDivUx(&nDigit, pDividend, 10, pDividend);
      uint8_t cDigitChar;
      uint8_t* pDigitChar = &cDigitChar;
      *pDigitChar = (uint8_t)(nDigit + '0');
      DigitBuffer_Append(pOutBuffer, 1, pDigitChar);
    } while (BigBufferCompareUi(0, pDividend));

    const uint32_t nCount = pOutBuffer->nLen;
    for (uint32_t nIndex = 0; nIndex < nCount / 2; nIndex++) {
      uint8_t& cNear = pOutBuffer->pData[nIndex];
      uint8_t& cFar = pOutBuffer->pData[nCount - nIndex - 1];
      const uint8_t cSwap = cNear;
      cNear = cFar;
      cFar = cSwap;
    }

    *DigitBuffer_New(pOutBuffer) = '\0';
    pStack->nUsed--;
}

static void BigBufferToStream(TSGrowableArray_Uc * pOutBuffer, BigBuffer * pSrcBignum) {
    BigBufferToBinary(pSrcBignum, pOutBuffer);
    BigBufferEncodeDataBytes(pOutBuffer->nLen, pOutBuffer);
    BigBufferToBinaryAppend(pOutBuffer, pSrcBignum);
}

void __stdcall SBigAdd(BigData * pResult, BigData * pBigA, BigData * pBigB) {
    BigBufferAdd(&pBigA->sPrimary, &pBigB->sPrimary, &pResult->sPrimary);
}

void __stdcall SBigAnd(BigData * pResult, BigData * pBigA, BigData * pBigB) {
    BigBufferAnd(&pBigA->sPrimary, &pBigB->sPrimary, &pResult->sPrimary);
}

void __stdcall SBigCopy(BigData * pDst, BigData * pSrc) {
    if (pDst != pSrc) {
      TSBaseArrayUiCopy((TSGrowableArray_Ui*)pDst, pSrc->sPrimary.nCount, pSrc->sPrimary.pData);
    }

    pDst->sPrimary.nGrowStep = pSrc->sPrimary.nGrowStep;
    pDst->sPrimary.nStartWord = pSrc->sPrimary.nStartWord;
}

void __stdcall SBigDec(BigData * pDstBignum, BigData * pSrcBignum) {
    BigBufferSubUi(&pDstBignum->sPrimary, &pSrcBignum->sPrimary, 1);
}

void * __thiscall Destructor(BigData * pBigData, uint8_t byDeleteFlags) {
    pBigData->~BigData();
    if (byDeleteFlags & 1 && pBigData) {
      SMem::SMemFree(pBigData, "delete", -1, 0);
    }

    return pBigData;
}

void __stdcall SBigFromBinary(BigData * pDstBignum, void * pSrcBytes, uint32_t nByteCount) {
    BigBufferFromBinary(pSrcBytes, nByteCount, &pDstBignum->sPrimary);
}

void __stdcall SBigFromStr(BigData * pDstBignum, char * szText) {
    BigBufferFromStr(&pDstBignum->sPrimary, szText);
}

void __stdcall SBigFromStream(BigData * pDstBignum, uint8_t * pSrc, uint32_t nMaxLen, int * pnBytesRead) {
    BigBufferFromStream(&pDstBignum->sPrimary, pnBytesRead, nMaxLen, pSrc);
}

void __stdcall SBigFromUnsigned(BigData * pDstBignum, uint32_t dwValue) {
    BigBufferFromUnsigned(dwValue, &pDstBignum->sPrimary);
}

void __stdcall SBigInc(BigData * pDstBignum, BigData * pSrcBignum) {
    BigBufferAddUi(&pDstBignum->sPrimary, &pSrcBignum->sPrimary, 1);
}

BOOL __stdcall SBigIsOdd(BigData * pBigNum) {
    return BigBufferIsOdd(&pBigNum->sPrimary);
}

BOOL __stdcall SBigIsOne(BigData * pBigNum) {
    return BigBufferIsOne(&pBigNum->sPrimary);
}

BOOL __stdcall SBigIsZero(BigData * pBigNum) {
    return BigBufferIsZero(&pBigNum->sPrimary);
}

void __stdcall SBigNew(BigData * * ppBigData) {
    *ppBigData = new (SMem::SMemAlloc(sizeof(BigData), ".\\SOURCE\\SBig.cpp", 0x521, 0)) BigData;
}

void __stdcall SBigNot(BigData * pResult, BigData * pBigSrc) {
    BigBufferNot(&pBigSrc->sPrimary, &pResult->sPrimary);
}

void __stdcall SBigOr(BigData * pResult, BigData * pBigA, BigData * pBigB) {
    BigBufferOr(&pBigA->sPrimary, &pBigB->sPrimary, &pResult->sPrimary);
}

void __stdcall SBigSet2Exp(BigData * pResult, uint32_t nBitIndex) {
    BigBufferSet2Exp(nBitIndex, &pResult->sPrimary);
}

void __stdcall SBigSetOne(BigData * pResult) {
    BigBufferSetOne(&pResult->sPrimary);
}

void __stdcall SBigSetZero(BigData * pResult) {
    BigBufferSetZero(&pResult->sPrimary);
}

void __stdcall SBigShl(BigData * pnDst, BigData * pnSrc, uint32_t nShift) {
    BigBufferShl(&pnDst->sPrimary, &pnSrc->sPrimary, nShift);
}

void __stdcall SBigShr(BigData * pnDst, BigData * pnSrc, uint32_t nShift) {
    BigBufferShr(&pnDst->sPrimary, &pnSrc->sPrimary, nShift);
}

void __stdcall SBigSub(BigData * pResult, BigData * pBigA, BigData * pBigB) {
    BigBufferSub(&pResult->sPrimary, &pBigA->sPrimary, &pBigB->sPrimary);
}

void __stdcall SBigToBinaryArray(BigData * pBigData, void * pDestArray, int32_t bAppend) {
    BigBufferToBinary(&pBigData->sPrimary, &pBigData->sOutBuffer);
    if (bAppend) {
      ArrayByteAppendData((TSGrowableArray_Uc*)pDestArray, pBigData->sOutBuffer.nLen, pBigData->sOutBuffer.pData);
      return;
    }

    TSBaseArrayUcCopy((TSGrowableArray_Uc*)pDestArray, pBigData->sOutBuffer.nLen, pBigData->sOutBuffer.pData);
}

void __stdcall SBigToBinaryBuffer(BigData * pBigData, void * pDest, uint32_t nMaxBytes, uint32_t * pnSize) {
    BigBufferToBinary(&pBigData->sPrimary, &pBigData->sOutBuffer);
    uint32_t nOutLen = pBigData->sOutBuffer.nLen;
    if (nOutLen < nMaxBytes) {
      nMaxBytes = nOutLen;
    }

    SMem::SMemCopy(pDest, pBigData->sOutBuffer.pData, nMaxBytes);
    if (!pnSize) {
      return;
    }

    *pnSize = nMaxBytes;
}

void __stdcall SBigToBinaryPtr(BigData * pBigData, uint8_t * * ppBufferOut, uint32_t * pnSizeOut) {
    BigBufferToBinary(&pBigData->sPrimary, &pBigData->sOutBuffer);
    *ppBufferOut = pBigData->sOutBuffer.pData;
    if (!pnSizeOut) {
      return;
    }

    *pnSizeOut = pBigData->sOutBuffer.nLen;
}

void __stdcall SBigToStrArray(BigData * pBigData, void * pDestArray, int32_t bAppend) {
    BigBufferToStr(&pBigData->sStack, &pBigData->sPrimary, &pBigData->sOutBuffer);
    if (bAppend) {
      AppendBytes((TSGrowableArray_Uc*)pDestArray, pBigData->sOutBuffer.nLen, pBigData->sOutBuffer.pData);
      return;
    }

    TSBaseArrayUcAltCopy((TSGrowableArray_Uc*)pDestArray, pBigData->sOutBuffer.nLen, pBigData->sOutBuffer.pData);
}

void __stdcall SBigToStrBuffer(BigData * pBigData, char * szText, int32_t nDestLen) {
    BigBufferToStr(&pBigData->sStack, &pBigData->sPrimary, &pBigData->sOutBuffer);
    SSTR::SStrCopy(szText, (char*)pBigData->sOutBuffer.pData, nDestLen);
}

void __stdcall SBigToStrPtr(BigData * pBigData, uint8_t * * ppStringOut) {
    BigBufferToStr(&pBigData->sStack, &pBigData->sPrimary, &pBigData->sOutBuffer);
    *ppStringOut = pBigData->sOutBuffer.pData;
}

void __stdcall SBigToStreamArray(BigData * pBigData, void * pDestArray, int32_t bAppend) {
    BigBufferToStream(&pBigData->sOutBuffer, &pBigData->sPrimary);
    if (bAppend) {
      ArrayByteAppendData((TSGrowableArray_Uc*)pDestArray, pBigData->sOutBuffer.nLen, pBigData->sOutBuffer.pData);
      return;
    }

    TSBaseArrayUcCopy((TSGrowableArray_Uc*)pDestArray, pBigData->sOutBuffer.nLen, pBigData->sOutBuffer.pData);
}

void __stdcall SBigToStreamBuffer(BigData * pBigData, void * pDest, uint32_t nMaxBytes, size_t * pnSize) {
    BigBufferToStream(&pBigData->sOutBuffer, &pBigData->sPrimary);
    uint32_t nOutLen = pBigData->sOutBuffer.nLen;
    if (nOutLen < nMaxBytes) {
      nMaxBytes = nOutLen;
    }

    SMem::SMemCopy(pDest, pBigData->sOutBuffer.pData, nMaxBytes);
    if (!pnSize) {
      return;
    }

    *pnSize = nMaxBytes;
}

void __stdcall SBigToStreamPtr(BigData * pBigData, uint8_t * * ppBufferOut, uint32_t * pnSizeOut) {
    BigBufferToStream(&pBigData->sOutBuffer, &pBigData->sPrimary);
    *ppBufferOut = pBigData->sOutBuffer.pData;
    *pnSizeOut = pBigData->sOutBuffer.nLen;
}

void __stdcall SBigXor(BigData * pResult, BigData * pBigA, BigData * pBigB) {
    BigBufferXor(&pBigA->sPrimary, &pBigB->sPrimary, &pResult->sPrimary);
}

void __thiscall CopyBigNumToTemp(BigStack * pStack, BigBuffer * pDest, BigBuffer * pSrc) {
    if (pDest != pSrc) {
      BigBuffer_AssignView(pDest, pSrc);
      pStack->nUsed--;
    }
}

// The used count of a BigBuffer held in a one-field struct, so it is copied before the offset is read.
struct SBigCountCopy {
    uint32_t nCount;
};

// BigBuffer::IsUsed reading the count through its struct copy.
static D2_FORCEINLINE BOOL SBigIsUsedCopied(BigBuffer * pBig, uint32_t nIndex) {
    const SBigCountCopy tCount = *(const SBigCountCopy*)&pBig->nCount;
    return nIndex + pBig->nStartWord < tCount.nCount;
}

// BigBuffer's digit nIndex past the offset, 0 beyond the stored digits, through the copied count.
static D2_FORCEINLINE uint32_t SBigGetCopied(BigBuffer * pBig, uint32_t nIndex) {
    return SBigIsUsedCopied(pBig, nIndex) ? pBig->pData[pBig->nStartWord + nIndex] : 0;
}

// BigBuffer::SetCount without the shrink test on the count alone: grow when past both the count and the capacity.
static D2_FORCEINLINE void SBigSetLengthBoth(BigBuffer * pBig, uint32_t nLength) {
    if (nLength > pBig->nCount && nLength > pBig->nCapacity) {
      uint32_t nChunk = pBig->nGrowStep;
      if (!nChunk) {
        nChunk = ((TSGrowableArray<uint32_t>*)pBig)->CalcChunkSize(nLength);
      }
      TSFixedArrayUiReallocData(pBig, D2_RoundUp(nLength, nChunk));
    }
    pBig->nCount = nLength;
}

static D2_FORCEINLINE uint32_t SBigUiChunkSizeInline(BigBuffer * pBig, uint32_t nCount) {
    uint32_t nResult = nCount;
    if (nCount < 0x40) {
      while (nResult & (nResult - 1)) {
        nResult &= nResult - 1;
      }
      return nResult < 1 ? 1 : nResult;
    }
    pBig->nGrowStep = 0x40;
    return 0x40;
}

// BigBuffer::operator[] for writing, growing and zero-filling up to the digit, CalcChunkSize
// expanded.
static D2_FORCEINLINE uint32_t & SBigAtExpanded(BigBuffer * pBig, uint32_t nIndex) {
    const uint32_t nPosition = pBig->nStartWord + nIndex;
    if (nPosition >= pBig->nCount) {
      const uint32_t nNewCount = nPosition + 1;
      if (nNewCount > pBig->nCapacity) {
        const uint32_t nChunk = pBig->nGrowStep ? pBig->nGrowStep : SBigUiChunkSizeInline(pBig, nNewCount);
        TSFixedArrayUiReallocData(pBig, D2_RoundUp(nNewCount, nChunk));
      }
      SMem::SMemZero(&pBig->pData[pBig->nCount], (nPosition - pBig->nCount + 1) * sizeof(uint32_t));
      pBig->nCount = nPosition + 1;
    }
    return pBig->pData[pBig->nStartWord + nIndex];
}

// A view of a digit array: its data and its count.
struct SBigDigitView {
    uint32_t * pData;
    uint32_t nCount;
};

static inline uint32_t & SBigRef(BigBuffer * pBig, int nIndex) {
    GrowToIndex(pBig, nIndex);
    return pBig->pData[pBig->nStartWord + nIndex];
}

// BigBuffer::SetStart: move the offset, growing the array to cover the digit below it.
static inline void SBigSetStart(BigBuffer * pBig, uint32_t nStart) {
    pBig->nStartWord = nStart;
    if (nStart) {
      GrowToIndex(pBig, -1);
    }
}

// Big integer division with modulo: divides pDividend by pDivisor, writing quotient and remainder.
static void __stdcall BigBufferDiv(BigBuffer * pQuotient, BigBuffer * pRemainder, BigBuffer * pDivisor, BigStack * pStack, BigBuffer * pDividend) {
    TrimLeadingZeros(pDividend);
    TrimLeadingZeros(pDivisor);
    uint32_t nDividendLen = BigBuffer_Count(pDividend);
    uint32_t nDivisorLen = BigBuffer_Count(pDivisor);
    if (nDivisorLen > nDividendLen) {
      BigBuffer_Assign(pRemainder, pDividend);
      BigBufferSetZero(pQuotient);
      return;
    }
    if (nDivisorLen <= 1) {
      BigBufferDivUx(&SBigRef(pRemainder, 0), pDividend, BigBuffer_Get(pDivisor, 0), pQuotient);
      GrowToIndexNoZero(pRemainder, 1);
      return;
    }
    BigBuffer* pnRem = &pStack->aBuffers[pStack->nUsed++];
    BigBuffer* pnDiv = &pStack->aBuffers[pStack->nUsed++];
    BigBuffer* pnProduct = &pStack->aBuffers[pStack->nUsed++];
    uint32_t nShift = 31 - (BigBufferFindHighestBit(pDivisor) & 31);
    BigBufferShl(pnRem, pDividend, nShift);
    BigBufferShl(pnDiv, pDivisor, nShift);
    uint32_t nLastDigit = nDivisorLen - 1;
    uint32_t nTop = SBigRef(pnDiv, nLastDigit) + 1;
    uint32_t i = nDividendLen - nDivisorLen + 1;
    GrowToIndexNoZero(pQuotient, i);
    while (i) {
      --i;
      SBigSetStart(pQuotient, i);
      SBigSetStart(pnRem, i);
      if (!nTop) {
        SBigRef(pQuotient, 0) = SBigRef(pnRem, nDivisorLen);
      } else {
        const uint32_t & nHigh = SBigRef(pnRem, nDivisorLen);
        const uint32_t & nLow = SBigRef(pnRem, nLastDigit);
        uint64_t nWide = (uint64_t)nHigh * 0x100000000ULL;
        nWide += nLow;
        SBigRef(pQuotient, 0) = (uint32_t)(nWide / nTop);
      }
      if (SBigRef(pQuotient, 0)) {
        BigBufferMulUx(pnProduct, pnDiv, SBigRef(pQuotient, 0));
        BigBufferSub(pnRem, pnRem, pnProduct);
      }
      while (SBigAtExpanded(pnRem, nDivisorLen) || BigBufferCompare(pnRem, pnDiv) >= 0) {
        SBigAtExpanded(pQuotient, 0)++;
        BigBufferSub(pnRem, pnRem, pnDiv);
      }
    }
    BigBufferShr(pRemainder, pnRem, nShift);
    TrimLeadingZeros(pRemainder);
    pStack->nUsed -= 3;
}

static void __stdcall BigBufferGcd(BigBuffer * pnA, BigStack * pStack, BigBuffer * pnB, BigBuffer * pnResult) {
    BigBuffer* pnRemainder = &pStack->aBuffers[pStack->nUsed++];
    BigBuffer* pnNext = &pStack->aBuffers[pStack->nUsed++];
    if (BigBufferCompare(pnA, pnB) > 0) {
      BigBuffer_AssignView(pnResult, pnA);
      BigBuffer_AssignView(pnNext, pnB);
    } else {
      BigBuffer_AssignView(pnResult, pnB);
      BigBuffer_AssignView(pnNext, pnA);
    }
    while (!BigBufferIsZero(pnNext)) {
      BigBufferDiv(pnResult, pnRemainder, pnNext, pStack, pnResult);
      BigBuffer_AssignView(pnResult, pnNext);
      BigBuffer_AssignView(pnNext, pnRemainder);
    }
    pStack->nUsed -= 2;
}

static void __stdcall BigBufferMulMod(BigBuffer * pnB, BigBuffer * pnResult, BigBuffer * pnA, BigBuffer * pnModulus, BigStack * pStack) {
    uint32_t nStackBase = pStack->nUsed;
    BigBuffer* pnProduct = pStack->aBuffers + nStackBase;
    pStack->nUsed = nStackBase + 1;
    BigBufferMul(pnProduct, pnA, pnB, pStack);
    BigBufferDiv(pnProduct, pnResult, pnModulus, pStack, pnProduct);
    pStack->nUsed--;
}

static void __stdcall BigBufferPow(BigBuffer * pnResult, BigBuffer * pnBase, uint32_t nExponent, BigStack * pStack) {
    uint32_t dwBitMask = nExponent;
    while ((dwBitMask - 1) & dwBitMask) {
      dwBitMask &= dwBitMask - 1;
    }

    BigBuffer* pnAcc = pnResult == pnBase ? &pStack->aBuffers[pStack->nUsed++] : pnResult;
    BigBuffer_AssignView(pnAcc, pnBase);
    while (dwBitMask > 1) {
      BigBufferMul(pnAcc, pnAcc, pnAcc, pStack);
      dwBitMask >>= 1;
      if (nExponent & dwBitMask) {
        BigBufferMul(pnAcc, pnAcc, pnBase, pStack);
      }
    }

    if (pnResult != pnAcc) {
      BigBuffer_Assign(pnResult, pnAcc);
      pStack->nUsed--;
    }
}

// BigBuffer::SetCount with the reserve and its chunk size expanded in place.
static D2_FORCEINLINE void SBigSetCountExpanded(BigBuffer * pBig, uint32_t nCount) {
    const uint32_t nLength = pBig->nStartWord + nCount;
    if (nLength > pBig->nCount) {
      uint32_t nNeeded = nLength - pBig->nCount;
      nNeeded += pBig->nCount;
      if (nNeeded > pBig->nCapacity) {
        const uint32_t nChunk = pBig->nGrowStep ? pBig->nGrowStep : SBigUiChunkSizeInline(pBig, nNeeded);
        TSFixedArrayUiReallocData(pBig, D2_RoundUp(nNeeded, nChunk));
      }
    }
    pBig->nCount = nLength;
}

// BigBuffer::SetCount with the chunk size read first and computed only when the array has none.
static inline void SBigSetCountChunked(BigBuffer * pBig, uint32_t nCount) {
    uint32_t nLength = pBig->nStartWord + nCount;
    if (nLength > pBig->nCount) {
      uint32_t nNeeded = nLength - pBig->nCount;
      nNeeded += pBig->nCount;
      if (nNeeded > pBig->nCapacity) {
        uint32_t nChunk = pBig->nGrowStep;
        if (!nChunk) {
          nChunk = ((TSGrowableArray<uint32_t>*)pBig)->CalcChunkSize(nNeeded);
        }
        nNeeded = D2_RoundUp(nNeeded, nChunk);
        TSFixedArrayUiReallocData(pBig, nNeeded);
      }
    }
    pBig->nCount = nLength;
}

void __stdcall BigBufferRand(BigBuffer * pnResult, BigBuffer * pnModulus, BigBuffer * pnInput, BigStack * pStack) {
    static uint8_t gbSBigMontgomeryConstant2[8] = { 0x50, 0x46, 0x0, 0x0, 0x69, 0x90, 0x0, 0x0 };
    static uint8_t gbSBigMontgomeryConstant1[8] = { 0xb5, 0x3b, 0x12, 0x1f, 0xe5, 0x55, 0x9a, 0x15 };
    BigBuffer* pnMul = &pStack->aBuffers[pStack->nUsed++];
    BigBuffer* pnShiftTmp = &pStack->aBuffers[pStack->nUsed++];
    BigBuffer* pnQuotient;
    if (pnResult) {
      pnQuotient = pnResult;
    } else {
      pnQuotient = pnResult;
    }
    BigBuffer* pnWork = pnInput;
    if (pnQuotient == pnModulus || pnQuotient == pnWork) {
      pnQuotient = &pStack->aBuffers[pStack->nUsed++];
    }
    if (pnWork == pnModulus) {
      pnWork = &pStack->aBuffers[pStack->nUsed++];
    }

    BigBuffer & tWork = *pnWork;
    TrimLeadingZeros(&tWork);
    BOOL bReseed = BigBuffer_Count(&tWork) < 2;
    SBigSetCountChunked(&tWork, 2);
    if (bReseed) {
      for (uint32_t i = 0; i < _countof(gbSBigMontgomeryConstant1); i++) {
        ((uint8_t*)&SBigRef(&tWork, 0))[i] = gbSBigMontgomeryConstant1[i];
      }
    }

    SBigSetCountChunked(pnMul, 2);
    for (uint32_t i = 0; i < _countof(gbSBigMontgomeryConstant2); i++) {
      ((uint8_t*)&SBigAtExpanded(pnMul, 0))[i] = gbSBigMontgomeryConstant2[i];
    }

    if (pnInput) {
      TrimLeadingZeros(pnModulus);
    } else {
      TrimLeadingZeros(pnModulus);
    }
    SBigSetCountExpanded(pnQuotient, 0);
    uint32_t nBits;
    if (pStack) {
      nBits = BigBuffer_Count(pnModulus) * 32;
    } else {
      nBits = BigBuffer_Count(pnModulus) * 32;
    }
    for (uint32_t k = 0; k < (nBits + 31) / 32; k++, nBits = pStack ? BigBuffer_Count(pnModulus) * 32 : BigBuffer_Count(pnModulus) * 32) {
      BigBufferMul(&tWork, &tWork, pnMul, pStack);
      BigBufferShr(pnShiftTmp, &tWork, 0x10);
      BigBufferAdd(pnShiftTmp, &tWork, &tWork);
      SBigSetCountExpanded(&tWork, 2);
      BigBufferShl(pnQuotient, pnQuotient, 0x20);
      BigBufferAdd(pnQuotient, &tWork, pnQuotient);
      BigBufferShr(pnShiftTmp, &tWork, 0x20);
      BigBufferAdd(pnQuotient, pnShiftTmp, pnQuotient);
    }

    BigBufferDiv(pnShiftTmp, pnQuotient, pnModulus, pStack, pnQuotient);
    if (pnInput != &tWork) {
      TSBaseArrayUiCopy((TSGrowableArray_Ui*)pnInput, tWork.nCount, tWork.pData);
      pnInput->nGrowStep = tWork.nGrowStep;
      pnInput->nStartWord = tWork.nStartWord;
      pStack->nUsed--;
    }
    if (pnResult != pnQuotient) {
      SBigDigitView tView;
      tView.pData = pnQuotient->pData;
      tView.nCount = pnQuotient->nCount;
      TSBaseArrayUiCopy((TSGrowableArray_Ui*)pnResult, tView.nCount, tView.pData);
      pnResult->nGrowStep = pnQuotient->nGrowStep;
      pnResult->nStartWord = pnQuotient->nStartWord;
      pStack->nUsed--;
    }
    pStack->nUsed -= 2;
}

void __stdcall BigBufferSquare(BigBuffer * pnResult, BigBuffer * pnInput, BigStack * pStack) {
    BigBuffer* pnAcc;
    if (pnResult == pnInput) {
      pnAcc = &pStack->aBuffers[pStack->nUsed++];
    } else {
      pnAcc = pnResult;
    }

    SBigSetLengthBoth(pnAcc, pnAcc->nStartWord);
    for (uint32_t i = 0; SBigIsUsedCopied(pnInput, i); i++) {
      uint64_t nCarry = 0;
      uint32_t j;
      for (j = 0; j <= i; j++) {
        const uint32_t nDigit = SBigGetCopied(pnInput, j);
        const uint64_t nProduct = (uint64_t)BigBufferGetWord(pnInput, i) * nDigit;
        const uint32_t k = i + j;
        const uint64_t nSum = SBigAtExpanded(pnAcc, i + j) + nProduct;
        if (j < i) {
          nCarry += nProduct;
        }
        SBigAtExpanded(pnAcc, k) = AccumulatorAddWithCarry(nSum, &nCarry);
      }
      SBigAtExpanded(pnAcc, j + i) = (uint32_t)nCarry;
    }

    if (pnResult != pnAcc) {
      TSBaseArrayUiCopy((TSGrowableArray_Ui*)pnResult, pnAcc->nCount, pnAcc->pData);
      pnResult->nGrowStep = pnAcc->nGrowStep;
      pnResult->nStartWord = pnAcc->nStartWord;
      pStack->nUsed--;
    }
}

void __stdcall SBigDel(BigData * pBigData) {
    if (!pBigData) {
      return;
    }

    pBigData->~BigData();
    SMem::SMemFree(pBigData, "delete", -1, 0);
}

void __stdcall SBigDiv(BigData * pResult, BigData * pBigA, BigData * pBigB) {
    BigStack* pStack = &pResult->sStack;
    BigBufferDiv(&pResult->sPrimary, &pStack->aBuffers[pStack->nUsed++], &pBigB->sPrimary, pStack, &pBigA->sPrimary);
    pStack->nUsed--;
}

void __stdcall SBigGcd(BigData * pResult, BigData * pBigA, BigData * pBigB) {
    BigBufferGcd(&pBigA->sPrimary, &pResult->sStack, &pBigB->sPrimary, &pResult->sPrimary);
}

void __stdcall SBigMod(BigData * pResult, BigData * pBigA, BigData * pBigB) {
    BigStack* pStack = &pResult->sStack;
    BigBufferDiv(&pStack->aBuffers[pStack->nUsed++], &pResult->sPrimary, &pBigB->sPrimary, pStack, &pBigA->sPrimary);
    pStack->nUsed--;
}

void __stdcall SBigMul(BigData * pResult, BigData * pBigA, BigData * pBigB) {
    BigBufferMul(&pResult->sPrimary, &pBigA->sPrimary, &pBigB->sPrimary, &pResult->sStack);
}

void __stdcall SBigMulMod(BigData * pResult, BigData * pBigA, BigData * pBigB, BigData * pModulus) {
    BigBufferMulMod(&pBigB->sPrimary, &pResult->sPrimary, &pBigA->sPrimary, &pModulus->sPrimary, &pResult->sStack);
}

void __stdcall SBigPow(BigData * pResult, BigData * pBigBase, uint32_t nExponent) {
    BigBufferPow(&pResult->sPrimary, &pBigBase->sPrimary, nExponent, &pResult->sStack);
}

void __stdcall SBigRand(BigData * pResult, BigData * pModulus, BigData * pInput) {
    BigBufferRand(&pResult->sPrimary, &pModulus->sPrimary, &pInput->sPrimary, &pResult->sStack);
}

void __stdcall SBigSquare(BigData * pResult, BigData * pBigSrc) {
    BigBufferSquare(&pResult->sPrimary, &pBigSrc->sPrimary, &pResult->sStack);
}

static void __stdcall BigBufferInvMod(BigBuffer * pnResult, BigBuffer * pnModulus, BigStack * pStack, BigBuffer * pnInput) {
    BigBuffer* pnPrev = &pStack->aBuffers[pStack->nUsed++];
    BigBuffer* pnNum = &pStack->aBuffers[pStack->nUsed++];
    BigBuffer* pnDen = &pStack->aBuffers[pStack->nUsed++];
    BigBuffer* pnQuotient = &pStack->aBuffers[pStack->nUsed++];
    BigBuffer* pnRemainder = &pStack->aBuffers[pStack->nUsed++];
    BigBuffer_AssignView(pnNum, pnInput);
    BigBuffer_AssignView(pnDen, pnModulus);
    BigBufferSetOne(pnResult);
    BigBufferSetZero(pnPrev);
    int nSign = 1;
    while (!BigBufferIsZero(pnDen)) {
      BigBufferDiv(pnQuotient, pnRemainder, pnDen, pStack, pnNum);
      BigBufferMul(pnQuotient, pnQuotient, pnPrev, pStack);
      BigBufferAdd(pnResult, pnQuotient, pnQuotient);
      BigBuffer_AssignView(pnResult, pnPrev);
      BigBuffer_AssignView(pnPrev, pnQuotient);
      BigBuffer_AssignView(pnNum, pnDen);
      BigBuffer_AssignView(pnDen, pnRemainder);
      nSign = -nSign;
    }
    if (nSign < 0) {
      BigBufferSub(pnResult, pnModulus, pnResult);
    }
    pStack->nUsed -= 5;
}

// PowMod: *pnResult = pnBase ^ pnExponent mod pnModulus over BigBuffer digits, scanning the exponent two bits
// at a time (square twice, then multiply by apBasePowers[bits] = base, base^2 or base^3) with
// BigBufferMulMod/Square/Div on pStack's scratch buffers.
static void __stdcall BigBufferPowMod(BigBuffer * pnResult, BigBuffer * pnBase, BigBuffer * pnExponent, BigBuffer * pnModulus, BigStack * pStack) {
    TrimLeadingZeros(pnExponent);
    if (!BigBuffer_Count(pnExponent)) {
      BigBufferSetOne(pnResult);
      return;
    }

    BigBuffer* pnQuotient = &pStack->aBuffers[pStack->nUsed++];
    BigBuffer* pnSquare = &pStack->aBuffers[pStack->nUsed++];
    BigBuffer* pnCube = &pStack->aBuffers[pStack->nUsed++];
    BOOL bAliased = pnResult == pnBase || pnResult == pnExponent || pnResult == pnModulus;
    BigBuffer* pnAcc = bAliased ? &pStack->aBuffers[pStack->nUsed++] : pnResult;
    BigBufferMulMod(pnBase, pnSquare, pnBase, pnModulus, pStack);
    BigBufferMulMod(pnBase, pnCube, pnSquare, pnModulus, pStack);
    BigBuffer* apPowers[3] = { pnBase, pnSquare, pnCube };
    BigBufferSetOne(pnAcc);

    uint32_t i = BigBuffer_Count(pnExponent);
    if (BigBuffer_Count(pnExponent)) {
      do {
        i--;
        const uint32_t nEnd = pnExponent->nCount;
        uint32_t dwDigit = BigBuffer_Get(pnExponent, i);
        uint32_t nBits = 32;
        if (i + 1 == nEnd - pnExponent->nStartWord) {
          while (!(dwDigit & 0xC0000000)) {
            dwDigit <<= 2;
            nBits -= 2;
          }
        }
        for (; nBits > 0; nBits -= 2) {
          BigBufferSquare(pnAcc, pnAcc, pStack);
          BigBufferDiv(pnQuotient, pnAcc, pnModulus, pStack, pnAcc);
          BigBufferSquare(pnAcc, pnAcc, pStack);
          BigBufferDiv(pnQuotient, pnAcc, pnModulus, pStack, pnAcc);
          if (dwDigit >> 30) {
            BigBufferMulMod(apPowers[(dwDigit >> 30) - 1], pnAcc, pnAcc, pnModulus, pStack);
          }
          dwDigit <<= 2;
        }
      } while (i);
    }
    if (pnResult != pnAcc) {
      BigBuffer_AssignView(pnResult, pnAcc);
      pStack->nUsed--;
    }
    pStack->nUsed -= 3;
}

void __stdcall SBigInvMod(BigData * pResult, BigData * pInput, BigData * pModulus) {
    BigBufferInvMod(&pResult->sPrimary, &pModulus->sPrimary, &pResult->sStack, &pInput->sPrimary);
}

void __stdcall SBigPowMod(BigData * pResult, BigData * pBase, BigData * pExponent, BigData * pModulus) {
    BigBufferPowMod(&pResult->sPrimary, &pBase->sPrimary, &pExponent->sPrimary, &pModulus->sPrimary, &pResult->sStack);
}

static int32_t __stdcall BigBufferIsPrime(BigStack * pStack, BigBuffer * pnCandidate) {
    static uint32_t gnSBigMillerRabinWitness[1] = { 0x2 };
    static uint32_t gaSBigSmallPrimesTable[171] = {
    0x3,
    0x5,
    0x7,
    0xb,
    0xd,
    0x11,
    0x13,
    0x17,
    0x1d,
    0x1f,
    0x25,
    0x29,
    0x2b,
    0x2f,
    0x35,
    0x3b,
    0x3d,
    0x43,
    0x47,
    0x49,
    0x4f,
    0x53,
    0x59,
    0x61,
    0x65,
    0x67,
    0x6b,
    0x6d,
    0x71,
    0x7f,
    0x83,
    0x89,
    0x8b,
    0x95,
    0x97,
    0x9d,
    0xa3,
    0xa7,
    0xad,
    0xb3,
    0xb5,
    0xbf,
    0xc1,
    0xc5,
    0xc7,
    0xd3,
    0xdf,
    0xe3,
    0xe5,
    0xe9,
    0xef,
    0xf1,
    0xfb,
    0x101,
    0x107,
    0x10d,
    0x10f,
    0x115,
    0x119,
    0x11b,
    0x125,
    0x133,
    0x137,
    0x139,
    0x13d,
    0x14b,
    0x151,
    0x15b,
    0x15d,
    0x161,
    0x167,
    0x16f,
    0x175,
    0x17b,
    0x17f,
    0x185,
    0x18d,
    0x191,
    0x199,
    0x1a3,
    0x1a5,
    0x1af,
    0x1b1,
    0x1b7,
    0x1bb,
    0x1c1,
    0x1c9,
    0x1cd,
    0x1cf,
    0x1d3,
    0x1df,
    0x1e7,
    0x1eb,
    0x1f3,
    0x1f7,
    0x1fd,
    0x209,
    0x20b,
    0x21d,
    0x223,
    0x22d,
    0x233,
    0x239,
    0x23b,
    0x241,
    0x24b,
    0x251,
    0x257,
    0x259,
    0x25f,
    0x265,
    0x269,
    0x26b,
    0x277,
    0x281,
    0x283,
    0x287,
    0x28d,
    0x293,
    0x295,
    0x2a1,
    0x2a5,
    0x2ab,
    0x2b3,
    0x2bd,
    0x2c5,
    0x2cf,
    0x2d7,
    0x2dd,
    0x2e3,
    0x2e7,
    0x2ef,
    0x2f5,
    0x2f9,
    0x301,
    0x305,
    0x313,
    0x31d,
    0x329,
    0x32b,
    0x335,
    0x337,
    0x33b,
    0x33d,
    0x347,
    0x355,
    0x359,
    0x35b,
    0x35f,
    0x36d,
    0x371,
    0x373,
    0x377,
    0x38b,
    0x38f,
    0x397,
    0x3a1,
    0x3a9,
    0x3ad,
    0x3b3,
    0x3b9,
    0x3c7,
    0x3cb,
    0x3d1,
    0x3d7,
    0x3df,
    0x3e5,
    0x3f1,
    0x3f5,
    0x3fb,
    0x3fd
};

    BigBuffer* pnNegOne = &pStack->aBuffers[pStack->nUsed++];
    BigBuffer* pnOddPart = &pStack->aBuffers[pStack->nUsed++];
    BigBuffer* pnWork = &pStack->aBuffers[pStack->nUsed++];
    BigBuffer* pnWitness = &pStack->aBuffers[pStack->nUsed++];
    int bIsProbablePrime = 1;
    TrimLeadingZeros(pnCandidate);
    if (BigBufferIsZero(pnCandidate)) {
      bIsProbablePrime = 0;
    } else {
      const uint32_t nCount = *(const volatile uint32_t*)&pnCandidate->nCount;
      const uint32_t nStart = pnCandidate->nStartWord;
      if (!((nStart < nCount ? pnCandidate->pData[nStart] : 0) & 1)) {
        bIsProbablePrime = 0;
      }
    }
    for (uint32_t i = 0; bIsProbablePrime && i < _countof(gaSBigSmallPrimesTable); i++) {
      // Widened to 64 bits: primes past 32 bits would take the long division.
      uint64_t nPrime = gaSBigSmallPrimesTable[i];
      if (nPrime < 0x100000000ULL) {
        uint32_t nRemainder;
        BigBufferDivUx(&nRemainder, pnCandidate, nPrime, pnWork);
        if (!nRemainder && !BigBufferIsOne(pnWork)) {
          bIsProbablePrime = 0;
        }
      } else {
        BigBufferFromUnsigned((uint32_t)nPrime, pnWitness);
        BigBufferDiv(pnWork, pnOddPart, pnWitness, pStack, pnCandidate);
        if (BigBufferIsZero(pnOddPart) && !BigBufferIsOne(pnWork)) {
          bIsProbablePrime = 0;
        }
      }
    }
    BigBufferSubUi(pnNegOne, pnCandidate, 1);
    BigBuffer_AssignView(pnOddPart, pnNegOne);
    uint32_t nShift = BigBufferFindLowestBit(pnOddPart);
    if (nShift) {
      BigBufferShr(pnOddPart, pnOddPart, nShift);
    }
    for (uint32_t i = 0; bIsProbablePrime && i < 6; i++) {
      BigBufferFromUnsigned(gaSBigSmallPrimesTable[i], pnWitness);
      if (BigBufferCompare(pnWitness, pnCandidate) >= 0) {
        break;
      }
      BigBufferPowMod(pnWork, pnWitness, pnOddPart, pnCandidate, pStack);
      if (!BigBufferIsOne(pnWork)) {
        uint32_t j = 0;
        while (BigBufferCompare(pnWork, pnNegOne)) {
          if (++j == nShift) {
            bIsProbablePrime = 0;
            break;
          }
          BigBufferMulMod(pnWork, pnWork, pnWork, pnCandidate, pStack);
          if (BigBufferIsOne(pnWork)) {
            bIsProbablePrime = 0;
            break;
          }
        }
      }
    }
    for (uint32_t i = 0; bIsProbablePrime && i < 1; i++) {
      BigBufferFromUnsigned(gnSBigMillerRabinWitness[i], pnWitness);
      BigBufferPowMod(pnWork, pnWitness, pnCandidate, pnCandidate, pStack);
      if (BigBufferCompare(pnWork, pnWitness)) {
        bIsProbablePrime = 0;
      }
    }
    pStack->nUsed -= 4;
    return bIsProbablePrime;
}

BOOL __stdcall SBigIsPrime(BigData * pBigNum) {
    return BigBufferIsPrime(&pBigNum->sStack, &pBigNum->sPrimary);
}

static void __stdcall BigBufferFindPrime(int32_t nBitLength, BigBuffer * pnLowerBound, BigBuffer * pnCoprimeWith, BigStack * pStack, BigBuffer * pnPrime) {
    BigBuffer* pnStep = &pStack->aBuffers[pStack->nUsed++];
    BigBuffer* pnLimit = &pStack->aBuffers[pStack->nUsed++];
    BigBuffer* pnGcd = &pStack->aBuffers[pStack->nUsed++];
    BigBufferSet2Exp(nBitLength - 2, pnStep);
    BigBufferSet2Exp(nBitLength - 1, pnLimit);
    BigBufferAdd(pnLimit, pnStep, pnLimit);
    BigBufferDiv(pnGcd, pnPrime, pnStep, pStack, pnLowerBound);
    BigBufferAdd(pnPrime, pnLimit, pnPrime);
    if (BigBufferIsLowestBitClear(pnPrime)) {
      BigBufferAddUi(pnPrime, pnPrime, 1);
    }

    BigBufferAdd(pnLimit, pnStep, pnLimit);
    BigBufferSubUi(pnLimit, pnLimit, 2);
    for (;;) {
      if (BigBufferIsPrime(pStack, pnPrime)) {
        if (BigBufferIsOne(pnCoprimeWith)) {
          break;
        }

        BigBufferSubUi(pnGcd, pnPrime, 1);
        BigBufferGcd(pnGcd, pStack, pnCoprimeWith, pnGcd);
        if (BigBufferIsOne(pnGcd)) {
          break;
        }
      }

      BigBufferAddUi(pnPrime, pnPrime, 2);
      if (BigBufferCompare(pnPrime, pnLimit) > 0) {
        BigBufferSub(pnPrime, pnPrime, pnStep);
      }
    }

    pStack->nUsed -= 3;
}

void __stdcall SBigFindPrime(BigData * pResult, int32_t nBitLength, BigData * pLowerBound, BigData * pCoprimeWith) {
    BigBufferFindPrime(nBitLength, &pLowerBound->sPrimary, &pCoprimeWith->sPrimary, &pResult->sStack, &pResult->sPrimary);
}

BigBuffer * __fastcall TSBaseArrayUcAltConstructor2(BigBuffer * pBitSet) {
    pBitSet->nCapacity = 0;
    pBitSet->nCount = 0;
    pBitSet->pData = 0;
    return pBitSet;
}

BigBuffer * __fastcall TSBaseArrayUcAltConstructor3(BigBuffer * pBitSet) {
    pBitSet->nCapacity = 0;
    pBitSet->nCount = 0;
    pBitSet->pData = 0;
    return pBitSet;
}

BigBuffer * __fastcall TSBaseArrayUcAltConstructor4(BigBuffer * pBitSet) {
    pBitSet->nCapacity = 0;
    pBitSet->nCount = 0;
    pBitSet->pData = 0;
    return pBitSet;
}

BigBuffer * __fastcall TSBaseArrayUcAltConstructor5(BigBuffer * pBitSet) {
    pBitSet->nCapacity = 0;
    pBitSet->nCount = 0;
    pBitSet->pData = 0;
    return pBitSet;
}

BigBuffer * __fastcall TSBaseArrayUcAltConstructor6(BigBuffer * pBitSet) {
    pBitSet->nCapacity = 0;
    pBitSet->nCount = 0;
    pBitSet->pData = 0;
    return pBitSet;
}

BigBuffer * __fastcall TSBaseArrayUcAltConstructor7(BigBuffer * pBitSet) {
    pBitSet->nCapacity = 0;
    pBitSet->nCount = 0;
    pBitSet->pData = 0;
    return pBitSet;
}

BigBuffer * __fastcall TSBaseArrayUcAltConstructor8(BigBuffer * pBitSet) {
    pBitSet->nCapacity = 0;
    pBitSet->nCount = 0;
    pBitSet->pData = 0;
    return pBitSet;
}

BigBuffer * __fastcall TSBaseArrayUcAltConstructor9(BigBuffer * pBitSet) {
    pBitSet->nCapacity = 0;
    pBitSet->nCount = 0;
    pBitSet->pData = 0;
    return pBitSet;
}

} // namespace Storm::Source::SBig