#include "Source/Bnclient/SRP/SHA.h"
#include "Source/Bnclient/SHA1.h"
#include "Source/Bnclient/SRP/SRP.h"
#include "Source/D2Headers/d2_platform.h"

namespace Bnclient::SHA1 {

void __fastcall SHA1Init(D2BnSha1ContextStrc * context) {
    /* SHA1 initialization constants */
    context->aState[0] = 0x67452301;
    context->aState[1] = 0xEFCDAB89;
    context->aState[2] = 0x98BADCFE;
    context->aState[3] = 0x10325476;
    context->aState[4] = 0xC3D2E1F0;
    context->nBitCountLow = context->nBitCountHigh = 0;
}

} // namespace Bnclient::SHA1

namespace Bnclient::SHA {

uint8_t * __fastcall HashWideString(uint8_t * pHashOut, char * pWideStr, int32_t nLength) {
    uint32_t i;
    uint32_t nHalfLen;
    uint8_t* pTmpBuf;
    uint8_t aHashBuf[20];
    D2BnSha1ContextStrc shaCtx;
    do {
      if (*pWideStr != '\0') {
        break;
      }

      pWideStr++;
    } while (--nLength);

    if (nLength & 1) {
      pWideStr++;
      nLength--;
    }

    nHalfLen = (uint32_t)nLength >> 1;
    pTmpBuf = (uint8_t*)Storm::Source::SMem::SMemAlloc(nHalfLen, ".\\SHA.cpp", 200, 0);
    if (!pTmpBuf) {
      return nullptr;
    }

    for (i = 0; i < nHalfLen; i++) {
      pTmpBuf[i] = pWideStr[i * 2];
    }
    SHA1::SHA1Init(&shaCtx);
    SHA1::SHA1Update(&shaCtx, pTmpBuf, nHalfLen);
    SHA1::SHA1Final(aHashBuf, &shaCtx);
    for (i = 0; i < sizeof(aHashBuf); i++) {
      pHashOut[i * 2] = aHashBuf[i];
    }

    for (i = 0; i < nHalfLen; i++) {
      pTmpBuf[i] = pWideStr[i * 2 + 1];
    }
    SHA1::SHA1Init(&shaCtx);
    SHA1::SHA1Update(&shaCtx, pTmpBuf, nHalfLen);
    SHA1::SHA1Final(aHashBuf, &shaCtx);
    for (i = 0; i < sizeof(aHashBuf); i++) {
      pHashOut[i * 2 + 1] = aHashBuf[i];
    }

    Storm::Source::SMem::SMemFree(pTmpBuf, ".\\SHA.cpp", 0xef, 0);
    return pHashOut;
}

BigData * __fastcall BigIntFromUnsigned(uint32_t nValue) {
    BigData* pNewBigInt;
    Storm::Source::SBig::SBigNew(&pNewBigInt);
    Storm::Source::SBig::SBigFromUnsigned(pNewBigInt, nValue);
    return pNewBigInt;
}

BigData * __fastcall FromBigIntBytes(void * pData, uint32_t nByteCount) {
    BigData* pNewBigInt;
    Storm::Source::SBig::SBigNew(&pNewBigInt);
    Storm::Source::SBig::SBigFromBinary(pNewBigInt, pData, nByteCount);
    return pNewBigInt;
}

uint32_t __fastcall ToBigIntBytes(BigData * pBigNum, uint8_t * pOutBuf, uint32_t nBufSize) {
    uint32_t nWritten;
    Storm::Source::SBig::SBigToBinaryBuffer(pBigNum, pOutBuf, nBufSize, &nWritten);
    if (nWritten < nBufSize) {
      Storm::Source::SMem::SMemZero(pOutBuf + nWritten, nBufSize - nWritten);
    }

    return nWritten;
}

int32_t __fastcall CompareBigInt(BigData * pBigA, BigData * pBigB) {
    int32_t nCmpResult = Storm::Source::SBig::CompareBigBuffersForSha1(pBigA, pBigB);
    return nCmpResult;
}

// Compares pBigInt with the unsigned dwValue: builds a temporary BigData from dwValue (SBigNew +
// SBigFromUnsigned), returns CompareBigBuffersForSha1(pBigInt, tmp) and frees the temporary.
int32_t __fastcall BigIntCompareValue(BigData * pBigInt, uint32_t dwValue) {
    BigData* pTmpBigInt;
    Storm::Source::SBig::SBigNew(&pTmpBigInt);
    Storm::Source::SBig::SBigFromUnsigned(pTmpBigInt, dwValue);
    int32_t nCompare = Storm::Source::SBig::CompareBigBuffersForSha1(pBigInt, pTmpBigInt);
    Storm::Source::SBig::SBigDel(pTmpBigInt);
    return nCompare;
}

void __fastcall BigIntAdd(BigData * pResult, BigData * pBigA, BigData * pBigB) {
    Storm::Source::SBig::SBigAdd(pResult, pBigA, pBigB);
}

void __fastcall BigIntSub(BigData * pResult, BigData * pBigIntA, BigData * pBigIntB) {
    Storm::Source::SBig::SBigSub(pResult, pBigIntA, pBigIntB);
}

void __fastcall BigIntMulValue(BigData * pResult, BigData * pBigA, uint32_t dwValue) {
    BigData* pTmpBigInt;
    Storm::Source::SBig::SBigNew(&pTmpBigInt);
    Storm::Source::SBig::SBigFromUnsigned(pTmpBigInt, dwValue);
    Storm::Source::SBig::SBigMul(pResult, pBigA, pTmpBigInt);
    Storm::Source::SBig::SBigDel(pTmpBigInt);
}

void __fastcall BigIntPowMod(BigData * pResult, BigData * pBase, BigData * pExponent, BigData * pModulus) {
    Storm::Source::SBig::SBigPowMod(pResult, pBase, pExponent, pModulus);
}

void __fastcall BigIntFree(BigData * pBigData) {
    Storm::Source::SBig::SBigDel(pBigData);
}

} // namespace Bnclient::SHA