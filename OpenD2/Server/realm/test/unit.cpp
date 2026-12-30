/*
 * d2realm's limits, seats and stash pages, on a clock the test moves and a server library that is
 * only this file: the callbacks the realm gives it are called as the engine calls them.
 *
 *   ninja -C build-server d2realm_test && build-server/d2realm_test <scratch folder>
 */
#include <dirent.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include "Games.h"
#include "Rules.h"
#include "Store.h"
#include "Source/D2Game/Player/StashFile.h"
#include "opend2/server.h"

using namespace Realm;
namespace StashFile = D2Game::PLAYER::StashFile;

namespace {

int gnFailed = 0;
int64_t gnNow = 1000000;
od2_realm_callbacks gtRealm;
uint32_t gnTallView = 2; /* what the server was last told; 2: nothing yet */
void (*gpfnScript)() = nullptr;
std::string gsData;

/* What the realm last handed to the server library. */
struct Delivered {
    bool bPages = false, bShared = false;
    std::vector<uint8_t> aOwn, aShared;
} gtDelivered;

using Bytes = std::vector<uint8_t>;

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

/* An item list as far as the file cares: "JM", a count, and four bytes an item. */
Bytes List(int nItems, uint8_t nFill) {
    Bytes a = {'J', 'M', (uint8_t)nItems, (uint8_t)(nItems >> 8)};
    a.insert(a.end(), (size_t)nItems * 4, nFill);
    return a;
}

size_t MeasureTestList(const uint8_t* p, size_t n) {
    if (n < 4 || p[0] != 'J' || p[1] != 'M') {
        return 0;
    }
    const size_t nSize = 4 + 4 * (size_t)(p[2] | p[3] << 8);
    return nSize <= n ? nSize : 0;
}

StashFile::Book Book(std::initializer_list<int> aCounts, uint8_t nFill, uint32_t nGold = 0) {
    StashFile::Book t;
    t.nGold = nGold;
    for (int n : aCounts) {
        StashFile::Page tPage;
        tPage.aItems = List(n, nFill);
        t.aPages.push_back(tPage);
    }
    return t;
}

bool Same(const StashFile::Book& a, const StashFile::Book& b) {
    bool bOk = a.nGold == b.nGold && a.aPages.size() == b.aPages.size();
    for (size_t i = 0; bOk && i < a.aPages.size(); i++) {
        bOk = a.aPages[i].sName == b.aPages[i].sName && a.aPages[i].aItems == b.aPages[i].aItems;
    }
    return bOk;
}

uint32_t Crc(const Bytes& a, size_t n) {
    uint32_t nCrc = 0xffffffffu;
    for (size_t i = 0; i < n; i++) {
        nCrc ^= a[i];
        for (int k = 0; k < 8; k++) {
            nCrc = nCrc >> 1 ^ (nCrc & 1 ? 0xedb88320u : 0);
        }
    }
    return ~nCrc;
}

void Set32(Bytes& a, size_t nAt, uint32_t n) {
    for (int i = 0; i < 4; i++) {
        a[nAt + i] = (uint8_t)(n >> (8 * i));
    }
}

/* The CRC made right again, so that what is inside is what gets refused. */
Bytes Sealed(Bytes a) {
    Set32(a, a.size() - 8, Crc(a, a.size() - 8));
    return a;
}

bool Reads(StashFile::eKind kind, const Bytes& a, StashFile::Book& t, const StashFile::Measure& fn = nullptr) {
    return StashFile::Read(kind, a.data(), a.size(), fn, t);
}

void Files() {
    for (const StashFile::eKind kind : {StashFile::PERSONAL, StashFile::SHARED}) {
        StashFile::Book tBook = Book({2, 0, 3, 0, 0}, 7, kind == StashFile::SHARED ? 123456 : 0), tBack;
        tBook.aPages[1].sName = "runes";
        const Bytes a = StashFile::Write(kind, tBook);
        StashFile::Book tWant = tBook;
        tWant.aPages.resize(3); /* the empty ones at the end are left out */
        CHECK(Reads(kind, a, tBack) && Same(tBack, tWant));
        CHECK(Reads(kind, a, tBack, &MeasureTestList) && Same(tBack, tWant));
        CHECK(Reads(kind, Bytes(), tBack) && tBack.aPages.empty());
        CHECK(!Reads(kind == StashFile::SHARED ? StashFile::PERSONAL : StashFile::SHARED, a, tBack));

        /* Cut anywhere: refused, or (the plain layout does not look at the trailer) all there. */
        int nWrong = 0;
        for (size_t n = 1; n < a.size(); n++) {
            const Bytes aCut(a.begin(), a.begin() + n);
            nWrong += Reads(kind, aCut, tBack);
            nWrong += Reads(kind, aCut, tBack, &MeasureTestList) && !Same(tBack, tWant);
        }
        CHECK(!nWrong);

        /* Any byte changed under the CRC, or the CRC itself. */
        nWrong = 0;
        for (size_t i = 0; i < a.size() - 4; i++) {
            Bytes aBad = a;
            aBad[i] ^= 0x40;
            nWrong += Reads(kind, aBad, tBack);
        }
        CHECK(!nWrong);

        /* Hostile numbers under a right CRC: page counts and lengths. */
        const size_t nCount = a.size() - 12, nLengths = nCount - 3 * 4;
        /* The page count after the header: a zero word, or the gold, comes before it here. */
        const size_t nInFile = 10;
        for (uint32_t n : {0u, 2u, 4u, 1001u, 0x40000000u, 0xffffffffu}) {
            Bytes aBad = a;
            Set32(aBad, nCount, n);
            CHECK(!Reads(kind, Sealed(aBad), tBack));
            aBad = a;
            Set32(aBad, nInFile, n);
            CHECK(!Reads(kind, Sealed(aBad), tBack));
            aBad = a;
            Set32(aBad, nLengths, n);
            CHECK(!Reads(kind, Sealed(aBad), tBack));
        }
    }

    /* Files without a trailer, with the flags and as the oldest ones were, without. */
    for (bool bFlags : {true, false}) {
        for (const bool bGold : {false, true}) {
            Bytes a = {'S', 'S', 'S', 0, '0', (uint8_t)(bGold ? '2' : '1')};
            if (bGold) {
                a.insert(a.end(), {10, 0, 0, 0});
            }
            a.insert(a.end(), {2, 0, 0, 0});
            for (const char* szName : {"", "one"}) {
                a.insert(a.end(), {'S', 'T'});
                if (bFlags) {
                    a.insert(a.end(), {1, 0, 0, 0});
                }
                a.insert(a.end(), szName, szName + strlen(szName) + 1);
                const Bytes aList = List(1, 9);
                a.insert(a.end(), aList.begin(), aList.end());
            }
            StashFile::Book t;
            CHECK(Reads(StashFile::SHARED, a, t, &MeasureTestList) && t.aPages.size() == 2 &&
                t.aPages[1].sName == "one" && t.aPages[1].aItems == List(1, 9) && t.nGold == (bGold ? 10u : 0u));
            CHECK(!Reads(StashFile::SHARED, a, t)); /* nothing says how long its lists are */
        }
    }
    const Bytes aHuge(StashFile::kFileBytesMax + 1, 0);
    StashFile::Book t;
    CHECK(!Reads(StashFile::SHARED, aHuge, t, &MeasureTestList));
    /* A list longer than a page's. */
    CHECK(!Reads(StashFile::SHARED, StashFile::Write(StashFile::SHARED, Book({5000}, 1)), t));
}

Bytes Contents(const std::string& sPath) {
    Bytes a;
    FILE* pFile = fopen((gsData + "/" + sPath).c_str(), "rb");
    if (!pFile) {
        return a;
    }
    uint8_t aPart[4096];
    for (size_t n; (n = fread(aPart, 1, sizeof(aPart), pFile));) {
        a.insert(a.end(), aPart, aPart + n);
    }
    fclose(pFile);
    return a;
}

void Put(const std::string& sPath, const Bytes& a) {
    FILE* pFile = fopen((gsData + "/" + sPath).c_str(), "wb");
    CHECK(pFile && fwrite(a.data(), 1, a.size(), pFile) == a.size());
    if (pFile) {
        fclose(pFile);
    }
}

bool Have(const std::string& sPath) { return !access((gsData + "/" + sPath).c_str(), F_OK); }

int gnStepsLeft = 0;
void DieAtStep() {
    if (!--gnStepsLeft) {
        _exit(7);
    }
}

/* Runs fn in a process that is stopped at the nStep-th step of its writes; false when it ran to
   its end first. */
template <typename F>
bool Killed(int nStep, F fn) {
    fflush(stdout);
    const pid_t nChild = fork();
    if (!nChild) {
        gnStepsLeft = nStep;
        gpfnStoreStep = &DieAtStep;
        fn();
        _exit(0);
    }
    int nStatus = 0;
    waitpid(nChild, &nStatus, 0);
    CHECK(WIFEXITED(nStatus) && (WEXITSTATUS(nStatus) == 0 || WEXITSTATUS(nStatus) == 7));
    return WEXITSTATUS(nStatus) == 7;
}

/* A save of a character, the game's changes being bytes after its header. */
Bytes Save(const std::string& sAccount, const std::string& sName, uint8_t nChange) {
    Bytes a;
    CHECK(LoadCharacterSave(sAccount, sName, a));
    a.resize(335);
    a.insert(a.end(), 40, nChange);
    return a;
}

void Atomic() {
    CHECK(CreateCharacter("carol", "Carla", 1, 0x20) == STORE_OK);
    const Bytes aSave[2] = {Save("carol", "Carla", 1), Save("carol", "Carla", 2)};
    const Bytes aOwn[2] = {StashFile::Write(StashFile::PERSONAL, Book({1}, 1)),
        StashFile::Write(StashFile::PERSONAL, Book({0, 2}, 2))};
    const Bytes aShared[2] = {StashFile::Write(StashFile::SHARED, Book({3}, 1)),
        StashFile::Write(StashFile::SHARED, Book({1, 1}, 2))};
    auto Store = [&](int i) {
        return StoreCharacterStash("carol", "Carla", aSave[i].data(), aSave[i].size(), {aOwn[i].data(), aOwn[i].size()}, 0,
            {aShared[i].data(), aShared[i].size()});
    };
    auto Is = [&](int i) {
        return Contents("chars/carol/carla.d2s") == aSave[i] && Contents("chars/carol/carla.d2x") == aOwn[i] &&
            Contents("chars/carol/softcore.sss") == aShared[i];
    };
    CHECK(Store(0) && Is(0));
    int nOld = 0, nNew = 0, nSteps = 1;
    for (;; nSteps++) {
        CHECK(Store(0));
        if (!Killed(nSteps, [&] { Store(1); })) {
            break;
        }
        CHECK(StoreOpen(gsData)); /* the next start */
        nOld += Is(0);
        nNew += Is(1);
        CHECK(Is(0) || Is(1));
        CHECK(!Have("chars/carol/.journal"));
    }
    printf("save of three files: stopped at %d steps, %d left the old ones, %d the new\n", nSteps - 1, nOld, nNew);
    CHECK(nOld >= 4 && nNew >= 3 && nOld + nNew == nSteps - 1);

    /* The first read after a stop finishes it, without a restart. */
    CHECK(Store(0));
    CHECK(Killed(7, [&] { Store(1); })); /* the journal is there, one file moved */
    CHECK(Have("chars/carol/.journal"));
    Bytes a;
    CHECK(LoadCharacterSave("carol", "Carla", a) && a == aSave[1] && Is(1));

    /* A store that fails keeps the old three. */
    CHECK(Store(0));
    for (const char* szBlocked : {"chars/carol/carla.d2x.new", "chars/carol/softcore.sss.new", "chars/carol/.journal.new"}) {
        CHECK(!mkdir((gsData + "/" + szBlocked).c_str(), 0700));
        CHECK(!Store(1) && Is(0));
        CHECK(!rmdir((gsData + "/" + szBlocked).c_str()));
    }
    CHECK(Store(1) && Is(1));

    /* Deleting the character takes its own pages; a new one of the name starts without. */
    CHECK(DeleteCharacter("carol", "Carla") && !Have("chars/carol/carla.d2x") && Have("chars/carol/softcore.sss"));
    Put("chars/carol/carla.d2x", aOwn[0]); /* left behind */
    CHECK(CreateCharacter("carol", "Carla", 1, 0x20) == STORE_OK && !Have("chars/carol/carla.d2x"));
}

void Season() {
    CHECK(CreateCharacter("dora", "Dorothea", 1, 0x60) == STORE_OK);
    const std::string sFolder = "chars/dora/";
    auto Shared = [](const StashFile::Book& t) { return StashFile::Write(StashFile::SHARED, t); };
    const Bytes aSoft = Shared(Book({1}, 1, 5)), aLadder = Shared(Book({2, 0, 3}, 2, 7)),
                aHardLadder = Shared(Book({4}, 3));
    StashFile::Book tWant = Book({1, 2, 0, 3}, 2, 12);
    tWant.aPages[0].aItems = List(1, 1);
    tWant.aPages[2].aItems = List(0, 0);
    auto Reset = [&] {
        for (const char* sz : {"softcore.sss", "hardcore.sss", "ladder.sss", "ladder-hardcore.sss", "ended-1-softcore.sss",
                 "ended-1-hardcore.sss"}) {
            unlink((gsData + "/" + sFolder + sz).c_str());
        }
        Put(sFolder + "softcore.sss", aSoft);
        Put(sFolder + "ladder.sss", aLadder);
        Put(sFolder + "ladder-hardcore.sss", aHardLadder);
    };
    auto End = [] {
        return SetAsideLadderStash("chars/dora", 1) && MergeEndedStash("chars/dora", false) &&
            MergeEndedStash("chars/dora", true);
    };
    auto Done = [&] {
        StashFile::Book t;
        return Reads(StashFile::SHARED, Contents(sFolder + "softcore.sss"), t) && Same(t, tWant) &&
            Contents(sFolder + "hardcore.sss") == aHardLadder && !Have(sFolder + "ladder.sss") &&
            !Have(sFolder + "ladder-hardcore.sss") && !Have(sFolder + "ended-1-softcore.sss") &&
            !Have(sFolder + "ended-1-hardcore.sss");
    };
    Reset();
    CHECK(End() && Done());
    CHECK(End() && Done()); /* twice: nothing is doubled */
    int nSteps = 1;
    for (;; nSteps++) {
        Reset();
        if (!Killed(nSteps, [&] { End(); })) {
            break;
        }
        CHECK(StoreOpen(gsData));
        CHECK(End() && Done());
    }
    printf("season end of the shared pages: stopped at %d steps\n", nSteps - 1);
    CHECK(nSteps > 5);

    /* Pages that cannot be read, or do not fit, stay as they are. */
    Reset();
    const Bytes aBroken = {'S', 'S', 'S', 0, '0', '1', 9};
    Put(sFolder + "softcore.sss", aBroken);
    CHECK(End() && Contents(sFolder + "softcore.sss") == aBroken && Contents(sFolder + "ended-1-softcore.sss") == aLadder);
    Reset();
    StashFile::Book tFull;
    tFull.aPages.resize(999, Book({1}, 4).aPages[0]);
    const Bytes aFull = Shared(tFull);
    Put(sFolder + "softcore.sss", aFull);
    CHECK(End() && Contents(sFolder + "softcore.sss") == aFull && Contents(sFolder + "ended-1-softcore.sss") == aLadder);
    /* The same season's number again, after an old backup: neither lot is written over. */
    Put(sFolder + "ladder.sss", aHardLadder);
    CHECK(SetAsideLadderStash("chars/dora", 1) && Contents(sFolder + "ended-1-softcore.sss") == aLadder &&
        Contents(sFolder + "ended-1.2-softcore.sss") == aHardLadder);

    const uint8_t aKey[32] = {};
    CHECK(CreateAccount("dora", aKey, aKey) == STORE_OK);
    CHECK(DeleteAccount("dora") && !Have("chars/dora"));
}

/* Joins the game and asks for the character, as the engine does; what was delivered. */
Delivered Load(const Conn& tConn, const char* szGame, uint32_t nGame) {
    uint32_t nId = 0, nHash = 0;
    CHECK(JoinGame(tConn, szGame, "", nId, nHash) == 0);
    CHECK(Admit(tConn.sCharacter.c_str(), nGame, nHash));
    gtDelivered = Delivered();
    od2_character_request t;
    memset(&t, 0, sizeof(t));
    t.request_id = 1;
    t.game_id = nGame;
    t.char_name = tConn.sCharacter.c_str();
    t.account_name = tConn.sAccount.c_str();
    gtRealm.load_character(gtRealm.user, &t);
    return gtDelivered;
}

/* The engine's save of a character with pages; whether it was stored. */
bool SavePages(const char* szAccount, const char* szCharacter, uint32_t nGame, uint8_t nChange, const Bytes* pShared) {
    const Bytes aSave = Save(szAccount, szCharacter, nChange);
    const Bytes aOwn = StashFile::Write(StashFile::PERSONAL, Book({1}, nChange));
    od2_character_save t = {nGame, szCharacter, szAccount, aSave.data(), (uint32_t)aSave.size()};
    od2_character_pages p;
    memset(&p, 0, sizeof(p));
    p.struct_size = sizeof(p);
    p.own = aOwn.data();
    p.own_size = (uint32_t)aOwn.size();
    if (pShared) {
        p.shared = pShared->data();
        p.shared_size = (uint32_t)pShared->size();
    }
    gtRealm.save_character_with_pages(gtRealm.user, &t, &p);
    Bytes aStored;
    return LoadCharacterSave(szAccount, szCharacter, aStored) && aStored == aSave;
}

void Leave(const char* szCharacter, uint32_t nGame) {
    od2_player_info t = Player(szCharacter, nGame);
    gtRealm.on_player_leave(gtRealm.user, &t);
}

void StashLocks() {
    CHECK(CreateCharacter("erin", "Erina", 1, 0x20) == STORE_OK);
    CHECK(CreateCharacter("erin", "Erona", 2, 0x20) == STORE_OK);
    CHECK(CreateCharacter("erin", "Hardy", 3, 0x24) == STORE_OK);
    CHECK(CreateCharacter("erin", "Classic", 0, 0x00) == STORE_OK);
    Conn tOne, tTwo;
    tOne.sAccount = tTwo.sAccount = "erin";
    tOne.sCharacter = "Erina";
    tTwo.sCharacter = "Erona";
    tOne.sIp = tTwo.sIp = "192.0.2.9";
    uint32_t nGame = 0, nHard = 0, nClassic = 0;
    GameParams tParams;
    tParams.sName = "stash";
    CHECK(CreateGame(tOne, tParams, nGame) == 0);
    Conn tHard = tOne, tClassic = tOne;
    tHard.sCharacter = "Hardy";
    tClassic.sCharacter = "Classic";
    tParams.sName = "hard";
    CHECK(CreateGame(tHard, tParams, nHard) == 0);
    tParams.sName = "classic";
    CHECK(CreateGame(tClassic, tParams, nClassic) == 0);

    /* Off, as a realm starts: no pages, and no view higher than the original game's. */
    CHECK(!Load(tOne, "stash", nGame).bPages);
    CHECK(gnTallView == 0);
    Leave("Erina", nGame);

    /* The rule, by its name, as the host's channel sets it; the server hears it with a character. */
    CHECK(SetRule(LiveRules(), "tall-view", "1") && RulesText(LiveRules()).find("\ntall-view 1\n") != std::string::npos);
    CHECK(!SetRule(LiveRules(), "tall-view", "yes"));
    CHECK(SetRule(LiveRules(), "tall-view", "1"));
    Load(tOne, "stash", nGame);
    CHECK(gnTallView == 1);
    Leave("Erina", nGame);
    CHECK(SetRule(LiveRules(), "tall-view", "0") && !LiveRules().bTallView);

    LiveRules().bStashPages = true;
    Delivered t = Load(tOne, "stash", nGame);
    CHECK(t.bPages && t.bShared && t.aOwn.empty() && t.aShared.empty());
    CHECK(SharedStashHeld("Erin", 0) && !SharedStashHeld("erin", 1));
    /* The second character of the account: its own pages, the shared ones closed. */
    t = Load(tTwo, "stash", nGame);
    CHECK(t.bPages && !t.bShared && t.aShared.empty());
    const Bytes aMine = StashFile::Write(StashFile::SHARED, Book({1}, 11));
    const Bytes aTheirs = StashFile::Write(StashFile::SHARED, Book({1}, 22));
    CHECK(SavePages("erin", "Erina", nGame, 11, &aMine));
    CHECK(!SavePages("erin", "Erona", nGame, 22, &aTheirs)); /* never written by it */
    CHECK(Contents("chars/erin/softcore.sss") == aMine);
    CHECK(SavePages("erin", "Erona", nGame, 23, nullptr));
    /* Another kind has its own. A classic character has none. */
    t = Load(tHard, "hard", nHard);
    CHECK(t.bPages && t.bShared && t.aShared.empty());
    Leave("Hardy", nHard);
    CHECK(!Load(tClassic, "classic", nClassic).bPages);
    Leave("Classic", nClassic);

    /* The holder leaves after its last save: the next load has them. */
    CHECK(SavePages("erin", "Erina", nGame, 12, &aMine) && SharedStashHeld("erin", 0));
    Leave("Erina", nGame);
    CHECK(!SharedStashHeld("erin", 0));
    Leave("Erona", nGame);
    t = Load(tTwo, "stash", nGame);
    CHECK(t.bShared && t.aShared == aMine && !t.aOwn.empty());

    /* The same character again: the engine ends a ghost's seat before it admits the new join. */
    Leave("Erona", nGame);
    t = Load(tTwo, "stash", nGame);
    CHECK(t.bShared);
    /* A join that fails after the load, and a game that closes, free them too. */
    gtRealm.release_character(gtRealm.user, nGame, "Erona", "erin");
    CHECK(!SharedStashHeld("erin", 0));
    CHECK(Load(tOne, "stash", nGame).bShared);
    od2_game_closed tClosed;
    memset(&tClosed, 0, sizeof(tClosed));
    tClosed.game_id = nGame;
    gtRealm.on_game_close(gtRealm.user, &tClosed);
    CHECK(!SharedStashHeld("erin", 0) && !CharacterBusy("Erina"));

    /* Between seasons the ladder's shared pages are closed, and pages put aside are added when the
       others are next given out. */
    Put("chars/erin/ended-1-softcore.sss", aTheirs);
    tParams.sName = "after";
    CHECK(CreateGame(tOne, tParams, nGame) == 0);
    t = Load(tOne, "after", nGame);
    StashFile::Book tBoth;
    CHECK(t.bShared && Reads(StashFile::SHARED, t.aShared, tBoth) && tBoth.aPages.size() == 2 &&
        !Have("chars/erin/ended-1-softcore.sss"));
    Leave("Erina", nGame);

    /* Turned off again: the files stay. */
    LiveRules().bStashPages = false;
    CHECK(!Load(tOne, "after", nGame).bPages && Have("chars/erin/erina.d2x") && Have("chars/erin/softcore.sss"));
    Leave("Erina", nGame);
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
od2_result od2_character_deliver(od2_server*, od2_request_id, const uint8_t*, uint32_t) {
    gtDelivered = Delivered();
    return OD2_OK;
}
od2_result od2_character_deliver_with_pages(od2_server*, od2_request_id, const uint8_t*, uint32_t,
    const od2_character_pages* p) {
    gtDelivered.bPages = true;
    gtDelivered.bShared = p->shared_open != 0;
    gtDelivered.aOwn.assign(p->own, p->own + p->own_size);
    gtDelivered.aShared.assign(p->shared, p->shared + p->shared_size);
    return OD2_OK;
}
od2_result od2_server_set_stash_pages(od2_server*, uint32_t, uint32_t, uint32_t) { return OD2_OK; }
od2_result od2_server_set_auto_gold(od2_server*, uint32_t) { return OD2_OK; }
od2_result od2_server_set_ladder_items(od2_server*, uint32_t) { return OD2_OK; }
od2_result od2_server_set_pandemonium_event(od2_server*, uint32_t) { return OD2_OK; }
od2_result od2_server_set_immunity_charms(od2_server*, uint32_t) { return OD2_OK; }
od2_result od2_server_set_terror_zones(od2_server*, uint32_t) { return OD2_OK; }
od2_result od2_server_set_tall_view(od2_server*, uint32_t nOn) {
    gnTallView = nOn;
    return OD2_OK;
}
od2_result od2_character_refuse(od2_server*, od2_request_id) { return OD2_OK; }
const char* od2_result_string(od2_result) { return ""; }
}

int main(int argc, char** argv) {
    if (argc != 2 || !StoreOpen(argv[1])) {
        fprintf(stderr, "usage: d2realm_test <empty scratch folder>\n");
        return 2;
    }
    gsData = argv[1];
    Limits();
    Files();
    Atomic();
    Season();
    gnNow += 3600000;
    gpfnScript = [] {
        Seats();
        gnNow += 3600000;
        StashLocks();
    };
    Config tConfig;
    RunServer(tConfig);
    printf(gnFailed ? "%d checks failed\n" : "PASS\n", gnFailed);
    return gnFailed != 0;
}
