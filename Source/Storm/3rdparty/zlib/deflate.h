#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/3rdparty/zlib/trees.h"

// Forward declarations
#ifndef D2_DEFINED_FN_z_alloc_func
#define D2_DEFINED_FN_z_alloc_func
typedef void * (__fastcall *z_alloc_func)(void * opaque, uint32_t items, uint32_t size);
#endif
#ifndef D2_DEFINED_FN_z_free_func
#define D2_DEFINED_FN_z_free_func
typedef void (__fastcall *z_free_func)(void * opaque, void * address);
#endif

#ifndef D2_DEFINED_gz_header
#define D2_DEFINED_gz_header
struct gz_header {
    int text;
    uint32_t time;
    int xflags;
    int os;
    uint8_t * extra;
    uint32_t extra_len;
    uint32_t extra_max;
    uint8_t * name;
    uint32_t name_max;
    uint8_t * comment;
    uint32_t comm_max;
    int hcrc;
    int done;
};

#endif // D2_DEFINED_gz_header
#ifndef D2_DEFINED_static_tree_desc
#define D2_DEFINED_static_tree_desc
struct static_tree_desc {
    ct_data * static_tree; // static tree or NULL
    int32_t * extra_bits; // extra bits for each code or NULL
    int32_t extra_base; // base index for extra_bits
    int32_t elems; // max number of elements in the tree
    int32_t max_length; // max bit length for the codes
};

#endif // D2_DEFINED_static_tree_desc
#ifndef D2_DEFINED_tree_desc
#define D2_DEFINED_tree_desc
struct tree_desc {
    ct_data * dyn_tree; // the dynamic tree
    int32_t max_code; // largest code with non zero frequency
    static_tree_desc * stat_desc; // the corresponding static tree
};

#endif // D2_DEFINED_tree_desc
#ifndef D2_DEFINED_z_stream
#define D2_DEFINED_z_stream
struct z_stream {
    uint8_t * next_in; // next input byte
    uint32_t avail_in; // number of bytes available at next_in
    uint32_t total_in; // total number of input bytes read so far
    uint8_t * next_out; // next output byte will go here
    uint32_t avail_out; // remaining free space at next_out
    uint32_t total_out; // total number of bytes output so far
    char * msg; // last error message, NULL if no error
    void * state; // internal state (deflate_state* or inflate_state*)
    void * (__fastcall *zalloc)(void *, uint32_t, uint32_t);
    void (__fastcall *zfree)(void *, void *);
    void * opaque; // private data object passed to zalloc and zfree
    int32_t data_type;
    uint32_t adler; // Adler-32 or CRC-32 value of the uncompressed data
    uint32_t reserved; // reserved for future use
};

#endif // D2_DEFINED_z_stream
#ifndef D2_DEFINED_deflate_state
#define D2_DEFINED_deflate_state
D2_PACKED_BEGIN struct __attribute__((packed)) deflate_state {
    z_stream * strm; // pointer back to this zlib stream
    int32_t status; // deflate state machine status
    uint8_t * pending_buf; // output still pending
    uint32_t pending_buf_size; // size of pending_buf
    uint8_t * pending_out; // next pending byte to output to strm->next_out
    uint32_t pending; // nb of bytes in the pending buffer
    int32_t wrap; // bit 0 true for zlib, bit 1 true for gzip
    gz_header * gzhead; // gzip header information to write
    int32_t gzindex; // where in extra, name, or comment
    uint8_t method; // STORED (0) or DEFLATED (8)
    uint8_t _pad_25[3]; // padding for method field
    int32_t last_flush; // value of flush param for previous deflate call
    uint32_t w_size; // LZ77 window size (32K by default)
    uint32_t w_bits; // log2(w_size) (8..15)
    uint32_t w_mask; // w_size - 1
    uint8_t * window; // sliding window buffer
    uint32_t window_size; // actual size of window: 2*w_size
    uint16_t * prev; // link to older string with same hash index
    uint16_t * head; // heads of the hash chains or NIL
    uint32_t ins_h; // hash index of string to be inserted
    uint32_t hash_size; // number of elements in hash table
    uint32_t hash_bits; // log2(hash_size)
    uint32_t hash_mask; // hash_size - 1
    uint32_t hash_shift; // number of bits by which ins_h must be shifted at each input step
    int32_t block_start; // window position at beginning of current output block
    uint32_t match_length; // length of best match
    uint32_t prev_match; // previous match
    int32_t match_available; // set if previous match exists
    uint32_t strstart; // start of string to insert
    uint32_t match_start; // start of matching string
    uint32_t lookahead; // number of valid bytes ahead in window
    uint32_t prev_length; // length of best match at previous step; MIN_MATCH-1 when no previous match
    uint32_t max_chain_length; // maximum hash chain length for deflate
    uint32_t max_lazy_match; // attempt to find a better match when current match is < this value
    int32_t level; // compression level (1..9)
    int32_t strategy; // compression strategy
    uint32_t good_match; // use a lazy match when best match is <= this
    int32_t nice_match; // stop searching when current match exceeds this
    ct_data dyn_ltree[573]; // literal and length tree
    ct_data dyn_dtree[61]; // distance tree
    ct_data bl_tree[39]; // Huffman tree for bit lengths
    tree_desc l_desc; // desc. for literal tree
    tree_desc d_desc; // desc. for distance tree
    tree_desc bl_desc; // desc. for bit length tree
    uint16_t bl_count[16]; // number of codes at each bit length for an optimal tree
    int32_t heap[573]; // heap used to build the Huffman trees
    int32_t heap_len; // number of elements in the heap
    int32_t heap_max; // element of largest frequency
    uint8_t depth[573]; // depth of each subtree used as tie breaker for trees of equal frequency
    uint8_t field_0x1695;
    uint8_t field_0x1696;
    uint8_t field_0x1697;
    uint8_t * l_buf; // buffer for literals or lengths
    uint32_t lit_bufsize; // Size of match buffer for literals/lengths; there are 4 reasons for limiting lit_bufsize to 64K
    uint32_t last_lit; // running index in l_buf
    uint16_t * d_buf; // buffer for distances, parallel to l_buf
    uint32_t opt_len; // bit length of current block with optimal trees
    uint32_t static_len; // bit length of current block with static trees
    uint32_t matches; // number of string matches in current block
    uint32_t insert; // bytes at end of window left to insert
    uint16_t bi_buf; // output buffer; bits are inserted starting at the bottom
    uint8_t field_0x16ba;
    uint8_t field_0x16bb;
    int32_t bi_valid; // number of valid bits in bi_buf
    uint32_t high_water; // high water mark offset in window for initialized bytes
}; D2_PACKED_END

#endif // D2_DEFINED_deflate_state
namespace Storm::_3rdparty::zlib::deflate {

uint32_t __fastcall deflate(z_stream * strm, int32_t flush);
int __fastcall deflateResetKeep(z_stream * strm);
int __fastcall deflateSetHeader(z_stream * strm, gz_header * head);
int __fastcall deflatePending(z_stream * strm, uint32_t * pending, int * bits);
int __fastcall deflatePrime(z_stream * strm, int32_t bits, int32_t value);
int __fastcall deflateTune(z_stream * strm, int32_t good_length, int32_t max_lazy, int32_t nice_length, int32_t max_chain);
int32_t __fastcall deflateBound(z_stream * strm, uint32_t sourceLen);
uint32_t __fastcall deflateEnd(z_stream * strm);
int __fastcall deflateCopy(z_stream * dest, z_stream * source);
int32_t __fastcall deflate_stored(deflate_state * s, int32_t flush);
// zlib deflate_fast() - hash-chain matching, single pass compression strategy
int32_t __fastcall deflate_fast(deflate_state * s, int32_t flush);
int32_t __fastcall deflate_slow(deflate_state * s, int32_t flush);
int __fastcall deflateSetDictionary(z_stream * strm, uint8_t * dictionary, uint32_t dictLength);
int32_t __fastcall deflateReset(z_stream * strm);
int32_t __fastcall deflateInit2_(z_stream * strm, uint32_t level, int32_t method, int32_t windowBits, int32_t memLevel, uint32_t strategy, char * version, int32_t stream_size);
uint32_t __fastcall deflateParams(z_stream * strm, int32_t level, uint32_t strategy);
int __fastcall deflateInit_(z_stream * strm, uint32_t level, char * version, int32_t stream_size);
// 7 internal functions (defined in .cpp)

} // namespace Storm::_3rdparty::zlib::deflate