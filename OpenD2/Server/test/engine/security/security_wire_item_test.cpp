// A hostile game server against the client's item decoder. The bit stream of the item messages
// (0x9c, 0x9d) is read by D2Common, which this program links: real items are packed as the server
// packs them, altered, and read as the client reads them, each from a buffer of exactly its length.
// The client's handlers themselves are not linked here.
#include "OpenD2/Server/test/engine/security/security_util.h"
#include "OpenD2/Server/test/engine/engine_world.h"
#include "OpenD2/Server/test/engine/d2game_items/items_fixture.h"
#include "Source/D2Common/Items/Items.h"
#include "Source/D2Common/DataTbls/ItemTbls.h"
#include <memory>
#include <random>

using namespace D2Security;
namespace Items = D2Common::ITEMS::Items;

namespace {

// What the client does with an item message's bytes: the details, a unit of the class they name,
// then the whole read onto that unit. False where the client refuses the stream before a unit.
bool Decode(const uint8_t * pBytes, size_t nLength) {
    std::unique_ptr<uint8_t[]> pExact(new uint8_t[nLength ? nLength : 1]);
    memcpy(pExact.get(), pBytes, nLength);
    if (!Items::IsItemStreamSound(pExact.get(), nLength)) {
        return false;
    }
    D2UnitDataItemDetailsStrc tDetails = {};
    Items::ExtractItemDetails(pExact.get(), nLength, 0, &tDetails);
    D2UnitStrc * pUnit = d2game_items::NewItem("hax");
    REQUIRE(pUnit != nullptr);
    pUnit->nClassId = tDetails.classId;
    int bFailed = 0;
    Items::LoadFromSaveData(pUnit, pExact.get(), nLength, 0, nullptr, 0x60, &bFailed);
    d2game_items::FreeItem(pUnit);
    return true;
}

std::vector<std::vector<uint8_t>> Corpus(EngineTest::FrameScope & tFrames) {
    std::vector<std::vector<uint8_t>> aCorpus;
    for (int nClass = 0; D2Common::DATATBLS::ItemTbls::ItemsGetLine(nClass); nClass++) {
        const eD2ItemQuality eQuality = (eD2ItemQuality)(1 + nClass % 8);
        D2UnitStrc * pItem = d2game_items::Drop::CreateFromTemplate(nullptr, nClass, d2game_items::Town().pGame, 0, eQuality, FALSE, FALSE,
                                                                    60, 1, 0x1234 + nClass, 0x5678);
        if (!pItem) {
            continue;
        }
        uint8_t aStream[0xf4] = {};
        const int nLength = Items::SerializeItem(pItem, aStream, sizeof(aStream), nullptr, 0, nClass & 1);
        if (nLength > 0) {
            aCorpus.emplace_back(aStream, aStream + nLength);
        }
        d2game_items::FreeItem(pItem);
    }
    return aCorpus;
}

}

TEST_CASE("security: an item the server packs is read by the client's decoder") {
    ENGINE_TEST_REQUIRE_DATA();
    EngineTest::FrameScope tFrames(EngineTest::SharedGame());
    const std::vector<std::vector<uint8_t>> aCorpus = Corpus(tFrames);
    REQUIRE(aCorpus.size() > 500);
    uint32_t nRefused = 0;
    for (const std::vector<uint8_t> & a : aCorpus) {
        nRefused += !Decode(a.data(), a.size());
    }
    CHECK(nRefused == 0);
    MESSAGE("items packed ", aCorpus.size(), " refused ", nRefused);
}

TEST_CASE("security: altered item streams are read in bounds") {
    ENGINE_TEST_REQUIRE_DATA();
    EngineTest::FrameScope tFrames(EngineTest::SharedGame());
    const std::vector<std::vector<uint8_t>> aCorpus = Corpus(tFrames);
    REQUIRE(!aCorpus.empty());
    const char * szCount = getenv("D2_SEC_ITEMFUZZ");
    const char * szSeed = getenv("D2_SEC_SEED");
    const uint32_t nCount = szCount ? (uint32_t)strtoul(szCount, nullptr, 0) : 4000;
    std::mt19937 tRng(szSeed ? (uint32_t)strtoul(szSeed, nullptr, 0) : 1);
    uint32_t nRead = 0;
    for (uint32_t n = 0; n < nCount; n++) {
        std::vector<uint8_t> a = aCorpus[tRng() % aCorpus.size()];
        switch (tRng() % 4) {
            case 0:  // a few bits
                for (uint32_t i = 1 + tRng() % 6; i; i--) {
                    a[tRng() % a.size()] ^= (uint8_t)(1u << (tRng() % 8));
                }
                break;
            case 1:  // a run of bytes anew, behind the flags and often behind the item's code
                for (size_t i = a.size() > 12 && (tRng() & 1) ? 10 + tRng() % (a.size() - 10) : tRng() % a.size(); i < a.size(); i++) {
                    a[i] = (uint8_t)tRng();
                }
                break;
            case 2:  // cut, or grown
                a.resize(1 + tRng() % 0xef, (uint8_t)tRng());
                break;
            default:  // flags that say more than the item holds
                a[tRng() % (a.size() < 4 ? a.size() : 4)] = (uint8_t)tRng();
                break;
        }
        if (getenv("D2_SEC_TRACE")) {
            std::string s;
            char sz[4];
            for (uint8_t c : a) {
                snprintf(sz, sizeof(sz), "%02x", c);
                s += sz;
            }
            fprintf(stderr, "item %u %s\n", n, s.c_str());
        }
        nRead += Decode(a.data(), a.size());
    }
    MESSAGE("altered ", nCount, " read ", nRead, " refused ", nCount - nRead);
    CHECK(nRead > nCount / 4);
}
