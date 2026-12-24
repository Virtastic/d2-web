// Public interface of Bnclient: the functions, globals and types the other modules use.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Storm.h"

// Forward declarations
struct D2BNetClientCallbacksStrc;
struct D2BNetGatewayAccessStr;
struct D2BnNewsEntryStrc;

#ifndef D2_DEFINED_BigStack
#define D2_DEFINED_BigStack
D2_PACKED_BEGIN struct __attribute__((packed)) BigStack {
    BigBuffer aBuffers[16]; // scratch BigBuffers; BigBufferMul/Div/IsPrime take aBuffers[nUsed] and bump nUsed
    uint32_t nUsed; // index of the next free scratch buffer

    BigStack();
}; D2_PACKED_END
#endif // D2_DEFINED_BigStack
#ifndef D2_DEFINED_BnMessQueue
#define D2_DEFINED_BnMessQueue
D2_PACKED_BEGIN struct __attribute__((packed)) BnMessQueue {
    int nZero;
    char bBuffer[288];
    uint32_t nDataSize;
    struct BnMessQueue * pNext;
}; D2_PACKED_END
#endif // D2_DEFINED_BnMessQueue
#ifndef D2_DEFINED_D2BnCacheBlockEntryStrc
#define D2_DEFINED_D2BnCacheBlockEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2BnCacheBlockEntryStrc {
    LONG nFileOffset;
    uint32_t dwBlockSize;
    uint32_t dwDataSize;
    uint32_t dwFlags;
}; D2_PACKED_END
#endif // D2_DEFINED_D2BnCacheBlockEntryStrc
#ifndef D2_DEFINED_D2BnCacheFileHeaderStrc
#define D2_DEFINED_D2BnCacheFileHeaderStrc
struct D2BnCacheFileHeaderStrc {
    uint32_t dwSignature; // 'BN3\x1a' 0x1a334e42; 'BN2\x1a' 0x1a324e42 is the old format
    uint32_t dwHeaderSize; // 0x2c
    uint32_t dwFileSize; // end of data; each new entry is appended here and it grows
    uint32_t dwUnk0C;
    uint32_t dwHashTableOffset; // 0x2c
    uint32_t dwBlockTableOffset; // 0x402c
    uint32_t nHashTableSize; // 16-byte entries, power of two (default 0x400); size-1 is the hash mask
    uint32_t nBlockTableSize;
    uint32_t dwHeaderCrc32; // CRC32 of the 0x2c header with this field zeroed
    uint32_t dwHashTableCrc32;
    uint32_t dwBlockTableCrc32;
};
#endif // D2_DEFINED_D2BnCacheFileHeaderStrc
#ifndef D2_DEFINED_D2BnNewsEntryStrc
#define D2_DEFINED_D2BnNewsEntryStrc
struct D2BnNewsEntryStrc {
    uint32_t dwFlags;
    uint32_t dwTimestamp;
    char szText[1024];
};
#endif // D2_DEFINED_D2BnNewsEntryStrc
#ifndef D2_DEFINED_D2BnNewsTableStrc
#define D2_DEFINED_D2BnNewsTableStrc
struct D2BnNewsTableStrc {
    uint32_t nCapacity; // unsigned
    uint32_t nCount;
    struct D2BnNewsEntryStrc * pEntries; // 0x408-byte entries; entry layout not modelled
    uint32_t nGrowStep; // 0 -> NewsRoundToPowerOfTwo sets 8
};
#endif // D2_DEFINED_D2BnNewsTableStrc
#ifndef D2_DEFINED_D2BnReadUserDataStrc
#define D2_DEFINED_D2BnReadUserDataStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2BnReadUserDataStrc {
    uint32_t nAccountCount;
    uint32_t nKeyCount;
    uint32_t nRequestId;
    char szValues[0];
}; D2_PACKED_END
#endif // D2_DEFINED_D2BnReadUserDataStrc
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
#ifndef D2_DEFINED_D2SrpSaltVerifierStrc
#define D2_DEFINED_D2SrpSaltVerifierStrc
struct D2SrpSaltVerifierStrc {
    uint8_t aSalt[32]; // new-password SRP salt s
    uint8_t aVerifier[32]; // new-password SRP verifier v
};
#endif // D2_DEFINED_D2SrpSaltVerifierStrc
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

// Functions
namespace Bnclient {
// Initializes the BNet lobby chat message queue via Init, then returns a pointer to the global sgBNetClientCallbacks structure used for lobby chat callbacks.
struct D2BNetClientCallbacksStrc * __fastcall GetCallbacks();
} // namespace Bnclient
namespace Bnclient::_net_sid {
// SHA-0 block transform (plain XOR schedule, no rotate).
void __stdcall TransformHash(uint32_t * pShaCtx);
void __stdcall ShaDestroy();
void __stdcall IdeaDestroy();
} // namespace Bnclient::_net_sid
namespace Bnclient::BNGatewayAccess {
void __stdcall SaveAndUnload(struct D2BNetGatewayAccessStr * pGatewayAccess);
char * __stdcall Name(struct D2BNetGatewayAccessStr * pGatewayAccess, int nIndex);
char * __stdcall Realm(struct D2BNetGatewayAccessStr * pGatewayAccess, int32_t nIndex);
void __stdcall SetCurGateway(struct D2BNetGatewayAccessStr * pGatewayAccess, int32_t nGatewayIdx);
void __stdcall Load(struct D2BNetGatewayAccessStr * pGatewayAccess);
} // namespace Bnclient::BNGatewayAccess
