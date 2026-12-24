#include "Source/Storm/H/stpl.h"
#include "Source/D2Common/Chat/Ignorelist/MappingEntryNode.h"
#include "Source/D2Headers/d2_platform.h"

// operator[]: address of element nIndex.
template<> TSExplicitList<::MappingEntryNode, -572662307>* TSGrowableArray<TSExplicitList<MappingEntryNode, -572662307>>::OperatorIndex(uint32_t nIndex) {
    return this->m_data + nIndex;
}

template<> TSLink<::MappingEntryNode>* TSLink<MappingEntryNode>::NextLink(intptr_t nLinkOffset) {
    intptr_t nNextOffset = this->m_next;
    if (nNextOffset < 0) {
      return (TSLink<::MappingEntryNode>*)~nNextOffset;
    }
    if (nLinkOffset < 0) {
      nLinkOffset = (intptr_t)this - this->m_prevlink->m_next;
    }

    return (TSLink<::MappingEntryNode>*)(nNextOffset + nLinkOffset);
}

// Test a flag bit in nBucketMask field of the hash table (variant 2)
template<> uint32_t TSHashTable<MappingEntryNode, HASHKEY_STRI>::CalcSlot(uint32_t dwHashVal) {
    return this->nSlotMask & dwHashVal;
}
