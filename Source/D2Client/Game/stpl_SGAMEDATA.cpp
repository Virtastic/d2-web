#include "Source/Storm/Storm.h"
#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Headers/d2_platform.h"

// Returns the link after this one; a negative link offset is derived from the neighbour.
template<> TSLink<::SGAMEDATA>* TSLink<SGAMEDATA>::NextLink(intptr_t nLinkOffset) {
    intptr_t nOffset = this->m_next;
    if (nOffset < 0) {
      return (TSLink<::SGAMEDATA>*)~nOffset;
    }
    if (nLinkOffset < 0) {
      nLinkOffset = (intptr_t)this - this->m_prevlink->m_next;
    }

    return (TSLink<::SGAMEDATA>*)(nOffset + nLinkOffset);
}

// TSLink<SGAMEDATA>::Next: the next node, or NULL at the list terminator.
::SGAMEDATA * __fastcall LinkGetNext(TSLink<::SGAMEDATA> * pLink) {
    return pLink->m_next <= 0 ? 0 : (::SGAMEDATA*)pLink->m_next;
}

template<> void __fastcall TSLink<SGAMEDATA>::LinkedListUnlinkSelf(StormLinkStrc * pNode) {
    StormLinkStrc** ppNextLink;
    StormLinkStrc* pPrevNode = pNode->pPrevLink;
    if (!pPrevNode) {
      return;
    }

    ppNextLink = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppNextLink = pPrevNode;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

// operator[]: address of element nIndex.
template<> TSExplicitList<::SGAMEDATA, -572662307>* TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::OperatorIndex(uint32_t nIndex) {
    return this->m_data + nIndex;
}

// TSLink<SGAMEDATA>::Next: the next node, or NULL at the list terminator.
::SGAMEDATA * __fastcall LinkGetNext2(TSLink<::SGAMEDATA> * pLink) {
    return pLink->m_next <= 0 ? 0 : (::SGAMEDATA*)pLink->m_next;
}

template<> int TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::ReturnFour() {
    return 4;
}

TSLink<::SGAMEDATA>* __thiscall NextLink2(TSLink<::SGAMEDATA>* pThis, intptr_t nLinkOffset) {
    intptr_t nOffset = pThis->m_next;
    if (nOffset < 0) {
      return (TSLink<::SGAMEDATA>*)~nOffset;
    }
    if (nLinkOffset < 0) {
      nLinkOffset = (intptr_t)pThis - pThis->m_prevlink->m_next;
    }

    return (TSLink<::SGAMEDATA>*)(nOffset + nLinkOffset);
}

// A base pointer plus a byte offset, as the list templates address a node's link.
uint8_t * __fastcall AddByteOffsetSGameData1(uint8_t * pBase, intptr_t nOffset) {
    return pBase + nOffset;
}

uint8_t * __fastcall AddByteOffsetSGameData2(uint8_t * pBase, intptr_t nOffset) {
    return pBase + nOffset;
}

// Points an empty list's terminator at itself.
intptr_t __fastcall InitTerminator(StormLinkedListStrc * pList) {
    StormLinkStrc* pHeadLink = &pList->head;
    pHeadLink->pPrevLink = pHeadLink;
    pList->head.pNext = ~(uintptr_t)pHeadLink;
    return ~(uintptr_t)pHeadLink;
}

intptr_t __fastcall InitTerminator2(StormLinkedListStrc * pList) {
    StormLinkStrc* pHeadLink = &pList->head;
    pHeadLink->pPrevLink = pHeadLink;
    pList->head.pNext = ~(uintptr_t)pHeadLink;
    return ~(uintptr_t)pHeadLink;
}

// Static: rounds nValue up to a multiple of nMultiple.
template<> uint32_t __stdcall TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::RoundToMultiple(uint32_t nValue, uint32_t nMultiple) {
    if (nValue % nMultiple) {
      nValue += nMultiple - nValue % nMultiple;
    }

    return nValue;
}

// Copies pSource's link offset and resets this list's terminator to empty.
template<> void TSExplicitList<SGAMEDATA, -572662307>::Assign(TSExplicitList<::SGAMEDATA, -572662307>* pSource) {
    int dwValue = pSource->m_linkoffset;
    TSLink<::SGAMEDATA>* pLink = &this->m_terminator;
    pLink->m_prevlink = pLink;
    this->m_linkoffset = dwValue;
    this->m_terminator.m_next = ~(uintptr_t)pLink;
}

// Address of pNode's link in this list, or the terminator for a null node.
template<> TSLink<::SGAMEDATA>* TSExplicitList<SGAMEDATA, -572662307>::Link(::SGAMEDATA * pNode) {
    if (pNode) {
      return (TSLink<::SGAMEDATA>*)((char*)pNode + this->m_linkoffset);
    }

    return &this->m_terminator;
}

template<> uint32_t * __fastcall TSExplicitList<SGAMEDATA, -572662307>::TSLinkConstructor(uint32_t * pLink) {
    *pLink = 0;
    pLink[1] = 0;
    return pLink;
}

template<> void __fastcall TSExplicitList<SGAMEDATA, -572662307>::LinkedListUnlinkSelf(StormLinkStrc * pNode) {
    StormLinkStrc** ppNextLink;
    StormLinkStrc* pPrevNode = pNode->pPrevLink;
    if (!pPrevNode) {
      return;
    }

    ppNextLink = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppNextLink = pPrevNode;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

template<> uint32_t * __fastcall TSExplicitList<SGAMEDATA, -572662307>::TSLinkConstructor2(uint32_t * pLink) {
    *pLink = 0;
    pLink[1] = 0;
    return pLink;
}

TSLink<::SGAMEDATA>* __thiscall Link2(TSExplicitList<::SGAMEDATA, -572662307>* pThis, ::SGAMEDATA * pNode) {
    if (pNode) {
      return (TSLink<::SGAMEDATA>*)((char*)pNode + pThis->m_linkoffset);
    }

    return &pThis->m_terminator;
}

// Unlinks pNode from this list and clears its link.
template<> void TSExplicitList<SGAMEDATA, -572662307>::UnlinkNode(::SGAMEDATA * pNode) {
    TSLink<::SGAMEDATA>* pNodeLink;
    TSLink<::SGAMEDATA>** pPrevLink;
    if (pNode) {
      pNodeLink = (TSLink<::SGAMEDATA>*)((char*)pNode + this->m_linkoffset);
    } else {
      pNodeLink = &this->m_terminator;
    }

    TSLink<::SGAMEDATA>* pNextNode = pNodeLink->m_prevlink;
    if (!pNextNode) {
      return;
    }

    pPrevLink = (TSLink<::SGAMEDATA>**)D2_StormNextLink(pNodeLink, -1);
    *pPrevLink = pNextNode;
    pNodeLink->m_prevlink->m_next = pNodeLink->m_next;
    pNodeLink->m_prevlink = 0;
    pNodeLink->m_next = 0;
}

// Sets the link offset and resets the terminator to empty.
template void TSExplicitList<SGAMEDATA, -572662307>::SetLinkOffset(int32_t nLinkOffset);

void __thiscall SetLinkOffset2(TSExplicitList<::SGAMEDATA, -572662307>* pThis, int32_t nLinkOffset) {
    pThis->m_linkoffset = nLinkOffset;
    TSLink<::SGAMEDATA>* pLink = &pThis->m_terminator;
    pLink->m_prevlink = pLink;
    pThis->m_terminator.m_next = ~(uintptr_t)pLink;
}

// Copy constructor: takes pSource's link offset and starts with an empty terminator; returns this.
template TSExplicitList<::SGAMEDATA, -572662307>* TSExplicitList<SGAMEDATA, -572662307>::CopyConstructor(TSExplicitList<::SGAMEDATA, -572662307>* pSource);

void __thiscall UnlinkNode2(TSExplicitList<::SGAMEDATA, -572662307>* pThis, ::SGAMEDATA * pNode) {
    TSLink<::SGAMEDATA>* pNodeLink;
    TSLink<::SGAMEDATA>** pPrevLink;
    if (pNode) {
      pNodeLink = (TSLink<::SGAMEDATA>*)((char*)pNode + pThis->m_linkoffset);
    } else {
      pNodeLink = &pThis->m_terminator;
    }

    TSLink<::SGAMEDATA>* pNext = pNodeLink->m_prevlink;
    if (!pNext) {
      return;
    }

    pPrevLink = (TSLink<::SGAMEDATA>**)D2_StormNextLink(pNodeLink, -1);
    *pPrevLink = pNext;
    pNodeLink->m_prevlink->m_next = pNodeLink->m_next;
    pNodeLink->m_prevlink = 0;
    pNodeLink->m_next = 0;
}

// Changes the link offset; when it differs, unlinks every node first and resets the terminator.
template void TSExplicitList<SGAMEDATA, -572662307>::ChangeLinkOffset(int32_t nLinkOffset);

template<> StormLinkedListStrc * __fastcall TSExplicitList<SGAMEDATA, -572662307>::TSListConstructor(StormLinkedListStrc * pList) {
    StormLinkStrc* pHeadLink = &pList->head;
    pHeadLink->pPrevLink = 0;
    pHeadLink->pNext = 0;
    pList->head.pPrevLink = pHeadLink;
    pList->nLinkOffset = 0;
    pList->head.pNext = ~(uintptr_t)pHeadLink;
    return pList;
}

template<> void TSExplicitList<SGAMEDATA, -572662307>::HashObjectDestructorThunk() {
    ((TSHashObject<::SGAMEDATA, HASHKEY_NONE>*)this)->Destructor();
}

void __thiscall Destructor2(TSExplicitList<::SGAMEDATA, -572662307>* pThis) {
    TSLink<::SGAMEDATA>** pPrevLink;
    pThis->UnlinkAll();
    TSLink<::SGAMEDATA>* pLink = &pThis->m_terminator;
    TSLink<::SGAMEDATA>* pNext = pLink->m_prevlink;
    if (!pNext) {
      return;
    }

    pPrevLink = (TSLink<::SGAMEDATA>**)D2_StormNextLink(pLink, -1);
    *pPrevLink = pNext;
    pLink->m_prevlink->m_next = pLink->m_next;
    pLink->m_prevlink = 0;
    pLink->m_next = 0;
}

// Destructor: unlinks every chunk, then unlinks the terminator.
template void TSExplicitList<TSHashObjectChunk<SGAMEDATA, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>::Destructor();

template TSExplicitList<TSHashObjectChunk<::SGAMEDATA, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>* TSExplicitList<TSHashObjectChunk<SGAMEDATA, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>::Constructor();

template<> void TSExplicitList<SGAMEDATA, -572662307>::PlacementConstructor() {
    if (!this) {
      return;
    }

    TSLink<::SGAMEDATA>* pLink = &this->m_terminator;
    pLink->m_prevlink = 0;
    pLink->m_next = 0;
    this->m_terminator.m_prevlink = pLink;
    this->m_linkoffset = -0x22222223;
    this->m_terminator.m_next = ~(uintptr_t)pLink;
}

TSExplicitList<::SGAMEDATA, -572662307>* __thiscall CopyConstructor2(TSExplicitList<::SGAMEDATA, -572662307>* pThis, TSExplicitList<::SGAMEDATA, -572662307>* pSource) {
    TSLink<::SGAMEDATA>* pLink = &pThis->m_terminator;
    pLink->m_prevlink = 0;
    pLink->m_next = 0;
    int nListId = pSource->m_linkoffset;
    pLink->m_prevlink = pLink;
    pThis->m_linkoffset = nListId;
    pThis->m_terminator.m_next = ~(uintptr_t)pLink;
    return pThis;
}

template<> __attribute__((noinline)) inline void TSGrowableArray<SGAMEDATA>::ReallocData(uint32_t nAlloc) {
    ::SGAMEDATA* pOldBuffer = this->m_data;
    for (uint32_t i = nAlloc; i < this->m_count; i++) {
      pOldBuffer[i].Destructor();
    }

    this->m_alloc = nAlloc;
    this->m_data = (::SGAMEDATA*)Storm::Source::SMem::SMemReAlloc((uint32_t*)pOldBuffer, nAlloc * sizeof(::SGAMEDATA), D2Client::GAME::Game::gszTypeNameSGameData, -2, 0x10);
    if (this->m_data) {
      return;
    }

    this->m_data = (::SGAMEDATA*)Storm::Source::SMem::SMemAlloc(nAlloc * sizeof(::SGAMEDATA), D2Client::GAME::Game::gszTypeNameSGameData, -2, 0);
    if (!pOldBuffer) {
      return;
    }

    uint32_t nCount = this->m_count;
    if (nAlloc < nCount) {
      nCount = nAlloc;
    }
    for (uint32_t j = 0; j < nCount; j++) {
      ::SGAMEDATA* pNew = &this->m_data[j];
      if (pNew) {
        D2Client::GAME::Game::CopyConstructor(pNew, &pOldBuffer[j]);
      }
      pOldBuffer[j].Destructor();
    }

    Storm::Source::SMem::SMemFree(pOldBuffer, D2Client::GAME::Game::gszTypeNameSGameData, -2, 0);
}

static inline uint32_t D2_RoundUp(uint32_t n, uint32_t g) {
    if (n % g) {
        n = g - n % g + n;
    }
    return n;
}

template<> void TSGrowableArray<SGAMEDATA>::Reserve(uint32_t nCount, int32_t bRound) {
    nCount = nCount + this->m_count;
    if (nCount <= this->m_alloc) {
      return;
    }
    if (bRound) {
      uint32_t nGranularity;
      nGranularity = this->m_chunk;
      if (!nGranularity) {
        nGranularity = this->CalcChunkSize(nCount);
      }

      nCount = D2_RoundUp(nCount, nGranularity);
    }

    this->ReallocData(nCount);
}

// The TSGrowableArray constructor: an empty array.
TSGrowableArray<::SGAMEDATA> * __fastcall ConstructSGameDataGrowableArray(TSGrowableArray<::SGAMEDATA> * pArray) {
    memset(pArray, 0, sizeof(*pArray));
    return pArray;
}

template<> __attribute__((noinline)) inline ::SGAMEDATA * TSGrowableArray<SGAMEDATA>::New() {
    uint32_t nNeeded = this->m_count + 1;
    if (nNeeded > this->m_alloc) {
      uint32_t nGranularity;
      nGranularity = this->m_chunk;
      if (!nGranularity) {
        nGranularity = this->CalcChunkSize(nNeeded);
      }

      nNeeded = D2_RoundUp(nNeeded, nGranularity);
      this->ReallocData(nNeeded);
    }

    ::SGAMEDATA* pNewEntry = this->m_data + this->m_count;
    if (pNewEntry) {
      pNewEntry->m_linktoslot.m_prevlink = 0;
      pNewEntry->m_linktoslot.m_next = 0;
      pNewEntry->m_linktofull.m_prevlink = 0;
      pNewEntry->m_linktofull.m_next = 0;
    }

    return &this->m_data[this->m_count++];
}

// Grows the capacity to m_count + nCount without rounding.
template<> void TSGrowableArray<SGAMEDATA>::ReserveNoRound(uint32_t nCount) {
    uint32_t nNewCount = this->m_count + nCount;
    if (nNewCount <= this->m_alloc) {
      return;
    }

    this->ReallocData(nNewCount);
}

template<> void TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::DestructorUnwindThunk2() {
    ((TSGrowableArray<::SGAMEDATA>*)this)->New();
}

// The TSHashObjectChunk<SGAMEDATA> constructor: an empty array and an unlinked chunk link.
TSHashObjectChunk<::SGAMEDATA, HASHKEY_NONE> * __fastcall ConstructSGameDataHashObjectChunk(TSHashObjectChunk<::SGAMEDATA, HASHKEY_NONE> * pChunk) {
    memset(pChunk, 0, sizeof(*pChunk));
    return pChunk;
}

template<> TSHashObjectChunk<::SGAMEDATA, HASHKEY_NONE>* TSExplicitList<TSHashObjectChunk<SGAMEDATA, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>::NewNode(uint32_t nLocation, uint32_t nExtraBytes, uint32_t dwFlags) {
    TSHashObjectChunk<::SGAMEDATA, HASHKEY_NONE>* pChunkNew = (TSHashObjectChunk<::SGAMEDATA, HASHKEY_NONE>*)Storm::Source::SMem::SMemAlloc(nExtraBytes + sizeof(SGAMEDATAChunk), D2Client::GAME::Record::gszTypeNameSGameDataHashChunk, -2, dwFlags | 8);
    TSHashObjectChunk<::SGAMEDATA, HASHKEY_NONE>* pChunk;
    if (pChunkNew) {
      pChunkNew->nArrayAlloc = 0;
      pChunkNew->nArrayCount = 0;
      pChunkNew->pArray = 0;
      pChunkNew->nArrayChunk = 0;
      pChunkNew->m_link.m_prevlink = 0;
      pChunkNew->m_link.m_next = 0;
      pChunk = pChunkNew;
    } else {
      pChunk = 0;
    }
    if (nLocation) {
      this->LinkNode(pChunk, nLocation, nullptr);
    }

    return pChunk;
}

template<> void TSHashTableReuse<SGAMEDATA, HASHKEY_NONE, 0>::DestructorThunk() {
    this->TSHashTableReuse::~TSHashTableReuse();
}

template TSExportTableSimple<SGAMEDATA, HSGAMEDATA__*, 0>::TSExportTableSimple();

template TSExportTableSync<SGAMEDATA, HSGAMEDATA__*, HSGAMEDATALOCK__*, CCritSect, 0>::TSExportTableSync();

// Static data members

