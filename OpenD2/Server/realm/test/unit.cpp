/*
 * d2realm's limits and seats, on a clock the test moves and a server library that is only
 * this file: the callbacks the realm gives it are called as the engine calls them.
 *
 *   ninja -C build-server d2realm_test && build-server/d2realm_test <scratch folder>
 */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "Games.h"
#include "Store.h"
#include "opend2/server.h"

using namespace Realm;

namespace {

int gnFailed = 0;
int64_t gnNow = 1000000;
od2_realm_callbacks gtRealm;
void (*gpfnScript)() = nullptr;

#define CHECK(x) ((x) ? (void)0 : (void)(printf("FAIL line %d: %s\n", __LINE__, #x), gnFailed++))

void Limits() {
    for (int i = 0; i < 20000; i++) {
        CHECK(Allowed("logon-of made-up" + std::to_string(i), 10, 300000));
    }
    CHECK(LimitKeys() == 0);

    for (int i = 0; i < 10; i++) {
        CHECK(Allow("logon-of victim", 10, 300000));
    }
    CHECK(!Allowed("logon-of victim", 10, 300000));
    /* A table filled with running limits: the victim's stays, and nothing new is let through. */
    for (size_t i = 0; i < kMaxLimits + 100; i++) {
        Allow("key " + std::to_string(i), 10, 300000);
    }
    CHECK(LimitKeys() == kMaxLimits);
    CHECK(!Allowed("logon-of victim", 10, 300000));
    CHECK(!Allowed("never seen", 10, 300000));
    CHECK(!Allow("never seen", 10, 300000));
    /* Once the windows have passed, the expired ones make room. */
    gnNow += 300001;
    CHECK(Allow("never seen", 10, 300000));
    CHECK(LimitKeys() == 1);
    CHECK(Allowed("logon-of victim", 10, 300000));
}

bool Admit(const char* szCharacter, uint32_t nGame, uint32_t nHash) {
    od2_join_request tRequest = {nGame, nHash, szCharacter};
    od2_join_grant tGrant;
    memset(&tGrant, 0, sizeof(tGrant));
    return gtRealm.validate_join(gtRealm.user, &tRequest, &tGrant) != 0;
}

od2_player_info Player(const char* szCharacter, uint32_t nGame) {
    od2_player_info t;
    memset(&t, 0, sizeof(t));
    t.game_id = nGame;
    t.char_name = szCharacter;
    t.account_name = "alice";
    return t;
}

void Seats() {
    CHECK(CreateCharacter("alice", "Conan", 4, 0x20) == STORE_OK);
    Conn tFirst, tSecond;
    tFirst.sAccount = tSecond.sAccount = "alice";
    tFirst.sCharacter = tSecond.sCharacter = "Conan";
    tFirst.sIp = tSecond.sIp = "192.0.2.1";
    GameParams tParams;
    tParams.sName = "one";
    uint32_t nOne = 0, nTwo = 0, nId = 0, nHash = 0, nAgain = 0;
    CHECK(CreateGame(tFirst, tParams, nOne) == 0);
    tParams.sName = "two";
    CHECK(CreateGame(tFirst, tParams, nTwo) == 0);

    /* A character has one join at a time: the second ask replaces the first. */
    CHECK(!gtRealm.release_stale_seat(gtRealm.user, "Conan"));
    CHECK(JoinGame(tFirst, "two", "", nId, nAgain) == 0);
    CHECK(JoinGame(tSecond, "one", "", nId, nHash) == 0);
    CHECK(!Admit("Conan", nTwo, nAgain));
    CHECK(Admit("Conan", nOne, nHash));
    CHECK(!Admit("Conan", nOne, nHash));
    /* Admitted and still loading: busy. */
    CHECK(CharacterBusy("conan"));

    od2_player_info tPlayer = Player("Conan", nOne);
    gtRealm.on_player_enter(gtRealm.user, &tPlayer);
    /* A seated character is admitted nowhere until the engine ends the seat, which it may
       do for a join the realm has just given, and for no other logon. */
    CHECK(!gtRealm.release_stale_seat(gtRealm.user, "Conan"));
    CHECK(JoinGame(tSecond, "two", "", nId, nAgain) == 0);
    CHECK(gtRealm.release_stale_seat(gtRealm.user, "conan"));
    CHECK(!Admit("Conan", nTwo, nAgain));
    gnNow += 60001;
    CHECK(!gtRealm.release_stale_seat(gtRealm.user, "Conan"));

    /* The game list's side panel: who is in, and nothing of who is in a game with a password. */
    GameDetails tDetails;
    CHECK(DescribeGame("ONE", tDetails) && tDetails.aPlayers.size() == 1 && tDetails.aPlayers[0].sName == "Conan");
    CHECK(!DescribeGame("no such game", tDetails));
    bool bPrivate = true;
    CHECK(GameOf("conan", bPrivate) == "one" && !bPrivate);
    tParams.sName = "locked";
    tParams.sPassword = "key";
    uint32_t nLocked = 0;
    CHECK(CreateGame(tFirst, tParams, nLocked) == 0);
    od2_player_info tInside = Player("Barbara", nLocked);
    gtRealm.on_player_enter(gtRealm.user, &tInside);
    GameDetails tLocked;
    CHECK(DescribeGame("locked", tLocked) && tLocked.aPlayers.empty());

    /* The leave: the engine saves first. Until the leave is reported there is no seat. */
    std::vector<uint8_t> aSave;
    CHECK(LoadCharacterSave("alice", "Conan", aSave));
    aSave.push_back(0x5a); /* what the game changed */
    od2_character_save tSave = {nOne, "Conan", "alice", aSave.data(), (uint32_t)aSave.size()};
    gtRealm.save_character(gtRealm.user, &tSave);
    CHECK(CharacterBusy("Conan"));
    gtRealm.on_player_leave(gtRealm.user, &tPlayer);
    CHECK(!CharacterBusy("Conan"));
    std::vector<uint8_t> aStored;
    CHECK(LoadCharacterSave("alice", "Conan", aStored) && aStored == aSave);

    /* A join that fails after it was let in frees the seat; another game's report does not. */
    CHECK(JoinGame(tFirst, "two", "", nId, nHash) == 0);
    CHECK(Admit("Conan", nTwo, nHash));
    gtRealm.release_character(gtRealm.user, nOne, "Conan", "alice");
    CHECK(CharacterBusy("Conan"));
    gtRealm.release_character(gtRealm.user, nTwo, "Conan", "alice");
    CHECK(!CharacterBusy("Conan"));
}

}  // namespace

namespace Realm {
int64_t NowMs() { return gnNow; }
void Log(const char*, ...) {}
void LogRefused(const std::string&, const std::string&) {}
void RandomBytes(void* p, size_t n) {
    static uint8_t nNext = 1;
    for (size_t i = 0; i < n; i++) {
        ((uint8_t*)p)[i] = nNext++;
    }
}
bool PollServices(int) { return false; }
}  // namespace Realm

/* The server library, as far as Games.cpp uses it. */
extern "C" {
void od2_server_config_init(od2_server_config* p) { memset(p, 0, sizeof(*p)); }
od2_result od2_server_create(const od2_server_config*, const od2_realm_callbacks* p, od2_server** pp) {
    gtRealm = *p;
    *pp = nullptr;
    return OD2_OK;
}
od2_result od2_server_run(od2_server*) {
    gpfnScript();
    return OD2_OK;
}
void od2_server_destroy(od2_server*) {}
od2_result od2_game_create_ex(od2_server*, const od2_game_params*, uint32_t, od2_game_id* p) {
    static od2_game_id nNext = 1;
    *p = nNext++;
    return OD2_OK;
}
od2_result od2_game_get_ex(od2_server*, od2_game_id, od2_game_info*, uint32_t) { return OD2_ERR_NOT_FOUND; }
od2_result od2_player_kick(od2_server*, const char*) { return OD2_OK; }
od2_result od2_game_close(od2_server*, od2_game_id) { return OD2_OK; }
od2_result od2_character_deliver(od2_server*, od2_request_id, const uint8_t*, uint32_t) { return OD2_OK; }
od2_result od2_character_refuse(od2_server*, od2_request_id) { return OD2_OK; }
const char* od2_result_string(od2_result) { return ""; }
}

int main(int argc, char** argv) {
    if (argc != 2 || !StoreOpen(argv[1])) {
        fprintf(stderr, "usage: d2realm_test <empty scratch folder>\n");
        return 2;
    }
    Limits();
    gnNow += 3600000;
    gpfnScript = &Seats;
    Config tConfig;
    RunServer(tConfig);
    printf(gnFailed ? "%d checks failed\n" : "PASS\n", gnFailed);
    return gnFailed != 0;
}
