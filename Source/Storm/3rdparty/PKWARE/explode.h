#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
#ifndef D2_DEFINED_FN_pfnPkwareRead
#define D2_DEFINED_FN_pfnPkwareRead
typedef uint32_t (*pfnPkwareRead)(void * pBuf, uint32_t * pnSize, void * pContext);
#endif
#ifndef D2_DEFINED_FN_pfnPkwareWrite
#define D2_DEFINED_FN_pfnPkwareWrite
typedef void (*pfnPkwareWrite)(void * pBuf, uint32_t * pnSize, void * pContext);
#endif

#ifndef D2_DEFINED_TDcmpStruct
#define D2_DEFINED_TDcmpStruct
struct TDcmpStruct {
    uint32_t offs0000;
    uint32_t ctype;
    uint32_t outputPos;
    uint32_t dsize_bits;
    uint32_t dsize_mask;
    uint32_t bit_buff;
    uint32_t extra_bits;
    uint32_t in_pos;
    uint32_t in_bytes;
    void * param;
    uint32_t (*read_buf)(void *, uint32_t *, void *);
    void (*write_buf)(void *, uint32_t *, void *);
    uint8_t out_buff[8708];
    uint8_t in_buff[2048];
    uint8_t DistPosCodes[256];
    uint8_t LengthCodes[256];
    uint8_t offs2C34[256];
    uint8_t offs2D34[256];
    uint8_t offs2E34[128];
    uint8_t offs2EB4[256];
    uint8_t ChBitsAsc[256];
    uint8_t DistBits[64];
    uint8_t LenBits[16];
    uint8_t ExLenBits[16];
    uint16_t LenBase[16];
};

#endif // D2_DEFINED_TDcmpStruct
namespace Storm::_3rdparty::PKWARE::explode {

// PKWARE Data Compression Library explode(): callback-driven decompressor.
uint8_t explode(pfnPkwareRead pfnRead, pfnPkwareWrite pfnWrite, struct TDcmpStruct * pWorkBuf, void * pUserData);
uint32_t Expand(struct TDcmpStruct * pItemData);
uint32_t DecodeLit(struct TDcmpStruct * pDcmp);
int DecodeDist(struct TDcmpStruct * pClientSideData, int nMatchLength);
BOOL WasteBits(struct TDcmpStruct * pClientSideData, uint32_t nBitCount);
void GenDecodeTabs(int nCount, uint8_t * pBitsTable, uint8_t * pBaseTable, char * pOutTable);
void GenAscTabs(struct TDcmpStruct * pState);
void lmemcpy(uint32_t * pDst, uint32_t * pSrc, uint32_t nSize);

} // namespace Storm::_3rdparty::PKWARE::explode