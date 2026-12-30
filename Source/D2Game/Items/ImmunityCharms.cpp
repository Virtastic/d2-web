#include "Source/D2Game/Game/TerrorZones.h"
#include "Source/D2Game/Items/ImmunityCharms.h"

#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/D2MonStatsTxt.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Common/DataTbls/ItemTbls.h"
#include "Source/D2Common/DataTbls/LvlTbls.h"
#include "Source/D2Common/DataTbls/MonsterTbls.h"
#include "Source/D2Common/Dungeon/Dungeon.h"
#include "Source/D2Common/Inventory/Inventory.h"
#include "Source/D2Common/Items/ImmunityCharmRows.h"
#include "Source/D2Common/Items/Items.h"
#include "Source/D2Common/Seed.h"
#include "Source/D2Common/Stats/StatsEx.h"
#include "Source/D2Common/Units/Units.h"
#include "Source/D2Game/Items/Items/Drop.h"
#include "Source/D2Game/Monster/Monsters.h"
#include "Source/D2Headers/D2UnitAccess.h"

#include <stdlib.h>

#include <algorithm>

namespace D2Game::ITEMS::ImmunityCharms {

namespace {

namespace Rows = D2Common::ITEMS::ImmunityCharmRows;
namespace StatsEx = D2Common::Stats::StatsEx;
namespace Inventory = D2Common::INVENTORY::Inventory;

constexpr int kImmune = 100;
constexpr int kBroken = 95;
constexpr int kHardestAreas = 85;
constexpr int kInventoryGrid = 1;

bool gbOn = false;
bool gbConfigured = false;
int gnOneIn = kOneIn;

bool Carries(D2UnitStrc * pPlayer, int eResistStat) {
    if (!pPlayer->pInventory) {
        return false;
    }
    for (D2UnitStrc * pNode = Inventory::GetFirstItem(pPlayer->pInventory); pNode; pNode = Inventory::GetNextItem(pNode)) {
        D2UnitStrc * pItem = Inventory::GetCarriedItem(pNode);
        const int nKind = Rows::KindOfItem(pItem);
        if (nKind >= 0 && Rows::gaKinds[nKind].nResistStat == eResistStat &&
            Inventory::ItemGetItemDataD2InventoryGridType(pNode) == kInventoryGrid &&
            D2Common::ITEMS::Items::IsActiveCharm(pItem, pPlayer)) {
            return true;
        }
    }
    return false;
}

} // namespace

void Configure(bool bOn) {
    gbConfigured = true;
    gbOn = bOn;
}

bool On() {
    if (!gbConfigured) {
        const char * sz = getenv("D2_IMMUNITY_CHARMS");
        Configure(sz && atoi(sz) == 1);
    }
    return gbOn;
}

void SetOneIn(int nOneIn) {
    gnOneIn = nOneIn > 0 ? nOneIn : kOneIn;
}

int Resistance(D2UnitStrc * pAttacker, D2UnitStrc * pMonster, int eResistStat, int ePierceStat, int nUsual) {
    if (!On() || !pAttacker || UnitGetType(pAttacker) != UNIT_PLAYER) {
        return nUsual;
    }
    const int nNow = StatsEx::StatsGetCurrentStat(pMonster, eResistStat, 0);
    // Without what curses and auras have put on it.
    const int nOwn = StatsEx::GetUnitStat(pMonster, eResistStat, 0);
    if ((nNow < kImmune && nOwn < kImmune) || !Carries(pAttacker, eResistStat)) {
        return nUsual;
    }
    int nBroken = nOwn >= kImmune ? nNow - (nOwn - kBroken) : kBroken;
    if (ePierceStat != -1) {
        int nPierce = StatsEx::StatsGetCurrentStat(pAttacker, ePierceStat, 0);
        if (ePierceStat == UNITSTAT_passive_cold_pierce) {
            if (D2StatListExStrc * pMastery = StatsEx::GetStatsByState(pAttacker, STATE_coldmastery)) {
                const int nMastery = StatsEx::GetBaseStatValue(pMastery, ePierceStat, 0);
                nPierce -= nMastery - nMastery / 5;
            }
        }
        nBroken -= nPierce;
    }
    // A curse may have broken the immunity already, and then all of Cold Mastery counts.
    return std::min(nBroken, nUsual);
}

void DropFrom(SGAMEDATA * pGame, D2UnitStrc * pMonster) {
    if (!On() || !pGame->bExpansion || pGame->nDifficulty != DIFFICULTY_HELL || Rows::RowOf(0) < 0) {
        return;
    }
    const D2MonStatsTxt * pMonStats = D2Common::DATATBLS::MonsterTbls::MonStatsGetLine(UnitGetClass(pMonster));
    if (!pMonStats || !(pMonStats->boss || Monsters::CheckMonsterType(pMonster, 2 | 4 | 8))) {
        return;
    }
    const eD2LevelId eLevel = D2Common::DUNGEON::Dungeon::DrlgRoomGetLevelIdFromRoom(D2Common::Units::UnitGetRoom(pMonster));
    if (D2Common::DATATBLS::LvlTbls::LevelsGetMonLvlForDifficulty(eLevel, pGame->nDifficulty, pGame->bExpansion) < kHardestAreas &&
        !GAME::TerrorZones::IsTerrorized(pGame, pMonster)) {
        return;
    }
    if (D2_SeedRollLimited(&pMonster->sSeed, gnOneIn)) {
        return;
    }
    int nWeights = 0;
    for (const Rows::Kind & k : Rows::gaKinds) {
        nWeights += k.nWeight;
    }
    int nRoll = (int)D2_SeedRollLimited(&pMonster->sSeed, nWeights);
    int nKind = 0;
    while (nRoll >= Rows::gaKinds[nKind].nWeight) {
        nRoll -= Rows::gaKinds[nKind++].nWeight;
    }
    Items::Drop::DropUnique(pGame, pMonster, Rows::RowOf(nKind));
}

} // namespace D2Game::ITEMS::ImmunityCharms
