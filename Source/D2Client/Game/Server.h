#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

namespace D2Client::GAME::Server {

// Main cooperative game loop thread
// for single-player/LAN/Open Battle.net. Checks EnteringGame/ExitingGame flags under lock, ticks all active
// games via QSERVER_TickAllGames at 25 FPS, dispatches incoming packets, and handles cleanup. When
// ExitingGame set, shuts down all games and deletes critical section. Sleeps 10ms between ticks if games
// active, 30ms if idle.
DWORD __stdcall QServerCooperativeThreadMain(void * lpThreadParam);

} // namespace D2Client::GAME::Server