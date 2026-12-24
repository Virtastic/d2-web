#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Bnclient/SRP/SRP.h"
#include "Source/Storm/Source/SBig.h"

D2_PACKED_BEGIN struct __attribute__((packed)) BigData {
    BigBuffer sPrimary; // the number itself; every SBig* wrapper passes the handle as this BigBuffer
    BigStack sStack; // scratch stack; the BigStack of SBigMul/Div/PowMod
    TSGrowableArray_Uc sOutBuffer; // byte output buffer filled by SBigToBinary*/ToStr*/ToStream*
}; D2_PACKED_END

#ifndef D2_DEFINED_D2Srp
#define D2_DEFINED_D2Srp
struct D2Srp {
    int bInitialized; // 1 once N/g set
    struct BigData * pGenerator; // SRP generator g bignum (47; built from SetParameters p1/p2, PowMod base)
    struct BigData * pModulusN; // SRP modulus N bignum (32 bytes; PowMod/MulMod modulus, B reduced by it)
    uint8_t aRandomPoolA[20]; // SHA1 random pool seed/A
    uint8_t aRandomPoolB[20]; // SHA1 random pool counter/B
    uint8_t aOutputBuffer[20]; // SHA1 output block for session-key bytes
    uint32_t nBytesAvailable; // bytes left in output buffer
};

#endif // D2_DEFINED_D2Srp