// Putting the cursor item into the inventory (0x18) at positions far outside the grid.
#include "OpenD2/Server/test/engine/security/security_util.h"

using namespace D2Security;

TEST_CASE("security: placing an item at a huge grid position stays inside the grid") {
    ENGINE_TEST_REQUIRE_DATA();
    TestPlayer tPlayer(0, "SecGrid");
    REQUIRE(tPlayer.Ok());
    D2UnitStrc * pItem = d2game_items::GiveItem(tPlayer.pUnit, "rin", 0, 0, true);
    REQUIRE(pItem != nullptr);
    for (uint32_t nAt : {0x7fffffffu, 0x80000000u, 0xffffffffu, 0x10000u}) {
        for (int nAxis = 0; nAxis < 2; nAxis++) {
            CAPTURE(nAt);
            CAPTURE(nAxis);
            if (Inv::INVENTORYGetHandItem(tPlayer.pUnit->pInventory) != pItem) {
                SendExact(tPlayer, Pkt(0x19).U32(UnitGetId(pItem)).a);
            }
            REQUIRE(Inv::INVENTORYGetHandItem(tPlayer.pUnit->pInventory) == pItem);
            SendExact(tPlayer, Pkt(0x18).U32(UnitGetId(pItem)).U32(nAxis ? 0 : nAt).U32(nAxis ? nAt : 0).U32(0).a);
            // Still on the cursor, or in one of the inventory's 10 x 4 cells.
            const bool bHeld = Inv::INVENTORYGetHandItem(tPlayer.pUnit->pInventory) == pItem;
            const bool bInside = (uint32_t)D2Common::Units::GetXPosFromDynamicPathUnit(pItem) < 10 &&
                                 (uint32_t)D2Common::Units::GetYPosFromDynamicPathUnit(pItem) < 4;
            CHECK((bHeld || bInside));
        }
    }
}
