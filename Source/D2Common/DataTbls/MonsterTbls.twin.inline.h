#pragma once

#include "Source/D2Common/DataTbls/MonsterTbls.inline.h"
#include "Source/D2Common/Units/Units.twin.inline.h"

namespace D2Common::DATATBLS::MonsterTbls {

static D2_FORCEINLINE D2MonStats2Txt * TXT_MonStats_GetMonStats2Inline(int32_t nClassId) {
    if (nClassId >= 0 && nClassId < ITEMS::Items::sgptDataTable->nTxtMonStatsSize) {
      const int32_t nMonStats2Id = ITEMS::Items::sgptDataTable->pTxtMonStats[nClassId].MonStatsEx;
      if (nMonStats2Id >= 0 && nMonStats2Id < ITEMS::Items::sgptDataTable->nTxtMonStatsExSize) {
        return ITEMS::Items::sgptDataTable->pTxtMonStatsEx + nMonStats2Id;
      }
    }

    return nullptr;
}

// The BaseId of a MonStats line; a class id without a line is its own base.
static D2_FORCEINLINE int32_t TXT_MonStats_GetBaseIdInline(int32_t nClassId) {
    D2MonStatsTxt* pMonStatsTxt = TXT_MonStats_GetLineInline(nClassId);
    if (!pMonStatsTxt) {
      return nClassId;
    }

    return pMonStatsTxt->BaseId;
}

// A monster unit's base class id, -1 for other units and for a base outside the MonStats table.
static D2_FORCEINLINE int32_t TXT_MonStats_GetUnitBaseIdInline(D2UnitStrc * pUnit) {
    if (Units::GetTypeInline(pUnit) == UNIT_MONSTER) {
      const int32_t nBaseId = TXT_MonStats_GetBaseIdInline(pUnit->nClassId);
      if (nBaseId >= 0 && nBaseId < ITEMS::Items::sgptDataTable->nTxtMonStatsSize) {
        return nBaseId;
      }
    }

    return -1;
}

} // namespace D2Common::DATATBLS::MonsterTbls
