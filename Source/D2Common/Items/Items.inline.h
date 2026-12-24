#pragma once

#include "Source/D2Common/Items/Items.h"
#include "Source/D2Common/DataTbls/ItemTbls.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Common/D2UnitDataItemStrc.h"
#include "Source/D2Common/Units/Units.twin.inline.h"
#include "Source/Fog/BitBuffer.h"

// windef.h's min/max.
#ifndef min
#define min(a, b) (((a) < (b)) ? (a) : (b))
#endif
#ifndef max
#define max(a, b) (((a) > (b)) ? (a) : (b))
#endif

namespace D2Common::ITEMS::Items {

static inline void ITEM_GetItemsTxt_nWidthAndHeightInline(D2UnitStrc * pUnit, uint8_t * pWidth, uint8_t * pHeight) {
    if (!(pUnit && pUnit->eUnitType == UNIT_ITEM)) {
      return;
    }

    int nClassId = pUnit->nClassId;
    D2ItemsTxt* pItemsTxt = DATATBLS::ItemTbls::ItemsGetLine(nClassId);
    if (!pItemsTxt) {
      return;
    }

    *pWidth = pItemsTxt->bInvWidth;
    *pHeight = pItemsTxt->bInvHeight;
}

static D2_FORCEINLINE eD2ItemFlag ITEM_GetItemData_eD2ItemFlagInline(D2UnitStrc * pUnit) {
    if (pUnit && pUnit->eUnitType == UNIT_ITEM && pUnit->pUnitData.pUnitDataItem) {
      return pUnit->pUnitData.pUnitDataItem->dwItemFlags;
    }

    return 0;
}

static inline uint32_t ITEM_CheckItemDataFlagInline(D2UnitStrc * pItem, eD2ItemFlag eItemFlag) {
    if (pItem->eUnitType == UNIT_ITEM && pItem->pUnitData.pUnitDataItem) {
      return pItem->pUnitData.pUnitDataItem->dwItemFlags & eItemFlag;
    }

    return 0;
}

static inline D2ItemStatCostTxt * TXT_ItemStatCost_GetLineInline(eD2UnitStat eUnitStat) {
    if ((int)eUnitStat >= 0 && (int)eUnitStat < sgptDataTable->nTxtItemStatCostSize) {
      return sgptDataTable->pTxtItemStatCost + eUnitStat;
    }

    return nullptr;
}

// Two more stat-cost line getters that DeserializeFromBitBuffer expands, each with its own bounds-test order
// (the game tells the three apart).
static D2_FORCEINLINE D2ItemStatCostTxt * ITEMS_GetStatCostRecordInline(eD2UnitStat eUnitStat) {
    if ((int)eUnitStat < sgptDataTable->nTxtItemStatCostSize && (int)eUnitStat >= 0) {
      return sgptDataTable->pTxtItemStatCost + eUnitStat;
    }

    return nullptr;
}

static D2_FORCEINLINE D2ItemStatCostTxt * ITEMS_GetItemStatCostTxtInline(eD2UnitStat eUnitStat) {
    if ((int)eUnitStat < 0 || (int)eUnitStat >= sgptDataTable->nTxtItemStatCostSize) {
      return nullptr;
    }

    return sgptDataTable->pTxtItemStatCost + eUnitStat;
}

// The item code's bit reader, a thin wrapper over Fog's.
static inline uint32_t BitManipReadInline(D2BitBufferStrc * pBitBuffer, int32_t nBits) {
    return Fog::BitBuffer::ReadUnsigned(pBitBuffer, nBits);
}

// A player's name in an item's bit stream, 7 bits a character up to a NUL, into the
// 16-byte szPlayerName. The original game stores every character up to the NUL, over the item's inventory
// pointers; here the 16th and later are read off the stream and dropped.
static inline void ReadItemPlayerName(D2BitBufferStrc * pBitBuffer, char * szName) {
    int nName = 0;
    char cName;
    do {
      cName = (char)BitManipReadInline(pBitBuffer, 7);
      if (nName < 15) {
        szName[nName++] = cName;
      }
    } while (cName);
    szName[nName] = 0;
}

static inline void SetMagixPrefixInline(D2UnitStrc * pUnit, int32_t wMagicPrefix, int32_t nIndex) {
    if (pUnit && pUnit->eUnitType == UNIT_ITEM && pUnit->pUnitData.pUnitDataItem) {
      pUnit->pUnitData.pUnitDataItem->wMagicPrefix[nIndex] = wMagicPrefix;
    }
}

// Whether an item lies on the floor (on the ground or still dropping).
static inline BOOL ITEMS_IsOnGroundInline(D2UnitStrc * pItem) {
    if (pItem && (pItem->eAnimMode.eItemMode == Ground || pItem->eAnimMode.eItemMode == Dropped)) {
      return TRUE;
    }

    return FALSE;
}

static inline D2ItemTypesTxt * ItemTypes_GetLineInline(int32_t nItemType) {
    if (nItemType >= 0 && nItemType < sgptDataTable->nTxtItemTypesSize) {
      return sgptDataTable->pTxtItemTypes + nItemType;
    }

    return nullptr;
}

} // namespace D2Common::ITEMS::Items
