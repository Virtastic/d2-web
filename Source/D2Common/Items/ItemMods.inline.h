#pragma once

#include "Source/D2Common/Items/ItemMods.h"
#include "Source/D2Common/DataTbls/ItemTbls.h"
#include "Source/D2Common/D2UnitStrc.h"

#include "Source/D2Headers/D2MinMax.h"

namespace D2Common::ITEMS::ItemMods {

static D2_FORCEINLINE int32_t RollPropertyValueInline(D2UnitStrc * pItem, int32_t nMin, int32_t nMax) {
    if (nMax == nMin) {
      return nMin;
    }
    if (nMax < nMin) {
      int32_t nSwap = nMax;
      nMax = nMin;
      nMin = nSwap;
    }

    int32_t nRange;
    if (Items::GetItemDataItemVersion(pItem) < 1) {
      nRange = nMax - nMin;
    } else {
      nRange = nMax - nMin + 1;
    }

    return nMin + Seed::RandomRandomNumberSelector(Items::GetItemSeed(pItem), nRange);
}

} // namespace D2Common::ITEMS::ItemMods
