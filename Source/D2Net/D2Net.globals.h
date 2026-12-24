// Data of module D2Net that no single translation unit holds. Declarations another
// module references come first; the rest compile only inside D2Net.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"

namespace D2Net::Game::Server {
extern eD2GSConnectionType nD2GSConnectionType;
} // namespace D2Net::Game::Server
namespace D2Net::SRC::Client {
extern SOCKET CLIENT_SocketToServer;
// lpThreadId parameter of CreateThread
extern LPDWORD gdwNetThreadId;
extern int gbClientConnected;
} // namespace D2Net::SRC::Client
