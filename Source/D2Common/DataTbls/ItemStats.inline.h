#pragma once

#include "Source/D2Common/DataTbls/ItemStats.h"
#include "Source/D2Common/Skills/Skills.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Common::DATATBLS::ItemStats {

#ifndef D2_DEFINED_INLINE_ItemStatCostGetLine
#define D2_DEFINED_INLINE_ItemStatCostGetLine
__attribute__((noinline)) inline D2ItemStatCostTxt * __fastcall ItemStatCostGetLine(eD2UnitStat eUnitStat) {
    if ((int)eUnitStat >= 0 && (int)eUnitStat < ITEMS::Items::sgptDataTable->nTxtItemStatCostSize) {
      return ITEMS::Items::sgptDataTable->pTxtItemStatCost + eUnitStat;
    }

    return nullptr;
}
#endif

} // namespace D2Common::DATATBLS::ItemStats