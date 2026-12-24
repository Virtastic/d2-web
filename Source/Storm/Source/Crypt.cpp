// RSA and SHA-1 for the signatures of archives.

#include "Source/Storm/Source/SSignature.h"
#include "Source/Fog/Debug.h"
#include "Source/Storm/D2Srp.h"
#include "Source/Storm/Source/SBig.h"
#include "Source/Storm/Source/SLog.h"
#include "Source/Storm/Source/SMem.h"
#include "Source/Storm/3rdparty/zlib/deflate.h"
#include "Source/Storm/H/stpl.h"
#include "Source/Storm/Source/SCMD.h"
#include "Source/Storm/Source/SComp.h"
#include "Source/Storm/Source/SErr.h"
#include "Source/Storm/Source/SFile.h"
#include "Source/Storm/Source/SMem.h"
#include "Source/Storm/Storm.globals.h"
#include "Source/Storm/StormRoot.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Source/SSignature.inline.h"

namespace Storm::Source::SSignature {

// Rotates a word left.
inline uint32_t __fastcall SHA1Rotl(uint32_t nValue, int nBits) {
    return _rotl(nValue, nBits);
}

// CONFIRMED CORRECT as to operation and ordering - one of the few Storm names in this database that survived
// checking. Body: E += rol(A,5) + ((~B & D) | (B & C)) + 0x5A827999 + W; B = rol(B,30). That is Ch with K1,
// i.e. SHA-1 rounds 0..19.
inline void __fastcall SHA1Round1(uint32_t nA, uint32_t * pnB, uint32_t nC, uint32_t nD, uint32_t * pnE, uint32_t * pnW) {
    *pnE += SHA1Rotl(nA, 5) + ((*pnB & nC) | (~*pnB & nD)) + *pnW + 0x5a827999;
    *pnB = SHA1Rotl(*pnB, 30);
    *pnW = 0;
}

// E += rol(A,5) + (B ^ C ^ D) + 0x6ED9EBA1 + W - Parity with K2, SHA-1 rounds 20..39.
inline void __fastcall SHA1Round2(uint32_t nA, uint32_t * pnB, uint32_t nC, uint32_t nD, uint32_t * pnE, uint32_t * pnW) {
    *pnE += SHA1Rotl(nA, 5) + (*pnB ^ nC ^ nD) + *pnW + 0x6ed9eba1;
    *pnB = SHA1Rotl(*pnB, 30);
    *pnW = 0;
}

// E += rol(A,5) + ((B & C) | (B & D) | (C & D)) + 0x8F1BBCDC + W - Maj with K3, SHA-1 rounds 40..59.
inline void __fastcall SHA1Round3(uint32_t nA, uint32_t * pnB, uint32_t nC, uint32_t nD, uint32_t * pnE, uint32_t * pnW) {
    *pnE += SHA1Rotl(nA, 5) + ((*pnB & nC) | (*pnB & nD) | (nC & nD)) + *pnW + 0x8f1bbcdc;
    *pnB = SHA1Rotl(*pnB, 30);
    *pnW = 0;
}

// E += rol(A,5) + (B ^ C ^ D) + 0xCA62C1D6 + W - Parity with K4, SHA-1 rounds 60..79.
inline void __fastcall SHA1Round4(uint32_t nA, uint32_t * pnB, uint32_t nC, uint32_t nD, uint32_t * pnE, uint32_t * pnW) {
    *pnE += SHA1Rotl(nA, 5) + (*pnB ^ nC ^ nD) + *pnW + 0xca62c1d6;
    *pnB = SHA1Rotl(*pnB, 30);
    *pnW = 0;
}

// Loads a big-endian 32-bit word.
inline void __fastcall LoadBigEndian32(uint32_t * pValue, uint8_t * pBytes) {
    *pValue = (((pBytes[0] << 8 | pBytes[1]) << 8 | pBytes[2]) << 8) | pBytes[3];
}

// SHA-1 cryptographic hash transform. Processes 512-bit message block in 80 rounds (4 phases with different
// functions). Updates 5 hash state variables (A,B,C,D,E). NOT part of SBig: it is a client of SBig's file,
// not a member; module fixed to SSignature.
void __fastcall Sha1Pump(uint32_t * pHashState, uint8_t * pBuffer) {
    uint32_t aW[80];
    int i;
    for (i = 0; i < 16; i++) {
      LoadBigEndian32(&aW[i], pBuffer);
      pBuffer += sizeof(uint32_t);
    }
    do {
      aW[i] = SHA1Rotl(aW[i - 3] ^ aW[i - 8] ^ aW[i - 14] ^ aW[i - 16], 1);
    } while (++i < 80);

    uint32_t nA = pHashState[0];
    uint32_t nB = pHashState[1];
    uint32_t nC = pHashState[2];
    uint32_t nD = pHashState[3];
    uint32_t nE = pHashState[4];
    i = 0;
    do {
      SHA1Round1(nA, &nB, nC, nD, &nE, &aW[i]);
      SHA1Round1(nE, &nA, nB, nC, &nD, &aW[i + 1]);
      SHA1Round1(nD, &nE, nA, nB, &nC, &aW[i + 2]);
      SHA1Round1(nC, &nD, nE, nA, &nB, &aW[i + 3]);
      SHA1Round1(nB, &nC, nD, nE, &nA, &aW[i + 4]);
      i += 5;
    } while (i < 20);
    do {
      SHA1Round2(nA, &nB, nC, nD, &nE, &aW[i]);
      SHA1Round2(nE, &nA, nB, nC, &nD, &aW[i + 1]);
      SHA1Round2(nD, &nE, nA, nB, &nC, &aW[i + 2]);
      SHA1Round2(nC, &nD, nE, nA, &nB, &aW[i + 3]);
      SHA1Round2(nB, &nC, nD, nE, &nA, &aW[i + 4]);
      i += 5;
    } while (i < 40);
    do {
      SHA1Round3(nA, &nB, nC, nD, &nE, &aW[i]);
      SHA1Round3(nE, &nA, nB, nC, &nD, &aW[i + 1]);
      SHA1Round3(nD, &nE, nA, nB, &nC, &aW[i + 2]);
      SHA1Round3(nC, &nD, nE, nA, &nB, &aW[i + 3]);
      SHA1Round3(nB, &nC, nD, nE, &nA, &aW[i + 4]);
      i += 5;
    } while (i < 60);
    do {
      SHA1Round4(nA, &nB, nC, nD, &nE, &aW[i]);
      SHA1Round4(nE, &nA, nB, nC, &nD, &aW[i + 1]);
      SHA1Round4(nD, &nE, nA, nB, &nC, &aW[i + 2]);
      SHA1Round4(nC, &nD, nE, nA, &nB, &aW[i + 3]);
      SHA1Round4(nB, &nC, nD, nE, &nA, &aW[i + 4]);
      i += 5;
    } while (i < 80);

    pHashState[0] += nA;
    pHashState[1] += nB;
    pHashState[2] += nC;
    pHashState[3] += nD;
    pHashState[4] += nE;
}

// Storm SBig SHA-1 implementation - init, update, and finalize functions
// SHA-1 confirmed by constant, not by name.
void __fastcall Sha1Init(D2Sha1ContextStrc * pCtx) {
    pCtx->qwBitCount = 0;
    pCtx->aState[0] = 0x67452301;
    pCtx->aState[1] = 0xefcdab89;
    pCtx->aState[2] = 0x98badcfe;
    pCtx->aState[3] = 0x10325476;
    pCtx->aState[4] = 0xc3d2e1f0;
}

// Storm SBig SHA-1 implementation - init, update, and finalize functions
void __thiscall Sha1Append(D2Sha1ContextStrc * pCtx, uint8_t * pData, uint32_t nLen) {
    uint32_t nBufIndex = (uint32_t)pCtx->qwBitCount >> 3 & 0x3f;
    pCtx->qwBitCount += (uint64_t)nLen << 3;
    if (nBufIndex) {
      nLen += nBufIndex;
      pData -= nBufIndex;
      if (nLen >= sizeof(pCtx->aBuffer)) {
        for (; nBufIndex < sizeof(pCtx->aBuffer); nBufIndex++) {
          pCtx->aBuffer[nBufIndex] = pData[nBufIndex];
        }

        Sha1Pump(pCtx->aState, pCtx->aBuffer);
        nLen -= sizeof(pCtx->aBuffer);
        pData += sizeof(pCtx->aBuffer);
        nBufIndex = 0;
      }
    }

    while (nLen >= sizeof(pCtx->aBuffer)) {
      Sha1Pump(pCtx->aState, pData);
      nLen -= sizeof(pCtx->aBuffer);
      pData += sizeof(pCtx->aBuffer);
    }

    for (; nBufIndex < nLen; nBufIndex++) {
      pCtx->aBuffer[nBufIndex] = pData[nBufIndex];
    }
}

// Storm SBig SHA-1 implementation - init, update, and finalize functions
void __thiscall Sha1Finalize(D2Sha1ContextStrc * pCtx, uint8_t * pDigest) {
    static uint8_t gaSha1PaddingBlock[64] = {
    0x80,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0
};

    uint8_t abyBitLength[8];
    uint64_t qwBitCount = pCtx->qwBitCount;
    for (int nByte = sizeof(abyBitLength) - 1; nByte >= 0; nByte--) {
      abyBitLength[nByte] = (uint8_t)qwBitCount;
      qwBitCount >>= 8;
    }

    Sha1Append(pCtx, gaSha1PaddingBlock, (0x37 - ((uint32_t)pCtx->qwBitCount >> 3) & 0x3f) + 1);
    Sha1Append(pCtx, abyBitLength, 8);
    for (int nWord = 0; nWord < (int)_countof(pCtx->aState); nWord++) {
      uint32_t dwStateWord = pCtx->aState[nWord];
      for (int nByte = 3; nByte >= 0; nByte--) {
        pDigest[nWord * 4 + nByte] = (uint8_t)dwStateWord;
        dwStateWord >>= 8;
      }
    }
}

// So the object is a pair of BigBuffer handles at +0 and +4. ppKey[0] is the modulus and ppKey[1] the
// exponent: CryptRSAProcess calls SBigPowMod(out, in, ppKey[1], ppKey[0]). SSignatureGenerate passes one
// modulus with its private then its public exponent, so neither pair is 'public' or 'private' as a whole.
void __thiscall CryptRSAPrepare(BigData * * ppKey, void * pModulusBytes, uint32_t nModulusLen, void * pExponentBytes, uint32_t nExponentLen) {
    SBig::SBigFromBinary(*ppKey, pModulusBytes, nModulusLen);
    SBig::SBigFromBinary(ppKey[1], pExponentBytes, nExponentLen);
}

// Crypt::RSA::Process: one RSA operation in place on nDataLen bytes at pData. Loads the bytes into a BigData,
// computes SBigPowMod(out, in, ppKey[1] exponent, ppKey[0] modulus), writes the result back with
// SBigToBinaryBuffer and zero-fills any shorter tail; used for both signing (SSignatureGenerate) and
// verifying (VerifyStreamFinish).
void __thiscall CryptRSAProcess(BigData * * ppKey, uint8_t * pData, uint32_t nDataLen) {
    RsaKey* pKey = (RsaKey*)ppKey;
    SBigScoped tInput;
    tInput.FromBinary(pData, nDataLen);
    SBigScoped tResult;
    tResult.PowMod(tInput, pKey->tExponent, pKey->tModulus);
    tResult.ToBinaryZeroPadded(pData, nDataLen);
}

} // namespace Storm::Source::SSignature
