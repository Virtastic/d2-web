#include "Source/Storm/H/stpl.h"
#include "Source/D2Common/Chat/Ignorelist/StringEntryNode.h"
#include "Source/D2Headers/d2_platform.h"

// operator[]: address of element nIndex.
template<> TSExplicitList<::StringEntryNode, -572662307>* TSGrowableArray<TSExplicitList<StringEntryNode, -572662307>>::OperatorIndex(uint32_t nIndex) {
    return this->m_data + nIndex;
}

int __fastcall ReturnFourStringEntry1() {
    return 4;
}

int __fastcall ReturnFourStringEntry2() {
    return 4;
}

template<> TSLink<::StringEntryNode>* TSLink<StringEntryNode>::NextLink(intptr_t nLinkOffset) {
    intptr_t nNextOffset = this->m_next;
    if (nNextOffset < 0) {
      return (TSLink<::StringEntryNode>*)~nNextOffset;
    }
    if (nLinkOffset < 0) {
      nLinkOffset = (intptr_t)this - this->m_prevlink->m_next;
    }

    return (TSLink<::StringEntryNode>*)(nNextOffset + nLinkOffset);
}

// TSLink<StringEntryNode>::Next: the next node, or NULL at the list terminator.
::StringEntryNode * __fastcall GameNext3(TSLink<::StringEntryNode> * pLink) {
    return pLink->m_next <= 0 ? 0 : (::StringEntryNode*)pLink->m_next;
}

template void TSLink<StringEntryNode>::Constructor();

// Test a flag bit in nBucketMask field of the hash table
template<> uint32_t TSHashTable<StringEntryNode, HASHKEY_STRI>::CalcSlot(uint32_t dwHashVal) {
    return this->nSlotMask & dwHashVal;
}

// TSLink<StringEntryNode>::Next: the next node, or NULL at the list terminator.
::StringEntryNode * __fastcall GameNext4(TSLink<::StringEntryNode> * pLink) {
    return pLink->m_next <= 0 ? 0 : (::StringEntryNode*)pLink->m_next;
}

// A base pointer plus a byte offset, as the list templates address a node's link.
uint8_t * __fastcall AddByteOffsetStringEntry(uint8_t * pBase, intptr_t nOffset) {
    return pBase + nOffset;
}

// Static data members

