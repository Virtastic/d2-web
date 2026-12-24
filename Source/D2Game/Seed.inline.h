#pragma once

#include "Source/D2Game/Seed.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Game::Seed {

#ifndef D2_DEFINED_INLINE_RollBetweenMinAndMax
#define D2_DEFINED_INLINE_RollBetweenMinAndMax
__attribute__((noinline)) inline int32_t __fastcall RollBetweenMinAndMax(D2SeedStrc * pSeed, int32_t nMin, uint32_t nMax) {
    return D2_SeedRollLimited(pSeed, nMax) + nMin;
}
#endif

#ifndef D2_DEFINED_INLINE_RollRange
#define D2_DEFINED_INLINE_RollRange
inline int32_t __fastcall RollRange(D2SeedStrc * pSeed, int32_t nMin, int32_t nMax) {
    uint32_t dSeedResult;
    if (nMax <= nMin) {
      return nMin;
    }

    uint32_t nRangeWidth = nMax - nMin;
    if (nRangeWidth & nRangeWidth - 1) {
      dSeedResult = D2_SeedRoll(pSeed);
      return (int)(dSeedResult % nRangeWidth) + nMin;
    }

    dSeedResult = D2_SeedRoll(pSeed);
    return (nRangeWidth - 1 & dSeedResult) + nMin;
}
#endif

#ifndef D2_DEFINED_INLINE_RollRangeInclusive
#define D2_DEFINED_INLINE_RollRangeInclusive
__attribute__((noinline)) inline int32_t __fastcall RollRangeInclusive(D2SeedStrc * pSeed, int32_t nMinValue, int32_t nMaxValue) {
    if (nMinValue >= nMaxValue) {
      return nMinValue;
    }

    uint32_t nRandResult = D2Common::Seed::RandomRandomNumberSelector(pSeed, nMaxValue - nMinValue + 1);
    return nRandResult + nMinValue;
}
#endif

} // namespace D2Game::Seed