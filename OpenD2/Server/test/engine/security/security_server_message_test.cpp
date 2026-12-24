// A hostile game server against the client: made-up and cut messages through the client's size
// function and its message check, each in a buffer of exactly its length, so that a read past the
// end is the sanitizer's report. The test program links no client code: the handlers are not called.
#include "OpenD2/Server/test/engine/security/security_util.h"
#include "Source/D2Net/Src/Server.h"
#include <memory>
#include <random>

using namespace D2Security;
namespace NetSize = D2Net::Game::Server;

TEST_CASE("security: the client sizes and checks made-up and cut server messages in bounds") {
    ENGINE_TEST_REQUIRE_DATA();
    std::mt19937 tRng(1);
    uint32_t nSound = 0, nSized = 0;
    for (uint32_t n = 0; n < 400000; n++) {
        const size_t nLength = 1 + tRng() % (n & 1 ? 48 : 520);
        std::unique_ptr<char[]> p(new char[nLength]);
        // Half the runs hold no zero byte, so no string ends by chance.
        for (size_t i = 0; i < nLength; i++) {
            p[i] = (char)((n & 2) ? 1 + tRng() % 255 : tRng());
        }
        p[0] = (char)(n / 4 % 0xb5);
        int nSize = 0;
        if (NetSize::GetIncomingPacketSizeFromTableAndVariableSize(p.get(), nLength, &nSize) && nSize > 0 && (size_t)nSize <= nLength) {
            nSized++;
            std::unique_ptr<char[]> pExact(new char[nSize]);
            memcpy(pExact.get(), p.get(), nSize);
            nSound += NetSize::IsServerMessageSound(pExact.get(), nSize);
        }
    }
    MESSAGE("sized ", nSized, " sound ", nSound);
    CHECK(nSized > 100000);
    CHECK(nSound < nSized);
}

TEST_CASE("security: the client refuses a server message that does not hold what it says") {
    ENGINE_TEST_REQUIRE_DATA();
    const auto Sound = [](const std::vector<uint8_t> & a) { return NetSize::IsServerMessageSound((const char *)a.data(), (int32_t)a.size()); };
    // A monster class past monstats.
    std::vector<uint8_t> aMonster(13, 0);
    aMonster[0] = 0xac;
    aMonster[5] = aMonster[6] = 0xff;
    CHECK(!Sound(aMonster));
    // A new object of no row, of another unit type, or in no object mode.
    std::vector<uint8_t> aObject(14, 0);
    aObject[0] = 0x51;
    aObject[1] = 2;
    aObject[6] = 1;
    CHECK(Sound(aObject));
    aObject[7] = 0xff;
    CHECK(!Sound(aObject));
    aObject[7] = 0;
    aObject[1] = 1;
    CHECK(!Sound(aObject));
    aObject[1] = 2;
    aObject[12] = 9;
    CHECK(!Sound(aObject));
    // A mode below 8 that some row has no graphics for.
    aObject[6] = aObject[7] = aObject[12] = 0;
    uint32_t nWithout = 0;
    for (int32_t nClass = 1; nClass < 256; nClass++) {
        aObject[6] = (uint8_t)nClass;
        for (uint8_t nMode = 0; nMode < 8; nMode++) {
            aObject[12] = nMode;
            nWithout += !Sound(aObject);
        }
    }
    CHECK(nWithout > 0);
    // More skills, or units, than the message carries.
    CHECK(!Sound({0x94, 200, 1, 0, 0, 0, 1, 0, 1}));
    CHECK(!Sound({0x16, 13, 0, 50, 0, 1, 0, 0, 0, 1, 0, 1, 0}));
    // A name with no end.
    std::vector<uint8_t> aJoined(34, 'A');
    aJoined[0] = 0x5b;
    CHECK(!Sound(aJoined));
    // An item action the handlers halt on.
    CHECK(!Sound({0x9c, 5, 8, 0, 0, 0, 0, 0}));
}

TEST_CASE("security: the client refuses indexes past their tables and the warden") {
    ENGINE_TEST_REQUIRE_DATA();
    const auto Message = [](uint8_t nId, size_t nSize, size_t nAt, uint8_t nValue) {
        std::vector<uint8_t> a(nSize, 0);
        a[0] = nId;
        a[nAt] = nValue;
        return NetSize::IsServerMessageSound((const char *)a.data(), (int32_t)a.size());
    };
    // Difficulty, act, overhead lines, cut scene, quest event, level.
    CHECK(Message(0x01, 8, 1, 2));
    CHECK(!Message(0x01, 8, 1, 3));
    CHECK(!Message(0x03, 12, 1, 5));
    CHECK(Message(0x27, 40, 6, 7));
    CHECK(!Message(0x27, 40, 6, 8));
    CHECK(!Message(0x61, 2, 1, 8));
    CHECK(!Message(0x89, 2, 1, 20));
    CHECK(!Message(0x07, 6, 5, 250));
    // A skill past skills.txt.
    CHECK(Message(0x23, 13, 7, 1));
    CHECK(!Message(0x23, 13, 8, 0xff));
    CHECK(!Message(0x21, 12, 8, 0xff));
    // A skill tab bonus of nothing.
    CHECK(!Message(0x93, 8, 7, 1));
    // The warden, whatever it holds.
    CHECK(!Message(0xae, 8, 1, 5));
}
