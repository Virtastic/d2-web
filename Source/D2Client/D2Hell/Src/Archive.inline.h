#pragma once

#include "Source/D2Client/D2Hell/Src/Archive.h"
#include "Source/Storm/Storm.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Client::Archive {

#ifndef D2_DEFINED_INLINE_ClearList
#define D2_DEFINED_INLINE_ClearList
__attribute__((noinline)) inline void __fastcall ClearList(StormLinkedListStrc * nList) {
    StormLinkStrc** pPrevLink;
    StormLinkStrc* pNode;
    while (true) {
      StormLinkStrc* pNext;
      pNode = (intptr_t)(StormLinkStrc*)nList->head.pNext > 0 ? (StormLinkStrc*)nList->head.pNext : 0;
      if (!pNode) {
        break;
      }

      pNext = pNode->pPrevLink;
      if (pNext) {
        pPrevLink = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
        *pPrevLink = pNext;
        pNode->pPrevLink->pNext = pNode->pNext;
        pNode->pPrevLink = 0;
        pNode->pNext = 0;
      }
    }
}
#endif

} // namespace D2Client::Archive