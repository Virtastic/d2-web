#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Storm.h"

// Forward declarations
struct BigData;
struct D2Srp;

#ifndef D2_DEFINED_BigStack
#define D2_DEFINED_BigStack
D2_PACKED_BEGIN struct __attribute__((packed)) BigStack {
    BigBuffer aBuffers[16]; // scratch BigBuffers; BigBufferMul/Div/IsPrime take aBuffers[nUsed] and bump nUsed
    uint32_t nUsed; // index of the next free scratch buffer

    BigStack();
}; D2_PACKED_END

#endif // D2_DEFINED_BigStack
#ifndef D2_DEFINED_D2BnSha1ContextStrc
#define D2_DEFINED_D2BnSha1ContextStrc
struct D2BnSha1ContextStrc {
    uint32_t aState[5];
    uint32_t nBitCountLow;
    uint32_t nBitCountHigh;
    uint8_t abyBlock[64];
};

#endif // D2_DEFINED_D2BnSha1ContextStrc
#ifndef D2_DEFINED_D2SrpCredentialsStrc
#define D2_DEFINED_D2SrpCredentialsStrc
struct D2SrpCredentialsStrc {
    char szUsername[32];
    char szPassword[32]; // wiped with a 0x20 memset after key exchange
    uint8_t aClientPrivateKey_a[32];
    uint8_t aClientPublicKey_A[32];
    uint8_t aSessionKey_K[40];
    uint8_t aClientProof_M1[20];
};

#endif // D2_DEFINED_D2SrpCredentialsStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SrpSeedEntropyStrc {
    __time32_t tTime; // _time32() result
    uint32_t dwSeed; // copy of InitRandomState's dwSeed
    int32_t nRand; // rand() after srand(dwSeed)
}; D2_PACKED_END
static_assert(sizeof(D2SrpSeedEntropyStrc) == 0xC, "InitRandomState hashes the 12-byte seed run");

#ifndef D2_DEFINED_TSGrowableArray_Uc
#define D2_DEFINED_TSGrowableArray_Uc
struct TSGrowableArray_Uc {
    uint32_t nCapacity; // allocated byte capacity
    uint32_t nLen; // current used byte count
    uint8_t * pData; // pointer to byte data
    uint32_t nGrowStep; // capacity grow step (pow2)

    TSGrowableArray_Uc();
    ~TSGrowableArray_Uc();
};

#endif // D2_DEFINED_TSGrowableArray_Uc
namespace Bnclient::SRP {

// In-place constructor for the SRP
// context: zeroes bInitialized (+0) and nBytesAvailable.
struct D2Srp * __fastcall ConstructContext(struct D2Srp * pSrp);
// Seeds the SRP random pool. Fills a 12-byte frame run sSeedEntropy {_time32, dwSeed, rand}
// (D2SrpSeedEntropyStrc), calls srand(dwSeed) then rand, SHA1s those 12 bytes into aRandomPoolA, copies the
// 20-byte digest to aRandomPoolB, and clears aOutputBuffer (20 bytes) and nBytesAvailable.
void __thiscall InitRandomState(struct D2Srp * pThis, uint32_t dwSeed);
void __thiscall ExtractSessionKeyBytes(struct D2Srp * * pThis, void * pDst, uint32_t nBytes);
void __thiscall CalcPasswordHash(struct D2Srp * pSrp, void * pSalt, char * szText1, char * szText2, struct BigData * * ppPasswordHash);
void __thiscall CalcScramblingParam(struct D2Srp * pThis, struct BigData * * ppBase, struct BigData * * ppResult);
void __thiscall HashBigNumToU32(struct D2Srp * pSrp, struct BigData * * ppBigNum, uint32_t * pdwOut);
int __thiscall ClientCalcSharedSecret(struct D2Srp * pSrp, struct BigData * * pPrivateKey, struct BigData * * ppServerPublic, struct BigData * * ppPasswordHash, struct BigData * * ppSharedSecret);
void __thiscall CalcClientProof(struct D2Srp * pThis, char * szUsername, void * pSalt, void * pClientPublic, void * pServerPublic, void * pSessionKey, uint8_t * pClientProofOut);
void __thiscall CalcServerProof(struct D2Srp * pSrp, void * pClientPublic, void * pClientProof, void * pSessionKey, uint8_t * pHashOut);
BOOL __fastcall IsContextInitialized(struct D2Srp * pSrp);
struct D2Srp * * __fastcall CreateContext(struct D2Srp * * ppSrp);
BOOL __thiscall SetParameters(struct D2Srp * * ppSrp, uint32_t nGeneratorLen, uint8_t * pGeneratorBytes, uint32_t nModulusLen, uint8_t * pModulusBytes);
// Seeds the SRP context's random state: loads *ppSrp and calls InitRandomState(pSrp, dwSeed).
void __thiscall SeedRandom(struct D2Srp * * ppSrp, uint32_t dwSeed);
void __fastcall FreeParameters(struct D2Srp * * ppSrp);
void __thiscall ClientGenerateVerifier(void * pThis, char * szUsername, uint32_t * szPassword, uint32_t * pSaltOut, void * pVerifierOut);
void __thiscall GenerateAccountCredentials(struct D2Srp * * pThis, struct D2SrpCredentialsStrc * pCreds, char * szUsername, char * szPassword);
BOOL __thiscall ClientKeyExchange(struct D2Srp * * pThis, struct D2SrpCredentialsStrc * pContext, void * pSaltBytes, void * pServerPublicBytes);
BOOL __thiscall ClientVerifyServerProof(struct D2Srp * * pThis, struct D2SrpCredentialsStrc * pSrpContext, uint8_t * pServerProof);
void __stdcall GlobalInit();
void AtexitCleanup();
// 1 internal function (defined in .cpp)

} // namespace Bnclient::SRP