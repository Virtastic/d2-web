// Memory the game copies or allocates without having written all of it. At each mark the hook gets the
// site's number, the region and the part of it nothing wrote. A recording logs the region as the game
// holds it; a replay writes the recording's bytes of that part into it.
//
// - AI command arguments. CreateMinion (to each minion) and CreateAiCmdAndFill (to the unit) copy all five
//   nCmdArg of the caller's D2MonsterAiCmdStrc, and most callers store only some of them; the rest is the
//   caller's stack. ThinkMinion reads the unit of args 1..2, so the bytes decide what a minion does.
//   Region: nCmdArg[0..4] (20 bytes).
// - NPC interaction. AddPlayerInteraction allocates a D2NpcPlayerInteractionStrc from the game's pool
//   (AllocServerMemory, not zeroed) and does not write bGambling, which OpenTradeScreen and SellItem read
//   before ProcessNpcAction stores it. Region: bGambling (4 bytes), none of it written.
#pragma once

#include <stdint.h>

namespace D2Game {

extern void (*gpfnUnwrittenHook)(uint32_t nSite, void * pBase, uint32_t nSize, uint32_t nFrom, uint32_t nTo);
#define D2_UNWRITTEN(nSite, pBase, nSize, nFrom, nTo)                                    \
    do {                                                                                 \
        if (::D2Game::gpfnUnwrittenHook) {                                               \
            ::D2Game::gpfnUnwrittenHook((nSite), (void *)(pBase), (nSize), (nFrom), (nTo)); \
        }                                                                                \
    } while (0)

// An AI command struct before CreateMinion or CreateAiCmdAndFill copies it at site nSite: arguments nFirst..nLast are never written by the caller (nFirst > nLast:
// every one is).
#define D2_UNWRITTEN_CMD_ARGS(nSite, tCmd, nFirst, nLast) \
    D2_UNWRITTEN((nSite), &(tCmd).nCmdArg[0], 20u, 4u * (nFirst), (nFirst) > (nLast) ? 4u * (nFirst) : 4u * ((nLast) + 1))

}  // namespace D2Game
