#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct StormLinkStrc;
struct StormLinkedListStrc;
#ifndef D2_DEFINED_FN_pfnSCompCodec
#define D2_DEFINED_FN_pfnSCompCodec
typedef void (__fastcall *pfnSCompCodec)(void * pDst, uint32_t * pnDstLen, void * pSrc, uint32_t nSrcLen, void * pvParam);
#endif
#ifndef D2_DEFINED_FN_pfnSCompEncodeCodec
#define D2_DEFINED_FN_pfnSCompEncodeCodec
typedef void (__fastcall *pfnSCompEncodeCodec)(short * pDst, uint32_t * pnDstLen, short * pSrc, uint32_t nSrcLen, void * pUserData, uint32_t nBitsPerSample);
#endif

struct D2BitStreamReader32Strc {
    uint32_t * pCur;
    uint32_t dwBitBuffer;
    uint32_t nBitCount;
};

struct D2BitStreamReaderStrc {
    uint16_t * pCur;
    uint32_t dwBitBuffer;
    uint32_t nBitCount;
};

struct D2BitStreamWriterStrc {
    uint8_t * pOutStart; // output buffer start; written by the init, not read back
    int nBytesRemaining; // remaining byte capacity in output buffer
    uint8_t * pOutPtr; // current output write pointer
    uint32_t nBitAccum; // bit accumulator (packed bits shift in here)
    int nBitsHeld; // number of valid bits currently in nBitAccum
};

#ifndef D2_DEFINED_D2CompressHuffNodeStrc
#define D2_DEFINED_D2CompressHuffNodeStrc
struct D2CompressHuffNodeStrc {
    struct D2CompressHuffNodeStrc * pNext; // next sibling in sorted list (or 0)
    struct D2CompressHuffNodeStrc * nPrevOffset; // encoded back-link: if negative, ~value is absolute ptr; else relative offset from pNext to prev->pNext
    int nSymbol; // symbol value (0..0x101)
    uint32_t nWeight; // Huffman frequency/weight
    struct D2CompressHuffNodeStrc * pParent; // parent node in Huffman tree
    struct D2CompressHuffNodeStrc * pSibling; // sibling node in Huffman tree
};

#endif // D2_DEFINED_D2CompressHuffNodeStrc
struct D2ScompArenaStrc {
    uint8_t * pCur;
    uint32_t nSize; // unsigned JC/JNC compares
    uint8_t * pBase;
};

struct PKWARE_STREAM {
    void * pOutBuf; // destination base; write callback writes at pOutBuf+nOutPos
    uint32_t nOutPos; // bytes written so far; returned to caller via *pdwOutLength
    uint32_t nOutLen; // destination capacity, seeded from *pdwOutLength
    void * pInBuf; // source base; read callback reads at pInBuf+nInPos
    uint32_t nInPos; // bytes consumed so far
    uint32_t nInLen; // source length
};

#ifndef D2_DEFINED_SCompCodecEntryStrc
#define D2_DEFINED_SCompCodecEntryStrc
struct SCompCodecEntryStrc {
    uint32_t dwMethodMask;
    void (__fastcall *pfnCodec)(void *, uint32_t *, void *, uint32_t, void *);
};

#endif // D2_DEFINED_SCompCodecEntryStrc
#ifndef D2_DEFINED_SCompEncodeCodecEntryStrc
#define D2_DEFINED_SCompEncodeCodecEntryStrc
struct SCompEncodeCodecEntryStrc {
    uint32_t dwMethodMask;
    void (__fastcall *pfnCodec)(short *, uint32_t *, short *, uint32_t, void *, uint32_t);
};

#endif // D2_DEFINED_SCompEncodeCodecEntryStrc
#ifndef D2_DEFINED_StormLinkStrc
#define D2_DEFINED_StormLinkStrc
struct StormLinkStrc {
    struct StormLinkStrc * pPrevLink; // points at the previous node's link, or at the list head's own link
    intptr_t pNext; // pointer to the NEXT ITEM (not its link); end of list is ~(int)&headLink, i.e. negative
};
#endif // D2_DEFINED_StormLinkStrc
#ifndef D2_DEFINED_StormLinkedListStrc
#define D2_DEFINED_StormLinkedListStrc
struct StormLinkedListStrc {
    int32_t nLinkOffset; // byte offset from an item pointer to its StormLinkStrc
    StormLinkStrc head; // sentinel link; empty list = {&head, ~(int)&head}
};
#endif // D2_DEFINED_StormLinkedListStrc
#ifndef D2_DEFINED_D2CompressEncoderStrc
#define D2_DEFINED_D2CompressEncoderStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2CompressEncoderStrc {
    uint32_t nReserved00; // field at +0
    uint32_t nRootWeight; // set to 1 after init (root weight or ready flag)
    D2CompressHuffNodeStrc aNodePool[515]; // Huffman node pool: 515*24=12360 bytes
    StormLinkedListStrc sFreeList; // nodes free for reuse; CompressInitEncoderContext moves every node of sSortedList here, then takes from here before the pool
    StormLinkedListStrc sSortedList; // Huffman nodes in weight order, lowest first (STORMLIST_GetHead)
    int nNodeCount; // nodes allocated from pool so far
    struct D2CompressHuffNodeStrc * apSymbolNodes[258]; // symbol-to-node lookup table (0x102 entries)
}; D2_PACKED_END

#endif // D2_DEFINED_D2CompressEncoderStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2HuffQuickEntryStrc {
    uint32_t nEpoch; // equals D2HuffmanContextStrc.nEpoch when the entry is valid
    uint32_t nBitCount; // code length in bits
    union {
        int nSymbol; // decoded symbol when nBitCount <= 7
        struct D2CompressHuffNodeStrc * pNode; // tree node to continue from when nBitCount > 7
    };
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2HuffmanContextStrc {
    uint32_t nUnused0; // unused pad
    int32_t nEpoch; // rebuild epoch; quick-table entries are invalid when their epoch != this
    D2CompressHuffNodeStrc aNodes[515]; // 0x203 tree nodes
    intptr_t nFreeCount; // free-list count
    struct D2CompressHuffNodeStrc * nFreeListSelf; // free-list sentinel
    struct D2CompressHuffNodeStrc * nFreeListBack; // free-list sentinel back link
    intptr_t nActiveCount; // active-list count
    struct D2CompressHuffNodeStrc * pActiveListSelf; // active-list sentinel
    struct D2CompressHuffNodeStrc * nActiveListBack; // active-list sentinel back link
    int32_t nNodeCount; // nodes allocated so far
    struct D2CompressHuffNodeStrc * _pad306C[258]; // symbol-to-node lookup table (0x102 entries); same layout as D2CompressEncoderStrc.apSymbolNodes
    struct D2HuffQuickEntryStrc aQuickTable[128]; // 0x80 quick-decode entries
}; D2_PACKED_END
// The decoder runs the encoder's tree code (COMPRESS_*) on itself: its head is a D2CompressEncoderStrc on every ABI.
static_assert(offsetof(D2HuffmanContextStrc, _pad306C) == offsetof(D2CompressEncoderStrc, apSymbolNodes), "D2HuffmanContextStrc: the head must keep the D2CompressEncoderStrc layout");

namespace Storm::Source::SComp {

void __fastcall CompressDestroyEncoderContext(struct D2CompressEncoderStrc * pEncoder);
void __fastcall LinkedListNodeDestructor(struct StormLinkStrc * pNode);
struct D2BitStreamReaderStrc * __thiscall LinkedListUnlink(struct D2BitStreamReaderStrc * pList, uint32_t * pNode);
int __fastcall BitBufferReadBit(struct D2BitStreamReader32Strc * pReader);
uint32_t __thiscall BitBufferPeekBits(struct D2BitStreamReaderStrc * pBitBuf, uint32_t nBits, uint32_t nMask);
void __thiscall LinkedListClear(uint8_t * pBitBuffer, int32_t nBits);
struct D2BitStreamWriterStrc * __thiscall LinkedListInsertAfter(struct D2BitStreamWriterStrc * pList, uint8_t * pNode, int32_t pNewNode);
int32_t __fastcall BitBufferGetRemainingBits(struct D2BitStreamWriterStrc * pBitStream);
void __thiscall BitStreamWriteBits(struct D2BitStreamWriterStrc * pBitStream, int32_t nBitsValue, int32_t nBitCount);
void __fastcall BitStreamFlush(struct D2BitStreamWriterStrc * pBitStream);
void __thiscall BitStreamWriteLiteralByte(struct D2CompressEncoderStrc * pHuffState, struct D2BitStreamWriterStrc * pBitStream, int32_t nSymbol);
uint32_t PkwareBufferRead(void * pDst, uint32_t * pnReqSize, struct PKWARE_STREAM * pStream);
void PkwareBufferWrite(void * pSrc, uint32_t * pnReqSize, struct PKWARE_STREAM * pStream);
void __fastcall PkwareCompress(void * pOutBuf, uint32_t * pdwOutLength, void * pInBuf, uint32_t nInLen, int * pnMode, uint32_t dwUnused);
void __fastcall PkwareDecompress(void * pOutBuf, uint32_t * pdwOutLength, void * pInBuf, uint32_t nInLen, void * pvUnused);
void * __fastcall ArenaAlloc(struct D2ScompArenaStrc * pArenaState, int32_t nItems, int32_t nItemSize);
void __fastcall ArenaFree(struct D2ScompArenaStrc * pArenaState, void * pBlock);
void __fastcall ZlibCompressWithLevel(uint8_t * pDst, uint32_t * pnDstLen, uint8_t * pSrc, uint32_t nSrcLen, uint32_t * pUserData, int32_t nLevel);
void __fastcall Bzip2Decompress(uint8_t * pDst, uint32_t * pnDstLen, uint8_t * pSrc, uint32_t nSrcLen, void * pUserData);
void __fastcall AdpcmMonoCompress(short * pDst, uint32_t * pnDstLen, short * pSrc, uint32_t nSrcLen, uint32_t * pUserData, uint32_t nBitsPerSample);
void __fastcall AdpcmMonoDecompress(short * pDst, uint32_t * pnDstLen, uint8_t * pSrc, int32_t nSrcLen, void * pUserData);
void __fastcall AdpcmStereoCompress(short * pDst, uint32_t * pnDstLen, short * pSrc, uint32_t nSrcLen, uint32_t * pUserData, uint32_t nBitsPerSample);
void __fastcall AdpcmStereoDecompress(short * pDst, uint32_t * pnDstLen, uint8_t * pSrc, int32_t nSrcLen, void * pUserData);
BOOL __stdcall SCompCompress(uint8_t * pDst, uint32_t * pnDstLen, uint32_t * pSrc, uint32_t nSrcLen, uint32_t nMethodMask, uint32_t nLevel, uint32_t dwUserData);
BOOL __stdcall SCompDecompress(uint32_t * pDst, uint32_t * pnDstSize, uint32_t * pSrc, uint32_t nSrcSizeIn, void * pvUserData);
BOOL __stdcall FreeTempBuffer();
struct StormLinkStrc * __thiscall HuffmanGetDecodedOffset(struct StormLinkStrc * pNode, intptr_t pBase);
intptr_t __fastcall TSLinkNext(struct StormLinkStrc * pLink);
intptr_t __fastcall TSLinkNextOfHandle(void * pHandle);
void __fastcall LinkedListNodeDestructor2(struct StormLinkStrc * pNode);
void __fastcall TSListInitTerminator(struct StormLinkedListStrc * pList);
int __fastcall Swap(int * pValueA, int * pValueB);
uint32_t __thiscall BitBufferReadBits(struct D2BitStreamReaderStrc * pBitBuf, uint32_t nBits, uint32_t nMask);
void __stdcall DecompressSimple(uint32_t * pDst, uint32_t * pnDstSize, uint32_t * pSrc, uint32_t nSrcSize);
intptr_t __fastcall TSLinkNext2(struct StormLinkStrc * pLink);
uintptr_t __fastcall TSLinkRawNext(struct StormLinkStrc * pLink);
struct StormLinkStrc * __fastcall TSLinkConstruct(struct StormLinkStrc * pLink);
void __fastcall LinkedListUnlinkSelf(struct StormLinkStrc * pNode);
void __fastcall LinkedListNodeDestructor3(struct StormLinkStrc * pNode);
int32_t __thiscall HuffmanGetNextNodeOrDefault(int32_t pThis, int32_t nChildOrDefault);
void __thiscall LinkedListUnlinkNode(struct StormLinkedListStrc * pThis, int * pNode);
uint32_t * __fastcall TSLinkConstruct2(uint32_t * pData);
int32_t __thiscall HuffmanDecodeSymbol(struct D2HuffmanContextStrc * pThis, struct D2BitStreamReaderStrc * pBitBuf);
void __fastcall LinkedListNodeDestructor4(struct StormLinkStrc * pNode);
struct StormLinkedListStrc * __fastcall TSListConstruct(struct StormLinkedListStrc * pList);
void __thiscall LinkedListMoveNode(int * * pListHead, int * * pNode, int32_t nInsertAtHead, int * * pInsertRef);
void * __fastcall LinkedListLinkBefore(void * pNode);
void __fastcall LinkedListNodeDestructor5(struct StormLinkStrc * pNode);
void __thiscall CompressInitEncoderContext(struct D2CompressEncoderStrc * pEncoder, uint32_t nTableSel);
void __thiscall CompressUpdateFrequencies(struct D2CompressEncoderStrc * pEncoder, struct D2CompressHuffNodeStrc * pSymbolNode);
void __fastcall CompressFlushEncoderState(struct StormLinkedListStrc * pEncoder);
// Initialise a Huffman encoder/decoder context: zero all linked-list sentinels, set epoch to 1, clear node-count and quick-table epoch
struct D2CompressEncoderStrc * __fastcall HuffmanInitContext(struct D2CompressEncoderStrc * pEncoder);
void __thiscall CompressEncodeSymbol(struct D2CompressEncoderStrc * pEncoder, int nSymbol);
int __thiscall HuffmanDecompressBlock(struct D2HuffmanContextStrc * pDecoderCtx, uint8_t * pDst, int32_t nDstMax, struct D2BitStreamReaderStrc * pBitBuf);
int __thiscall CompressEncodeBuffer(struct D2CompressEncoderStrc * pHuffCtx, struct D2BitStreamWriterStrc * pBitStream, uint8_t * pbSrc, int32_t nSrcLen, uint32_t nTableSel);
struct D2HuffmanContextStrc * __fastcall HuffmanConstructorWithTable(struct D2HuffmanContextStrc * pHuffCtx);
void __fastcall HuffmanCompress(uint8_t * pBitStreamCtx, uint32_t * pnBytesWritten, uint8_t * pbSrc, int32_t nSrcLen, uint8_t * pbTableSel, uint32_t dwFlags);
void __fastcall HuffmanDecompress(uint8_t * pDst, int * pnDstSize, uint32_t * pBitStreamCtx, uint32_t dwFlags, void * pvParam);
void __fastcall LinkedListNodeDestructor6(struct StormLinkStrc * pNode);
void StaticInitSCompCriticalSection();
void StaticFiniSCompCriticalSection();
// 7 internal functions (defined in .cpp)

} // namespace Storm::Source::SComp