#include "Source/D2Common/Seed.h"
#include "Source/D2Common/D2SeedStrc.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Common::Seed {

uint32_t __fastcall RngGetRandomInRange(D2SeedStrc * pSeed, int32_t nMax) {
    uint32_t lSeedNext = D2_SeedRoll(pSeed);
    return nMax - 1U & lSeedNext;
}

uint32_t __fastcall GenerateRandomSeed(int32_t nSeedOffset) {
    __time32_t tTime = _time32(nullptr);
    DWORD dwTickCount = GetTickCount();
    return (((dwTickCount + tTime + nSeedOffset) * 0x19660d + 0x3c6ef35f) * 0x19660d + 0x3c6ef35f) * 0x19660d + 0x3c6ef35f & 0x7fffffff;
}

void __fastcall InitDefault(D2SeedStrc * pSeed) {
    pSeed->nSeedLow = 1;
    pSeed->nSeedHigh = 0x29a;
}

void __fastcall InitSeedParam666(D2SeedStrc * pSeed, int32_t nInitSeed) {
    pSeed->nSeedLow = nInitSeed;
    pSeed->nSeedHigh = 666;
}

uint32_t __fastcall GetSeedSeedLow2(D2SeedStrc * pSeed) {
    return pSeed->nSeedLow;
}

void __fastcall SetSeed(D2SeedStrc * pSeed, uint32_t nSeedLow, uint32_t nSeedHigh) {
    pSeed->nSeedLow = nSeedLow;
    pSeed->nSeedHigh = nSeedHigh;
}

void __fastcall GetSeed(D2SeedStrc * pSeed, uint32_t * nSeedLow, uint32_t * nSeedHigh) {
    *nSeedLow = pSeed->nSeedLow;
    *nSeedHigh = pSeed->nSeedHigh;
}

} // namespace D2Common::Seed