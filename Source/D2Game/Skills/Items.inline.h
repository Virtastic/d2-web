#pragma once

#include "Source/D2Game/Skills/Items.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/DataTbls/ItemTbls.h"
#include "Source/D2Common/Items/ItemMods.h"
#include "Source/D2Common/Items/Items.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Game::SKILLS::Items {

static inline uint16_t ITEMMOD_GetMaxAffixGroupVersionedInline(int32_t bPrefix, D2UnitStrc * pItem) {
    if (D2Common::ITEMS::Items::GetItemDataItemVersion(pItem) >= 1) {
      return GetMaxToRoll(bPrefix, pItem);
    }

    return GetMaxAffixGroupClassic(bPrefix, pItem);
}

// True when one of the item's three prefix (or suffix) slots already holds nAffix or an affix of the same
// group.
static D2_FORCEINLINE BOOL ITEMMOD_HasAffixOrAffixGroupInline(D2UnitStrc * pItem, uint16_t nAffix, int32_t bIsPrefix) {
    for (int nSlot = 0; nSlot < 3; ++nSlot) {
      const uint16_t nSlotAffix = bIsPrefix ? D2Common::ITEMS::Items::GetMagicPrefix(pItem, nSlot) : D2Common::ITEMS::Items::GetMagicSuffix(pItem, nSlot);
      D2MagicAffixTxt* pSlotAffixTxt = D2Common::DATATBLS::ItemTbls::MagicaffixesGetLine(nSlotAffix);
      if (pSlotAffixTxt) {
        D2MagicAffixTxt* pAffixTxt = D2Common::DATATBLS::ItemTbls::MagicaffixesGetLine(nAffix);
        if (nAffix == nSlotAffix || pAffixTxt->group == pSlotAffixTxt->group) {
          return TRUE;
        }
      }
    }

    return FALSE;
}

static D2_FORCEINLINE void ITEMMOD_ApplyMagicAffixStatsInline(D2UnitStrc * pItem) {
    D2Common::ITEMS::Items::EditItemDataItemFlag(pItem, ITEMFLAG_IDENTIFIED, 0);
    for (int nSlot = 0; nSlot < 3; ++nSlot) {
      D2MagicAffixTxt* pPrefixTxt = D2Common::DATATBLS::ItemTbls::MagicaffixesGetLine(D2Common::ITEMS::Items::GetMagicPrefix(pItem, nSlot));
      if (pPrefixTxt) {
        D2Common::ITEMS::ItemMods::ApplyRuneAndGemStats(0, nullptr, pItem, pPrefixTxt, 0, 0);
      }

      D2MagicAffixTxt* pSuffixTxt = D2Common::DATATBLS::ItemTbls::MagicaffixesGetLine(D2Common::ITEMS::Items::GetMagicSuffix(pItem, nSlot));
      if (pSuffixTxt) {
        D2Common::ITEMS::ItemMods::ApplyRuneAndGemStats(0, nullptr, pItem, pSuffixTxt, 0, 0);
      }
    }
}

} // namespace D2Game::SKILLS::Items
