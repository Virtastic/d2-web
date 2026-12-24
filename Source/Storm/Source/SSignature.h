#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct BigData;
struct EHExceptionRecord;
struct EHRegistrationNode;
typedef int _EXCEPTION_DISPOSITION;
struct _CONTEXT;

#ifndef D2_DEFINED_D2Sha1ContextStrc
#define D2_DEFINED_D2Sha1ContextStrc
struct D2Sha1ContextStrc {
    uint64_t qwBitCount; // message length in bits; Sha1Append adds to it with add/adc
    uint32_t aState[5]; // H0..H4; Sha1Init stores 0x67452301..0xc3d2e1f0
    uint8_t aBuffer[64]; // partial 64-byte block, filled by Sha1Append
    uint32_t dwUnknown5C;
};

#endif // D2_DEFINED_D2Sha1ContextStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SsigContextStrc {
    uint32_t nModulusLen; // RSA modulus length in bytes, also the signature length; Finish passes it to CryptRSAPrepare as nModulusLen
    uint32_t nExponentLen; // RSA public exponent length in bytes; Finish passes it to CryptRSAPrepare as nExponentLen
    uint32_t nBytesBuffered; // bytes currently in pDataBuffer
    uint32_t nBufferSize; // allocated buffer size == nModulusLen+4 ("SIGN" magic + signature); returned by VerifyStreamGetSignatureLength
    uint8_t * pDataBuffer; // rolling data window; SMemAlloc'd
    uint8_t field_0x14;
    uint8_t field_0x15;
    uint8_t field_0x16;
    uint8_t field_0x17;
    D2Sha1ContextStrc sSha1; // SHA-1 context
}; D2_PACKED_END

namespace Storm::Source::SSignature {

// Storm SBig SHA-1 implementation - init, update, and finalize functions
// SHA-1 confirmed by constant, not by name.
void __fastcall Sha1Init(struct D2Sha1ContextStrc * pCtx);
// Storm SBig SHA-1 implementation - init, update, and finalize functions
void __thiscall Sha1Append(struct D2Sha1ContextStrc * pCtx, uint8_t * pData, uint32_t nLen);
// Storm SBig SHA-1 implementation - init, update, and finalize functions
void __thiscall Sha1Finalize(struct D2Sha1ContextStrc * pCtx, uint8_t * pDigest);
// Allocates the 0x78-byte verify-stream context and a nModulusLen+4 data buffer, and inits the embedded Sha1.
void __fastcall VerifyStreamBegin(struct D2SsigContextStrc * * ppContext, uint32_t nModulusLen, uint32_t nExponentLen);
// This function is 4 bytes, 1 param, returns the same field. No other SSignature function has that shape.
uint32_t __fastcall VerifyStreamGetSignatureLength(struct D2SsigContextStrc * pContext);
void __fastcall VerifyStreamProvideData(struct D2SsigContextStrc * pContext, uint8_t * pData, uint32_t nDataLen);
// Signs the data in place: hashes it, encrypts the hash with the private key and stores it after the "SIGN" magic (0x5349474e), which the buffer must hold.
int __fastcall SSignatureGenerate(uint8_t * pData, uint32_t * pnDataLen, void * pModulusBytes, int32_t nKeySize, void * pPrivateExponent, uint32_t nPrivateExponentLen, void * pPublicExponent, uint32_t nPublicExponentLen);
// Ends a verify stream: tests the "SIGN" magic (0x5349474e), checks the signature against the hash and frees the context.
int __fastcall VerifyStreamFinish(struct D2SsigContextStrc * pContext, void * pModulusBytes, void * pExponentBytes);
// It is a VERIFY, not a sign.
int __fastcall SSignatureVerify(uint8_t * pData, uint32_t nDataLen, void * pModulusBytes, uint32_t nModulusLen, void * pExponentBytes, uint32_t nExponentLen);
void __fastcall SHA1Round1(uint32_t nA, uint32_t * pnB, uint32_t nC, uint32_t nD, uint32_t * pnE, uint32_t * pnW);
// E += rol(A,5) + (B ^ C ^ D) + 0x6ED9EBA1 + W - Parity with K2, SHA-1 rounds 20..39.
void __fastcall SHA1Round2(uint32_t nA, uint32_t * pnB, uint32_t nC, uint32_t nD, uint32_t * pnE, uint32_t * pnW);
// E += rol(A,5) + ((B & C) | (B & D) | (C & D)) + 0x8F1BBCDC + W - Maj with K3, SHA-1 rounds 40..59.
void __fastcall SHA1Round3(uint32_t nA, uint32_t * pnB, uint32_t nC, uint32_t nD, uint32_t * pnE, uint32_t * pnW);
// E += rol(A,5) + (B ^ C ^ D) + 0xCA62C1D6 + W - Parity with K4, SHA-1 rounds 60..79.
void __fastcall SHA1Round4(uint32_t nA, uint32_t * pnB, uint32_t nC, uint32_t nD, uint32_t * pnE, uint32_t * pnW);
void __fastcall LoadBigEndian32(uint32_t * pValue, uint8_t * pBytes);
void __fastcall Sha1Pump(uint32_t * pHashState, uint8_t * pBuffer);
void __thiscall CryptRSAPrepare(struct BigData * * ppKey, void * pModulusBytes, uint32_t nModulusLen, void * pExponentBytes, uint32_t nExponentLen);
void __thiscall CryptRSAProcess(struct BigData * * ppKey, uint8_t * pData, uint32_t nDataLen);
// 2 internal functions (defined in .cpp)

} // namespace Storm::Source::SSignature