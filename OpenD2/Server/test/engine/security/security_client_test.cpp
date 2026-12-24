// What a hostile game server can send the client: byte streams over a loopback TCP pair into the
// client's receive thread (ThreadClientToServer), run on the case's own thread. A stream the client
// cannot take ends the connection; nothing is written past a buffer and the thread returns.
#include "Source/globals/globals.h"
#include "Source/D2Net/D2Net.h"
#include "Source/D2Net/D2Net.globals.h"
#include "Source/D2Net/Src/Client.h"
#include "Source/D2Net/Src/Client.data.h"
#include "Source/D2Net/Src/D2Net.h"
#include "Source/D2Net/Src/Server.h"
#include "Source/Fog/Fog.h"
#include "OpenD2/Server/test/engine/engine_test.h"

#include <string.h>

#include <vector>

namespace {

namespace Net = D2Net::Game::Server;
namespace Client = D2Net::SRC::Client;

const SOCKET kNoSocket = (SOCKET)~0;

// Two ends of a TCP connection on 127.0.0.1, with the client's network state set up on one of them,
// as d2net_client3_test does; all of it is put back.
struct HostileServer {
    SOCKET hClient = kNoSocket;
    SOCKET hServer = kNoSocket;
    int32_t nType;
    int32_t nConnected;
    SOCKET hSaved;

    HostileServer() : nType(Net::nD2GSConnectionType), nConnected(Client::gbClientConnected), hSaved(Client::CLIENT_SocketToServer) {
        Fog::Src::Safesock::StartUp();
        SOCKET hListen = socket(AF_INET, SOCK_STREAM, 0);
        sockaddr_in tAddr;
        memset(&tAddr, 0, sizeof(tAddr));
        tAddr.sin_family = AF_INET;
        const uint8_t aLoopback[] = {127, 0, 0, 1};
        memcpy(&tAddr.sin_addr, aLoopback, sizeof(aLoopback));
        int nLen = (int)sizeof(tAddr);
        if (_Wrappers::bind(hListen, (sockaddr *)&tAddr, (int)sizeof(tAddr)) == 0 && _Wrappers::listen(hListen, 1) == 0 &&
            getsockname(hListen, (sockaddr *)&tAddr, &nLen) == 0) {
            hClient = socket(AF_INET, SOCK_STREAM, 0);
            if (connect(hClient, (sockaddr *)&tAddr, (int)sizeof(tAddr)) == 0) {
                hServer = _Wrappers::accept(hListen, nullptr, nullptr);
            }
        }
        Fog::Src::Safesock::CloseSocket(hListen);
        Client::ConnectToServer(CONNECTIONTYPE_SINGLEPLAYER, nullptr);
        Drain();
        char szLoopback[] = "127.0.0.1";
        Client::ServerConnectionThreadLpStartAddress(szLoopback);
        if (Client::CLIENT_SocketToServer != kNoSocket) {
            Fog::Src::Safesock::CloseSocket(Client::CLIENT_SocketToServer);
        }
        Client::CLIENT_SocketToServer = hClient;
        Net::SetD2GSConnectionType(CONNECTIONTYPE_SERVER);
        Client::gbClientConnected = 1;
    }

    ~HostileServer() {
        Drain();
        Net::SetD2GSConnectionType(CONNECTIONTYPE_SINGLEPLAYER);
        Client::ShutdownConnection();
        Net::SetD2GSConnectionType(nType);
        Client::gbClientConnected = nConnected;
        Client::CLIENT_SocketToServer = hSaved;
        if (hClient != kNoSocket) {
            Fog::Src::Safesock::CloseSocket(hClient);
        }
        Fog::Src::Safesock::WSACleanup();
    }

    void Drain() {
        char a[0x210];
        while (Client::ExtractPacketSizeTo0xAE(a, sizeof(a)) != (uint32_t)-1) {
        }
        while (Client::ExtractPacketSizeFrom0xAE(a, sizeof(a)) != (uint32_t)-1) {
        }
    }

    // Sends the stream, closes the server's end and runs the client's thread to its end.
    void Run(const std::vector<uint8_t> & aStream) {
        REQUIRE(send(hServer, (const char *)aStream.data(), (int)aStream.size(), 0) == (int)aStream.size());
        Fog::Src::Safesock::CloseSocket(hServer);
        hServer = kNoSocket;
        CHECK(Client::ThreadClientToServer(nullptr) == 0u);
        CHECK(Client::IsConnected() == 0);
    }
};

// 14 quest infos, a player move and the 0xAF01 that turns compression on: exactly the first read of
// 1460 bytes, so what follows is read as frames.
std::vector<uint8_t> CompressionOn() {
    std::vector<uint8_t> a;
    for (int i = 0; i < 14; i++) {
        std::vector<uint8_t> aQuest(103, 0);
        aQuest[0] = 0x28;
        a.insert(a.end(), aQuest.begin(), aQuest.end());
    }
    a.push_back(0x0f);
    a.resize(1458, 0);
    a.push_back(0xaf);
    a.push_back(0x01);
    return a;
}

}  // namespace

TEST_CASE("security: a server sending an opcode with no size does not overrun the client's buffer") {
    HostileServer t;
    REQUIRE(t.hServer != kNoSocket);
    std::vector<uint8_t> a(6000, 0x41);
    a[0] = 0xb5;
    t.Run(a);
}

TEST_CASE("security: a server sending a packet of length 0 does not hang the client") {
    HostileServer t;
    REQUIRE(t.hServer != kNoSocket);
    // 0xA6 takes its length from bytes 2..3.
    std::vector<uint8_t> a = {0xa6, 0, 0, 0};
    t.Run(a);
}

TEST_CASE("security: a server sending an oversized packet length does not stop the client") {
    HostileServer t;
    REQUIRE(t.hServer != kNoSocket);
    std::vector<uint8_t> a = {0xa6, 0, 0xff, 0xff};
    t.Run(a);
}

TEST_CASE("security: an oversized compressed frame does not overrun the client's stack") {
    HostileServer t;
    REQUIRE(t.hServer != kNoSocket);
    std::vector<uint8_t> a = CompressionOn();
    a.resize(a.size() + 6000, 0xff);
    t.Run(a);
}

TEST_CASE("security: an empty compressed frame does not hang the client") {
    HostileServer t;
    REQUIRE(t.hServer != kNoSocket);
    std::vector<uint8_t> a = CompressionOn();
    a.push_back(0);
    a.push_back(0);
    t.Run(a);
}

TEST_CASE("security: a server cannot replace the client's decompression table") {
    HostileServer t;
    REQUIRE(t.hServer != kNoSocket);
    // 0xAF 0x81 and 128 bytes of code lengths, all 1: 256 codes of one bit.
    std::vector<uint8_t> a = {0xaf, 0x81};
    a.resize(130, 0);
    t.Run(a);
}
