// The longest client packet the framing accepts, through the server's own queue: the packet is
// queued as a client's is and taken off into a buffer of the size HandleAnyIncomingPacket has. A
// cut packet leaves a chat message without its NULs, and SStrLen (which the checked build does not
// instrument, sanitize-ignore.txt) then reads on past the server's stack buffer.
#include "OpenD2/Server/test/engine/security/security_util.h"

#include "Source/D2Net/Src/Server.h"

using namespace D2Security;

TEST_CASE("security: the longest chat packet reaches the server's buffer whole") {
    ENGINE_TEST_REQUIRE_DATA();
    // Header, a message and two empty strings: 0x204 bytes, the most the server takes.
    std::vector<uint8_t> a(0x204, 'a');
    a[0] = 0x15;
    a[1] = 1;
    a[2] = 0;
    a[a.size() - 3] = a[a.size() - 2] = a[a.size() - 1] = 0;
    D2Net::Game::Server::EnqueueClientPacket((char *)a.data(), (uint16_t)a.size(), 0x79ff);
    char aBuffer[D2Game::GAME::Server::kClientPacketBufferSize];
    const int nSize = D2Net::Game::Server::DequeueModePacketMode1(aBuffer, sizeof(aBuffer));
    CHECK(nSize == (int)a.size());
    CHECK(memchr(aBuffer + 4 + 3, 0, nSize - 3) != nullptr);
}
