#pragma once

#include "Source/D2Common/D2Common.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Game::Quests::QUESTS {

// A superunique's hard-coded index (superuniques.txt hcIdx), -1 out of range. In the header only its callers
// include.
D2_FORCEINLINE int __fastcall GetSuperUniqueHcIdx(int nIndex) {
    if (nIndex >= 0 && nIndex < D2Common::ITEMS::Items::sgptDataTable->nTxtSuperUniquesSize) {
      return D2Common::ITEMS::Items::sgptDataTable->pTxtSuperUniques[nIndex].hcIdx;
    }

    return -1;
}

} // namespace D2Game::Quests::QUESTS
