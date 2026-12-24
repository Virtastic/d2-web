// Memory the game reads that nothing wrote: the bytes a caller never stored in a stack struct before a
// callee copies the whole struct into game state, and pool memory a node is allocated in and never
// initialised there. A replay cannot compute what they held; like a clock read they are an input. The
// recording logs those bytes where the game takes them (kUnwritten, ReplayLog.h: the site and the
// bytes), and a replay hands them to its game at the same point, so the state that follows is the
// recording's.
//
// The game marks each such point with D2Game::gpfnUnwrittenHook (Source/D2Game/Unwritten.h): the site
// (a number), the whole region the game copies or allocates (pBase, nSize) and the part of it nothing
// wrote ([nFrom, nTo); empty where every byte is written). A recording logs the whole region; a replay
// writes the logged bytes of the unwritten part into its own region and leaves the rest to its game.
//
// Recorder and Player install the hook themselves (Recorder from FrameZero to End, Player for each
// frame from NextFrame to EndFrame) through the slot the game side of the replay gives here
// (ReplayGame.cpp); a build without the game has no slot.
#pragma once

#include <stdint.h>

namespace Replay::Unwritten {

using Hook = void (*)(uint32_t nSite, void * pBase, uint32_t nSize, uint32_t nFrom, uint32_t nTo);

// The game's hook pointer; null when this build has no game.
extern Hook * gppfnSlot;

// The header key a recording that logs these records carries (any non-empty value). A log without it was made by a recorder that logged none: a
// replay of it leaves its game's own bytes there.
constexpr const char * kHeaderKey = "unwritten";

}  // namespace Replay::Unwritten
