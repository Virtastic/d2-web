#pragma once

// A closed single-player game: hosted locally (SGAMETYPE_BNET_HOST, 0) and of game type
// GAMETYPE_SINGLEPLAYER. It picks the single-player columns of monlvl.txt and monstats.txt and
// keeps ladder-only uniques and recipes out.
#ifndef GAME_IsSinglePlayer
#define GAME_IsSinglePlayer(pGame) ((pGame)->nGameType == SGAMETYPE_BNET_HOST && (pGame)->eGameType == GAMETYPE_SINGLEPLAYER)
#endif
