// Win32Posix, the browser: when the game server's bytes reached the page (SocketsWeb.inl), for the
// client's tick to follow them (D2Client/Game/TickPhase.h).
#pragma once

#include <stdint.h>

namespace Win32PosixBsd {

// How many messages have come from a game server, on the clock of emscripten_get_now.
uint32_t WebArrivalCount();
// The time of the nIndex'th of them, of which the last 256 are kept.
double WebArrivalAt(uint32_t nIndex);

}  // namespace Win32PosixBsd
