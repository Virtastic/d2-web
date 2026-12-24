#include "Source/D2Client/D2Hell/Src/Archive.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/D2Hell/Src/Archive.inline.h"

namespace D2Client::Archive {

intptr_t __fastcall InitTerminator(StormLinkedListStrc * pList) {
    StormLinkStrc* pLink = &pList->head;
    pLink->pPrevLink = pLink;
    pList->head.pNext = ~(uintptr_t)pLink;
    return ~(uintptr_t)pLink;
}

uint32_t __fastcall GetHead(int * pList) {
    return pList[2] <= 0 ? 0 : pList[2];
}

uint32_t * __fastcall InitLink(uint32_t * pData) {
    *pData = 0;
    pData[1] = 0;
    return pData;
}

void __fastcall LinkedListUnlinkSelf(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevLink;
    StormLinkStrc* pLink = pNode->pPrevLink;
    if (!pLink) {
      return;
    }

    ppPrevLink = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevLink = pLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

void __thiscall UnlinkNode(StormLinkedListStrc * pThis, int * pNode) {
    StormLinkStrc** pPrevLink;
    if (!pNode) {
      pNode = (int*)&pThis->head;
    }

    StormLinkStrc* nNext = ((StormLinkStrc*)pNode)->pPrevLink;
    if (!nNext) {
      return;
    }

    pPrevLink = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *pPrevLink = nNext;
    ((StormLinkStrc*)pNode)->pPrevLink->pNext = ((StormLinkStrc*)pNode)->pNext;
    ((StormLinkStrc*)pNode)->pPrevLink = 0;
    ((StormLinkStrc*)pNode)->pNext = 0;
}

// The TSList constructor: an empty list with link offset 0.
StormLinkedListStrc * __fastcall InitList(StormLinkedListStrc * pList) {
    StormLinkStrc* pLink = &pList->head;
    pLink->pPrevLink = 0;
    pLink->pNext = 0;
    pList->head.pPrevLink = pLink;
    pList->nLinkOffset = 0;
    pList->head.pNext = ~(uintptr_t)pLink;
    return pList;
}

void __thiscall LinkNode(StormLinkedListStrc * pList, StormLinkStrc * pNode, int32_t nMode, StormLinkStrc * pTarget) {
    StormLinkStrc** pPrevLink;
    StormLinkStrc* pCurNode = pNode;
    if (!pNode) {
      pCurNode = &pList->head;
    }

    StormLinkStrc* pNext = pCurNode->pPrevLink;
    if (pNext) {
      pPrevLink = (StormLinkStrc**)D2_StormNextLink(pCurNode, -1);
      *pPrevLink = pNext;
      pCurNode->pPrevLink->pNext = pCurNode->pNext;
      pCurNode->pPrevLink = 0;
      pCurNode->pNext = 0;
    }
    if (!pTarget) {
      pTarget = &pList->head;
    }

    switch (nMode) {
      case 1:
        {
          pCurNode->pPrevLink = pTarget;
          pCurNode->pNext = pTarget->pNext;
          *(StormLinkStrc**)D2_StormNextLink(pTarget, pList->nLinkOffset) = pCurNode;
          pTarget->pNext = (intptr_t)pNode;
          return;
        }
      default:
        {
          pNext = pTarget->pPrevLink;
          pCurNode->pPrevLink = pNext;
          pCurNode->pNext = pNext->pNext;
          pNext->pNext = (intptr_t)pNode;
          pTarget->pPrevLink = pCurNode;
          return;
        }
    }
}

StormLinkStrc * __fastcall InitLink2(StormLinkStrc * pLink) {
    pLink->pPrevLink = 0;
    pLink->pNext = 0;
    return pLink;
}

void __fastcall LinkedListUnlinkSelf2(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevLink;
    StormLinkStrc* pLink = pNode->pPrevLink;
    if (!pLink) {
      return;
    }

    ppPrevLink = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevLink = pLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

uint32_t * __fastcall InitLink3(uint32_t * pData) {
    *pData = 0;
    pData[1] = 0;
    return pData;
}

void __fastcall LinkedListUnlinkSelf3(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevLink;
    StormLinkStrc* pLink = pNode->pPrevLink;
    if (!pLink) {
      return;
    }

    ppPrevLink = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevLink = pLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

} // namespace D2Client::Archive