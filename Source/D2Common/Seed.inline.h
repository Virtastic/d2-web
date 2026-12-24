#pragma once

#include "Source/D2Common/Seed.h"
#include "Source/D2Common/D2SeedStrc.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Common::Seed {

#ifndef D2_DEFINED_INLINE_UnitGetModuloFromSeed
#define D2_DEFINED_INLINE_UnitGetModuloFromSeed
__attribute__((noinline)) inline uint32_t __fastcall UnitGetModuloFromSeed(D2SeedStrc * pSeed, uint32_t nModulo) {
    if ((int)nModulo <= 0) {
      return 0;
    }
    if (nModulo & nModulo - 1) {
      return D2_SeedRoll(pSeed) % nModulo;
    }

    return nModulo - 1 & D2_SeedRoll(pSeed);
}
#endif

#ifndef D2_DEFINED_INLINE_RandomRandomNumberSelector
#define D2_DEFINED_INLINE_RandomRandomNumberSelector
__attribute__((noinline)) inline uint32_t __fastcall RandomRandomNumberSelector(D2SeedStrc * pSeed, uint32_t nModulo) {
#ifdef D2_SEED_SELECTOR_LIMITED_ROLL
    return D2_SeedRollLimited(pSeed, (int)nModulo);
#else
    uint32_t nSeedRoll;
    if ((int)nModulo <= 0) {
      return 0;
    }
    if (nModulo & nModulo - 1) {
      nSeedRoll = D2_SeedRoll(pSeed);
      return (uint32_t)(nSeedRoll % nModulo);
    }

    nSeedRoll = D2_SeedRoll(pSeed);
    return nModulo - 1 & nSeedRoll;
#endif
}
#endif

} // namespace D2Common::Seed