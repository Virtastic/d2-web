// The NPC purchase (0x32) naming another player's item, in the buy modes no client sends.
#include "OpenD2/Server/test/engine/security/security_util.h"

#include "OpenD2/Server/test/engine/d2game_items/npc_fixture.h"

using namespace D2Security;

TEST_CASE("security: a purchase in any buy mode takes only what the vendor holds") {
    ENGINE_TEST_REQUIRE_DATA();
    TestPlayer tBuyer(0, "SecBuyA");
    TestPlayer tOwner(0, "SecBuyB");
    REQUIRE(tBuyer.Ok());
    REQUIRE(tOwner.Ok());
    D2UnitStrc * pOwned = d2game_items::GiveItem(tOwner.pUnit, "rin", 0, 0, true, QUALITY_MAGIC);
    REQUIRE(pOwned != nullptr);
    StatsEx::SetUnitStat(tBuyer.pUnit, UNITSTAT_gold, 10000, 0);
    d2game_items::Npc tCharsi(d2game_items::kCharsi);
    REQUIRE(tCharsi.pNpc != nullptr);
    tCharsi.Talk(tBuyer.pUnit);
    tCharsi.Menu(tBuyer.pUnit, 1);
    const int32_t nItems = CountItems(tBuyer.pUnit);
    // [op][npc guid][item guid][mode | client guid][cost]
    for (uint32_t nMode : {1u, 3u, 0xffffu}) {
        CAPTURE(nMode);
        SendExact(tBuyer, Pkt(0x32).U32(tCharsi.Guid()).U32(UnitGetId(pOwned)).U32(nMode).U32(0).a);
        CHECK(CountItems(tBuyer.pUnit) == nItems);
        CHECK(Stat(tBuyer.pUnit, UNITSTAT_gold) == 10000);
    }
    tCharsi.Close(tBuyer.pUnit);
}
