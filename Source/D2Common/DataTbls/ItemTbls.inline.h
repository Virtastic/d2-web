#pragma once

#include "Source/D2Common/DataTbls/ItemTbls.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/Skills/Skills.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Common::DATATBLS::ItemTbls {

#ifndef D2_DEFINED_INLINE_GetSetsLine
#define D2_DEFINED_INLINE_GetSetsLine
__attribute__((noinline)) inline D2SetsTxt * __fastcall GetSetsLine(int32_t nSetId) {
    if (nSetId >= 0 && nSetId < ITEMS::Items::sgptDataTable->nTxtSetsSize) {
      return ITEMS::Items::sgptDataTable->pTxtSets + nSetId;
    }

    return nullptr;
}
#endif

#ifndef D2_DEFINED_INLINE_GetSetItemsLine
#define D2_DEFINED_INLINE_GetSetItemsLine
__attribute__((noinline)) inline D2SetItemsTxt * __fastcall GetSetItemsLine(int32_t nSetItemId) {
    if (nSetItemId >= 0 && nSetItemId < ITEMS::Items::sgptDataTable->nTxtSetItemsSize) {
      return ITEMS::Items::sgptDataTable->pTxtSetItems + nSetItemId;
    }

    return nullptr;
}
#endif

#ifndef D2_DEFINED_INLINE_InvGetUniqueItemsTxtLine
#define D2_DEFINED_INLINE_InvGetUniqueItemsTxtLine
inline D2UniqueItemsTxt * __fastcall InvGetUniqueItemsTxtLine(int32_t nFileIndex) {
    if (nFileIndex >= 0 && nFileIndex < ITEMS::Items::sgptDataTable->nTxtUniqueItemsSize) {
      return ITEMS::Items::sgptDataTable->pTxtUniqueItems + nFileIndex;
    }

    return nullptr;
}
#endif

} // namespace D2Common::DATATBLS::ItemTbls