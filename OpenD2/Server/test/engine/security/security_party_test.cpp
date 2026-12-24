// The party screen packets (0x5D, 0x5E) with an action the screen does not have.
#include "OpenD2/Server/test/engine/security/security_util.h"

using namespace D2Security;

TEST_CASE("security: party action 10 is bad data and calls nothing past the handler table") {
    ENGINE_TEST_REQUIRE_DATA();
    TestPlayer tSender(0, "SecPartyA");
    TestPlayer tTarget(0, "SecPartyB");
    REQUIRE(tSender.Ok());
    REQUIRE(tTarget.Ok());
    const uint32_t nTarget = UnitGetId(tTarget.pUnit);
    CHECK(SendExact(tSender, Pkt(0x5e).U8(10).U32(nTarget).a) == kBadData);
    CHECK(SendExact(tSender, Pkt(0x5d).U8(10).U8(1).U32(nTarget).a) == kBadData);
}
