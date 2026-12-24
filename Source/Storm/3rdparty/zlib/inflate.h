#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct gz_header;
struct z_stream;

#ifndef D2_DEFINED_inflate_code
#define D2_DEFINED_inflate_code
struct inflate_code {
    inflate_code() = default;
    inflate_code(uint32_t v) { *reinterpret_cast<uint32_t*>(this) = v; }
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }
    inflate_code(uint8_t byOp, uint8_t byBits, uint16_t wVal) : op(byOp), bits(byBits), val(wVal) {}

    uint8_t op; // operation, extra bits, table bits
    uint8_t bits; // bits in this part of the code
    uint16_t val; // offset in table or code value
};

#endif // D2_DEFINED_inflate_code
union inflateSync_Slotm8 {
    uint8_t nLife0[4];
    uint32_t nTotalIn;
};

#pragma pack(push, 1)
struct inflate_state {
    int32_t mode; // current inflate mode
    int32_t last; // true if processing last block
    int32_t wrap; // bit 0 true for zlib, bit 1 true for gzip, bit 2 to validate check value
    int32_t havedict; // true if dictionary provided
    int32_t flags; // gzip header method and flags (0 if zlib)
    uint32_t dmax; // zlib header max distance (INFLATE_STRICT)
    uint32_t check; // protected copy of check value
    uint32_t total; // protected copy of output count
    gz_header * head; // where to save gzip header information
    uint32_t wbits; // log base 2 of requested window size
    uint32_t wsize; // window size or zero if not using window
    uint32_t whave; // valid bytes in the window
    uint32_t wnext; // window write index
    uint8_t * window; // allocated sliding window if wbits != 0
    uint32_t hold; // input bit accumulator
    uint32_t bits; // number of bits in hold
    uint32_t length; // literal or length of data to copy
    uint32_t offset; // distance back to copy string from
    uint32_t extra; // extra bits needed
    inflate_code * lencode; // starting table for length/literal decoding
    inflate_code * distcode; // starting table for distance decoding
    uint32_t lenbits; // index bits for lencode
    uint32_t distbits; // index bits for distcode
    uint32_t ncode; // number of code length code lengths
    uint32_t nlen; // number of length code lengths
    uint32_t ndist; // number of distance code lengths
    uint32_t have; // number of code lengths in lens[]
    void * next; // next available space in codes[]
    uint16_t lens[320]; // temporary storage for code lengths
    uint16_t work[288]; // work area for code table building
    inflate_code codes[1444]; // space for code tables
    int32_t sane; // if false, allow invalid distance too far
    int32_t back; // bits back of last unprocessed length/lit
    uint32_t was; // initial length of match
};
#pragma pack(pop)

namespace Storm::_3rdparty::zlib::inflate {

int32_t __fastcall inflate(z_stream * strm, int32_t flush);
int __fastcall inflateResetKeep(z_stream * strm);
int __fastcall inflateReset(z_stream * strm);
int __fastcall inflateReset2(z_stream * strm, int windowBits);
int32_t __fastcall inflateInit2_(z_stream * strm, uint32_t windowBits, char * version, int32_t stream_size);
int __fastcall inflateInit_(z_stream * strm, char * version, int32_t stream_size);
int __fastcall inflatePrime(z_stream * strm, int32_t bits, uint32_t value);
int __fastcall inflateEnd(z_stream * strm);
int __fastcall inflateGetDictionary(z_stream * strm, uint8_t * dictionary, uint32_t * dictLength);
int __fastcall inflateSetDictionary(z_stream * strm, uint8_t * dictionary, uint32_t dictLength);
int __fastcall inflateGetHeader(z_stream * strm, gz_header * head);
int __fastcall inflateSync(z_stream * strm);
int __fastcall inflateSyncPoint(z_stream * strm);
int __fastcall inflateCopy(z_stream * dest, z_stream * source);
int __fastcall inflateUndermine(z_stream * strm, int subvert);
int32_t __fastcall inflateMark(z_stream * strm);
// 3 internal functions (defined in .cpp)

} // namespace Storm::_3rdparty::zlib::inflate