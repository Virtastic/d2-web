// The swap of the held item with one in the inventory (0x1F), at a position the held item cannot
// take. The original game takes the other item to the cursor first: the held one is then on no cursor and in no
// grid, yet still points at the inventory, and is read when the game ends after that was freed.
#include "OpenD2/Server/test/engine/security/security_util.h"

using namespace D2Security;

TEST_CASE("security: a swap that cannot place the held item changes nothing") {
    ENGINE_TEST_REQUIRE_DATA();
    TestPlayer tPlayer(1, "SecSwap");
    REQUIRE(tPlayer.Ok());
    D2UnitStrc * pHeld = d2game_items::GiveItem(tPlayer.pUnit, "tbk", 0, 0);
    D2UnitStrc * pOther = d2game_items::GiveItem(tPlayer.pUnit, "rin", 4, 0);
    D2UnitStrc * pThird = d2game_items::GiveItem(tPlayer.pUnit, "rin", 4, 1);
    REQUIRE(pHeld);
    REQUIRE(pOther);
    REQUIRE(pThird);
    const uint32_t nHeld = UnitGetId(pHeld);
    const uint32_t nOther = UnitGetId(pOther);
    REQUIRE(Send(tPlayer, Pkt(0x19).U32(nHeld)) == kOk);
    REQUIRE(HandItem(tPlayer.pUnit) == pHeld);
    // Off the grid, and over two items.
    for (uint32_t nX : {200u, 4u}) {
        CAPTURE(nX);
        Send(tPlayer, Pkt(0x1f).U32(nHeld).U32(nOther).U32(nX).U32(0));
        CHECK(HandItem(tPlayer.pUnit) == pHeld);
        if (HandItem(tPlayer.pUnit) != pHeld) {
            break;
        }
    }
    // The control: a position it fits swaps the two.
    if (HandItem(tPlayer.pUnit) == pHeld) {
        Send(tPlayer, Pkt(0x1f).U32(nHeld).U32(nOther).U32(3).U32(0));
        CHECK(HandItem(tPlayer.pUnit) == pOther);
    }
}
