#pragma once

#include "Source/D2Common/Monsters/MONSTERS.h"
#include "Source/D2Common/D2MonStatsTxt.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Common::Monsters::MONSTERS {

#ifndef D2_DEFINED_INLINE_GetMonsterClassByDifficulty
#define D2_DEFINED_INLINE_GetMonsterClassByDifficulty
inline int32_t __fastcall GetMonsterClassByDifficulty(int32_t nMonstatId, int32_t nDifficulty) {
    int nDiffStep;
    D2MonStatsTxt* pMonStatLine = nMonstatId >= 0 && nMonstatId < ITEMS::Items::sgptDataTable->nTxtMonStatsSize ? ITEMS::Items::sgptDataTable->pTxtMonStats + nMonstatId : nullptr;
    if (!pMonStatLine) {
      return -1;
    }

    int32_t nClassId = (int32_t)pMonStatLine->BaseId;
    for (nDiffStep = 0; nDiffStep < nDifficulty; nDiffStep++) {
      nClassId = (int32_t)pMonStatLine->NextInClass;
      pMonStatLine = nClassId >= 0 && nClassId < ITEMS::Items::sgptDataTable->nTxtMonStatsSize ? ITEMS::Items::sgptDataTable->pTxtMonStats + nClassId : nullptr;
      if (!pMonStatLine) {
        return nClassId;
      }
    }

    return nClassId;
}
#endif

} // namespace D2Common::Monsters::MONSTERS