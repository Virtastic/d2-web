// Fuzz runs over what a stranger sends: every in-game client packet, and the character file. Off
// unless asked for, since they are long:
//   D2_SEC_FUZZ=<packets>        in-game packets (0x01..0x66) from a joined player
//   D2_SEC_SAVEFUZZ=<saves>      mutated .d2s images through the loader
//   D2_SEC_SEED=<n>              the generator's seed (1)
//   D2_SEC_FIRST=<n>             skip the first n inputs, to reproduce one
//   D2_SEC_TRACE=1               print each input before it runs
// A fault shows as the sanitizer's report or the process ending; run a checked build.
#include "OpenD2/Server/test/engine/security/security_util.h"

#include "Source/D2Game/Player/PlayerSave.h"
#include "Source/D2Net/Src/Server.h"
#include "Source/Fog/Save.h"

#include <stdio.h>

#include <random>

using namespace D2Security;

namespace {

uint32_t EnvNumber(const char * szName, uint32_t nDefault) {
    const char * sz = getenv(szName);
    return sz ? (uint32_t)strtoul(sz, nullptr, 0) : nDefault;
}

void Print(const char * szWhat, uint32_t nAt, const uint8_t * p, size_t n) {
    fprintf(stderr, "%s %u:", szWhat, nAt);
    for (size_t i = 0; i < n; i++) {
        fprintf(stderr, " %02x", p[i]);
    }
    fprintf(stderr, "\n");
    fflush(stderr);
}

// A field's value: a unit that exists, a boundary, or anything.
uint32_t Field(std::mt19937 & tRng, const std::vector<uint32_t> & aGuids) {
    static const uint32_t anEdges[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 15, 16, 31, 32, 0x7f, 0x80, 0xff, 0x100,
                                       0x3ff, 0x400, 0x7fff, 0x8000, 0xffff, 0x10000, 0x7fffffff, 0x80000000u, 0xfffffffeu, 0xffffffffu};
    switch (tRng() % 4) {
        case 0:
            return aGuids.empty() ? 0 : aGuids[tRng() % aGuids.size()];
        case 1:
            return anEdges[tRng() % (sizeof(anEdges) / sizeof(anEdges[0]))];
        case 2:
            return tRng() % 600;
        default:
            return (uint32_t)tRng();
    }
}

}  // namespace

TEST_CASE("security: fuzz of the in-game client packets") {
    const uint32_t nCount = EnvNumber("D2_SEC_FUZZ", 0);
    if (!nCount) {
        return;
    }
    ENGINE_TEST_REQUIRE_DATA();
    TestPlayer tPlayer(1, "SecFuzzA");
    TestPlayer tOther(4, "SecFuzzB");
    REQUIRE(tPlayer.Ok());
    REQUIRE(tOther.Ok());
    for (const char * szCode : {"rin", "hax", "hp1", "tbk", "box"}) {
        d2game_items::GiveItem(tPlayer.pUnit, szCode, 0, 0, true);
    }
    StatsEx::SetUnitStat(tPlayer.pUnit, UNITSTAT_gold, 10000, 0);
    std::mt19937 tRng(EnvNumber("D2_SEC_SEED", 1));
    const uint32_t nFirst = EnvNumber("D2_SEC_FIRST", 0);
    const bool bTrace = getenv("D2_SEC_TRACE") != nullptr;
    std::vector<uint32_t> aGuids;
    for (uint32_t i = 0; i < nCount; i++) {
        if (i % 64 == 0) {
            aGuids.clear();
            for (int32_t nType : {UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_ITEM}) {
                const std::vector<uint32_t> a = UnitGuids(tPlayer.pGame, nType);
                aGuids.insert(aGuids.end(), a.begin(), a.end());
            }
            tPlayer.Drain();
            tOther.Drain();
        }
        const uint8_t nOpcode = (uint8_t)(1 + tRng() % 0x66);
        // The size the server's framing gives the opcode (the variable ones: any up to 64).
        char aProbe[64];
        memset(aProbe, 1, sizeof(aProbe));
        aProbe[0] = (char)nOpcode;
        int nSize = 0;
        D2Net::Game::Server::GetOutgoingPacketSizeFromTableAndVariableSize(aProbe, sizeof(aProbe), &nSize);
        if (nOpcode == 0x14 || nOpcode == 0x15 || nOpcode == 0x66 || nSize <= 0) {
            nSize = (int)(3 + tRng() % 62);
        }
        std::vector<uint8_t> a((size_t)nSize);
        a[0] = nOpcode;
        // Fields are mostly 16 or 32 bits wide, after the opcode.
        const bool bWide = (tRng() % 4) != 0;
        for (size_t n = 1; n < a.size(); n += bWide ? 4 : 2) {
            const uint32_t v = Field(tRng, aGuids);
            memcpy(&a[n], &v, a.size() - n < (bWide ? 4u : 2u) ? a.size() - n : (bWide ? 4u : 2u));
        }
        // What the framing guarantees of the text packets: three terminated strings.
        if (nOpcode == 0x14 || nOpcode == 0x15) {
            a[a.size() - 1] = a[a.size() - 2] = a[a.size() - 3] = 0;
        }
        if (i < nFirst) {
            continue;
        }
        if (bTrace) {
            Print("packet", i, a.data(), a.size());
        }
        SendExact(tPlayer, a);
    }
    MESSAGE("packets run: ", nCount);
}

TEST_CASE("security: fuzz of the character file") {
    const uint32_t nCount = EnvNumber("D2_SEC_SAVEFUZZ", 0);
    if (!nCount) {
        return;
    }
    ENGINE_TEST_REQUIRE_DATA();
    std::vector<uint8_t> aSave;
    {
        TestPlayer tPlayer(1, "SecSaver");
        REQUIRE(tPlayer.Ok());
        for (const char * szCode : {"rin", "amu", "hax", "hp1", "tbk", "box", "cm1", "jew"}) {
            d2game_items::GiveItem(tPlayer.pUnit, szCode, 0, 0, true, QUALITY_MAGIC);
        }
        d2game_items::GiveItem(tPlayer.pUnit, "crs", 0, 0, true, QUALITY_RARE);
        aSave = tPlayer.Save();
    }
    REQUIRE(aSave.size() > 0x300);
    // The control: the image itself loads, else the run below only tests the refusal.
    {
        TestPlayer tPlayer(aSave.data(), (uint32_t)aSave.size(), 1, "SecSaver");
        MESSAGE("unmutated save of ", aSave.size(), " bytes: join result ", tPlayer.nJoinResult);
        REQUIRE(tPlayer.Ok());
    }
    std::mt19937 tRng(EnvNumber("D2_SEC_SEED", 1));
    const uint32_t nFirst = EnvNumber("D2_SEC_FIRST", 0);
    const bool bTrace = getenv("D2_SEC_TRACE") != nullptr;
    int32_t nLoaded = 0;
    for (uint32_t i = 0; i < nCount; i++) {
        std::vector<uint8_t> a = aSave;
        // Mostly past the fixed header, where the variable sections are.
        const int32_t nEdits = 1 + (int32_t)(tRng() % 6);
        for (int32_t e = 0; e < nEdits; e++) {
            const size_t nAt = (tRng() % 8) ? 0x14f + tRng() % (a.size() - 0x14f) : tRng() % a.size();
            switch (tRng() % 4) {
                case 0:
                    a[nAt] ^= (uint8_t)(1u << (tRng() % 8));
                    break;
                case 1:
                    a[nAt] = (uint8_t)tRng();
                    break;
                case 2:
                    a[nAt] = 0xff;
                    break;
                default:
                    a[nAt] = 0;
                    break;
            }
        }
        if (tRng() % 8 == 0) {
            a.resize(0x14 + tRng() % (a.size() - 0x14));
        }
        // The header's size and checksum as ParseHeaderAndCreateUnit checks them.
        if (a.size() >= sizeof(D2SaveFileHeaderStrc)) {
            const uint32_t nSize = (uint32_t)a.size();
            memcpy(&a[8], &nSize, 4);
            memset(&a[12], 0, 4);
            const uint32_t nSum = Fog::Save::CalcChecksum(a.data(), (int32_t)a.size());
            memcpy(&a[12], &nSum, 4);
        }
        if (i < nFirst) {
            continue;
        }
        if (bTrace) {
            Print("save", i, a.data(), a.size());
        }
        // Every unit of the game and its inventories agree, with the player in and after it left.
        std::string sBroken;
        bool bLeft = false;
        {
            TestPlayer tPlayer(a.data(), (uint32_t)a.size(), 1, "SecSaver");
            nLoaded += tPlayer.Ok();
            sBroken = CheckItemLinks(EngineTest::SharedGame());
        }
        if (sBroken.empty()) {
            bLeft = true;
            sBroken = CheckItemLinks(EngineTest::SharedGame());
        }
        if (!sBroken.empty()) {
            // The first file that breaks it is the one to look at: what follows runs on its damage.
            Print("save", i, a.data(), a.size());
            FAIL("save " << i << std::string(bLeft ? ", after the player left: " : ", after the load: ") << sBroken);
        }
    }
    MESSAGE("saves run: ", nCount, ", loaded: ", nLoaded);
    // All refused means the mutated images never passed the header: nothing was fuzzed.
    if (nCount - nFirst >= 100) {
        CHECK(nLoaded > 0);
    }
}
