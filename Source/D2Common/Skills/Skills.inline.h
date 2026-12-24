#pragma once

#include "Source/D2Common/Skills/Skills.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/D2SkillsTxt.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Common::Skills {

#ifndef D2_DEFINED_INLINE_GetLine
#define D2_DEFINED_INLINE_GetLine
__attribute__((noinline)) inline D2SkillsTxt * __fastcall GetLine(eD2Skills eSkill) {
    if ((int)eSkill >= 0 && (int)eSkill < ITEMS::Items::sgptDataTable->nTxtSkillsCount) {
      return ITEMS::Items::sgptDataTable->pTxtSkills + eSkill;
    }

    return nullptr;
}
#endif

static inline D2SkillsTxt * TXT_Skills_GetLineInline(eD2Skills eSkill) {
    if ((int)eSkill >= 0 && (int)eSkill < ITEMS::Items::sgptDataTable->nTxtSkillsCount) {
      return ITEMS::Items::sgptDataTable->pTxtSkills + eSkill;
    }

    return nullptr;
}

__attribute__((noinline)) inline void __fastcall StoreLastSkillHit(eSkillEType pSkill, D2UnitStrc * pUnit, eD2UnitType nUnitType, uint32_t nUid) {
    if (!(pUnit && pUnit->eUnitType == UNIT_PLAYER && pUnit->pUnitData.pUnitDataPlayer)) {
      return;
    }

    pUnit->pUnitData.pUnitDataPlayer->bHasPendingInteract = 1;
    pUnit->pUnitData.pUnitDataPlayer->eQueuedSkillId = pSkill;
    pUnit->pUnitData.pUnitDataPlayer->eTargetUnitType = nUnitType;
    pUnit->pUnitData.pUnitDataPlayer->nTargetUnitGUID = nUid;
}

#ifndef D2_DEFINED_INLINE_GetSkillDescription
#define D2_DEFINED_INLINE_GetSkillDescription
inline D2SkillDescTxt * __fastcall GetSkillDescription(eD2Skills eSkillId) {
    D2SkillsTxt* pSkillsTxt = (int)eSkillId >= 0 && (int)eSkillId < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + eSkillId : nullptr;
    if (pSkillsTxt) {
      int nSkillDescIdx;
      nSkillDescIdx = (int)pSkillsTxt->skilldesc;
      if (nSkillDescIdx >= 0 && nSkillDescIdx < ITEMS::Items::sgptDataTable->nTxtSkillDescSize) {
        return ITEMS::Items::sgptDataTable->pTxtSkillDesc + nSkillDescIdx;
      }
    }

    return nullptr;
}
#endif

#ifndef D2_DEFINED_INLINE_GetMaxLevelForSkill
#define D2_DEFINED_INLINE_GetMaxLevelForSkill
__attribute__((noinline)) inline int32_t __fastcall GetMaxLevelForSkill(int32_t skillId) {
    int32_t nMaxLevel;
    if (!(skillId < 0 || skillId >= ITEMS::Items::sgptDataTable->nTxtSkillsCount || (nMaxLevel = (int32_t)ITEMS::Items::sgptDataTable->pTxtSkills[skillId].maxlvl , nMaxLevel <= 0))) {
      return nMaxLevel;
    }

    nMaxLevel = 0x14;
    return nMaxLevel;
}
#endif

#ifndef D2_DEFINED_INLINE_GetManaCostMultiplier
#define D2_DEFINED_INLINE_GetManaCostMultiplier
inline int32_t __fastcall GetManaCostMultiplier(int32_t nSkillId) {
    D2SkillsTxt* pSkillsTxt = nSkillId >= 0 && nSkillId < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + nSkillId : nullptr;
    if (!pSkillsTxt) {
      return 0;
    }

    return pSkillsTxt->Param[0];
}
#endif

#ifndef D2_DEFINED_INLINE_MissileGetBoltSpeed
#define D2_DEFINED_INLINE_MissileGetBoltSpeed
inline int32_t __fastcall MissileGetBoltSpeed(int32_t nSkillId, int32_t nSkillLevel) {
    D2SkillsTxt* pSkillsTxtLine = nSkillId >= 0 && nSkillId < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + nSkillId : nullptr;
    if (!pSkillsTxtLine) {
      return 0;
    }
    if (nSkillLevel <= 0) {
      return 0;
    }

    return (nSkillLevel - 1) * pSkillsTxtLine->Param[3] + pSkillsTxtLine->Param[2];
}
#endif

#ifndef D2_DEFINED_INLINE_GetSkillRange
#define D2_DEFINED_INLINE_GetSkillRange
__attribute__((noinline)) inline int32_t __fastcall GetSkillRange(eD2Skills eSkill, int32_t pnSkillLevel) {
    D2SkillsTxt* pSkillsTxtLine = (int)eSkill >= 0 && (int)eSkill < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + eSkill : nullptr;
    if (!pSkillsTxtLine) {
      return 0;
    }
    if (pnSkillLevel <= 0) {
      return 0;
    }

    return (pnSkillLevel - 1) * pSkillsTxtLine->Param[1] + pSkillsTxtLine->Param[0];
}
#endif

#ifndef D2_DEFINED_INLINE_GetSkilParam1
#define D2_DEFINED_INLINE_GetSkilParam1
inline int32_t __fastcall GetSkilParam1(eD2Skills eSkill) {
    D2SkillsTxt* pSkillsTxt = (int)eSkill >= 0 && (int)eSkill < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + eSkill : nullptr;
    if (!pSkillsTxt) {
      return 0;
    }

    return pSkillsTxt->Param[1];
}
#endif

#ifndef D2_DEFINED_INLINE_GetSkilParam2
#define D2_DEFINED_INLINE_GetSkilParam2
__attribute__((noinline)) inline int32_t __fastcall GetSkilParam2(eD2Skills eSkill) {
    D2SkillsTxt* pSkillsTxt = (int)eSkill >= 0 && (int)eSkill < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + eSkill : nullptr;
    if (!pSkillsTxt) {
      return 0;
    }

    return pSkillsTxt->Param[2];
}
#endif

#ifndef D2_DEFINED_INLINE_GetSkilParam3
#define D2_DEFINED_INLINE_GetSkilParam3
__attribute__((noinline)) inline int32_t __fastcall GetSkilParam3(eD2Skills eSkill) {
    D2SkillsTxt* pSkillsTxt = (int)eSkill >= 0 && (int)eSkill < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + eSkill : nullptr;
    if (!pSkillsTxt) {
      return 0;
    }

    return pSkillsTxt->Param[3];
}
#endif

#ifndef D2_DEFINED_INLINE_GetSkillParam42
#define D2_DEFINED_INLINE_GetSkillParam42
inline int32_t __fastcall GetSkillParam4(int32_t nSkillId, int32_t nSkillLevel) {
    D2SkillsTxt* pSkillsTxt = nSkillId >= 0 && nSkillId < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + nSkillId : nullptr;
    if (!pSkillsTxt) {
      return 0;
    }
    if (nSkillLevel <= 0) {
      return 0;
    }

    return (nSkillLevel - 1) * pSkillsTxt->Param[5] + pSkillsTxt->Param[4];
}
#endif

#ifndef D2_DEFINED_INLINE_GetTxtSkillParam5
#define D2_DEFINED_INLINE_GetTxtSkillParam5
__attribute__((noinline)) inline int32_t __fastcall GetTxtSkillParam5(int32_t nSkillId) {
    D2SkillsTxt* pSkillsTxt = nSkillId >= 0 && nSkillId < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + nSkillId : nullptr;
    if (!pSkillsTxt) {
      return 0;
    }

    return pSkillsTxt->Param[5];
}
#endif

} // namespace D2Common::Skills