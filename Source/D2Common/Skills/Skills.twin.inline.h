#pragma once

#include "Source/D2Common/Skills/Skills.inline.h"

namespace D2Common::Skills {

static inline D2SkillDescTxt * GetSkillDescriptionInline(eD2Skills eSkillId) {
    D2SkillsTxt* pSkillsTxt = TXT_Skills_GetLineInline(eSkillId);
    if (pSkillsTxt) {
      int nSkillDescIdx = pSkillsTxt->skilldesc;
      if (nSkillDescIdx >= 0 && nSkillDescIdx < ITEMS::Items::sgptDataTable->nTxtSkillDescSize) {
        return ITEMS::Items::sgptDataTable->pTxtSkillDesc + nSkillDescIdx;
      }
    }

    return nullptr;
}

static inline int32_t MISSILE_GetBoltSpeedInline(eD2Skills eSkill, int32_t nSkillLevel) {
    D2SkillsTxt* pSkillsTxtLine = TXT_Skills_GetLineInline(eSkill);
    if (!pSkillsTxtLine) {
      return 0;
    }
    if (nSkillLevel <= 0) {
      return 0;
    }

    return (nSkillLevel - 1) * pSkillsTxtLine->Param[3] + pSkillsTxtLine->Param[2];
}

} // namespace D2Common::Skills
