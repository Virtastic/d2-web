// The single-player logon (0x67), which any connection may send.
#include "OpenD2/Server/test/engine/security/security_util.h"

using namespace D2Security;

namespace {

// A logon with the fields a hostile client may set.
std::vector<uint8_t> LogonSP(uint32_t eHostGameType, uint32_t nDifficulty) {
    D2GSGameSetupMsgUnion u;
    memset((void *)&u, 0, sizeof(u));
    u.sGameLogonSP.nOpcode = 0x67;
    strcpy(u.sGameLogonSP.szGameName, "sec");
    strcpy(u.sGameLogonSP.szCharName, "Intruder");
    u.sGameLogonSP.eHostGameType = (decltype(u.sGameLogonSP.eHostGameType))eHostGameType;
    u.sGameLogonSP.nDifficulty = (decltype(u.sGameLogonSP.nDifficulty))nDifficulty;
    u.sGameLogonSP.eArenaFlags = ARENAFLAG_ClientUpdate;
    const uint8_t * p = (const uint8_t *)&u.sGameLogonSP;
    return std::vector<uint8_t>(p, p + sizeof(u.sGameLogonSP));
}

}  // namespace

TEST_CASE("security: a single-player logon does not stop a realm server") {
    ENGINE_TEST_REQUIRE_DATA();
    REQUIRE(BattleNetServerService != nullptr);
    SendSetup(0x7fee0002, LogonSP(SGAMETYPE_BNET_HOST, 0));
    CHECK(true);
}

TEST_CASE("security: a join that fails the hosted game's check goes no further") {
    ENGINE_TEST_REQUIRE_DATA();
    ::SGAMEDATA * pGame = EngineTest::SharedGame();
    REQUIRE(pGame);
    // The game a host without a realm has: the first of the token list.
    REQUIRE(D2Game::GAME::Server::IsTokenValid(1) != 0);
    NoRealmScope tNoRealm;
    const uint32_t nClients = pGame->nClientsCount;
    D2GSGameSetupMsgUnion u;
    memset((void *)&u, 0, sizeof(u));
    u.sGameLogonMulti.nOpcode = 0x68;
    u.sGameLogonMulti.nGameToken = 1;
    u.sGameLogonMulti.nCharClass = 1;
    strcpy(u.sGameLogonMulti.szCharName, "Stranger");
    u.sGameLogonMulti.dwClientVersion = 0;  // not 14: refused
    const uint8_t * p = (const uint8_t *)&u.sGameLogonMulti;
    SendSetup(0x79f0, std::vector<uint8_t>(p, p + sizeof(u.sGameLogonMulti)));
    CHECK(pGame->nClientsCount == nClients);
    char szName[16];
    CHECK(D2Game::GAME::Clients::GetPlayerNameByClientId(0x79f0, szName));
    if (pGame->nClientsCount != nClients) {
        D2Game::GAME::Clients::CleanUpClient(pGame, 0x79f0, 0);
    }
}

TEST_CASE("security: a logon naming a difficulty that does not exist is refused") {
    ENGINE_TEST_REQUIRE_DATA();
    NoRealmScope tNoRealm;
    // The control: Hell, the highest there is, passes.
    std::vector<uint8_t> aHell = LogonSP(SGAMETYPE_LAN_HOST, 2);
    CHECK(D2Game::GAME::Server::InitGameChecks(0x7fee0003, (D2GSMsg67GameLogonSPStrc *)aHell.data()) != 0);
    for (uint32_t nDifficulty : {3u, 200u, 255u}) {
        CAPTURE(nDifficulty);
        std::vector<uint8_t> a = LogonSP(SGAMETYPE_LAN_HOST, nDifficulty);
        CHECK(D2Game::GAME::Server::InitGameChecks(0x7fee0003, (D2GSMsg67GameLogonSPStrc *)a.data()) == 0);
    }
}
