#pragma once

#include "Source/Storm/Source/SSignature.h"
#include "Source/Storm/Storm.h"
#include "Source/D2Headers/d2_platform.h"

namespace Storm::Source::SSignature {

struct SBigScoped {
    BigData* pBig;

    SBigScoped() {
      SBig::SBigNew(&pBig);
    }

    ~SBigScoped() {
      SBig::SBigDel(pBig);
    }

    void FromBinary(void * pBytes, uint32_t nByteCount) {
      SBig::SBigFromBinary(pBig, pBytes, nByteCount);
    }

    SBigScoped& PowMod(SBigScoped& tBase, SBigScoped& tExponent, SBigScoped& tModulus) {
      SBig::SBigPowMod(pBig, tBase.pBig, tExponent.pBig, tModulus.pBig);
      return *this;
    }

    uint8_t* ToBinaryZeroPadded(uint8_t * pOutBuf, uint32_t nBufLen) {
      uint32_t nWritten;
      SBig::SBigToBinaryBuffer(pBig, pOutBuf, nBufLen, &nWritten);
      if (nWritten < nBufLen) {
        SMem::SMemZero(pOutBuf + nWritten, nBufLen - nWritten);
      }

      return pOutBuf;
    }
};

struct RsaKey {
    SBigScoped tModulus;
    SBigScoped tExponent;
};

} // namespace Storm::Source::SSignature