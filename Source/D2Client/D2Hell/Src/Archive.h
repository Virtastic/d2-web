#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/H/stpl.h"

// Forward declarations
struct D2BitBufferStrc;
struct StormLinkStrc;
struct StormLinkedListStrc;

struct SMemBlockDetailsStrc {
    DWORD dwSize; // set to sizeof by the caller (0x1c on x86), SMemFindNextBlock checks it
    void * pBlock;
    BOOL bAllocated;
    BOOL bValid;
    int nBlockSize;
    int nOverhead;
    uint32_t field_0x18;
};

#ifndef D2_DEFINED_SMemHeapDetailsStrc
#define D2_DEFINED_SMemHeapDetailsStrc
struct SMemHeapDetailsStrc {
    uint32_t dwSize; // set to sizeof by the caller (0x128)
    uint32_t hHeap;
    char szFilename[260];
    int32_t nLineNumber;
    uint32_t nRegions;
    uint32_t dwCommittedBytes;
    uint32_t dwReservedBytes;
    uint32_t dwMaximumSize;
    uint32_t nAllocatedBlocks;
    uint32_t dwAllocatedBytes; // summed per region like the fields before it
};

#endif // D2_DEFINED_SMemHeapDetailsStrc
D2_PACKED_BEGIN struct __attribute__((packed)) TALLOCREC {
    TSLink<TALLOCREC> m_link;
    SMemHeapDetailsStrc sHeapDetails;
}; D2_PACKED_END

namespace D2Client::Archive {

__attribute__((noinline)) inline void __fastcall ClearList(struct StormLinkedListStrc * nList);
intptr_t __fastcall InitTerminator(struct StormLinkedListStrc * pList);
uint32_t __fastcall GetHead(int * pList);
uint32_t * __fastcall InitLink(uint32_t * pData);
void __fastcall LinkedListUnlinkSelf(struct StormLinkStrc * pNode);
void __thiscall UnlinkNode(struct StormLinkedListStrc * pThis, int * pNode);
void __thiscall LinkNode(struct StormLinkedListStrc * pList, struct StormLinkStrc * pNode, int32_t nMode, struct StormLinkStrc * pTarget);
struct StormLinkStrc * __fastcall InitLink2(struct StormLinkStrc * pLink);
void __fastcall LinkedListUnlinkSelf2(struct StormLinkStrc * pNode);
uint32_t * __fastcall InitLink3(uint32_t * pData);
void __fastcall LinkedListUnlinkSelf3(struct StormLinkStrc * pNode);

} // namespace D2Client::Archive