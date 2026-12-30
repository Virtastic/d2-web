// The ladder's items (D2Game/Items/LadderItems.h): every unique item, cube recipe and runeword 1.14d's
// tables mark for the ladder is kept out of a realm's game outside it, as in the original, and is had in a
// ladder game and, with the setting on, in every game. Single player lacks the runewords only.
#include "OpenD2/Server/test/engine/d2game_items/items_fixture.h"

#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/Txt/Cube.h"
#include "Source/D2Game/Items/LadderItems.h"
#include "Source/D2Game/Player/PlayerTrade.h"

#include <string.h>

#include <algorithm>
#include <random>
#include <set>
#include <string>
#include <vector>

using namespace d2game_items;

namespace ladder_items {

namespace Ladder = D2Game::ITEMS::LadderItems;
namespace Trade = D2Game::PLAYER::PlayerTrade;

struct Kind {
    bool bSinglePlayer;
    bool bLadderGame;
    bool bEverywhere;
    bool HasWords() const { return bLadderGame || bEverywhere; }
    bool HasUniquesAndRecipes() const { return bSinglePlayer || bLadderGame || bEverywhere; }
};
constexpr Kind kKinds[] = {{false, false, false}, {false, true, false}, {false, false, true}, {false, true, true},
                           {true, false, false}, {true, false, true}};

// One kind of game, until the scope ends.
struct GameScope {
    ::SGAMEDATA * pGame = Town().pGame;
    const eD2GSGameType eType = pGame->eGameType;
    const decltype(pGame->nGameType) nHost = pGame->nGameType;
    uint32_t aUniques[128];
    explicit GameScope(const Kind & k) {
        memcpy(aUniques, pGame->fUniqueSpawn, sizeof(aUniques));
        pGame->eGameType = (eD2GSGameType)k.bLadderGame;
        pGame->nGameType = k.bSinglePlayer ? SGAMETYPE_SINGLEPLAYER : SGAMETYPE_BNET_HOST;
        Ladder::Configure(k.bEverywhere);
    }
    ~GameScope() {
        memcpy(pGame->fUniqueSpawn, aUniques, sizeof(aUniques));
        pGame->eGameType = eType;
        pGame->nGameType = nHost;
        Ladder::Configure(false);
    }
};

std::string CodeOf(int32_t nClassId) {
    const D2ItemsTxt * p = D2Common::DATATBLS::ItemTbls::ItemsGetLine(nClassId);
    if (!p) {
        return "";
    }
    char sz[5] = {};
    memcpy(sz, &p->dwCode, 4);
    std::string s(sz);
    s.erase(s.find_last_not_of(' ') + 1);
    return s;
}

// The rows a base takes when it is made unique many times over.
std::set<int> UniquesOf(const char * szCode) {
    std::set<int> tRows;
    std::mt19937 tSeeds(1234);
    for (int nTry = 0; nTry < 200; nTry++) {
        memset(Town().pGame->fUniqueSpawn, 0, sizeof(Town().pGame->fUniqueSpawn));
        const int32_t nSeed = (int32_t)(tSeeds() >> 1);
        D2UnitStrc * pItem = Drop::CreateFromTemplate(nullptr, ClassIdOf(szCode), Town().pGame, 0, QUALITY_UNIQUE, FALSE, FALSE, 99, 1,
                                                      nSeed, (int32_t)(tSeeds() >> 1));
        if (pItem && CItems::GetItemQuality(pItem) == QUALITY_UNIQUE) {
            tRows.insert((int)CItems::GetItemDataFileIndex(pItem));
        }
        FreeItem(pItem);
    }
    return tRows;
}

struct Cube {
    Hero tHero{0, "ladderCube"};
    D2UnitStrc * pCube = nullptr;
    Cube() { pCube = GiveItem(tHero.pPlayer, "box", 0, 0); }
    std::vector<D2UnitStrc *> Contents() {
        std::vector<D2UnitStrc *> a;
        for (D2UnitStrc * p = Inv::GetFirstItem(InvOf(tHero.pPlayer)); p; p = Inv::GetNextItem(p)) {
            if (CItems::GetContainingInventoryPage(p) == INVPAGE_CUBE) {
                a.push_back(p);
            }
        }
        return a;
    }
    void Transmute() {
        BOOL bResult = 0;
        IMode::SpecialItemsBonuses(Town().pGame, tHero.pPlayer, UnitGetId(pCube), GridX(tHero.pPlayer), GridY(tHero.pPlayer), &bResult);
        Trade::ClickButton(Town().pGame, tHero.pPlayer, 0x18, 0);
        Trade::ClickButton(Town().pGame, tHero.pPlayer, 0x17, 0);
    }
};

// A base the runeword goes into, with as many sockets as it has runes, in the player's pack.
D2UnitStrc * BaseFor(Hero & tHero, const D2RuneTableStrc & r, int nRunes) {
    for (int32_t nClassId = 0; nClassId < 508; nClassId++) {  // the weapons and the armor
        const std::string sCode = CodeOf(nClassId);
        D2UnitStrc * pItem = sCode.empty() ? nullptr : GroundItem(sCode.c_str(), QUALITY_NORMAL, 99);
        if (!pItem) {
            continue;
        }
        const auto IsA = [pItem](const short * pTypes, int n) {
            return std::any_of(pTypes, pTypes + n, [pItem](short nType) { return nType && CItems::ITEMSIsA(pItem, (eD2ItemTypes)nType); });
        };
        const short aIn[] = {r.itype1, r.itype2, r.itype3, r.itype4, r.itype5, r.itype6};
        const short aOut[] = {r.etype1, r.etype2, r.etype3};
        CItems::SetSocketCount(pItem, nRunes);
        if (IsA(aIn, 6) && !IsA(aOut, 3) && CItems::GetSocketsCount(pItem) == nRunes && PickUp(tHero.pPlayer, pItem)) {
            return ToGrid(tHero.pPlayer, pItem, 0, 0, true) ? pItem : nullptr;
        }
        FreeGround(pItem);
    }
    return nullptr;
}

}  // namespace ladder_items

using namespace ladder_items;

TEST_CASE("ladder items: the ladder's unique items drop in a ladder game, and in every game with the setting") {
    ITEMS_TEST_REQUIRE_TOWN();
    const D2DataTableTxtStrc * pTables = CItems::sgptDataTable;
    std::set<std::string> tCodes;
    int nLadder = 0;
    for (int i = 0; i < pTables->nTxtUniqueItemsSize; i++) {
        if (pTables->pTxtUniqueItems[i].ladder) {
            tCodes.insert(CodeOf(ClassIdOf(std::string((const char *)&pTables->pTxtUniqueItems[i].dwItemCode, 4).c_str())));
            nLadder++;
        }
    }
    CHECK(nLadder == 29);
    for (const Kind & k : kKinds) {
        CAPTURE(k.bSinglePlayer);
        CAPTURE(k.bLadderGame);
        CAPTURE(k.bEverywhere);
        GameScope tScope(k);
        std::set<int> tRows;
        for (const std::string & sCode : tCodes) {
            tRows.merge(UniquesOf(sCode.c_str()));
        }
        CHECK(std::count_if(tRows.begin(), tRows.end(), [&](int n) { return pTables->pTxtUniqueItems[n].ladder; }) == (k.HasUniquesAndRecipes() ? nLadder : 0));
        // The rings and amulets of every game are among them either way.
        CHECK(std::any_of(tRows.begin(), tRows.end(), [&](int n) { return !pTables->pTxtUniqueItems[n].ladder; }));
    }
}

TEST_CASE("ladder items: the ladder's cube recipes work in a ladder game, and in every game with the setting") {
    ITEMS_TEST_REQUIRE_TOWN();
    for (const Kind & k : kKinds) {
        CAPTURE(k.bSinglePlayer);
        CAPTURE(k.bLadderGame);
        CAPTURE(k.bEverywhere);
        GameScope tScope(k);
        int nLadder = 0;
        for (int i = 0; i < D2Common::Txt::Cube::GetRecipeCount(); i++) {
            const D2CubeMainTxt * pRow = D2Common::Txt::Cube::GetRecipeByIndex(i);
            if (!pRow->nLadder) {
                continue;
            }
            nLadder++;
            CAPTURE(i);
            Cube c;
            REQUIRE(c.pCube != nullptr);
            size_t nPut = 0;
            int32_t nBase = -1;
            for (const D2CubeInputStrc & tInput : pRow->pInputItem) {
                for (int n = 0; tInput.wFlagsAndUpgrade && n < std::max<int>(tInput.nQuantity, 1); n++) {
                    // By class, or an exceptional unique weapon or armor (the types 45 and 50).
                    std::string sCode = CodeOf(tInput.nItemClassId);
                    eD2ItemQuality eQuality = QUALITY_NORMAL;
                    if (tInput.wFlagsAndUpgrade & 2) {
                        sCode = tInput.nItemClassId == 45 ? "9ha" : "xea";
                        eQuality = QUALITY_UNIQUE;
                        nBase = ClassIdOf(sCode.c_str());
                        memset(Town().pGame->fUniqueSpawn, 0, sizeof(Town().pGame->fUniqueSpawn));
                    }
                    CAPTURE(sCode);
                    D2UnitStrc * pItem = GroundItem(sCode.c_str(), eQuality, 99);
                    REQUIRE(pItem != nullptr);
                    REQUIRE(PickUp(c.tHero.pPlayer, pItem));
                    REQUIRE(ToGrid(c.tHero.pPlayer, pItem, 0, 0, true, INVPAGE_CUBE));
                    nPut++;
                }
            }
            CHECK(nPut == pRow->nNumInputs);
            c.Transmute();
            const std::vector<D2UnitStrc *> a = c.Contents();
            REQUIRE(a.size() == (k.HasUniquesAndRecipes() ? 1 : nPut));
            if (k.HasUniquesAndRecipes() && nBase < 0) {
                CHECK(a[0]->nClassId == pRow->pOutputItem[0].nItemClassId);  // the next rune
            } else if (k.HasUniquesAndRecipes()) {
                // The same unique on the elite base.
                const D2ItemsTxt * pTxt = D2Common::DATATBLS::ItemTbls::ItemsGetLine(nBase);
                CHECK(D2Common::DATATBLS::ItemTbls::ItemsGetLine(a[0]->nClassId)->dwCode == pTxt->dwUltraCode);
                CHECK(CItems::GetItemQuality(a[0]) == QUALITY_UNIQUE);
            }
        }
        CHECK(nLadder == 21);
    }
}

TEST_CASE("ladder items: the ladder's runewords are made in a ladder game, and in every game with the setting") {
    ITEMS_TEST_REQUIRE_TOWN();
    D2RunesTxtTableStrc * pRunes = D2Common::DATATBLS::ItemTbls::GetRuneTableSize();
    for (const Kind & k : kKinds) {
        CAPTURE(k.bSinglePlayer);
        CAPTURE(k.bLadderGame);
        CAPTURE(k.bEverywhere);
        GameScope tScope(k);
        int nLadder = 0;
        for (int i = 0; i < pRunes->nSize; i++) {
            const D2RuneTableStrc & r = *(const D2RuneTableStrc *)&pRunes->pTable[i];
            if (!r.completed || !r.server) {
                continue;
            }
            nLadder++;
            CAPTURE(i);
            const int aSlots[] = {r.rune1, r.rune2, r.rune3, r.rune4, r.rune5, r.rune6};
            const int nRunes = (int)(std::find_if(aSlots, aSlots + 6, [](int n) { return n <= 0; }) - aSlots);
            Hero tHero(0, "ladderWord");
            D2UnitStrc * pBase = BaseFor(tHero, r, nRunes);
            REQUIRE(pBase != nullptr);
            for (int n = 0; n < nRunes; n++) {
                CHECK_FALSE(CItems::CheckItemFlag(pBase, ITEMFLAG_RUNEWORD, __LINE__, (char *)__FILE__));
                D2UnitStrc * pRune = GroundItem(CodeOf(aSlots[n]).c_str());
                REQUIRE(pRune != nullptr);
                REQUIRE(PickUp(tHero.pPlayer, pRune));
                int32_t nResult = 0;
                REQUIRE(IMode::PutItemInItem(Town().pGame, tHero.pPlayer, UnitGetId(pRune), UnitGetId(pBase), &nResult, 0, 1, 1, 1) != 0);
            }
            CHECK((CItems::CheckItemFlag(pBase, ITEMFLAG_RUNEWORD, __LINE__, (char *)__FILE__) != 0) == k.HasWords());
        }
        CHECK(nLadder == 23);
    }
}
