// The charms that break immunities (D2Game/Items/ImmunityCharms.h): what each does to a monster and to its
// carrier, that they last a save, when they drop, and that nothing of the game changes with the setting off.
#include "OpenD2/Server/test/engine/d2game_skills/skills_fixture.h"

#include "Source/D2Common/D2MonStatsTxt.h"
#include "Source/D2Common/Items/ImmunityCharmRows.h"
#include "Source/D2Game/D2DamageStrc.h"
#include "Source/D2Game/Items/ImmunityCharms.h"
#include "Source/D2Game/Items/LadderItems.h"
#include "Source/D2Lang/D2Lang.h"

#include <string.h>

#include <set>
#include <string>

using namespace d2game_skills;

namespace immunity_charms {

namespace Charms = D2Game::ITEMS::ImmunityCharms;
namespace Rows = D2Common::ITEMS::ImmunityCharmRows;
namespace Dmg = D2Game::UNIT::SUnitDmg;
namespace StatsEx = D2Common::Stats::StatsEx;
namespace CItems = D2Common::ITEMS::Items;
namespace Drop = D2Game::ITEMS::Items::Drop;
using d2game_items::ClassIdOf;
using d2game_items::FreeGround;
using d2game_items::FreeItem;
using d2game_items::Hero;
using d2game_items::PickUp;
using d2game_items::ToGrid;

constexpr int kSkeleton = 0;
constexpr int kNecromancer = 2;
constexpr int kSorceress = 1;
constexpr int kDamage = 100000;

struct Setting {
    explicit Setting(bool bOn) { Charms::Configure(bOn); }
    ~Setting() {
        Charms::Configure(false);
        Charms::SetOneIn(0);
    }
};

void Set(D2UnitStrc * pUnit, int eStat, int nValue) {
    StatsEx::SetUnitStat(pUnit, (eD2UnitStat)eStat, nValue, 0);
}

int32_t D2DamageStrc::* const kDamageOf[Rows::kKinds] = {&D2DamageStrc::dwColdDmg,   &D2DamageStrc::dwFireDmg,
                                                         &D2DamageStrc::dwLtngDamage, &D2DamageStrc::dwPoisDamage,
                                                         &D2DamageStrc::dwPhysDamage, &D2DamageStrc::dwMagDamage};
constexpr int kPierceOf[Rows::kKinds] = {UNITSTAT_passive_cold_pierce, UNITSTAT_passive_fire_pierce, UNITSTAT_passive_ltng_pierce,
                                         UNITSTAT_passive_pois_pierce, -1, -1};

// The per cent of a damage of this kind that gets through to the monster.
int Through(D2UnitStrc * pAttacker, D2UnitStrc * pMonster, int nKind) {
    D2DamageStrc t;
    memset(&t, 0, sizeof(t));
    t.*kDamageOf[nKind] = kDamage;
    Dmg::DamageApplyDefensiveReduction(Game(), pAttacker, pMonster, &t);
    return t.*kDamageOf[nKind] / (kDamage / 100);
}

D2UnitStrc * CharmNear(D2UnitStrc * pUnit, int nKind, bool bIdentified = true) {
    D2UnitStrc * pItem = Drop::DropUnique(Game(), pUnit, Rows::RowOf(nKind));
    if (pItem && bIdentified) {
        CItems::EditItemDataItemFlag(pItem, ITEMFLAG_IDENTIFIED, 1);
    }
    return pItem;
}

D2UnitStrc * GiveCharm(D2UnitStrc * pUnit, int nKind, eInventoryPage ePage = INVPAGE_INVENTORY, bool bIdentified = true) {
    D2UnitStrc * pItem = CharmNear(pUnit, nKind, bIdentified);
    return pItem && PickUp(pUnit, pItem) && ToGrid(pUnit, pItem, 0, 0, true, ePage) ? pItem : nullptr;
}

std::string Narrow(const uint16_t * wsz) {
    std::string s;
    for (; wsz && *wsz; wsz++) {
        s += (char)*wsz;
    }
    return s;
}

struct Fight {
    FieldPlayer tPlayer;
    d2game_units::UnitScope tScope;
    D2UnitStrc * pMonster = nullptr;
    explicit Fight(uint8_t nClass = kSorceress, int nLevel = 80) : tPlayer(nClass, "SkCharm") {
        if (tPlayer.Ok()) {
            Set(tPlayer.Unit(), UNITSTAT_level, nLevel);
            pMonster = SpawnNear(tPlayer.Unit(), kSkeleton, 3, 0);
        }
    }
    D2UnitStrc * Unit() const { return tPlayer.Unit(); }
    void Resist(int nKind, int nValue) { Set(pMonster, Rows::gaKinds[nKind].nResistStat, nValue); }
};

}  // namespace immunity_charms

using namespace immunity_charms;

TEST_CASE("immunity charms: six rows after the game's own, which no roll of the game takes") {
    SKILLS_TEST_REQUIRE_WORLD();
    const D2DataTableTxtStrc * pTables = CItems::sgptDataTable;
    CHECK(Rows::RowOf(0) == pTables->nTxtUniqueItemsSize - Rows::kKinds);
    for (int i = 0; i < Rows::kKinds; i++) {
        CAPTURE(i);
        const D2UniqueItemsTxt & r = pTables->pTxtUniqueItems[Rows::RowOf(i)];
        CHECK(r.wId == Rows::RowOf(i));
        CHECK_FALSE(r.enabled);
        CHECK(r.lvlReq == 75);
        CHECK(Narrow(D2Lang::StrTable::strtable::GetLocaleString(r.wNameStr)) == Rows::gaKinds[i].szName);
        // Eight bits of the save hold the worst roll, and the best.
        const D2ItemStatCostTxt * pCost = D2Common::DATATBLS::ItemStats::ItemStatCostGetLine((eD2UnitStat)Rows::gaKinds[i].nResistStat);
        CAPTURE((int)pCost->saveAdd[0]);
        CHECK(pCost->saveBits[0] == 8);
    }
    CHECK(Rows::KindOf(Rows::RowOf(0) - 1) == -1);
    // The game's own unique grand charm is one of the ladder's.
    D2Game::ITEMS::LadderItems::Configure(true);
    std::set<uint32_t> tRows;
    for (int i = 0; i < 300; i++) {
        memset(Game()->fUniqueSpawn, 0, sizeof(Game()->fUniqueSpawn));
        D2UnitStrc * p = Drop::CreateFromTemplate(nullptr, ClassIdOf("cm3"), Game(), 0, QUALITY_UNIQUE, FALSE, FALSE, 99, 1, i * 7919 + 1, i * 104729 + 3);
        if (p && CItems::GetItemQuality(p) == QUALITY_UNIQUE) {
            tRows.insert(CItems::GetItemDataFileIndex(p));
        }
        FreeItem(p);
    }
    memset(Game()->fUniqueSpawn, 0, sizeof(Game()->fUniqueSpawn));
    D2Game::ITEMS::LadderItems::Configure(false);
    REQUIRE(tRows.size() == 1);
    CHECK(Rows::KindOf((int32_t)*tRows.begin()) == -1);
}

TEST_CASE("immunity charms: each lets its carrier, and nobody else, through one immunity") {
    SKILLS_TEST_REQUIRE_WORLD();
    for (int i = 0; i < Rows::kKinds; i++) {
        CAPTURE(i);
        Fight t;
        REQUIRE(t.pMonster != nullptr);
        const int nBefore = Stat(t.Unit(), (eD2UnitStat)Rows::gaKinds[i].nResistStat);
        D2UnitStrc * pCharm = GiveCharm(t.Unit(), i);
        REQUIRE(pCharm != nullptr);
        const int nTaken = Stat(t.Unit(), (eD2UnitStat)Rows::gaKinds[i].nResistStat) - nBefore;
        CHECK(nTaken >= Rows::gaKinds[i].nWorst);
        CHECK(nTaken <= Rows::gaKinds[i].nBest);
        for (int nKind = 0; nKind < Rows::kKinds; nKind++) {
            t.Resist(nKind, 130);
        }
        {
            Setting tOff(false);
            CHECK(Through(t.Unit(), t.pMonster, i) == 0);
        }
        Setting tOn(true);
        for (int nKind = 0; nKind < Rows::kKinds; nKind++) {
            CAPTURE(nKind);
            CHECK(Through(t.Unit(), t.pMonster, nKind) == (nKind == i ? 5 : 0));
        }
        // A monster of his, or another player, gets nothing of it.
        CHECK(Through(t.pMonster, t.pMonster, i) == 0);
        Hero tOther(0, "SkOther");
        CHECK(Through(tOther.pPlayer, t.pMonster, i) == 0);
        // One that is not immune is hit as ever.
        for (int nResist : {99, 95, 60, 0, -40}) {
            t.Resist(i, nResist);
            CHECK(Through(t.Unit(), t.pMonster, i) == 100 - nResist);
        }
    }
}

TEST_CASE("immunity charms: a cast fire bolt burns a fire immune monster with the setting on alone") {
    SKILLS_TEST_REQUIRE_WORLD();
    constexpr int kFire = 1;
    for (bool bOn : {false, true}) {
        CAPTURE(bOn);
        Setting tSetting(bOn);
        Fight t;
        REQUIRE(GiveCharm(t.Unit(), kFire) != nullptr);
        t.Resist(kFire, 130);
        Set(t.pMonster, UNITSTAT_maxhp, 50000 << 8);
        Set(t.pMonster, UNITSTAT_hitpoints, 40000 << 8);
        Set(t.pMonster, UNITSTAT_hpregen, 0);
        Aim(t.Unit(), t.pMonster);
        REQUIRE_FALSE(Cast(t.Unit(), SKILL_FireBolt, 20).aMissiles.empty());
        d2game_units::Tick(40);
        CHECK((Stat(t.pMonster, UNITSTAT_hitpoints) < 40000 << 8) == bOn);
    }
}

TEST_CASE("immunity charms: they work identified, from level 75, and in the inventory alone") {
    SKILLS_TEST_REQUIRE_WORLD();
    Setting tOn(true);
    constexpr int kFire = 1;
    struct Case {
        int nLevel;
        eInventoryPage ePage;
        bool bIdentified;
        int nThrough;
    };
    for (const Case & c : {Case{80, INVPAGE_INVENTORY, true, 5}, Case{75, INVPAGE_INVENTORY, true, 5}, Case{74, INVPAGE_INVENTORY, true, 0},
                           Case{80, INVPAGE_INVENTORY, false, 0}, Case{80, INVPAGE_STASH, true, 0}}) {
        CAPTURE(c.nLevel);
        CAPTURE((int)c.ePage);
        CAPTURE(c.bIdentified);
        Fight t(kSorceress, c.nLevel);
        REQUIRE(t.pMonster != nullptr);
        REQUIRE(GiveCharm(t.Unit(), kFire, c.ePage, c.bIdentified) != nullptr);
        t.Resist(kFire, 130);
        CHECK(Through(t.Unit(), t.pMonster, kFire) == c.nThrough);
    }
}

TEST_CASE("immunity charms: curses and Cold Mastery count a fifth afterwards, enemy resistance on items in full") {
    SKILLS_TEST_REQUIRE_WORLD();
    Setting tOn(true);
    for (int i = 0; i < Rows::kKinds; i++) {
        if (kPierceOf[i] < 0) {
            continue;
        }
        CAPTURE(i);
        Fight t;
        REQUIRE(GiveCharm(t.Unit(), i) != nullptr);
        t.Resist(i, 130);
        Set(t.Unit(), kPierceOf[i], 20);
        CHECK(Through(t.Unit(), t.pMonster, i) == 25);
        // Not below -100, as for any monster.
        Set(t.Unit(), kPierceOf[i], 500);
        CHECK(Through(t.Unit(), t.pMonster, i) == 200);
        Set(t.Unit(), kPierceOf[i], 0);
    }
    {
        constexpr int kCold = 0;
        Fight t;
        REQUIRE(GiveCharm(t.Unit(), kCold) != nullptr);
        SkSrv::SetSkill(t.Unit(), SKILL_ColdMastery, 10, 1);
        SkSrv::ApplyAllPassiveStates(t.Unit());
        const int nMastery = Stat(t.Unit(), UNITSTAT_passive_cold_pierce);
        REQUIRE(nMastery >= 50);
        t.Resist(kCold, 130);
        CHECK(Through(t.Unit(), t.pMonster, kCold) == 5 + nMastery / 5);
        t.Resist(kCold, 60);
        CHECK(Through(t.Unit(), t.pMonster, kCold) == 40 + nMastery);
    }
    {
        constexpr int kFire = 1;
        Fight t(kNecromancer);
        REQUIRE(GiveCharm(t.Unit(), kFire) != nullptr);
        t.Resist(kFire, 130);
        Aim(t.Unit(), t.pMonster);
        REQUIRE(Cast(t.Unit(), SKILL_LowerResist, 1).bStarted);
        const int nCursed = Stat(t.pMonster, UNITSTAT_fireresist);
        CHECK(nCursed == 124);  // 31 of it, a fifth
        CHECK(Through(t.Unit(), t.pMonster, kFire) == 11);
    }
    {
        // Where the curse breaks the immunity by itself, the charm never makes it less.
        constexpr int kFire = 1;
        Fight t(kNecromancer);
        REQUIRE(GiveCharm(t.Unit(), kFire) != nullptr);
        t.Resist(kFire, 101);
        Aim(t.Unit(), t.pMonster);
        REQUIRE(Cast(t.Unit(), SKILL_LowerResist, 1).bStarted);
        CHECK(Through(t.Unit(), t.pMonster, kFire) == 11);
        Charms::Configure(false);
        CHECK(Through(t.Unit(), t.pMonster, kFire) == 5);
    }
}

TEST_CASE("immunity charms: what they take from the carrier lasts a save, with the setting off too") {
    SKILLS_TEST_REQUIRE_WORLD();
    for (int i = 0; i < Rows::kKinds; i++) {
        CAPTURE(i);
        Fight t;
        const eD2UnitStat eStat = (eD2UnitStat)Rows::gaKinds[i].nResistStat;
        std::set<int> tValues;
        for (int nTry = 0; nTry < 12; nTry++) {
            D2UnitStrc * pItem = CharmNear(t.Unit(), i, false);
            REQUIRE(pItem != nullptr);
            CHECK_FALSE(CItems::CheckItemFlag(pItem, ITEMFLAG_IDENTIFIED, 0, ""));
            CHECK(Rows::KindOfItem(pItem) == -1);
            CItems::EditItemDataItemFlag(pItem, ITEMFLAG_IDENTIFIED, 1);
            CHECK(Rows::KindOfItem(pItem) == i);
            D2UnitStrc * pCopy = Drop::DuplicateFromSerializedData(Game(), pItem, nullptr, FALSE);
            REQUIRE(pCopy != nullptr);
            CHECK(Rows::KindOfItem(pCopy) == i);
            CHECK(Stat(pCopy, eStat) == Stat(pItem, eStat));
            CHECK(Stat(pCopy, eStat) >= Rows::gaKinds[i].nWorst);
            CHECK(Stat(pCopy, eStat) <= Rows::gaKinds[i].nBest);
            tValues.insert(Stat(pItem, eStat));
            FreeItem(pCopy);
        }
        CHECK(tValues.size() > 2);
    }
}

TEST_CASE("immunity charms: champions, uniques and bosses of Hell's level 85 areas drop them, with the setting on") {
    SKILLS_TEST_REQUIRE_WORLD();
    ::SGAMEDATA * pGame = Game();
    const auto nDifficulty = pGame->nDifficulty;
    D2LevelsTxt & tLevel = CItems::sgptDataTable->pTxtLevels[LEVEL_BloodMoor];
    const auto nMonLvl = tLevel.MonLvlEx[DIFFICULTY_HELL];
    struct Case {
        bool bOn;
        int nDifficulty;
        int nLevel;
        int nType;
        bool bDrops;
    };
    for (const Case & c : {Case{true, 2, 85, 4, true}, Case{true, 2, 85, 8, true}, Case{true, 2, 85, 2 | 8, true}, Case{true, 2, 85, 0, false},
                           Case{true, 2, 85, 0x10, false}, Case{true, 2, 84, 8, false}, Case{true, 1, 85, 8, false}, Case{false, 2, 85, 8, false}}) {
        CAPTURE(c.bOn);
        CAPTURE(c.nDifficulty);
        CAPTURE(c.nLevel);
        CAPTURE(c.nType);
        Fight t;
        REQUIRE(t.pMonster != nullptr);
        Setting tSetting(c.bOn);
        Charms::SetOneIn(1);
        pGame->nDifficulty = (decltype(pGame->nDifficulty))c.nDifficulty;
        tLevel.MonLvlEx[DIFFICULTY_HELL] = (decltype(tLevel.MonLvlEx[0]))c.nLevel;
        t.pMonster->pUnitData.pUnitDataMonster->eMonsterType = (decltype(t.pMonster->pUnitData.pUnitDataMonster->eMonsterType))c.nType;
        const D2SeedStrc tSeed = t.pMonster->sSeed;
        const UnitSet tBefore = d2game_units::AllUnits();
        std::set<int> tKinds;
        for (int i = 0; i < (c.bDrops ? 120 : 1); i++) {
            Charms::DropFrom(pGame, t.pMonster);
            for (const auto & k : d2game_units::AllUnits()) {
                if (k.first == UNIT_ITEM && !tBefore.count(k)) {
                    D2UnitStrc * pItem = D2Game::UNIT::SUnit::FindUnitFromTable(pGame, UNIT_ITEM, k.second);
                    CItems::EditItemDataItemFlag(pItem, ITEMFLAG_IDENTIFIED, 1);
                    tKinds.insert(Rows::KindOfItem(pItem));
                    FreeGround(pItem);
                }
            }
        }
        pGame->nDifficulty = nDifficulty;
        tLevel.MonLvlEx[DIFFICULTY_HELL] = nMonLvl;
        CHECK((tKinds.size() >= 4) == c.bDrops);
        CHECK(tKinds.empty() == !c.bDrops);
        CHECK_FALSE(tKinds.count(-1));
        // Where none may drop, not a number of the game's own rolls is used.
        CHECK((memcmp(&tSeed, &t.pMonster->sSeed, sizeof(tSeed)) == 0) == !c.bDrops);
    }
}
