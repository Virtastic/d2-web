// The stash's pages (D2Game/Player/StashPages.cpp): no item is lost, doubled or changed by turning
// pages, by carrying items between them, or by a save and a load, whatever kind of item it is.
#include "OpenD2/Server/test/engine/security/security_util.h"
#include "OpenD2/Server/test/engine/engine_world.h"

#include "Source/D2Game/Player/StashFile.h"
#include "Source/D2Game/Player/StashPages.h"

#include <algorithm>
#include <random>

using namespace D2Security;

namespace {

namespace Pages = D2Game::PLAYER::StashPages;
namespace StashFile = D2Game::PLAYER::StashFile;
namespace IMode = D2Game::ITEMS::ItemMode;
using D2GamePlayersTest::TestPlayer;

// Pages on for the case; the program's other cases run as the original game.
struct PagesOn {
    explicit PagesOn(int nMax = 100) { Pages::Configure(true, nMax, nMax); }
    ~PagesOn() { Pages::Configure(false, 1, 1); }
};

void DeliverFiles(const char * szName, const Pages::Files & files, bool bShared = true) {
    Pages::Deliver(szName, files.aOwn.data(), files.aOwn.size(), files.aShared.data(), files.aShared.size(), bShared);
}

// The player at an open stash. Without it only the inventory's items can be taken up; with it none from
// the ground, which is how the cases make theirs.
struct Open {
    TestPlayer & t;
    explicit Open(TestPlayer & tPlayer) : t(tPlayer) { D2Game::UNIT::SUnit::SetInteractInfo(t.pUnit, UNIT_OBJECT, 1); }
    ~Open() { D2Game::UNIT::SUnit::ClearInteractInfo(t.pUnit); }
};

// A press of a button, with the frames a player's click is apart from the next.
void Press(EngineTest::FrameScope & frames, TestPlayer & t, uint16_t nButton, uint32_t nValue = 0) {
    frames.Run(4);
    t.Drain();
    Open open(t);
    CHECK(Pages::OnButton(t.pGame, t.pUnit, nButton, nValue));
    frames.Run(4);
}

bool Socket(TestPlayer & t, const char * szCode, D2UnitStrc * pInto) {
    D2UnitStrc * pFilling = d2game_items::GroundItem(szCode);
    int32_t nOut = 0;
    return pFilling && d2game_items::PickUp(t.pUnit, pFilling) &&
           IMode::PutItemInItem(t.pGame, t.pUnit, UnitGetId(pFilling), UnitGetId(pInto), &nOut, 0, 1, 1, 1) != 0;
}

D2UnitStrc * Give(TestPlayer & t, const char * szCode, eD2ItemQuality eQuality = QUALITY_NORMAL,
                  eInventoryPage ePage = INVPAGE_STASH) {
    D2UnitStrc * p = d2game_items::GiveItem(t.pUnit, szCode, 0, 0, true, eQuality, ePage);
    CHECK_MESSAGE(p != nullptr, szCode);
    return p;
}

// Every kind of item a save writes differently, as far as they fit one page.
void FillPage(TestPlayer & t) {
    D2UnitStrc * pArmor = Give(t, "qui");  // the runeword Stealth: Tal and Eth
    if (pArmor) {
        CItems::SetSocketCount(pArmor, 2);
        CHECK(Socket(t, "r07", pArmor));
        CHECK(Socket(t, "r05", pArmor));
        CHECK(CItems::CheckItemFlag(pArmor, ITEMFLAG_RUNEWORD, __LINE__, (char *)__FILE__));
    }
    D2UnitStrc * pShield = Give(t, "buc");  // one gem of two sockets
    if (pShield) {
        CItems::SetSocketCount(pShield, 2);
        CHECK(Socket(t, "gcv", pShield));
    }
    Give(t, "rin", QUALITY_UNIQUE);
    Give(t, "amu", QUALITY_RARE);
    Give(t, "jew", QUALITY_MAGIC);
    Give(t, "cm1", QUALITY_MAGIC);
    Give(t, "cm3", QUALITY_MAGIC);
    Give(t, "lbt", QUALITY_SET);
    if (D2UnitStrc * p = Give(t, "lgl", QUALITY_CRAFTED)) {
        CItems::EditItemDataItemFlag(p, ITEMFLAG_IDENTIFIED, 0);
    }
    if (D2UnitStrc * p = Give(t, "cap", QUALITY_SUPERIOR)) {
        CItems::SetPlayerName(p, (char *)"Somebody");
        CItems::EditItemDataItemFlag(p, ITEMFLAG_PLAYERNAME, 1);
        CItems::EditItemDataItemFlag(p, ITEMFLAG_ETHEREAL, 1);
    }
    if (D2UnitStrc * p = Give(t, "tbk")) {
        D2Common::Stats::StatsEx::SetUnitStat(p, UNITSTAT_quantity, 17, 0);
    }
    if (D2UnitStrc * p = Give(t, "key")) {
        D2Common::Stats::StatsEx::SetUnitStat(p, UNITSTAT_quantity, 7, 0);
    }
    Give(t, "r33");
    Give(t, "gpw");
    Give(t, "hp5");
    Give(t, "isc");
}

// What tells one item from another and shows a changed one: its bytes in a save but for where it
// lies, with its fillings.
std::string Print(D2UnitStrc * pItem) {
    uint8_t a[4096] = {};
    const int32_t n = CItems::SerializeItem(pItem, a, sizeof(a), (D2StatListExStrc *)1, 1, 0);
    CHECK(n > 0);
    const auto * pData = pItem->pUnitData.pUnitDataItem;
    std::string s = std::to_string(ItemCode(pItem)) + " q" + std::to_string((int)pData->eQuality) + " " + std::to_string(n) + " bytes";
    // Bits 58 to 75 are mode, body place, cell and page; the rest is the item.
    for (int i = 0; i < n; i++) {
        uint8_t b = a[i];
        if (i == 7) b &= 0x03;
        if (i == 8) b = 0;
        if (i == 9) b &= 0xf0;
        // ITEMFLAG_NEW, of the item and its fillings: the game's loader sets it on all it loads.
        if (i >= 3 && a[i - 3] == 'J' && a[i - 2] == 'M' && !(a[i - 1] & ~ITEMFLAG_IDENTIFIED)) b &= 0xdf;
        s += " " + std::to_string(b);
    }
    return s;
}

std::vector<std::string> PrintPage(TestPlayer & t, eInventoryPage ePage) {
    std::vector<std::string> a;
    for (D2UnitStrc * p = Inv::GetFirstItem(t.pUnit->pInventory); p; p = Inv::GetNextItem(p)) {
        if (d2game_items::ModeOf(p) == eD2ItemAnimMode_ns::Container && CItems::GetContainingInventoryPage(p) == ePage) {
            a.push_back(Print(p));
        }
    }
    return a;
}

// Every item of the character on every page, sorted.
std::vector<std::string> Census(EngineTest::FrameScope & frames, TestPlayer & t) {
    std::vector<std::string> a = PrintPage(t, INVPAGE_INVENTORY);
    if (D2UnitStrc * pHeld = HandItem(t.pUnit)) {
        a.push_back(Print(pHeld));
    }
    for (int nBook = 0; nBook < 2; nBook++) {
        Press(frames, t, Pages::BUTTON_FIRST);
        std::vector<std::string> aLast{"none"};
        for (int nPage = 0; nPage < 6; nPage++) {
            const auto aPage = PrintPage(t, INVPAGE_STASH);
            a.insert(a.end(), aPage.begin(), aPage.end());
            if (nPage < 5) {
                Press(frames, t, Pages::BUTTON_NEXT);
            }
        }
        Press(frames, t, Pages::BUTTON_OTHER);
    }
    Press(frames, t, Pages::BUTTON_FIRST);
    std::sort(a.begin(), a.end());
    return a;
}

}  // namespace

TEST_CASE("stash pages: every kind of item comes back from its page as it was, over a save too") {
    ENGINE_TEST_REQUIRE_DATA();
    PagesOn on(6);
    std::vector<uint8_t> aSave;
    Pages::Files files;
    std::vector<std::string> aOwn, aShared;
    {
        DeliverFiles("StashKinds", Pages::Files());
        TestPlayer t(1, "StashKinds");
        REQUIRE(t.Ok());
        REQUIRE(Pages::HasPages(t.pUnit));
        EngineTest::FrameScope frames(t.pGame);
        Give(t, "tsc");  // on the first page
        Press(frames, t, Pages::BUTTON_NEXT);
        CHECK(PrintPage(t, INVPAGE_STASH).empty());
        FillPage(t);
        frames.Run(2);
        aOwn = PrintPage(t, INVPAGE_STASH);
        CHECK(aOwn.size() >= 14);
        for (int i = 0; i < 3; i++) {
            Press(frames, t, Pages::BUTTON_PREVIOUS);
            CHECK(PrintPage(t, INVPAGE_STASH).size() == 1);
            Press(frames, t, Pages::BUTTON_NEXT);
            CHECK(PrintPage(t, INVPAGE_STASH) == aOwn);
            CHECK(CheckItemLinks(t.pGame) == "");
        }
        Press(frames, t, Pages::BUTTON_OTHER);
        CHECK(PrintPage(t, INVPAGE_STASH).empty());
        FillPage(t);
        frames.Run(2);
        aShared = PrintPage(t, INVPAGE_STASH);
        // Saved with a shared page on show: the .d2s has the first page all the same.
        REQUIRE(Pages::FilesForSave(t.pGame, t.pUnit, files));
        CHECK(files.bOwn);
        CHECK(files.bShared);
        aSave = t.Save();
        REQUIRE(aSave.size() > 0);
    }
    DeliverFiles("StashKinds", files);
    TestPlayer t(aSave.data(), (uint32_t)aSave.size(), 1, "StashKinds");
    REQUIRE(t.Ok());
    EngineTest::FrameScope frames(t.pGame);
    CHECK(PrintPage(t, INVPAGE_STASH).size() == 1);
    Press(frames, t, Pages::BUTTON_NEXT);
    CHECK(PrintPage(t, INVPAGE_STASH) == aOwn);
    Press(frames, t, Pages::BUTTON_OTHER);
    CHECK(PrintPage(t, INVPAGE_STASH) == aShared);
    CHECK(CheckItemLinks(t.pGame) == "");
    // Kept once more, nothing is new: the next save finds the same bytes.
    Pages::Files again;
    REQUIRE(Pages::FilesForSave(t.pGame, t.pUnit, again));
    CHECK(again.aOwn.size() == files.aOwn.size());
    CHECK(again.aShared.size() == files.aShared.size());
    Pages::Kept(t.pUnit, again);
    frames.Run(4);
    REQUIRE(Pages::FilesForSave(t.pGame, t.pUnit, files));
    CHECK_FALSE(Pages::Changed(t.pUnit, files));
}

TEST_CASE("stash pages: a worn item that came from the stash is no part of its page") {
    ENGINE_TEST_REQUIRE_DATA();
    PagesOn on;
    DeliverFiles("StashWorn", Pages::Files());
    TestPlayer t(1, "StashWorn");
    REQUIRE(t.Ok());
    EngineTest::FrameScope frames(t.pGame);
    D2UnitStrc * pCap = Give(t, "cap");
    REQUIRE(pCap);
    uint32_t nResult = 0;
    Open open(t);
    REQUIRE(IMode::TakeItemToCursor(t.pGame, t.pUnit, UnitGetId(pCap), &nResult, 1, 0, nullptr, 0));
    BOOL bBad = 0;
    REQUIRE(IMode::EquipItemToBodyLoc(t.pGame, t.pUnit, UnitGetId(pCap), BODYLOC_HEAD, 1, &bBad));
    CItems::SetItemDataPage(pCap, INVPAGE_STASH);  // the worst case: the page it came from still set
    CHECK_FALSE(Pages::InStash(pCap));
    const uint32_t nId = UnitGetId(pCap);
    Press(frames, t, Pages::BUTTON_NEXT);
    Press(frames, t, Pages::BUTTON_PREVIOUS);
    CHECK(D2Game::UNIT::SUnit::FindUnitFromTable(t.pGame, UNIT_ITEM, nId) == pCap);
    CHECK(d2game_items::ModeOf(pCap) == eD2ItemAnimMode_ns::Equipment);
    CHECK(PrintPage(t, INVPAGE_STASH).empty());
}

TEST_CASE("stash pages: Ctrl+click moves only the player's own items, and puts one back that has no room") {
    ENGINE_TEST_REQUIRE_DATA();
    PagesOn on;
    DeliverFiles("StashMove", Pages::Files());
    DeliverFiles("StashOther", Pages::Files());
    TestPlayer t(1, "StashMove");
    TestPlayer other(2, "StashOther", t);
    REQUIRE(t.Ok());
    REQUIRE(other.Ok());
    EngineTest::FrameScope frames(t.pGame);
    D2UnitStrc * pRing = Give(t, "rin", QUALITY_MAGIC, INVPAGE_INVENTORY);
    D2UnitStrc * pTheirs = Give(other, "amu", QUALITY_MAGIC, INVPAGE_INVENTORY);
    REQUIRE(pRing);
    REQUIRE(pTheirs);
    Press(frames, t, Pages::BUTTON_MOVE, UnitGetId(pRing));
    CHECK(Pages::InStash(pRing));
    Press(frames, t, Pages::BUTTON_MOVE, UnitGetId(pRing));
    CHECK(CItems::GetContainingInventoryPage(pRing) == INVPAGE_INVENTORY);
    CHECK(HandItem(t.pUnit) == nullptr);

    // Another player's, a player's, one that is not there.
    const auto aTheirs = PrintPage(other, INVPAGE_INVENTORY);
    for (uint32_t nId : {(uint32_t)UnitGetId(pTheirs), (uint32_t)UnitGetId(t.pUnit), 0u, 0x7fffffffu, 0xffffffffu}) {
        Press(frames, t, Pages::BUTTON_MOVE, nId);
    }
    CHECK(PrintPage(other, INVPAGE_INVENTORY) == aTheirs);
    CHECK(PrintPage(t, INVPAGE_STASH).empty());

    // A full stash: 48 cells of scrolls.
    for (int i = 0; i < 48; i++) {
        Give(t, "isc");
    }
    frames.Run(4);
    const auto aFull = PrintPage(t, INVPAGE_STASH);
    CHECK(aFull.size() == 48);
    const int nX = d2game_items::GridX(pRing), nY = d2game_items::GridY(pRing);
    Press(frames, t, Pages::BUTTON_MOVE, UnitGetId(pRing));
    CHECK(CItems::GetContainingInventoryPage(pRing) == INVPAGE_INVENTORY);
    CHECK(d2game_items::GridX(pRing) == nX);
    CHECK(d2game_items::GridY(pRing) == nY);
    CHECK(HandItem(t.pUnit) == nullptr);
    CHECK(PrintPage(t, INVPAGE_STASH) == aFull);
    CHECK(CheckItemLinks(t.pGame) == "");
}

TEST_CASE("stash pages: any order of turning, moving and holding keeps every item once") {
    ENGINE_TEST_REQUIRE_DATA();
    PagesOn on(6);
    DeliverFiles("StashAny", Pages::Files());
    TestPlayer t(1, "StashAny");
    REQUIRE(t.Ok());
    EngineTest::FrameScope frames(t.pGame);
    FillPage(t);
    Press(frames, t, Pages::BUTTON_OTHER);
    FillPage(t);
    Press(frames, t, Pages::BUTTON_NEXT);
    FillPage(t);
    const auto aBefore = Census(frames, t);
    CHECK(aBefore.size() >= 42);

    std::mt19937 roll(20261228);
    uint32_t nMessages = 0;
    int nMoved = 0, nHeld = 0, nTurned = 0;
    for (int nRound = 0; nRound < 10; nRound++) {
        for (int i = 0; i < 100; i++) {
            const uint32_t n = roll();
            // Now and then without the frames between, as a client that does not wait sends them.
            const int nFrames = n % 5 ? 2 : 0;
            std::vector<D2UnitStrc *> aItems;
            for (D2UnitStrc * p = Inv::GetFirstItem(t.pUnit->pInventory); p; p = Inv::GetNextItem(p)) {
                if (d2game_items::ModeOf(p) == eD2ItemAnimMode_ns::Container) {
                    aItems.push_back(p);
                }
            }
            D2UnitStrc * pItem = aItems.empty() ? nullptr : aItems[(n >> 8) % aItems.size()];
            Open open(t);
            if (n % 16 < 7) {
                Pages::OnButton(t.pGame, t.pUnit, (uint16_t)(Pages::BUTTON_PREVIOUS + (n >> 4) % 5), 0);
                nTurned++;
            } else if (n % 16 < 12) {
                if (pItem) {
                    Pages::OnButton(t.pGame, t.pUnit, Pages::BUTTON_MOVE, UnitGetId(pItem));
                    nMoved++;
                }
            } else if (D2UnitStrc * pHand = HandItem(t.pUnit)) {
                const eInventoryPage eWas = CItems::GetContainingInventoryPage(pHand);
                if (!d2game_items::ToGrid(t.pUnit, pHand, 0, 0, true, n & 0x1000 ? INVPAGE_STASH : INVPAGE_INVENTORY)) {
                    CItems::SetItemDataPage(pHand, eWas);
                }
            } else if (pItem) {
                uint32_t nResult = 0;
                IMode::TakeItemToCursor(t.pGame, t.pUnit, UnitGetId(pItem), &nResult, 1, 0, nullptr, 0);
                nHeld++;
            }
            frames.Run(nFrames);
            const std::string sRefused = RefusedByClient(t.Drain(), &nMessages);
            REQUIRE(sRefused == "");
        }
        const std::string sLinks = CheckItemLinks(t.pGame);
        REQUIRE(sLinks == "");
        const auto aNow = Census(frames, t);
        REQUIRE(aNow.size() == aBefore.size());
        REQUIRE(aNow == aBefore);
    }
    MESSAGE("turned ", nTurned, ", moved ", nMoved, ", held ", nHeld, ", messages ", nMessages);
}

TEST_CASE("stash pages: a trade, given up or made, begun with another page on show") {
    ENGINE_TEST_REQUIRE_DATA();
    PagesOn on(6);
    DeliverFiles("StashTradeA", Pages::Files());
    DeliverFiles("StashTradeB", Pages::Files());
    TestPlayer a(1, "StashTradeA");
    REQUIRE(a.Ok());
    TestPlayer b(4, "StashTradeB", a);
    REQUIRE(b.Ok());
    EngineTest::FrameScope frames(a.pGame);
    Give(a, "tsc");
    Give(a, "rin", QUALITY_MAGIC, INVPAGE_INVENTORY);
    Press(frames, a, Pages::BUTTON_NEXT);
    FillPage(a);
    Press(frames, b, Pages::BUTTON_OTHER);
    FillPage(b);
    const auto aA = Census(frames, a), aB = Census(frames, b);

    for (int nRound = 0; nRound < 2; nRound++) {
        const bool bMade = nRound == 1;
        Press(frames, a, Pages::BUTTON_NEXT);
        Press(frames, b, Pages::BUTTON_OTHER);
        CHECK(PrintPage(a, INVPAGE_STASH).size() >= 14);
        frames.Run(4);
        // The five seconds between two trades are the clock's.
        for (TestPlayer * p : {&a, &b}) {
            D2Common::Units::GetPlayerData(p->pUnit)->nAcceptTradeTick = 0;
        }
        CHECK(Send(a, Pkt(0x13).U32(UNIT_PLAYER).U32(UnitGetId(b.pUnit))) == 0);
        CHECK(D2Common::Units::GetPlayerData(a.pUnit)->dwTradeState == 1);
        frames.Run(4);
        CHECK(Send(b, Pkt(0x4f).U16(3).U32(0)) == 0);
        REQUIRE(D2Common::Units::GetPlayerData(a.pUnit)->dwTradeState == 3);
        // Both are back on their first pages, and no button turns them now.
        CHECK(PrintPage(a, INVPAGE_STASH).size() == 1);
        CHECK(PrintPage(b, INVPAGE_STASH).empty());
        for (uint16_t n = Pages::BUTTON_PREVIOUS; n <= Pages::BUTTON_MOVE; n++) {
            CHECK_FALSE(Pages::OnButton(a.pGame, a.pUnit, n, 0));
            Send(a, Pkt(0x4f).U16(n).U32(0));
        }
        CHECK(PrintPage(a, INVPAGE_STASH).size() == 1);
        frames.Run(4);
        if (bMade) {
            Send(a, Pkt(0x4f).U16(4).U32(0));
            Send(b, Pkt(0x4f).U16(4).U32(0));
        } else {
            Send(a, Pkt(0x4f).U16(2).U32(0));
        }
        frames.Run(400);
        CHECK(D2Common::Units::GetPlayerData(a.pUnit)->dwTradeState == 0);
        CHECK(CheckItemLinks(a.pGame) == "");
        CHECK(Census(frames, a) == aA);
        CHECK(Census(frames, b) == aB);
    }
}

TEST_CASE("stash pages: a file that is not whole is not shown and never written over") {
    ENGINE_TEST_REQUIRE_DATA();
    PagesOn on;
    Pages::Files bad;
    bad.aOwn = {'C', 'S', 'T', 'M', '0', '1', 0, 0, 0, 0, 1, 0, 0, 0, 'S', 'T'};
    bad.aShared = bad.aOwn;
    DeliverFiles("StashBad", bad);
    TestPlayer t(1, "StashBad");
    REQUIRE(t.Ok());
    EngineTest::FrameScope frames(t.pGame);
    Give(t, "isc");
    Press(frames, t, Pages::BUTTON_NEXT);
    CHECK(PrintPage(t, INVPAGE_STASH).size() == 1);
    Press(frames, t, Pages::BUTTON_OTHER);
    CHECK(PrintPage(t, INVPAGE_STASH).size() == 1);
    Pages::Files files;
    REQUIRE(Pages::FilesForSave(t.pGame, t.pUnit, files));
    CHECK_FALSE(files.bOwn);
    CHECK_FALSE(files.bShared);
}

TEST_CASE("stash pages: the shared pages stay closed for a second character of the account") {
    ENGINE_TEST_REQUIRE_DATA();
    PagesOn on;
    DeliverFiles("StashSecond", Pages::Files(), false);
    TestPlayer t(1, "StashSecond");
    REQUIRE(t.Ok());
    EngineTest::FrameScope frames(t.pGame);
    Give(t, "isc");
    Press(frames, t, Pages::BUTTON_OTHER);
    CHECK(PrintPage(t, INVPAGE_STASH).size() == 1);
    Press(frames, t, Pages::BUTTON_NEXT);
    CHECK(PrintPage(t, INVPAGE_STASH).empty());
    Pages::Files files;
    REQUIRE(Pages::FilesForSave(t.pGame, t.pUnit, files));
    CHECK(files.bOwn);
    CHECK_FALSE(files.bShared);
}

TEST_CASE("stash pages: switched off by the host, a character in a game keeps them until it leaves") {
    ENGINE_TEST_REQUIRE_DATA();
    PagesOn on;
    DeliverFiles("StashKeeps", Pages::Files());
    TestPlayer t(1, "StashKeeps");
    REQUIRE(t.Ok());
    EngineTest::FrameScope frames(t.pGame);
    Give(t, "isc");
    const auto aFirst = PrintPage(t, INVPAGE_STASH);
    Press(frames, t, Pages::BUTTON_NEXT);
    Give(t, "tsc");
    const auto aNext = PrintPage(t, INVPAGE_STASH);
    Pages::Configure(false, 1, 1);
    CHECK(Pages::HasPages(t.pUnit));
    Pages::Files files;
    REQUIRE(Pages::FilesForSave(t.pGame, t.pUnit, files));
    CHECK(files.bOwn);
    REQUIRE(Pages::FirstPageForSave(t.pUnit) != nullptr);
    Press(frames, t, Pages::BUTTON_FIRST);
    CHECK(PrintPage(t, INVPAGE_STASH) == aFirst);
    Press(frames, t, Pages::BUTTON_NEXT);
    CHECK(PrintPage(t, INVPAGE_STASH) == aNext);
}

TEST_CASE("stash pages: without them the buttons do nothing") {
    ENGINE_TEST_REQUIRE_DATA();
    TestPlayer t(1, "StashOff");
    REQUIRE(t.Ok());
    CHECK_FALSE(Pages::HasPages(t.pUnit));
    D2UnitStrc * pItem = Give(t, "isc");
    CHECK_FALSE(Pages::OnButton(t.pGame, t.pUnit, Pages::BUTTON_NEXT, 0));
    CHECK_FALSE(Pages::OnButton(t.pGame, t.pUnit, Pages::BUTTON_MOVE, UnitGetId(pItem)));
    CHECK(Pages::InStash(pItem));
}
