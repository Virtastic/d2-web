#pragma once

// A realm's game outside the ladder (SGAMETYPE_BNET_HOST, 0, of game type 0), for all its name: a game
// of the player's own is SGAMETYPE_SINGLEPLAYER, 3, and not one of these. It picks the columns of
// monlvl.txt and monstats.txt and keeps ladder-only uniques and recipes out (but see Items/LadderItems.h).
#ifndef GAME_IsSinglePlayer
#define GAME_IsSinglePlayer(pGame) ((pGame)->nGameType == SGAMETYPE_BNET_HOST && (pGame)->eGameType == GAMETYPE_SINGLEPLAYER)
#endif
