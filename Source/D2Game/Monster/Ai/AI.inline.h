#pragma once

#include "Source/D2Game/Monster/Ai/AI.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Common/DataTbls/MonsterTbls.inline.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Game::Monster::AI {

static D2_FORCEINLINE uint32_t FlagBit_D2UnitStrc_eUnitFlags_2(D2UnitStrc * p) {
    if (!p) {
        return 0;
    }
    return p->eUnitFlags >> 2 & 1;
}

static D2_FORCEINLINE uint32_t FlagBit_D2UnitStrc_eUnitFlags_1(D2UnitStrc * p) {
    if (!p) {
        return 0;
    }
    return p->eUnitFlags >> 1 & 1;
}

static inline uint32_t MonStatsFlagBit(int nClassId, TxtMonStatsField0x0c nFlag) {
    D2MonStatsTxt* pMonStatsTxt = nClassId >= 0 && nClassId < D2Common::ITEMS::Items::sgptDataTable->nTxtMonStatsSize ? D2Common::ITEMS::Items::sgptDataTable->pTxtMonStats + nClassId : nullptr;
    return D2Common::DATATBLS::MonsterTbls::MONSTATS_TestFlagInline(pMonStatsTxt, nFlag);
}

} // namespace D2Game::Monster::AI
