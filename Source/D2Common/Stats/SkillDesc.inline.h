#pragma once

#include "Source/D2Common/Stats/StatsEx.h"
#include "Source/D2Common/D2SkillsTxt.h"
#include "Source/D2Common/D2Common.globals.h"

// SkillsCheckSkillDescIndex.

namespace D2Common::Stats::StatsEx {

inline BOOL __fastcall SkillsCheckSkillDescIndex(int32_t nSkillId) {
    D2SkillsTxt* pSkillsTxt = nSkillId >= 0 && nSkillId < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + nSkillId : nullptr;
    if (pSkillsTxt) {
      int nSkillDescIndex;
      nSkillDescIndex = (int)pSkillsTxt->skilldesc;
      if (nSkillDescIndex >= 0 && nSkillDescIndex < ITEMS::Items::sgptDataTable->nTxtSkillDescSize) {
        return 1;
      }
    }

    return 0;
}

} // namespace D2Common::Stats::StatsEx
