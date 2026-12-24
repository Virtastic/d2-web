// Client packets that name a unit: 0x44 (put an item into an object, or close that window) and 0x4C
// (transmogrify an item). The original game checks neither the object's kind nor the item's owner.
#include "OpenD2/Server/test/engine/security/security_util.h"
#include "OpenD2/Server/test/engine/d2game_quests/quests_quests_a1_fixture.h"

using namespace D2Security;

TEST_CASE("security: 0x44 does not reset an object that has no item window") {
    ENGINE_TEST_REQUIRE_DATA();
    TestPlayer tPlayer(2, "SecCasket");
    REQUIRE(tPlayer.Ok());
    // objects.txt row 1, a casket, opened.
    d2game_quests_a1::ScopedUnit tObject(tPlayer, 1);
    REQUIRE(tObject.Get() != nullptr);
    D2Common::Units::ChangeAnimMode(tObject.Get(), 2);
    CHECK(Send(tPlayer, Pkt(0x44).U32(0).U32(tObject.Guid()).U32(0).U16(2).U16(0)) == kBadTarget);
    CHECK(UnitGetMode(tObject.Get()) == 2);
}

TEST_CASE("security: 0x4C does not take another player's item") {
    ENGINE_TEST_REQUIRE_DATA();
    TestPlayer tPlayer(1, "SecTake");
    TestPlayer tOther(4, "SecOwner");
    REQUIRE(tPlayer.Ok());
    REQUIRE(tOther.Ok());
    D2UnitStrc * pTheirs = d2game_items::GiveItem(tOther.pUnit, "hp1", 0, 0, true);
    D2UnitStrc * pOwn = d2game_items::GiveItem(tPlayer.pUnit, "hp1", 0, 0, true);
    REQUIRE(pTheirs);
    REQUIRE(pOwn);
    CHECK(Send(tPlayer, Pkt(0x4c).U32(UnitGetId(pTheirs))) == kBadTarget);
    // The controls: an item of one's own, and none, as the game's client sends.
    CHECK(Send(tPlayer, Pkt(0x4c).U32(UnitGetId(pOwn))) == kOk);
    CHECK(Send(tPlayer, Pkt(0x4c).U32(0xffffffffu)) == kOk);
}
