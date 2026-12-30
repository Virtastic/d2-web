/*
 * The realm's games, on the server library (opend2/server.h): made when the realm service
 * asks, and joined with a hash the realm service gave out a moment before. Everything here
 * runs on the server's thread.
 */
#ifndef OPEND2_REALM_GAMES_H
#define OPEND2_REALM_GAMES_H

#include <stdint.h>

#include <string>
#include <vector>

#include "Realm.h"

namespace Realm {

struct GameParams {
    std::string sName, sPassword, sDescription;
    uint32_t nDifficulty = 0;
    int nMaxPlayers = 8;
    int nLevelDiff = 0xff; /* how far from the maker's level a joiner may be; 0xff: any */
};

struct GameEntry {
    uint32_t nId;
    int nPlayers;
    std::string sName, sDescription;
};

struct GamePlayer {
    std::string sName;
    uint32_t nClass = 0, nLevel = 0;
};

struct GameDetails {
    uint32_t nId = 0, nSeconds = 0;
    int nMakerLevel = 1, nLevelDiff = 0xff, nMaxPlayers = 8;
    std::string sDescription;
    std::vector<GamePlayer> aPlayers;
};

/* The game of that name as the list's side panel shows it; false when there is none. A game
   with a password says nothing of who is in it. */
bool DescribeGame(const std::string& sName, GameDetails& tDetails);
/* The game a character is in: its name, or empty; bPrivate when it has a password. */
std::string GameOf(const std::string& sCharacter, bool& bPrivate);
int GameCount();

/* For the host (Admin.cpp): every game, with who is in it whether or not it has a password. */
struct GameView {
    std::string sName, sDescription;
    uint32_t nDifficulty = 0, nStatus = 0, nSeconds = 0;
    int nMaxPlayers = 8;
    bool bPrivate = false;
    std::vector<GamePlayer> aPlayers;
};
std::vector<GameView> AllGames();
/* Takes a character out of its game, saved as when a player leaves, and lets it into none it was
   on the way to. False when it was in neither. */
bool KickCharacter(const std::string& sCharacter);
/* The same for everybody. True once no character is in a game or on the way into one. */
bool KickEveryone();
/* Saves everybody in the game, puts them out and destroys it. False when there is none. */
bool EndGame(const std::string& sName);

/* Ends the ladder's games: everyone in them is saved and put out, before it returns. */
void EndLadderGames();

/* Both answer with the client's own result codes (ChatDlg.cpp), 0 for success. pWhy: what the
   player is told where the rules of the realm refuse a game. */
uint32_t CreateGame(const Conn& tConn, const GameParams& tParams, uint32_t& nId, std::string* pWhy = nullptr);
uint32_t JoinGame(const Conn& tConn, const std::string& sName, const std::string& sPassword,
    uint32_t& nId, uint32_t& nHash);
std::vector<GameEntry> ListGames(const Conn& tConn);
/* Whether a character is in a game or on its way into one. */
bool CharacterBusy(const std::string& sCharacter);
/* Whether a character holds the account's shared stash pages of this kind (Store.h StashKind):
   from its load until it has left the game, its last save stored. */
bool SharedStashHeld(const std::string& sAccount, int nKind);

/* Runs the game server, and from its loop the realm's services; returns when asked to stop. */
int RunServer(const Config& tConfig);

}  // namespace Realm

#endif
