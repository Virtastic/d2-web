#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SeedStrc;

namespace D2Common::Seed {

__attribute__((noinline)) inline uint32_t __fastcall UnitGetModuloFromSeed(struct D2SeedStrc * pSeed, uint32_t nModulo);
__attribute__((noinline)) inline uint32_t __fastcall RandomRandomNumberSelector(struct D2SeedStrc * pSeed, uint32_t nModulo);
uint32_t __fastcall RngGetRandomInRange(struct D2SeedStrc * pSeed, int32_t nMax);
uint32_t __fastcall GenerateRandomSeed(int32_t nSeedOffset);
void __fastcall InitDefault(struct D2SeedStrc * pSeed);
void __fastcall InitSeedParam666(struct D2SeedStrc * pSeed, int32_t nInitSeed);
uint32_t __fastcall GetSeedSeedLow2(struct D2SeedStrc * pSeed);
void __fastcall SetSeed(struct D2SeedStrc * pSeed, uint32_t nSeedLow, uint32_t nSeedHigh);
void __fastcall GetSeed(struct D2SeedStrc * pSeed, uint32_t * nSeedLow, uint32_t * nSeedHigh);
// 1 internal function (defined in .cpp)

} // namespace D2Common::Seed