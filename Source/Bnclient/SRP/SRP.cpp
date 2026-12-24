#include "Source/Bnclient/SRP/SRP.h"
#include "Source/Bnclient/BnclientRoot.h"
#include "Source/Bnclient/SRP/SHA.h"
#include "Source/Bnclient/SHA1.h"
#include "Source/Storm/D2Srp.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/Bnclient/net_sid.data.h"

namespace Bnclient::SRP {

// In-place constructor for the SRP context: zeroes bInitialized (+0) and nBytesAvailable.
D2Srp * __fastcall ConstructContext(D2Srp * pSrp) {
    pSrp->bInitialized = 0;
    pSrp->nBytesAvailable = 0;
    return pSrp;
}

// Seeds the SRP random pool. Fills a 12-byte frame run sSeedEntropy {_time32, dwSeed, rand}
// (D2SrpSeedEntropyStrc), calls srand(dwSeed) then rand, SHA1s those 12 bytes into aRandomPoolA, copies the
// 20-byte digest to aRandomPoolB, and clears aOutputBuffer (20 bytes) and nBytesAvailable. The length is the
// record's size, 0xc on a 32-bit target; where the C library's __time32_t is a 64-bit long the record is 16
// bytes, and all of it is hashed.
void __thiscall InitRandomState(D2Srp * pThis, uint32_t dwSeed) {
    D2SrpSeedEntropyStrc sSeedEntropy;
    D2BnSha1ContextStrc aShaCtx;
    _time32(&sSeedEntropy.tTime);
    sSeedEntropy.dwSeed = dwSeed;
    srand(dwSeed);
    sSeedEntropy.nRand = rand();
    SHA1::SHA1Init(&aShaCtx);
    SHA1::SHA1Update(&aShaCtx, &sSeedEntropy, sizeof(sSeedEntropy));
    SHA1::SHA1Final(pThis->aRandomPoolA, &aShaCtx);
    memcpy(pThis->aRandomPoolB, pThis->aRandomPoolA, sizeof(pThis->aRandomPoolB));
    memset(pThis->aOutputBuffer, 0, sizeof(pThis->aOutputBuffer));
    pThis->nBytesAvailable = 0;
}

// The end of D2Srp's aOutputBuffer, the byte the extracted session-key bytes count back from.
// An enumerator, so it is a constant with no storage, as the literal it replaces.
enum { kSrpOutputEnd = offsetof(D2Srp, aOutputBuffer) + sizeof(((D2Srp*)0)->aOutputBuffer) };

void __thiscall ExtractSessionKeyBytes(D2Srp * * pThis, void * pDst, uint32_t nBytes) {
    D2Srp* nSrpBase;
    D2BnSha1ContextStrc aShaCtx;
    if (nBytes) {
      uint32_t nAvail;
      nSrpBase = *pThis;
      nAvail = nSrpBase->nBytesAvailable;
      while (nBytes > nAvail) {
        // The unread tail of aOutputBuffer: its end is 0x48 on x86, 0x54 where the two BigData
        // pointers are 8 bytes.
        memcpy(pDst, (void*)((char*)nSrpBase + (kSrpOutputEnd - nAvail)), nAvail);
        pDst = (void*)((char*)pDst + (*pThis)->nBytesAvailable);
        nBytes -= (*pThis)->nBytesAvailable;
        SHA1::SHA1Init(&aShaCtx);
        SHA1::SHA1Update(&aShaCtx, (*pThis)->aRandomPoolA, 0x14);
        SHA1::SHA1Update(&aShaCtx, (*pThis)->aOutputBuffer, 0x14);
        SHA1::SHA1Update(&aShaCtx, (*pThis)->aRandomPoolB, 0x14);
        SHA1::SHA1Final((*pThis)->aOutputBuffer, &aShaCtx);
        (*pThis)->nBytesAvailable = 0x14;
        nSrpBase = *pThis;
        nAvail = nSrpBase->nBytesAvailable;
      }

      if (nBytes > 0) {
        memcpy(pDst, (void*)((char*)*pThis + (kSrpOutputEnd - (*pThis)->nBytesAvailable)), nBytes);
        (*pThis)->nBytesAvailable -= nBytes;
      }
    }
}

void __thiscall CalcPasswordHash(D2Srp * pSrp, void * pSalt, char * szText1, char * szText2, BigData * * ppPasswordHash) {
    static char * g_pColonSeparator = (char*)":";

    D2BnSha1ContextStrc sha1Ctx;
    uint8_t hashBuf[20];
    SHA1::SHA1Init(&sha1Ctx);
    uint32_t nStrLen = Storm::Source::SSTR::SStrLen(szText1);
    SHA1::SHA1Update(&sha1Ctx, szText1, nStrLen);
    nStrLen = Storm::Source::SSTR::SStrLen(g_pColonSeparator);
    SHA1::SHA1Update(&sha1Ctx, g_pColonSeparator, nStrLen);
    nStrLen = Storm::Source::SSTR::SStrLen(szText2);
    SHA1::SHA1Update(&sha1Ctx, szText2, nStrLen);
    SHA1::SHA1Final(hashBuf, &sha1Ctx);
    SHA1::SHA1Init(&sha1Ctx);
    SHA1::SHA1Update(&sha1Ctx, pSalt, 0x20);
    SHA1::SHA1Update(&sha1Ctx, hashBuf, 0x14);
    SHA1::SHA1Final(hashBuf, &sha1Ctx);
    BigData* nHashResult = SHA::FromBigIntBytes(hashBuf, 0x14);
    *ppPasswordHash = nHashResult;
}

void __thiscall CalcScramblingParam(D2Srp * pThis, BigData * * ppBase, BigData * * ppResult) {
    SHA::BigIntPowMod(*ppResult, pThis->pGenerator, *ppBase, pThis->pModulusN);
}

void __thiscall HashBigNumToU32(D2Srp * pSrp, BigData * * ppBigNum, uint32_t * pdwOut) {
    D2BnSha1ContextStrc sha1Ctx;
    uint8_t bigIntBytes[32];
    uint8_t aHash[20];
    uint32_t nByteLen = SHA::ToBigIntBytes(*ppBigNum, bigIntBytes, 0x20);
    SHA1::SHA1Init(&sha1Ctx);
    SHA1::SHA1Update(&sha1Ctx, bigIntBytes, nByteLen);
    SHA1::SHA1Final(aHash, &sha1Ctx);
    *pdwOut = (uint32_t)((uint32_t)((uint32_t)((uint16_t)(uint8_t)aHash[0] << 8 | (uint16_t)(uint8_t)aHash[1]) << 8 | (uint32_t)(uint8_t)aHash[2]) << 8 | (uint32_t)(uint8_t)aHash[3]);
}

int __thiscall ClientCalcSharedSecret(D2Srp * pSrp, BigData * * pPrivateKey, BigData * * ppServerPublic, BigData * * ppPasswordHash, BigData * * ppSharedSecret) {
    BigData* pExponentBase;
    BigData* pExponent;
    BigData* pBase;
    BigData* pScramblingLocal;
    uint32_t nMultiplierU;
    D2Srp* pThis = pSrp;
    int32_t nCmpResult = SHA::CompareBigInt(*ppServerPublic, pSrp->pModulusN);
    if (nCmpResult >= 0) {
      return 0;
    }

    nCmpResult = SHA::BigIntCompareValue(*ppServerPublic, 0);
    if (!nCmpResult) {
      return 0;
    }

    HashBigNumToU32(pSrp, ppServerPublic, &nMultiplierU);
    if (nMultiplierU) {
      BigData* pScramblingParam;
      pScramblingParam = SHA::BigIntFromUnsigned(0);
      pScramblingLocal = pScramblingParam;
      CalcScramblingParam(pSrp, ppPasswordHash, &pScramblingLocal);
      pExponentBase = SHA::BigIntFromUnsigned(0);
      pExponent = SHA::BigIntFromUnsigned(0);
      nCmpResult = SHA::CompareBigInt(*ppServerPublic, pScramblingParam);
      if (nCmpResult < 0) {
        SHA::BigIntAdd(pExponent, *ppServerPublic, pThis->pModulusN);
        pBase = pExponent;
      } else {
        pBase = *ppServerPublic;
      }

      SHA::BigIntSub(pExponentBase, pBase, pScramblingParam);
      SHA::BigIntMulValue(pExponent, *ppPasswordHash, nMultiplierU);
      SHA::BigIntAdd(pExponent, pExponent, *pPrivateKey);
      SHA::BigIntPowMod(*ppSharedSecret, pExponentBase, pExponent, pThis->pModulusN);
      SHA::BigIntFree(pExponent);
      SHA::BigIntFree(pExponentBase);
      SHA::BigIntFree(pScramblingParam);
      return 1;
    }

    return 0;
}

void __thiscall CalcClientProof(D2Srp * pThis, char * szUsername, void * pSalt, void * pClientPublic, void * pServerPublic, void * pSessionKey, uint8_t * pClientProofOut) {
    D2BnSha1ContextStrc sha1Ctx;
    uint8_t hashG[20];
    uint8_t xorHashNPrime[32];
    uint8_t hashN[20];
    uint32_t nByteLen = SHA::ToBigIntBytes(pThis->pModulusN, xorHashNPrime, 0x20);
    SHA1::SHA1Init(&sha1Ctx);
    SHA1::SHA1Update(&sha1Ctx, xorHashNPrime, nByteLen);
    SHA1::SHA1Final(hashN, &sha1Ctx);
    nByteLen = SHA::ToBigIntBytes(pThis->pGenerator, xorHashNPrime, 0x20);
    SHA1::SHA1Init(&sha1Ctx);
    SHA1::SHA1Update(&sha1Ctx, xorHashNPrime, nByteLen);
    SHA1::SHA1Final(hashG, &sha1Ctx);
    for (int i = 0; i < (int)_countof(hashG); i++) {
      xorHashNPrime[i] = hashG[i] ^ hashN[i];
    }

    SHA1::SHA1Init(&sha1Ctx);
    nByteLen = Storm::Source::SSTR::SStrLen(szUsername);
    SHA1::SHA1Update(&sha1Ctx, szUsername, nByteLen);
    SHA1::SHA1Final(hashN, &sha1Ctx);
    SHA1::SHA1Init(&sha1Ctx);
    SHA1::SHA1Update(&sha1Ctx, xorHashNPrime, 0x14);
    SHA1::SHA1Update(&sha1Ctx, hashN, 0x14);
    SHA1::SHA1Update(&sha1Ctx, pSalt, 0x20);
    SHA1::SHA1Update(&sha1Ctx, pClientPublic, 0x20);
    SHA1::SHA1Update(&sha1Ctx, pServerPublic, 0x20);
    SHA1::SHA1Update(&sha1Ctx, pSessionKey, 0x28);
    SHA1::SHA1Final(pClientProofOut, &sha1Ctx);
}

void __thiscall CalcServerProof(D2Srp * pSrp, void * pClientPublic, void * pClientProof, void * pSessionKey, uint8_t * pHashOut) {
    D2BnSha1ContextStrc sha1Ctx;
    SHA1::SHA1Init(&sha1Ctx);
    SHA1::SHA1Update(&sha1Ctx, pClientPublic, 0x20);
    SHA1::SHA1Update(&sha1Ctx, pClientProof, 0x14);
    SHA1::SHA1Update(&sha1Ctx, pSessionKey, 0x28);
    SHA1::SHA1Final(pHashOut, &sha1Ctx);
}

BOOL __fastcall IsContextInitialized(D2Srp * pSrp) {
    return (uint32_t)(pSrp->bInitialized != 0);
}

D2Srp * * __fastcall CreateContext(D2Srp * * ppSrp) {
    D2Srp* pAllocated = (D2Srp*)Storm::Source::SMem::SMemAlloc(sizeof(D2Srp), ".\\SRP.cpp", 0x157, 0);
    *ppSrp = pAllocated ? ConstructContext(pAllocated) : 0;
    return ppSrp;
}

BOOL __thiscall SetParameters(D2Srp * * ppSrp, uint32_t nGeneratorLen, uint8_t * pGeneratorBytes, uint32_t nModulusLen, uint8_t * pModulusBytes) {
    if ((*ppSrp)->bInitialized) {
      SHA::BigIntFree((*ppSrp)->pModulusN);
      SHA::BigIntFree((*ppSrp)->pGenerator);
    }

    BigData* nBigIntResult = SHA::FromBigIntBytes(pGeneratorBytes, nGeneratorLen);
    (*ppSrp)->pGenerator = nBigIntResult;
    nBigIntResult = SHA::FromBigIntBytes(pModulusBytes, nModulusLen);
    (*ppSrp)->pModulusN = nBigIntResult;
    (*ppSrp)->bInitialized = 1;
    D2Srp* pSrp = *ppSrp;
    BOOL bContextValid = IsContextInitialized(pSrp);
    if (!bContextValid) {
      SHA::BigIntFree(pSrp->pModulusN);
      SHA::BigIntFree((*ppSrp)->pGenerator);
      (*ppSrp)->bInitialized = 0;
      return (*ppSrp)->bInitialized;
    }

    return pSrp->bInitialized;
}

// Seeds the SRP context's random state: loads *ppSrp and calls InitRandomState(pSrp, dwSeed).
void __thiscall SeedRandom(D2Srp * * ppSrp, uint32_t dwSeed) {
    InitRandomState(*ppSrp, dwSeed);
}

void __fastcall FreeParameters(D2Srp * * ppSrp) {
    D2Srp* pSrpCtx = *ppSrp;
    if (pSrpCtx->bInitialized) {
      SHA::BigIntFree(pSrpCtx->pModulusN);
      SHA::BigIntFree((*ppSrp)->pGenerator);
    }

    (*ppSrp)->bInitialized = 0;
}

void __thiscall ClientGenerateVerifier(void * pThis, char * szUsername, uint32_t * szPassword, uint32_t * pSaltOut, void * pVerifierOut) {
    ExtractSessionKeyBytes((D2Srp**)pThis, pSaltOut, 0x20);
    BigData* pPasswordHash;
    CalcPasswordHash(*(D2Srp**)pThis, pSaltOut, szUsername, (char*)szPassword, &pPasswordHash);
    BigData* pVerifier = SHA::BigIntFromUnsigned(0);
    BigData* pVerifierArg = pVerifier;
    CalcScramblingParam(*(D2Srp**)pThis, &pPasswordHash, &pVerifierArg);
    SHA::ToBigIntBytes(pVerifier, (uint8_t*)pVerifierOut, 0x20);
    SHA::BigIntFree(pPasswordHash);
    SHA::BigIntFree(pVerifier);
}

void __thiscall GenerateAccountCredentials(D2Srp * * pThis, D2SrpCredentialsStrc * pCreds, char * szUsername, char * szPassword) {
    Storm::Source::SSTR::SStrCopy(pCreds->szUsername, szUsername, 0x7fffffff);
    Storm::Source::SSTR::SStrCopy(pCreds->szPassword, szPassword, 0x7fffffff);
    ExtractSessionKeyBytes(pThis, pCreds->aClientPrivateKey_a, 0x20);
    BigData* pPasswordHash = SHA::FromBigIntBytes(pCreds->aClientPrivateKey_a, 0x20);
    BigData* pVerifier = SHA::BigIntFromUnsigned(0);
    SHA::BigIntPowMod(pVerifier, (*pThis)->pGenerator, pPasswordHash, (*pThis)->pModulusN);
    SHA::BigIntFree(pPasswordHash);
    SHA::ToBigIntBytes(pVerifier, pCreds->aClientPublicKey_A, 0x20);
    SHA::BigIntFree(pVerifier);
}

BOOL __thiscall ClientKeyExchange(D2Srp * * pThis, D2SrpCredentialsStrc * pContext, void * pSaltBytes, void * pServerPublicBytes) {
    int bSharedSecretOk;
    uint32_t nSecretByteLen;
    BigData* pServerPublicB;
    BigData* pPasswordHash;
    BigData* pSharedSecretOut;
    uint8_t sessionKeyBytes[32];
    void* pSalt = pSaltBytes;
    BigData* pSharedSecret = SHA::FromBigIntBytes(pServerPublicBytes, 0x20);
    BigData* pClientPublicA = pSharedSecret;
    int32_t nCompareResult = SHA::BigIntCompareValue(pSharedSecret, 0);
    if (nCompareResult != 1) {
      SHA::BigIntFree(pSharedSecret);
      return 0;
    }

    CalcPasswordHash(*pThis, pSalt, pContext->szUsername, pContext->szPassword, &pPasswordHash);
    pSharedSecret = SHA::BigIntFromUnsigned(0);
    pSharedSecretOut = pSharedSecret;
    pServerPublicB = SHA::FromBigIntBytes(pContext->aClientPrivateKey_a, 0x20);
    bSharedSecretOk = ClientCalcSharedSecret(*pThis, &pServerPublicB, &pClientPublicA, &pPasswordHash, &pSharedSecretOut);
    SHA::BigIntFree(pServerPublicB);
    SHA::BigIntFree(pClientPublicA);
    SHA::BigIntFree(pPasswordHash);
    if (!bSharedSecretOk) {
      SHA::BigIntFree(pSharedSecret);
      return 0;
    } else {
      nSecretByteLen = SHA::ToBigIntBytes(pSharedSecret, sessionKeyBytes, 0x20);
      SHA::HashWideString(pContext->aSessionKey_K, (char*)sessionKeyBytes, nSecretByteLen);
      SHA::BigIntFree(pSharedSecretOut);
      CalcClientProof(*pThis, pContext->szUsername, pSalt, pContext->aClientPublicKey_A, pServerPublicBytes, pContext->aSessionKey_K, pContext->aClientProof_M1);
      return 1;
    }
}

BOOL __thiscall ClientVerifyServerProof(D2Srp * * pThis, D2SrpCredentialsStrc * pSrpContext, uint8_t * pServerProof) {
    uint8_t computedProofBuf[20];
    CalcServerProof(*pThis, pSrpContext->aClientPublicKey_A, pSrpContext->aClientProof_M1, pSrpContext->aSessionKey_K, computedProofBuf);
    return !memcmp(computedProofBuf, pServerProof, sizeof(computedProofBuf));
}

void __stdcall GlobalInit() {
    CreateContext(&g_pSrpContext);
    atexit(AtexitCleanup);
}

void AtexitCleanup() {
    SrpFreeContext(&g_pSrpContext);
}

} // namespace Bnclient::SRP