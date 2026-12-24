#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct deflate_state;

union COMPRESS_BuildHuffmanDecodeTable_Slotm20c {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint32_t nSymbolCode;
    uint8_t * pSymbolPtr;
};

#ifndef D2_DEFINED_D2SSCompDeflateBlockEntryStrc
#define D2_DEFINED_D2SSCompDeflateBlockEntryStrc
struct D2SSCompDeflateBlockEntryStrc {
    uint16_t good_length; // zlib configuration_table.good_length -> deflate_state.good_match
    uint16_t max_lazy; // zlib configuration_table.max_lazy -> deflate_state.max_lazy_match
    uint16_t nice_length; // zlib configuration_table.nice_length -> deflate_state.nice_match
    uint16_t max_chain; // zlib configuration_table.max_chain -> deflate_state.max_chain_length
    int32_t (__fastcall *func)(deflate_state *, int32_t);
};

#endif // D2_DEFINED_D2SSCompDeflateBlockEntryStrc
namespace Fog::Source::SSComp {

BOOL __fastcall CompressBuildHuffmanDecodeTable(uint8_t * pCodeLengths);
void __fastcall CompressHeapSiftDown(int32_t * pArray, int32_t nCount, int32_t nIndex);
void __fastcall CompressHeapSort(int32_t * pArray, int32_t nCount);
void __fastcall CompressBuildHuffmanTree(int * pWeights, int32_t nCount);

} // namespace Fog::Source::SSComp