// The character upload (0x6C) as a hostile client sends it, on the real game-setup handler.
#include "OpenD2/Server/test/engine/security/security_util.h"

using namespace D2Security;

TEST_CASE("security: an upload that claims 0x2000 bytes or more does not stop the server") {
    ENGINE_TEST_REQUIRE_DATA();
    // From a client that never joined: no game, no character.
    SendSetup(0x7fee0001, UploadChunk(0x2000, 8));
    SendSetup(0x7fee0001, UploadChunk(0xffffffff, 8));
    CHECK(true);
}

TEST_CASE("security: upload chunks whose total grows stay inside the save buffer") {
    ENGINE_TEST_REQUIRE_DATA();
    TestPlayer tPlayer(0, "SecUpGrow");
    REQUIRE(tPlayer.Ok());
    NoRealmScope tNoRealm;
    REQUIRE(tPlayer.pClient->nSaveOpenSize == 0);
    SendSetup(tPlayer.nClientId, UploadChunk(16, 8));
    CHECK(tPlayer.pClient->nSaveOpenSize == 8);
    SendSetup(tPlayer.nClientId, UploadChunk(0x1fff, 0xff));
    CHECK(tPlayer.pClient->nSaveOpenSize == 8 + 0xff);
}

TEST_CASE("security: an upload chunk past the claimed total does not stop the server") {
    ENGINE_TEST_REQUIRE_DATA();
    TestPlayer tPlayer(0, "SecUpPast");
    REQUIRE(tPlayer.Ok());
    NoRealmScope tNoRealm;
    SendSetup(tPlayer.nClientId, UploadChunk(16, 8));
    SendSetup(tPlayer.nClientId, UploadChunk(16, 200));
    CHECK(tPlayer.pClient->nSaveOpenSize == 8);
}

TEST_CASE("security: a realm server takes no character from the client") {
    ENGINE_TEST_REQUIRE_DATA();
    REQUIRE(BattleNetServerService != nullptr);
    TestPlayer tPlayer(0, "SecUpRealm");
    REQUIRE(tPlayer.Ok());
    const uint32_t nBefore = tPlayer.pClient->nSaveOpenSize;
    SendSetup(tPlayer.nClientId, UploadChunk(16, 8));
    CHECK(tPlayer.pClient->nSaveOpenSize == nBefore);
}
