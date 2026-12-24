// BigBufferMul, the schoolbook product of two bignums, in a file of its own with BigBufferGetWord.

#include "Source/Storm/Source/SBig.h"
#include "Source/Storm/D2Srp.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Source/SSystem.h"

namespace Storm::Source::SBig {

// TSGrowableArray as SBig.cpp declares it.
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

// BigBuffer as Storm's container templates see it, with their inline members: the digit array
// {alloc, count, data, chunk}, its count a one-field struct, then the start offset.
struct SBigMulCount {
    uint32_t n;
};

D2_PACKED_BEGIN struct __attribute__((packed)) SBigMulDigits {
    uint32_t nCapacity;
    SBigMulCount tCount;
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
            uint32_t nChunk = nGrowStep ? nGrowStep : ((TSGrowableArray<uint32_t>*)this)->CalcChunkSize(nCount);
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

struct SBigMulNum {
    SBigMulDigits tDigits;
    uint32_t nStart;

    BOOL InRange(uint32_t nIndex) const {
        return nStart + nIndex < tDigits.tCount.n;
    }
    BOOL IsUsed(uint32_t nIndex) const {
        const SBigMulCount tCount = tDigits.tCount;
        return nIndex + nStart < tCount.n;
    }
    uint32_t operator[](uint32_t nIndex) const {
        return InRange(nIndex) ? tDigits.pData[nStart + nIndex] : 0;
    }
    D2_FORCEINLINE uint32_t & operator[](uint32_t nIndex) {
        tDigits.GrowToFit(nStart + nIndex, TRUE);
        return tDigits.pData[nStart + nIndex];
    }
    void SetCount(uint32_t nCount) {
        tDigits.SetCount(nStart + nCount);
    }
};

struct SBigMulStack {
    SBigMulNum aNums[16];
    uint32_t nUsed;

    SBigMulNum & Alloc() {
        return aNums[nUsed++];
    }
    SBigMulNum & MakeDistinct(SBigMulNum & tOrig, BOOL bRequired) {
        return bRequired ? Alloc() : tOrig;
    }
};

// the digit array is packed so that a 64-bit target adds no tail padding before the start offset
static_assert(sizeof(SBigMulNum) == sizeof(BigBuffer) && offsetof(SBigMulNum, nStart) == offsetof(BigBuffer, nStartWord), "SBigMulNum is a view of BigBuffer");
static_assert(sizeof(SBigMulStack) == sizeof(BigStack) && offsetof(SBigMulStack, nUsed) == offsetof(BigStack, nUsed), "SBigMulStack is a view of BigStack");

// In SBig.cpp its callers see only the declaration.
__attribute__((noinline)) uint32_t __thiscall BigBufferGetWord(BigBuffer * pThis, int32_t nOffset) {
    if (pThis->nStartWord + nOffset < pThis->nCount) {
      return pThis->pData[pThis->nStartWord + nOffset];
    }

    return 0;
}

// The 64-bit accumulator, handing out its low limb and keeping the carry.
struct SBigMulAccum {
    uint64_t n;

    uint32_t LowPart() {
        uint32_t nLow = (uint32_t)n;
        n >>= 32;
        return nLow;
    }
};

// A view of a digit array: its data and its count.
struct SBigMulView {
    uint32_t * pData;
    uint32_t nCount;
};

void __stdcall BigBufferMul(BigBuffer * pnResult, BigBuffer * pnA, BigBuffer * pnB, BigStack * pStack) {
    SBigMulStack * pScratch = (SBigMulStack*)pStack;
    SBigMulNum & tResult = *(SBigMulNum*)pnResult;
    const SBigMulNum & tLhs = *(const SBigMulNum*)pnA;
    const SBigMulNum & tRhs = *(const SBigMulNum*)pnB;
    SBigMulNum & tAcc = pScratch->MakeDistinct(tResult, &tResult == &tLhs || &tResult == &tRhs);

    tAcc.SetCount(0);

    int32_t i = 0;
    for (; tLhs.IsUsed(i); i++) {
      SBigMulAccum tData;
      tData.n = 0;
      int32_t j = 0;
      for (; tRhs.IsUsed(j); j++) {
        tData.n += (uint64_t)BigBufferGetWord(pnA, i) * tRhs[j] + tAcc[i + j];
        tAcc[i + j] = tData.LowPart();
      }
      tAcc[i + j] = tData.LowPart();
    }

    if (&tResult != &tAcc) {
      SBigMulView tView;
      tView.pData = tAcc.tDigits.pData;
      tView.nCount = tAcc.tDigits.tCount.n;
      TSBaseArrayUiCopy((TSGrowableArray_Ui*)pnResult, tView.nCount, tView.pData);
      tResult.tDigits.nGrowStep = tAcc.tDigits.nGrowStep;
      tResult.nStart = tAcc.nStart;
      pScratch->nUsed--;
    }
}

} // namespace Storm::Source::SBig
