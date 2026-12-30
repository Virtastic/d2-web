#include "Source/D2Common/Items/ImmunityCharmRows.h"

#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Common/DataTbls/DataTbls.h"
#include "Source/D2Common/DataTbls/MonsterTbls.h"
#include "Source/D2Common/Items/Items.h"
#include "Source/D2Headers/D2UnitAccess.h"

#include <string.h>

namespace D2Common::ITEMS::ImmunityCharmRows {

// The numbers are those of the later game this idea is known from; the names are our own.
const Kind gaKinds[kKinds] = {
    {"Thawed Heart", "Breaks monsters' immunity to cold", UNITSTAT_coldresist, -90, -70, 30},
    {"Quenched Ember", "Breaks monsters' immunity to fire", UNITSTAT_fireresist, -90, -70, 30},
    {"Grounded Storm", "Breaks monsters' immunity to lightning", UNITSTAT_lightresist, -90, -70, 20},
    {"Purged Venom", "Breaks monsters' immunity to poison", UNITSTAT_poisonresist, -90, -70, 12},
    {"Cracked Ward", "Breaks monsters' immunity to physical damage", UNITSTAT_damageresist, -20, -10, 6},
    {"Hollow Seal", "Breaks monsters' immunity to magic", UNITSTAT_magicresist, -65, -45, 3},
};

namespace {

constexpr uint32_t kGrandCharm = 0x20336d63;  // "cm3 "
constexpr int32_t kSaveAdd = 200;             // eight bits then hold -200 to 55
constexpr int16_t kLevel = 69;
constexpr int16_t kRequiredLevel = 75;

int32_t gnFirst = -1;

// The row of properties.txt that does nothing but add to this stat.
int32_t PropertyOf(int32_t nStat) {
    const D2DataTableTxtStrc & t = *Items::sgptDataTable;
    for (int32_t i = 0; i < t.nTxtPropertiesSize; i++) {
        const D2PropertiesTxt & p = t.pTxtProperties[i];
        if (p.func[0] == 1 && p.stat[0] == nStat && !p.func[1]) {
            return i;
        }
    }
    return -1;
}

} // namespace

int32_t Append(void ** ppUniqueItems, int32_t nRows) {
    gnFirst = -1;
    const D2UniqueItemsTxt * pRows = (const D2UniqueItemsTxt *)*ppUniqueItems;
    int32_t nLike = 0;
    while (nLike < nRows && pRows[nLike].dwItemCode != kGrandCharm) {
        nLike++;
    }
    int32_t anProperty[kKinds];
    for (int i = 0; i < kKinds; i++) {
        anProperty[i] = PropertyOf(gaKinds[i].nResistStat);
        if (anProperty[i] < 0) {
            return nRows;
        }
    }
    if (nLike == nRows) {
        return nRows;
    }

    D2UniqueItemsTxt * pAll = (D2UniqueItemsTxt *)DATATBLS::DataTbls::GrowBinTable(*ppUniqueItems, nRows, nRows + kKinds, sizeof(D2UniqueItemsTxt));
    *ppUniqueItems = pAll;
    for (int i = 0; i < kKinds; i++) {
        D2UniqueItemsTxt & r = pAll[nRows + i];
        r = pAll[nLike];
        memset(r.index, 0, sizeof(r.index));
        strncpy(r.index, gaKinds[i].szName, sizeof(r.index) - 1);
        memset(r.invfile, 0, sizeof(r.invfile));  // a grand charm's own pictures
        r.enabled = 0;
        r.nolimit = 1;
        r.carry1 = 0;
        r.ladder = 0;
        r.rarity = 1;
        r.lvl = kLevel;
        r.lvlReq = kRequiredLevel;
        D2SetsTxtFStrc * pProperties = (D2SetsTxtFStrc *)r.sEntry;
        for (int n = 0; n < (int)_countof(r.sEntry); n++) {
            pProperties[n] = {-1, 0, 0, 0};
        }
        pProperties[0] = {anProperty[i], 0, gaKinds[i].nWorst, gaKinds[i].nBest};
    }
    gnFirst = nRows;
    return nRows + kKinds;
}

int32_t RowOf(int nKind) {
    return gnFirst < 0 || nKind < 0 || nKind >= kKinds ? -1 : gnFirst + nKind;
}

int KindOf(int32_t nRow) {
    return gnFirst < 0 || nRow < gnFirst || nRow >= gnFirst + kKinds ? -1 : nRow - gnFirst;
}

int KindOfItem(D2UnitStrc * pItem) {
    if (!pItem || UnitGetType(pItem) != UNIT_ITEM || !pItem->pUnitData.pUnitDataItem) {
        return -1;
    }
    const D2UnitDataItemStrc * pData = pItem->pUnitData.pUnitDataItem;
    if (pData->eQuality != QUALITY_UNIQUE || !(pData->dwItemFlags & ITEMFLAG_IDENTIFIED)) {
        return -1;
    }
    return KindOf(Items::GetItemDataFileIndex(pItem));
}

int32_t SaveAdd(D2UnitStrc * pItem, int32_t nStat, int32_t nTableSaveAdd) {
    if (!pItem || Items::GetItemQuality(pItem) != QUALITY_UNIQUE) {
        return nTableSaveAdd;
    }
    const int nKind = KindOf(Items::GetItemDataFileIndex(pItem));
    return nKind >= 0 && gaKinds[nKind].nResistStat == nStat ? kSaveAdd : nTableSaveAdd;
}

} // namespace D2Common::ITEMS::ImmunityCharmRows
