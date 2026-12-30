// Gold picked up by walking over it (D2Game/Player/AutoGold.cpp): only for the player who asked, only
// within reach, only what no player put there, and never a coin more or less.
#include "OpenD2/Server/test/engine/security/security_util.h"
#include "OpenD2/Server/test/engine/engine_world.h"

#include "Source/D2Game/Player/AutoGold.h"
#include "Source/D2Game/Player/Player.h"
#include "Source/D2Game/Player/PlayerTrade.h"

#include <algorithm>

using namespace D2Security;

namespace {

namespace AutoGold = D2Game::PLAYER::AutoGold;
namespace StatsEx = D2Common::Stats::StatsEx;
using D2GamePlayersTest::TestPlayer;

// On for the case; the program's other cases run as the original game.
struct GoldOn {
    GoldOn() { AutoGold::Configure(true); }
    ~GoldOn() { AutoGold::Configure(false); }
};

int Gold(D2UnitStrc * pUnit) { return (int)StatsEx::StatsGetCurrentStat(pUnit, UNITSTAT_gold, 0); }

// The choice as the client sends it.
void Choose(TestPlayer & t, uint32_t nValue) {
    CHECK(D2Game::PLAYER::PlayerTrade::ClickButton(t.pGame, t.pUnit, AutoGold::BUTTON_CHOICE, nValue) == SERVERSTATUS_OK);
}

// A pile as a monster leaves it, some tiles from the player.
uint32_t Pile(TestPlayer & t, int nGold, int nDx = 1, int nDy = 0) {
    D2UnitStrc * p = d2game_items::NewItem("gld");
    REQUIRE(p != nullptr);
    StatsEx::SetUnitStat(p, UNITSTAT_gold, nGold, 0);
    POINT at;
    D2Common::Units::GetCoords(t.pUnit, &at);
    d2game_items::Drop::DropItem(t.pGame, nullptr, p, D2Common::Units::UnitGetRoom(t.pUnit), at.x + nDx, at.y + nDy);
    return UnitGetId(p);
}

bool Lies(TestPlayer & t, uint32_t nPile) {
    return d2game_items::SUnit::FindUnitFromTable(t.pGame, UNIT_ITEM, nPile) != nullptr;
}

// Leaves the town's ground as it was.
struct CleanGround {
    ::SGAMEDATA * pGame;
    std::vector<uint32_t> aKeep;
    explicit CleanGround(::SGAMEDATA * p) : pGame(p), aKeep(D2GamePlayersTest::UnitGuids(p, UNIT_ITEM)) {}
    ~CleanGround() { D2GamePlayersTest::RemoveGroundItemsExcept(pGame, aKeep); }
};

} // namespace

TEST_CASE("auto gold: the player who asked gets it, and only then") {
    GoldOn on;
    TestPlayer t(1, "goldone");
    REQUIRE(t.Ok());
    EngineTest::FrameScope frames(t.pGame);
    CleanGround ground(t.pGame);
    AutoGold::OnClientEntered(t.pClient);

    const uint32_t nPile = Pile(t, 123);
    const int nBefore = Gold(t.pUnit);
    frames.Run(12);
    CHECK(Lies(t, nPile));

    Choose(t, 1);
    frames.Run(8);
    CHECK_FALSE(Lies(t, nPile));
    CHECK(Gold(t.pUnit) == nBefore + 123);

    Choose(t, 0);
    const uint32_t nSecond = Pile(t, 50);
    frames.Run(12);
    CHECK(Lies(t, nSecond));
    CHECK(Gold(t.pUnit) == nBefore + 123);
}

TEST_CASE("auto gold: a server without it is the original game") {
    AutoGold::Configure(false);
    TestPlayer t(1, "goldoff");
    REQUIRE(t.Ok());
    EngineTest::FrameScope frames(t.pGame);
    CleanGround ground(t.pGame);
    t.Drain();
    AutoGold::OnClientEntered(t.pClient);
    CHECK(t.Drain().empty());
    CHECK_FALSE(AutoGold::OnChoice(t.pUnit, 1));
    const uint32_t nPile = Pile(t, 123);
    frames.Run(12);
    CHECK(Lies(t, nPile));
}

TEST_CASE("auto gold: turned off by the host, it stops at once") {
    GoldOn on;
    TestPlayer t(1, "goldstop");
    REQUIRE(t.Ok());
    EngineTest::FrameScope frames(t.pGame);
    CleanGround ground(t.pGame);
    AutoGold::OnClientEntered(t.pClient);
    Choose(t, 1);
    AutoGold::Configure(false);
    const uint32_t nPile = Pile(t, 123);
    frames.Run(12);
    CHECK(Lies(t, nPile));
    Choose(t, 0);  // the client of a player who was offered it may still say so
}

TEST_CASE("auto gold: the offer is a packet the client can read") {
    GoldOn on;
    TestPlayer t(1, "goldoffer");
    REQUIRE(t.Ok());
    t.Drain();
    AutoGold::OnClientEntered(t.pClient);
    const auto aPackets = D2GamePlayersTest::SplitPackets(t.Drain());
    REQUIRE(aPackets.size() == 1);
    CHECK(aPackets[0].size() == 40);
    CHECK(aPackets[0][0] == 0x5a);
    CHECK(aPackets[0][1] == AutoGold::MESSAGE_OFFER);
}

TEST_CASE("auto gold: out of reach stays") {
    GoldOn on;
    TestPlayer t(1, "goldfar");
    REQUIRE(t.Ok());
    EngineTest::FrameScope frames(t.pGame);
    CleanGround ground(t.pGame);
    AutoGold::OnClientEntered(t.pClient);
    Choose(t, 1);
    const uint32_t nFar = Pile(t, 70, 12, 0);
    frames.Run(12);
    CHECK(Lies(t, nFar));
}

TEST_CASE("auto gold: what a player dropped stays") {
    GoldOn on;
    TestPlayer t(1, "golddrop");
    REQUIRE(t.Ok());
    EngineTest::FrameScope frames(t.pGame);
    CleanGround ground(t.pGame);
    AutoGold::OnClientEntered(t.pClient);
    StatsEx::SetUnitStat(t.pUnit, UNITSTAT_gold, 1000, 0);
    Choose(t, 1);

    const auto aBefore = D2GamePlayersTest::UnitGuids(t.pGame, UNIT_ITEM);
    // The button under the inventory.
    D2Game::PLAYER::Player::GoldDropGoldFromInventory(t.pGame, t.pUnit, UnitGetId(t.pUnit), 400);
    CHECK(Gold(t.pUnit) == 600);
    frames.Run(12);
    CHECK(Gold(t.pUnit) == 600);
    int nLying = 0;
    for (uint32_t n : D2GamePlayersTest::UnitGuids(t.pGame, UNIT_ITEM)) {
        nLying += std::find(aBefore.begin(), aBefore.end(), n) == aBefore.end();
    }
    CHECK(nLying == 1);
}

TEST_CASE("auto gold: a pile that does not fit whole stays whole") {
    GoldOn on;
    TestPlayer t(1, "goldfull");
    REQUIRE(t.Ok());
    EngineTest::FrameScope frames(t.pGame);
    CleanGround ground(t.pGame);
    AutoGold::OnClientEntered(t.pClient);
    const int nLimit = D2Common::Units::GetInventoryGoldLimit(t.pUnit);
    StatsEx::SetUnitStat(t.pUnit, UNITSTAT_gold, nLimit - 100, 0);
    Choose(t, 1);

    const uint32_t nBig = Pile(t, 101);
    const uint32_t nFits = Pile(t, 100, 0, 1);
    frames.Run(12);
    CHECK(Lies(t, nBig));
    CHECK(Gold(d2game_items::SUnit::FindUnitFromTable(t.pGame, UNIT_ITEM, nBig)) == 101);
    CHECK_FALSE(Lies(t, nFits));
    CHECK(Gold(t.pUnit) == nLimit);
}

TEST_CASE("auto gold: of two players one gets a pile, once") {
    GoldOn on;
    TestPlayer a(1, "goldtwoa");
    REQUIRE(a.Ok());
    TestPlayer b(2, "goldtwob", a);
    REQUIRE(b.Ok());
    EngineTest::FrameScope frames(a.pGame);
    CleanGround ground(a.pGame);
    AutoGold::OnClientEntered(a.pClient);
    AutoGold::OnClientEntered(b.pClient);
    Choose(a, 1);
    Choose(b, 1);
    const int nBefore = Gold(a.pUnit) + Gold(b.pUnit);
    int nSum = 0;
    for (int i = 0; i < 10; i++) {
        Pile(a, 11 + i, i % 3, i % 2);
        nSum += 11 + i;
    }
    frames.Run(16);
    CHECK(Gold(a.pUnit) + Gold(b.pUnit) == nBefore + nSum);
}

TEST_CASE("auto gold: a player at a trade or gone gets none") {
    GoldOn on;
    TestPlayer t(1, "goldbusy");
    REQUIRE(t.Ok());
    EngineTest::FrameScope frames(t.pGame);
    CleanGround ground(t.pGame);
    AutoGold::OnClientEntered(t.pClient);
    Choose(t, 1);
    D2Game::UNIT::SUnit::SetInteractInfo(t.pUnit, UNIT_OBJECT, 1);
    const uint32_t nPile = Pile(t, 30);
    AutoGold::Tick(t.pGame);
    frames.Run(4);
    CHECK(Lies(t, nPile));
    D2Game::UNIT::SUnit::ClearInteractInfo(t.pUnit);

    // Another player may get the same place in memory: the choice goes with the one who made it.
    AutoGold::OnClientRemoved(t.pClient);
    CHECK_FALSE(AutoGold::OnChoice(t.pUnit, 1));
    frames.Run(12);
    CHECK(Lies(t, nPile));
}
