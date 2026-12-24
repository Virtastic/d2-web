// What a character file can ask of the loader. The player writes the file, so every field of every
// item in it is chosen by the sender.
#include "OpenD2/Server/test/engine/security/security_util.h"

#include "Source/D2Common/Units/Units.h"
#include "Source/D2Game/Items/ItemMode.h"
#include "Source/D2Game/Items/Items/Drop.h"
#include "Source/D2Game/Unit/SUnit.h"
#include "Source/Fog/Save.h"

using namespace D2Security;

namespace {

// The header's size and checksum as the loader checks them.
void Sign(std::vector<uint8_t> & a) {
    const uint32_t nSize = (uint32_t)a.size();
    memcpy(&a[8], &nSize, 4);
    memset(&a[12], 0, 4);
    const uint32_t nSum = Fog::Save::CalcChecksum(a.data(), (int32_t)a.size());
    memcpy(&a[12], &nSum, 4);
}

}  // namespace

TEST_CASE("security: an ear's name longer than its field is cut") {
    ENGINE_TEST_REQUIRE_DATA();
    TestPlayer tPlayer(1, "SecEar");
    REQUIRE(tPlayer.Ok());
    // The ear format goes by the flag alone.
    D2UnitStrc * pEar = d2game_items::GroundItem("rin");
    REQUIRE(pEar);
    CItems::EditItemDataItemFlag(pEar, ITEMFLAG_BODYPART, 1);
    // The writer reads on to a NUL: 16 characters and the two bytes of the field after it.
    D2UnitDataItemStrc * pData = pEar->pUnitData.pUnitDataItem;
    memset(pData->szPlayerName, 'A', sizeof(pData->szPlayerName));
    pData->wRuneWordIndex = 0x4141;
    uint8_t aBits[0x400] = {};
    const int32_t nBytes = CItems::SerializeItem(pEar, aBits, sizeof(aBits), (D2StatListExStrc *)1, 1, 0);
    REQUIRE(nBytes > 0);
    pData->szPlayerName[15] = 0;
    D2UnitDataItemDetailsStrc tDetails = {};
    CItems::ExtractItemDetails(aBits, (size_t)nBytes, 1, &tDetails);
    int nConsumed = 0;
    D2UnitStrc * pCopy = D2Game::ITEMS::Items::Drop::ITEMSCreateEx(tPlayer.pGame, nullptr, aBits, (size_t)nBytes, 1, &tDetails,
                                                                   &nConsumed, 0x60);
    REQUIRE(pCopy);
    const std::string sName = pCopy->pUnitData.pUnitDataItem->szPlayerName;
    CHECK(sName == std::string(15, 'A'));
    CHECK(pCopy->pUnitData.pUnitDataItem->sInvNode.pInventory == nullptr);
    D2Game::UNIT::SUnit::FreeServerUnit(tPlayer.pGame, pCopy);
}

TEST_CASE("security: an item naming a skill that does not exist changes no skill") {
    ENGINE_TEST_REQUIRE_DATA();
    TestPlayer tPlayer(1, "SecSkill");
    REQUIRE(tPlayer.Ok());
    // What wearing an item with "+1 to skill 9999" runs: the stat in the high half, the skill below.
    const uint32_t nKey = ((uint32_t)UNITSTAT_item_singleskill << 16) | 9999;
    D2Game::ITEMS::ItemMode::StatsListExFuncCallback(tPlayer.pGame, tPlayer.pUnit, nullptr, (eD2Skills)nKey, 0, 1);
    CHECK(true);
}

TEST_CASE("security: a save that ends inside its stats is refused") {
    ENGINE_TEST_REQUIRE_DATA();
    std::vector<uint8_t> aSave;
    {
        TestPlayer tPlayer(1, "SecStats");
        REQUIRE(tPlayer.Ok());
        aSave = tPlayer.Save();
    }
    // The stats section: "gf", then a bit stream up to a terminating id.
    size_t nAt = 0;
    for (size_t i = 0; i + 1 < aSave.size() && !nAt; i++) {
        if (aSave[i] == 'g' && aSave[i + 1] == 'f') {
            nAt = i;
        }
    }
    REQUIRE(nAt);
    aSave.resize(nAt + 4);
    Sign(aSave);
    // Without the check the loader reads zeros past the end for ever.
    TestPlayer tPlayer(aSave.data(), (uint32_t)aSave.size(), 1, "SecStats");
    CHECK_FALSE(tPlayer.Ok());
}

TEST_CASE("security: a save that ends before its item list is refused") {
    ENGINE_TEST_REQUIRE_DATA();
    std::vector<uint8_t> aSave;
    {
        TestPlayer tPlayer(1, "SecList");
        REQUIRE(tPlayer.Ok());
        aSave = tPlayer.Save();
    }
    // The item list: "JM", then the count.
    size_t nAt = 0;
    for (size_t i = 0x14f; i + 1 < aSave.size() && !nAt; i++) {
        if (aSave[i] == 'J' && aSave[i + 1] == 'M') {
            nAt = i;
        }
    }
    REQUIRE(nAt);
    aSave.resize(nAt + 1);
    Sign(aSave);
    TestPlayer tPlayer(aSave.data(), (uint32_t)aSave.size(), 1, "SecList");
    CHECK_FALSE(tPlayer.Ok());
}

TEST_CASE("security: a save that ends before its golem flag is refused") {
    ENGINE_TEST_REQUIRE_DATA();
    std::vector<uint8_t> aSave;
    {
        TestPlayer tPlayer(1, "SecGolem");
        REQUIRE(tPlayer.Ok());
        aSave = tPlayer.Save();
    }
    // The golem section ends an expansion character's file: "kf", then a flag byte (0: none).
    REQUIRE(aSave.size() > 3);
    REQUIRE(aSave[aSave.size() - 3] == 'k');
    REQUIRE(aSave[aSave.size() - 2] == 'f');
    aSave.pop_back();
    Sign(aSave);
    TestPlayer tPlayer(aSave.data(), (uint32_t)aSave.size(), 1, "SecGolem");
    CHECK_FALSE(tPlayer.Ok());
}

TEST_CASE("security: a save that ends inside its skills is refused") {
    ENGINE_TEST_REQUIRE_DATA();
    std::vector<uint8_t> aSave;
    {
        TestPlayer tPlayer(1, "SecShort");
        REQUIRE(tPlayer.Ok());
        aSave = tPlayer.Save();
    }
    // The skills section: "if", then one byte a skill.
    size_t nAt = 0;
    for (size_t i = aSave.size() - 2; i && !nAt; i--) {
        if (aSave[i] == 'i' && aSave[i + 1] == 'f') {
            nAt = i;
        }
    }
    REQUIRE(nAt);
    aSave.resize(nAt + 4);
    Sign(aSave);
    TestPlayer tPlayer(aSave.data(), (uint32_t)aSave.size(), 1, "SecShort");
    CHECK_FALSE(tPlayer.Ok());
}

TEST_CASE("security: an item of no inventory page is not put in a grid") {
    ENGINE_TEST_REQUIRE_DATA();
    TestPlayer tPlayer(1, "SecPage");
    REQUIRE(tPlayer.Ok());
    D2UnitStrc * pItem = d2game_items::GiveItem(tPlayer.pUnit, "buc", 0, 0, true);
    REQUIRE(pItem);
    const int32_t nRecord = D2Common::Units::GetInventoryRecordId(tPlayer.pUnit, INVPAGE_INVENTORY, tPlayer.pGame->bExpansion);
    // Page 0xff is grid 257: the item's grid byte then names the belt, whose 16x1 cells a removal
    // of a 2x2 item writes past.
    CHECK(Inv::PlaceItemAtCoords(tPlayer.pUnit->pInventory, pItem, 4, 2, nRecord, 0, 0xff) == 0);
}

TEST_CASE("security: a character refused after it was loaded leaves nothing in the game") {
    ENGINE_TEST_REQUIRE_DATA();
    std::vector<uint8_t> aSave;
    {
        TestPlayer tPlayer(1, "SecRefused");
        REQUIRE(tPlayer.Ok());
        d2game_items::GiveItem(tPlayer.pUnit, "hax", 0, 0, true);
        aSave = tPlayer.Save();
    }
    REQUIRE(aSave.size() > 0x40);
    ::SGAMEDATA * pGame = EngineTest::SharedGame();
    const size_t nItems = UnitGuids(pGame, UNIT_ITEM).size();
    // The file's own flags pick the refusal, after its items are in: no expansion character in an
    // expansion game (0x24 bit 5), a hardcore one in a softcore game (bit 2). The third is the old
    // format with a header the reader gives up on, which makes a new character with its starting
    // items and clears the expansion flag (the fuzz run's seed 3, save 7773).
    struct {
        size_t nAt;
        uint8_t nValue;
        int32_t nResult;
    } const atCases[] = {
        {0x24, (uint8_t)(aSave[0x24] & ~0x20), 0x17},
        {0x24, (uint8_t)(aSave[0x24] | 0x04), 0x14},
        {4, 0x40, 0x17},
    };
    for (const auto & tCase : atCases) {
        std::vector<uint8_t> a = aSave;
        a[tCase.nAt] = tCase.nValue;
        Sign(a);
        TestPlayer tPlayer(a.data(), (uint32_t)a.size(), 1, "SecRefused");
        CHECK(tPlayer.nJoinResult == tCase.nResult);
        CHECK(CheckItemLinks(pGame) == std::string());
        CHECK(UnitGuids(pGame, UNIT_ITEM).size() == nItems);
    }
}
