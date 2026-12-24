#pragma once

#include "Source/D2Common/DataTbls/DataTbls.h"
#include "Source/D2Common/D2CharStatsTxt.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Common::DATATBLS::DataTbls {

#ifndef D2_DEFINED_INLINE_StatesGetLine
#define D2_DEFINED_INLINE_StatesGetLine
__attribute__((noinline)) inline D2StatesTxt * __fastcall StatesGetLine(eD2States eState) {
    if ((int)eState >= 0 && (int)eState < ITEMS::Items::sgptDataTable->nTxtStatesSize) {
      return ITEMS::Items::sgptDataTable->pTxtStates + eState;
    }

    return nullptr;
}
#endif

static inline D2StatesTxt * TXT_States_GetLineInline(eD2States eState) {
    if ((int)eState >= 0 && (int)eState < ITEMS::Items::sgptDataTable->nTxtStatesSize) {
      return ITEMS::Items::sgptDataTable->pTxtStates + eState;
    }

    return nullptr;
}

#ifndef D2_DEFINED_INLINE_D2ApplyPercent
#define D2_DEFINED_INLINE_D2ApplyPercent
__attribute__((noinline)) inline int32_t __fastcall D2ApplyPercent(int32_t nValue, int32_t nPercent, int32_t n100Percent) {
    if (!n100Percent) {
      return 0;
    }
    if (nValue > 0x100000) {
      if (n100Percent > nValue >> 4) {
        return (int32_t)((int64_t)nValue * nPercent / n100Percent);
      }
      return nValue / n100Percent * nPercent;
    }
    if (nPercent > 0x10000) {
      if (n100Percent > nPercent >> 4) {
        return (int32_t)((int64_t)nValue * nPercent / n100Percent);
      }
      return nPercent / n100Percent * nValue;
    }
    return nValue * nPercent / n100Percent;
}
#endif

static D2_FORCEINLINE int32_t D2ApplyPercentInline(int32_t nValue, int32_t nPercent, int32_t n100Percent) {
    if (nValue > 0x100000) {
      if (nValue >> 4 < n100Percent) {
        return (int32_t)((int64_t)nPercent * (int64_t)nValue / n100Percent);
      }
      return nValue / n100Percent * nPercent;
    }
    if (nPercent > 0x10000) {
      if (nPercent >> 4 < n100Percent) {
        return (int32_t)((int64_t)nPercent * (int64_t)nValue / n100Percent);
      }
      return nPercent / n100Percent * nValue;
    }
    return nPercent * nValue / n100Percent;
}

inline D2CharStatsTxt * __fastcall InvGetCharStatsTxtLine(int32_t nClassId) {
    if (nClassId >= 0 && nClassId < ITEMS::Items::sgptDataTable->nTxtCharStatsSize) {
      return ITEMS::Items::sgptDataTable->pTxtCharStats + nClassId;
    }

    return nullptr;
}

static inline D2CharStatsTxt * INV_GetCharStatsTxtLineInline(int32_t nClassId) {
    if (nClassId >= 0 && nClassId < ITEMS::Items::sgptDataTable->nTxtCharStatsSize) {
      return ITEMS::Items::sgptDataTable->pTxtCharStats + nClassId;
    }

    return nullptr;
}

#ifndef D2_DEFINED_INLINE_GetSkillParam41
#define D2_DEFINED_INLINE_GetSkillParam41
inline int32_t __fastcall GetSkillParam4(eD2Skills eSkill) {
    D2SkillsTxt* pSkillsTxt = (int)eSkill >= 0 && (int)eSkill < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + eSkill : nullptr;
    if (!pSkillsTxt) {
      return 0;
    }

    return pSkillsTxt->Param[4];
}
#endif

} // namespace D2Common::DATATBLS::DataTbls