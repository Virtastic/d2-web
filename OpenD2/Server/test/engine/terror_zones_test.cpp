// The terror zones (D2Game/Game/TerrorZones.h): whose turn it is, which monsters get what level, that they
// keep it, who is the host, what is said, and that nothing changes with the setting off.
#include "OpenD2/Server/test/engine/d2game_skills/skills_fixture.h"

#include "Source/D2Client/D2ClientStrc.h"
#include "Source/D2Common/D2MonStatsTxt.h"
#include "Source/D2Common/DataTbls/LvlTbls.h"
#include "Source/D2Common/DataTbls/MonsterTbls.h"
#include "Source/D2Common/Items/ImmunityCharmRows.h"
#include "Source/D2Common/QuestRecord/QuestRecord.h"
#include "Source/D2Game/Game/GameType.h"
#include "Source/D2Game/Game/TerrorZoneRules.h"
#include "Source/D2Game/Game/TerrorZones.h"
#include "Source/D2Game/Items/ImmunityCharms.h"
#include "Source/D2Game/Monster/Monsters.h"
#include "Source/D2Game/Quests/QUESTS.h"
#include "Source/D2Game/Unit/SUnitInactive.h"

#include <string.h>

#include <array>
#include <optional>
#include <set>
#include <string>

using namespace d2game_skills;

namespace terror_zones {

namespace Zones = D2Game::GAME::TerrorZones;
namespace Rules = D2Game::GAME::TerrorZones::Rules;
namespace Mon = D2Game::Monsters;
namespace StatsEx = D2Common::Stats::StatsEx;
using D2GamePlayersTest::TestPlayer;

constexpr int kSkeleton = 0;

int LevelOf(D2UnitStrc * p) { return Stat(p, UNITSTAT_level); }

// A time in which this zone has its turn, that many seconds into it.
int64_t TimeOf(int nZone, int nSeconds = 0) {
    for (int64_t n = 1000 * Rules::kZones;; n++) {
        if (Rules::ZoneInWindow(n) == nZone) {
            return n * Rules::kSeconds + nSeconds;
        }
    }
}

// The areas the shared game's monsters are made in, terrorized, as a game of this difficulty.
struct Terror {
    uint8_t nDifficultyBefore = Game()->nDifficulty;
    int nZone = Rules::ZoneOf(D2Common::DUNGEON::Dungeon::DrlgRoomGetLevelIdFromRoom(GetWorld()->pRoom));
    explicit Terror(int nDifficulty, bool bOn = true) {
        Game()->nDifficulty = (uint8_t)nDifficulty;
        Zones::Configure(bOn);
        Zones::ForgetGame(Game());
        Zones::SetNow(TimeOf(nZone, 7 * 60 + 30));
    }
    ~Terror() {
        Zones::Configure(false);
        Zones::SetNow(-1);
        Zones::ForgetGame(Game());
        Game()->nDifficulty = nDifficultyBefore;
    }
};

void BeatBaal(D2UnitStrc * pPlayer, bool bBeaten = true) {
    D2BitBufferStrc * pQuests = D2Game::Quests::QUESTS::GetQuestBitBuffer(Game(), pPlayer);
    if (bBeaten) {
        D2Common::QuestRecord::SetQuestState(pQuests, QUEST_EveOfDestruction, QUESTSTATE_Completed);
    } else {
        D2Common::QuestRecord::UnsetQuestState(pQuests, QUEST_EveOfDestruction, QUESTSTATE_Completed);
    }
}

struct Host {
    FieldPlayer tPlayer;
    explicit Host(int nLevel, bool bBaal = true, const char * szName = "TzHost") : tPlayer(1, szName) {
        StatsEx::SetUnitStat(Unit(), UNITSTAT_level, nLevel, 0);
        if (bBaal) {
            BeatBaal(Unit());
        }
        tPlayer.tPlayer.Drain();
        Zones::OnClientEntered(Client());
    }
    ~Host() { Zones::OnClientRemoved(Client()); }
    D2UnitStrc * Unit() const { return tPlayer.Unit(); }
    D2ClientStrc * Client() const { return tPlayer.tPlayer.pClient; }
    D2UnitStrc * Spawn(int nClass = kSkeleton) { return SpawnNear(Unit(), nClass, 4, 0); }
    std::vector<std::string> Lines() {
        std::vector<std::string> a;
        for (const auto & p : D2GamePlayersTest::SplitPackets(tPlayer.tPlayer.Drain())) {
            if (p[0] == 0x26 && p.size() > 11) {
                a.push_back((const char *)p.data() + 11);
            }
        }
        return a;
    }
};

// A champion or a unique, as the game rolls it.
D2UnitStrc * Elite() {
    d2game_units::World * w = GetWorld();
    return Mon::SpawnUniquePack(Game(), w->pRoom, nullptr, kSkeleton, 1, (uint16_t)w->nX, (uint16_t)w->nY, 1);
}

// Every 25th frame counts.
void NextLook() {
    const int n = Game()->dwGameFrame;
    Game()->dwGameFrame = 0;
    Zones::Tick(Game());
    Game()->dwGameFrame = n;
}

D2MonStatsInitStrc Scaled(int nClass, int nLevel) {
    D2MonStatsInitStrc t;
    memset(&t, 0, sizeof(t));
    D2Common::DATATBLS::MonsterTbls::CalcLevelScaledStats(nClass, !GAME_IsSinglePlayer(Game()), Game()->nDifficulty, nLevel, 7, &t);
    return t;
}

const D2MonStatsTxt & Txt(int nClass) { return *D2Common::DATATBLS::MonsterTbls::MonStatsGetLine(nClass); }

}  // namespace terror_zones

using namespace terror_zones;

TEST_CASE("terror zones: 34 groups, no area in two of them, towns and the event's areas in none") {
    CHECK(Rules::kZones == 34);
    std::set<int> tAreas;
    for (const auto & zone : Rules::gaZones) {
        CHECK(zone.aAreas[0] != 0);
        CHECK(strlen(zone.szName) <= 60);
        for (uint8_t n : zone.aAreas) {
            const bool bFirst = !n || tAreas.insert(n).second;
            CHECK(bFirst);
        }
    }
    // Towns, the Arreat Summit, and from the Matron's Den on.
    for (int n = 0; n < Rules::kAreas; n++) {
        CAPTURE(n);
        const bool bNever = n == 0 || n == 1 || n == 40 || n == 75 || n == 103 || n == 109 || n == 120 || n >= 133;
        CHECK((tAreas.count(n) == 0) == bNever);
        CHECK((Rules::ZoneOf(n) == -1) == bNever);
    }
    CHECK(Rules::ZoneOf(5000) == -1);
}

TEST_CASE("terror zones: a change at every full and half hour, each zone once a round, none twice running") {
    int nLast = -1;
    std::set<int> tRound;
    std::set<std::array<uint8_t, Rules::kZones>> tOrders;
    for (int64_t n = 0; n < 175320; n++) {  // ten years
        const int nZone = Rules::ZoneInWindow(n);
        REQUIRE(nZone >= 0);
        REQUIRE(nZone < Rules::kZones);
        REQUIRE(nZone != nLast);
        nLast = nZone;
        REQUIRE(tRound.insert(nZone).second);
        if (tRound.size() == Rules::kZones) {
            tRound.clear();
        }
        if (n % Rules::kZones == 0) {
            tOrders.insert(Rules::OrderOfRound(n / Rules::kZones));
        }
    }
    CHECK(tOrders.size() > 5000);
    constexpr int64_t kNoon = 1798545600;  // 2026-12-29 12:00:00 UTC
    CHECK(Rules::WindowAt(kNoon) == Rules::WindowAt(kNoon + 1799));
    CHECK(Rules::WindowAt(kNoon) == Rules::WindowAt(kNoon - 1) + 1);
    CHECK(Rules::WindowAt(kNoon + 1800) == Rules::WindowAt(kNoon) + 1);
    CHECK(Rules::MinutesLeft(kNoon) == 30);
    CHECK(Rules::MinutesLeft(kNoon + 1) == 30);
    CHECK(Rules::MinutesLeft(kNoon + 60) == 29);
    CHECK(Rules::MinutesLeft(kNoon + 1799) == 1);
}

TEST_CASE("terror zones: the host's level and two, between the difficulty's bounds, never below the monster's own") {
    struct Case { int nDifficulty, nHost, nOwn, nLevel; };
    for (const Case & c : {Case{0, 30, 1, 32}, Case{0, 1, 1, 3}, Case{0, 43, 1, 45}, Case{0, 99, 1, 45}, Case{0, 20, 43, 43},
                           Case{1, 60, 36, 62}, Case{1, 30, 36, 40}, Case{1, 90, 36, 71},
                           Case{2, 80, 67, 82}, Case{2, 60, 67, 70}, Case{2, 60, 85, 85}, Case{2, 94, 67, 96}, Case{2, 99, 67, 96}}) {
        CAPTURE(c.nDifficulty);
        CAPTURE(c.nHost);
        CHECK(Rules::LevelFor(c.nDifficulty, c.nHost, c.nOwn) == c.nLevel);
    }
}

TEST_CASE("terror zones: a monster's level, life, defence and experience follow the host in every difficulty") {
    SKILLS_TEST_REQUIRE_WORLD();
    const int aHost[] = {35, 60, 88}, aLevel[] = {37, 62, 90};
    for (int nDifficulty = 0; nDifficulty < 3; nDifficulty++) {
        CAPTURE(nDifficulty);
        Terror tTerror(nDifficulty);
        REQUIRE(tTerror.nZone >= 0);
        Host tHost(aHost[nDifficulty]);
        d2game_units::UnitScope tScope;
        REQUIRE(Zones::Active(Game()) == tTerror.nZone);
        D2UnitStrc * p = tHost.Spawn();
        REQUIRE(p != nullptr);
        CHECK(LevelOf(p) == aLevel[nDifficulty]);
        CHECK(Zones::IsTerrorized(Game(), p));
        const D2MonStatsInitStrc t = Scaled(kSkeleton, aLevel[nDifficulty]);
        CHECK(Stat(p, UNITSTAT_maxhp) / 256 >= t.nMinHP);
        CHECK(Stat(p, UNITSTAT_maxhp) / 256 <= t.nMaxHP);
        CHECK(StatsEx::GetUnitStat(p, UNITSTAT_armorclass, 0) == t.nAC);
        CHECK(Stat(p, UNITSTAT_experience) == t.nExp + t.nExp / 4);
    }
}

TEST_CASE("terror zones: off, in another zone, or with a host who has not beaten Baal, monsters are the original's") {
    SKILLS_TEST_REQUIRE_WORLD();
    for (int nWhy = 0; nWhy < 4; nWhy++) {
        CAPTURE(nWhy);
        Terror tTerror(2, nWhy != 1);
        if (nWhy == 2) {
            Zones::SetNow(TimeOf((tTerror.nZone + 1) % Rules::kZones));
        }
        if (nWhy == 0) {
            Zones::Configure(false);
        }
        Host tHost(90, nWhy != 3);
        d2game_units::UnitScope tScope;
        D2UnitStrc * p = tHost.Spawn();
        REQUIRE(p != nullptr);
        const int nArea = D2Common::DUNGEON::Dungeon::DrlgRoomGetLevelIdFromRoom(D2Common::Units::UnitGetRoom(p));
        const int nLevel = D2Common::DATATBLS::LvlTbls::LevelsGetMonLvlForDifficulty(nArea, 2, 1);
        CHECK(LevelOf(p) == nLevel);
        CHECK(Stat(p, UNITSTAT_experience) == Scaled(kSkeleton, nLevel).nExp);
        CHECK_FALSE(Zones::IsTerrorized(Game(), p));
        CHECK(Zones::AreaLevel(Game(), nArea) == nLevel);
        CHECK(tHost.Lines().size() == (nWhy == 2 ? 1u : 0u));
    }
}

TEST_CASE("terror zones: champions are two more, uniques, super uniques and bosses three") {
    SKILLS_TEST_REQUIRE_WORLD();
    World * w = GetWorld();
    uint8_t aFlags[64];
    memcpy(aFlags, Game()->nBossFlagList, sizeof(aFlags));
    for (int nHost : {80, 99}) {
        CAPTURE(nHost);
        Terror tTerror(2);
        Host tHost(nHost);
        d2game_units::UnitScope tScope;
        const int nBase = nHost == 80 ? 82 : 96;
        int nChampions = 0, nUniques = 0;
        for (int i = 0; i < 60 && (!nChampions || !nUniques); i++) {
            d2game_units::ResetSeed(0x9100 + i);
            D2UnitStrc * p = Elite();
            if (!p) {
                continue;
            }
            const bool bChampion = Mon::CheckMonsterType(p, 4) != 0;
            CHECK(LevelOf(p) == nBase + (bChampion ? 2 : 3));
            (bChampion ? nChampions : nUniques)++;
        }
        CHECK(nChampions > 0);
        CHECK(nUniques > 0);
        // Bishibosh, and the Summoner's and Radament's rows, whose classes are bosses besides.
        for (int nRow = 0; nRow < 66; nRow++) {
            const D2SuperUniquesTxt * pRow = D2Common::DATATBLS::MonsterTbls::SuperUniquesGetLine(nRow);
            const bool bBoss = Txt(pRow->Class).boss != 0;
            if (nRow != 0 && !bBoss) {
                continue;
            }
            if (nRow == 60) {  // Nihlathak changes the shared game's quests
                continue;
            }
            CAPTURE(nRow);
            D2UnitStrc * p = Mon::SpawnUniqueMonster(Game(), w->pRoom, w->nX, w->nY, nRow);
            if (p) {
                CHECK(LevelOf(p) == std::max(nBase + 3, bBoss ? Txt(pRow->Class).aLevel[2] + 3 : 0));
            }
        }
        memcpy(Game()->nBossFlagList, aFlags, sizeof(aFlags));
        // Andariel, Radament and Duriel by themselves.
        for (int nClass : {156, 229, 211}) {
            CAPTURE(nClass);
            D2UnitStrc * p = tHost.Spawn(nClass);
            if (p) {
                CHECK(LevelOf(p) == std::max<int>(nBase + 3, Txt(nClass).aLevel[2]));
            }
        }
    }
}

TEST_CASE("terror zones: summons, hirelings, town folk and Diablo's clone are as ever") {
    SKILLS_TEST_REQUIRE_WORLD();
    Terror tTerror(2);
    Host tHost(90);
    d2game_units::UnitScope tScope;
    D2UnitStrc * p = tHost.Spawn();
    REQUIRE(p != nullptr);
    const int nClassWas = p->nClassId;
    const uint32_t nIdWas = p->nUnitGUID;
    const int nCount = D2Common::ITEMS::Items::sgptDataTable->nTxtMonStatsSize;
    int nRaised = 0;
    for (int nClass = 0; nClass < nCount; nClass++) {
        CAPTURE(nClass);
        const D2MonStatsTxt & r = Txt(nClass);
        // Only its class and GUID are looked at.
        p->nClassId = nClass;
        p->nUnitGUID = 0x70000000 + nClass;
        int nLevel = r.aLevel[2];
        const bool bRaised = Zones::OnMonster(Game(), D2Common::Units::UnitGetRoom(p), p, &nLevel);
        CHECK(bRaised == (!r.noRatio && r.Align == 0 && r.aLevel[2] < 110 && !D2Common::Monsters::MONSTERS::GetMercType(p)));
        CHECK((bRaised || nLevel == r.aLevel[2]));
        nRaised += bRaised;
    }
    p->nClassId = nClassWas;
    p->nUnitGUID = nIdWas;
    CHECK(nRaised > 500);
}

TEST_CASE("terror zones: a monster keeps its level when the zone changes, put away and back too") {
    SKILLS_TEST_REQUIRE_WORLD();
    Terror tTerror(2);
    Host tHost(90);
    d2game_units::UnitScope tScope;
    D2UnitStrc * p = tHost.Spawn();
    REQUIRE(p != nullptr);
    D2RoomStrc * pRoom = D2Common::Units::UnitGetRoom(p);
    const uint32_t nId = UnitGetId(p);
    const int nExperience = Stat(p, UNITSTAT_experience), nLife = Stat(p, UNITSTAT_maxhp);
    REQUIRE(LevelOf(p) == 92);

    Zones::SetNow(Zones::Now() + Rules::kSeconds);
    NextLook();
    REQUIRE(Zones::Active(Game()) != tTerror.nZone);
    CHECK(LevelOf(p) == 92);
    D2UnitStrc * pUsual = tHost.Spawn();
    REQUIRE(pUsual != nullptr);
    const uint32_t nUsual = UnitGetId(pUsual);
    const int nUsualLevel = LevelOf(pUsual);
    CHECK(nUsualLevel < 70);

    namespace Inactive = D2Game::UNIT::SUnitInactive;
    const auto Return = [&](uint32_t n) {
        Inactive::SaveOrFreeUnit(Game(), D2Game::UNIT::SUnit::FindUnitFromTable(Game(), UNIT_MONSTER, n));
        REQUIRE(D2Game::UNIT::SUnit::FindUnitFromTable(Game(), UNIT_MONSTER, n) == nullptr);
        Inactive::RoomInit(Game(), pRoom);
        return D2Game::UNIT::SUnit::FindUnitFromTable(Game(), UNIT_MONSTER, n);
    };
    p = Return(nId);
    REQUIRE(p != nullptr);
    CHECK(LevelOf(p) == 92);
    CHECK(Stat(p, UNITSTAT_experience) == nExperience);
    CHECK(Stat(p, UNITSTAT_maxhp) == nLife);
    CHECK(Zones::IsTerrorized(Game(), p));

    // And one from before the zone's turn does not become one of it.
    Zones::SetNow(TimeOf(tTerror.nZone));
    NextLook();
    REQUIRE(Zones::Active(Game()) == tTerror.nZone);
    pUsual = Return(nUsual);
    REQUIRE(pUsual != nullptr);
    CHECK(LevelOf(pUsual) == nUsualLevel);
    CHECK_FALSE(Zones::IsTerrorized(Game(), pUsual));
}

TEST_CASE("terror zones: the maker of the game is the host, then from the next change the longest there who beat Baal") {
    SKILLS_TEST_REQUIRE_WORLD();
    Terror tTerror(2);
    std::optional<Host> tMaker;
    tMaker.emplace(80);
    Host tNew(99, false, "TzNew");
    Host tNext(90, true, "TzNext");
    Host tLast(70, true, "TzLast");
    const int nArea = D2Common::DUNGEON::Dungeon::DrlgRoomGetLevelIdFromRoom(GetWorld()->pRoom);
    CHECK(Zones::AreaLevel(Game(), nArea) == 82);
    StatsEx::SetUnitStat(tMaker->Unit(), UNITSTAT_level, 81, 0);
    NextLook();
    CHECK(Zones::AreaLevel(Game(), nArea) == 83);
    tMaker.reset();
    NextLook();
    CHECK(Zones::AreaLevel(Game(), nArea) == 83);
    // The next time this zone comes round.
    int64_t n = Rules::WindowAt(Zones::Now()) + 1;
    while (Rules::ZoneInWindow(n) != tTerror.nZone) {
        n++;
    }
    Zones::SetNow(n * Rules::kSeconds);
    NextLook();
    CHECK(Zones::AreaLevel(Game(), nArea) == 92);
}

TEST_CASE("terror zones: one line on joining, one at each change, and one when Baal falls") {
    SKILLS_TEST_REQUIRE_WORLD();
    Terror tTerror(2);
    Host tHost(90, false);
    CHECK(tHost.Lines().empty());
    BeatBaal(tHost.Unit());
    NextLook();
    const std::string sName = Rules::gaZones[tTerror.nZone].szName;
    CHECK(tHost.Lines() == std::vector<std::string>{"Terror Zone: " + sName + ", for 23 more minutes."});
    NextLook();
    CHECK(tHost.Lines().empty());
    {
        Host tGuest(20, false, "TzGuest");
        CHECK(tGuest.Lines() == std::vector<std::string>{"Terror Zone: " + sName + ", for 23 more minutes."});
        CHECK(tHost.Lines().empty());
        Zones::SetNow((Rules::WindowAt(Zones::Now()) + 1) * Rules::kSeconds);
        NextLook();
        const std::string sNext = Rules::gaZones[Zones::Active(Game())].szName;
        CHECK(sNext != sName);
        CHECK(tHost.Lines() == std::vector<std::string>{"Terror Zone: " + sNext + ", for 30 more minutes."});
        CHECK(tGuest.Lines() == std::vector<std::string>{"Terror Zone: " + sNext + ", for 30 more minutes."});
    }
    BeatBaal(tHost.Unit(), false);
}

TEST_CASE("terror zones: their uniques drop the charms that break immunities, in Hell, below level 85 too") {
    SKILLS_TEST_REQUIRE_WORLD();
    namespace Charms = D2Game::ITEMS::ImmunityCharms;
    Charms::Configure(true);
    Charms::SetOneIn(1);
    const auto Drops = [](int nDifficulty, bool bOn) {
        Terror tTerror(nDifficulty, bOn);
        Host tHost(75);
        d2game_units::UnitScope tScope;
        D2UnitStrc * p = Elite();
        REQUIRE(p != nullptr);
        const auto aBefore = D2GamePlayersTest::UnitGuids(Game(), UNIT_ITEM);
        Charms::DropFrom(Game(), p);
        const size_t n = D2GamePlayersTest::UnitGuids(Game(), UNIT_ITEM).size() - aBefore.size();
        D2GamePlayersTest::RemoveGroundItemsExcept(Game(), aBefore);
        return n;
    };
    CHECK(Drops(2, true) == 1);
    CHECK(Drops(2, false) == 0);
    CHECK(Drops(1, true) == 0);
    Charms::SetOneIn(0);
    Charms::Configure(false);
}
