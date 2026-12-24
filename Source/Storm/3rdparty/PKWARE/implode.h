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

#ifndef D2_DEFINED_TCmpStruct
#define D2_DEFINED_TCmpStruct
struct TCmpStruct {
    uint32_t distance;
    uint32_t out_bytes;
    uint32_t out_bits;
    uint32_t dsize_bits;
    uint32_t dsize_mask;
    uint32_t ctype;
    uint32_t dsize_bytes;
    uint8_t dist_bits[64];
    uint8_t dist_codes[64];
    uint8_t nChBits[774];
    uint16_t nChCodes[774];
    uint16_t offs09AE;
    void * param;
    uint32_t (*read_buf)(void *, uint32_t *, void *);
    void (*write_buf)(void *, uint32_t *, void *);
    uint16_t offs09BC[516];
    uint32_t offs0DC4;
    uint16_t phash_to_index[2304];
    uint16_t phash_to_index_end;
    uint8_t out_buff[2050];
    uint8_t work_buff[8708];
    uint16_t phash_offs[8708];
};

#endif // D2_DEFINED_TCmpStruct
namespace Storm::_3rdparty::PKWARE::implode {

// PKWARE Data Compression Library implode: the callback-driven compressor, sibling of
// PKWARE_explode. Storm::Source::SSComp::SCOMP_PKWareImplode, which passes SCOMP_PKWareReadCallback,
// SCOMP_PKWareWriteCallback, an allocated work buffer, the stream state, &nCompType and &nDictSize.
uint32_t implode(pfnPkwareRead pfnRead, pfnPkwareWrite pfnWrite, struct TCmpStruct * pWorkBuf, void * pUserData, uint32_t * pnType, uint32_t * pnDictSize);
void WriteCmpData(struct TCmpStruct * pCmp);
int FindRep(struct TCmpStruct * pCmpState, uint8_t * pbSrcPos);
void OutputBits(struct TCmpStruct * pCmp, uint32_t nBitCount, uint32_t nBitValue);
void lmemcpy(uint32_t * pDst, uint32_t * pSrc, uint32_t nSize);
void lmemset(uint32_t * pDst, uint8_t byFill, uint32_t nSize);
void FlushBuf(struct TCmpStruct * pCmp);
void SortBuffer(struct TCmpStruct * pCmp, uint8_t * pbStart, uint8_t * pbEnd);

} // namespace Storm::_3rdparty::PKWARE::implode