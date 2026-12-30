/*
 *  */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <list>
#include <map>

#include "Games.h"
#include "Rules.h"
#include "Store.h"
#include "opend2/server.h"

namespace Realm {

namespace {

constexpr int64_t kJoinMs = 60 * 1000;

struct Game {
    uint32_t nId;
    std::string sName, sPassword, sDescription;
    uint32_t nDifficulty, nStatus; /* the maker's hardcore, expansion and ladder bits */
    int nMaxPlayers, nLevelDiff, nMakerLevel;
    std::vector<GamePlayer> aPlayers; /* who the engine says is in it, as they came in */
};

/* A join the realm service allowed and the game server has not seen yet. */
struct Ticket {
    uint32_t nGame, nHash;
    std::string sCharacter, sAccount;
    int64_t nExpiresMs;
};

od2_server* gpServer = nullptr;
std::list<Game> gaGames;
std::list<Ticket> gaTickets;
/* The game each character holds a seat in, by name in lower case: from the join that was let
   in until the engine says the character left. One seat, so one copy of it is ever playing.
   A seat whose connection is gone is ended by the engine for the character's next join
   (ReleaseStaleSeat), so a player who dropped need not wait for the engine's timeout.
   The engine stores the last save before it reports the leave (Clients.cpp CleanUpClient:
   SavePlayerOnCleanUp, then fpLeaveGame), on the one server thread, so a seat that is free
   means a save that is on disk. */
std::map<std::string, uint32_t> gaSeats;

/* The characters in a game that were given stash pages, by name in lower case. The one with
   bShared holds its account's shared pages of that kind, so only its saves write them. An entry
   goes with its seat, which is after the last save. */
struct Pages {
    std::string sAccount;
    int nKind;
    bool bShared;
};
std::map<std::string, Pages> gaPages;

constexpr uint32_t kStatusKind = 0x04 | 0x20 | 0x40; /* hardcore, expansion, ladder */

void DropExpired() {
    int64_t nNow = NowMs();
    gaTickets.remove_if([nNow](const Ticket& t) { return t.nExpiresMs < nNow; });
}

Game* FindGame(const std::string& sName) {
    for (Game& tGame : gaGames) {
        if (Lower(tGame.sName) == Lower(sName)) {
            return &tGame;
        }
    }
    return nullptr;
}

int Players(uint32_t nId) {
    od2_game_info tInfo;
    return od2_game_get_ex(gpServer, nId, &tInfo, sizeof(tInfo)) == OD2_OK ? (int)tInfo.players : 0;
}

bool Printable(const std::string& s, size_t nMax) {
    if (s.size() > nMax) {
        return false;
    }
    for (char c : s) {
        if ((uint8_t)c < 0x20 || c == 0x7f) {
            return false;
        }
    }
    return true;
}

/* The status, progression and level of the character a connection plays. */
bool Character(const Conn& tConn, uint32_t& nStatus, int& nProgression, int& nLevel) {
    std::vector<uint8_t> aSave;
    if (tConn.sCharacter.empty() || !LoadCharacterSave(tConn.sAccount, tConn.sCharacter, aSave)) {
        return false;
    }
    nStatus = aSave[0x24];
    nProgression = aSave[0x25] & 0x1f;
    nLevel = aSave[0x2b];
    return true;
}

/* Titles: a classic character finishes a difficulty at 4, an expansion one at 5 steps. */
uint32_t DifficultyRefusal(uint32_t nStatus, int nProgression, uint32_t nDifficulty) {
    const int nStep = (nStatus & 0x20) ? 5 : 4;
    if (nDifficulty >= 1 && nProgression < nStep) {
        return 0x73;
    }
    if (nDifficulty >= 2 && nProgression < 2 * nStep) {
        return 0x74;
    }
    return 0;
}

int32_t OD2_CALL ValidateJoin(void*, const od2_join_request* pRequest, od2_join_grant* pGrant) {
    DropExpired();
    const std::string sName = Lower(pRequest->char_name);
    for (auto it = gaTickets.begin(); it != gaTickets.end(); ++it) {
        if (it->nGame == pRequest->game_id && it->nHash == pRequest->game_hash && Lower(it->sCharacter) == sName &&
            !gaSeats.count(sName)) {
            snprintf(pGrant->account_name, sizeof(pGrant->account_name), "%s", it->sAccount.c_str());
            gaTickets.erase(it); /* good for one join */
            gaSeats[sName] = pRequest->game_id;
            Log("game %u: %s admitted", pRequest->game_id, sName.c_str());
            return 1;
        }
    }
    return 0; /* OnRefused says so */
}

/* The engine asks before it refuses a logon for a name whose seat's connection is gone: end
   that seat for a join the realm has just given (a ticket), which only the character's own
   account can be. A seat whose connection is open is never asked about. */
int32_t OD2_CALL ReleaseStaleSeat(void*, const char* szCharacter) {
    DropExpired();
    const std::string sName = Lower(szCharacter);
    for (const Ticket& tTicket : gaTickets) {
        if (Lower(tTicket.sCharacter) == sName) {
            return 1;
        }
    }
    return 0;
}

/* Hands a character to the engine, with its stash pages when the realm has them on. */
void Deliver(const od2_character_request& tRequest, const std::vector<uint8_t>& aSave) {
    const std::string sName = Lower(tRequest.char_name);
    const std::string sAccount = Lower(tRequest.account_name);
    const RealmRules& tRules = Rules();
    od2_server_set_stash_pages(gpServer, tRules.bStashPages, tRules.nStashOwn, tRules.nStashShared);
    od2_server_set_auto_gold(gpServer, tRules.bAutoGold);
    od2_server_set_ladder_items(gpServer, tRules.bLadderItems);
    od2_server_set_pandemonium_event(gpServer, tRules.bPandemonium);
    od2_server_set_immunity_charms(gpServer, tRules.bImmunityCharms);
    od2_server_set_terror_zones(gpServer, tRules.bTerrorZones);
    od2_server_set_tall_view(gpServer, tRules.bTallView);
    const int nKind = StashKind(aSave[0x24]);
    gaPages.erase(sName);
    if (!tRules.bStashPages || nKind < 0) {
        od2_character_deliver(gpServer, tRequest.request_id, aSave.data(), (uint32_t)aSave.size());
        return;
    }
    std::vector<uint8_t> aOwn, aShared;
    if (!LoadOwnStash(sAccount, sName, aOwn)) {
        aOwn.assign(1, 0); /* no file reads as this, so the engine keeps it closed and unwritten */
    }
    /* Between two seasons the ladder's shared pages are the ended one's. */
    bool bShared = !((nKind & 2) && SeasonChanging()) && !SharedStashHeld(sAccount, nKind);
    if (bShared) {
        if (!(nKind & 2)) {
            MergeEndedStash("chars/" + sAccount, (nKind & 1) != 0);
        }
        bShared = LoadSharedStash(sAccount, nKind, aShared);
    }
    od2_character_pages tPages;
    memset(&tPages, 0, sizeof(tPages));
    tPages.struct_size = sizeof(tPages);
    tPages.shared_open = bShared;
    tPages.own = aOwn.data();
    tPages.own_size = (uint32_t)aOwn.size();
    tPages.shared = aShared.data();
    tPages.shared_size = (uint32_t)aShared.size();
    if (od2_character_deliver_with_pages(gpServer, tRequest.request_id, aSave.data(), (uint32_t)aSave.size(), &tPages) ==
        OD2_OK) {
        gaPages[sName] = {sAccount, nKind, bShared};
    }
}

void OD2_CALL LoadCharacter(void*, const od2_character_request* pRequest) {
    std::vector<uint8_t> aSave;
    /* Banned between its ticket and here: it is in no game yet that it could be taken out of. */
    if (!Banned(pRequest->account_name) && LoadCharacterSave(pRequest->account_name, pRequest->char_name, aSave)) {
        Deliver(*pRequest, aSave);
    } else {
        od2_character_refuse(gpServer, pRequest->request_id);
    }
}

void OD2_CALL SaveCharacter(void*, const od2_character_save* pSave) {
    bool bOk = StoreCharacterSave(pSave->account_name, pSave->char_name, pSave->data, pSave->size);
    Log("saved %s: %u bytes%s", pSave->char_name, pSave->size, bOk ? "" : ", NOT STORED");
}

/* The save with the stash pages of the same moment: all of it is stored or none. */
void OD2_CALL SaveCharacterPages(void*, const od2_character_save* pSave, const od2_character_pages* pPages) {
    const auto it = gaPages.find(Lower(pSave->char_name));
    /* Shared pages from a character that does not hold them would be written over another's. */
    const bool bHeld = it != gaPages.end() && it->second.sAccount == Lower(pSave->account_name) &&
        (!pPages->shared || it->second.bShared);
    const bool bOk = bHeld && StoreCharacterStash(pSave->account_name, pSave->char_name, pSave->data, pSave->size,
        {pPages->own, pPages->own_size}, it->second.nKind, {pPages->shared, pPages->shared_size});
    Log("saved %s: %u bytes, %u and %u of stash pages%s", pSave->char_name, pSave->size, pPages->own_size,
        pPages->shared_size, bOk ? "" : ", NOT STORED");
}

void FreeSeat(const char* szCharacter, uint32_t nGame) {
    auto it = gaSeats.find(Lower(szCharacter));
    if (it != gaSeats.end() && it->second == nGame) {
        gaPages.erase(it->first);
        gaSeats.erase(it);
    }
}

void ForgetPlayer(uint32_t nGame, const char* szCharacter) {
    for (Game& tGame : gaGames) {
        if (tGame.nId == nGame) {
            const std::string sName = Lower(szCharacter);
            for (auto it = tGame.aPlayers.begin(); it != tGame.aPlayers.end();) {
                it = Lower(it->sName) == sName ? tGame.aPlayers.erase(it) : std::next(it);
            }
        }
    }
}

void OD2_CALL OnEnter(void*, const od2_player_info* pPlayer) {
    ForgetPlayer(pPlayer->game_id, pPlayer->char_name);
    for (Game& tGame : gaGames) {
        if (tGame.nId == pPlayer->game_id) {
            tGame.aPlayers.push_back({pPlayer->char_name, pPlayer->char_class, pPlayer->char_level});
        }
    }
    Log("game %u: %s entered", pPlayer->game_id, pPlayer->char_name);
}

void OD2_CALL OnLeave(void*, const od2_player_info* pPlayer) {
    ForgetPlayer(pPlayer->game_id, pPlayer->char_name);
    FreeSeat(pPlayer->char_name, pPlayer->game_id);
    Log("game %u: %s left", pPlayer->game_id, pPlayer->char_name);
}

/* A join that was let in and failed before the character was in the game. */
void OD2_CALL OnRelease(void*, od2_game_id nGame, const char* szCharacter, const char*) {
    FreeSeat(szCharacter, nGame);
}

void OD2_CALL OnRefused(void*, const od2_join_refusal* pRefusal) {
    /* The engine gives no address: all of them together, by reason. */
    char szReason[32];
    snprintf(szReason, sizeof(szReason), "reason 0x%x", pRefusal->reason);
    LogRefused("a game logon", szReason);
}

void OD2_CALL OnClose(void*, const od2_game_closed* pClosed) {
    gaGames.remove_if([pClosed](const Game& t) { return t.nId == pClosed->game_id; });
    for (auto it = gaSeats.begin(); it != gaSeats.end();) {
        if (it->second == pClosed->game_id) {
            gaPages.erase(it->first);
            it = gaSeats.erase(it);
        } else {
            ++it;
        }
    }
    Log("game %u closed", pClosed->game_id);
}

void OD2_CALL OnLog(void*, int32_t nLevel, const char* szMessage) {
    /* "join of ..." is a refused logon, which OnRefused counts. */
    if (nLevel <= OD2_LOG_INFO && strncmp(szMessage, "join of ", 8)) {
        Log("server: %s", szMessage);
    }
}

int32_t OD2_CALL OnTick(void*) { return !PollServices(0); }

/* Why the rules refuse a new game of this kind, or empty. */
std::string Refused(uint32_t nStatus) {
    const RealmRules& tRules = Rules();
    if ((nStatus & 0x40) && !tRules.bLadderGames) {
        return "This realm takes no new ladder games.";
    }
    if ((nStatus & 0x04) && !tRules.bHardcoreGames) {
        return "This realm takes no new hardcore games.";
    }
    if (!(nStatus & 0x20) && !tRules.bClassicGames) {
        return "This realm takes no new classic games.";
    }
    if (tRules.nMaxGames && (int)gaGames.size() >= tRules.nMaxGames) {
        return "This realm has as many games as it allows. Join one, or try again later.";
    }
    return std::string();
}

}  // namespace

uint32_t CreateGame(const Conn& tConn, const GameParams& tParams, uint32_t& nId, std::string* pWhy) {
    uint32_t nStatus;
    int nProgression, nLevel;
    if (tParams.sName.empty() || !Printable(tParams.sName, 15) || !Printable(tParams.sPassword, 15) ||
        !Printable(tParams.sDescription, 31) || tParams.nDifficulty > 2) {
        return 0x1e;
    }
    if (!Character(tConn, nStatus, nProgression, nLevel) ||
        DifficultyRefusal(nStatus, nProgression, tParams.nDifficulty)) {
        return 0x21;
    }
    if (FindGame(tParams.sName)) {
        return 0x1f;
    }
    const std::string sRefused = Refused(nStatus);
    if (!sRefused.empty()) {
        if (pWhy) {
            *pWhy = sRefused;
        }
        return 0x22; /* "Error Creating Game": the client has no words for why */
    }
    if ((nStatus & 0x40) && SeasonChanging()) {
        return 0x22; /* "Error Creating Game": no ladder games until the season has ended */
    }
    if (!Allow("games by " + Lower(tConn.sAccount), 10, 10 * 60 * 1000) ||
        !Allow("games from " + Guesser(tConn.sIp), 30, 10 * 60 * 1000)) {
        return 0x20;
    }
    Game tGame;
    tGame.sName = tParams.sName;
    tGame.sPassword = tParams.sPassword;
    tGame.sDescription = tParams.sDescription;
    tGame.nDifficulty = tParams.nDifficulty;
    tGame.nStatus = nStatus & kStatusKind;
    tGame.nMaxPlayers = std::min(tParams.nMaxPlayers < 1 || tParams.nMaxPlayers > 8 ? 8 : tParams.nMaxPlayers,
        Rules().nMaxPlayers);
    tGame.nLevelDiff = tParams.nLevelDiff;
    tGame.nMakerLevel = nLevel;

    od2_game_params t;
    memset(&t, 0, sizeof(t));
    t.name = tGame.sName.c_str();
    t.password = tGame.sPassword.c_str();
    t.description = tGame.sDescription.c_str();
    t.difficulty = tGame.nDifficulty;
    t.expansion = (nStatus & 0x20) != 0;
    t.hardcore = (nStatus & 0x04) != 0;
    t.ladder = (nStatus & 0x40) != 0;
    t.max_players = (uint32_t)tGame.nMaxPlayers;
    od2_game_id nGame = 0;
    od2_result nResult = od2_game_create_ex(gpServer, &t, sizeof(t), &nGame);
    Log("#%u game %s: %s", tConn.nId, tGame.sName.c_str(), od2_result_string(nResult));
    if (nResult != OD2_OK) {
        return nResult == OD2_ERR_NAME_TAKEN ? 0x1f : 0x20;
    }
    tGame.nId = nId = nGame;
    gaGames.push_back(tGame);
    return 0;
}

uint32_t JoinGame(const Conn& tConn, const std::string& sName, const std::string& sPassword,
    uint32_t& nId, uint32_t& nHash) {
    uint32_t nStatus;
    int nProgression, nLevel;
    Game* pGame = FindGame(sName);
    if (!pGame) {
        return 0x2a;
    }
    /* Ten wrong passwords from an address and it waits, right or wrong. */
    const std::string sGuesses = "game passwords from " + Guesser(tConn.sIp);
    if (!pGame->sPassword.empty() && !Allowed(sGuesses, 10, 5 * 60 * 1000)) {
        return 0x29;
    }
    if (pGame->sPassword != sPassword) {
        Allow(sGuesses, 10, 5 * 60 * 1000);
        return 0x29;
    }
    if (!Character(tConn, nStatus, nProgression, nLevel)) {
        return 0x01;
    }
    uint32_t nDiffers = (nStatus ^ pGame->nStatus) & kStatusKind;
    if (nDiffers & 0x04) {
        return 0x71;
    }
    if (nDiffers & 0x20) {
        return (nStatus & 0x20) ? 0x79 : 0x78;
    }
    if (nDiffers & 0x40) {
        return 0x7d;
    }
    if (uint32_t nRefusal = DifficultyRefusal(nStatus, nProgression, pGame->nDifficulty)) {
        return nRefusal;
    }
    if (pGame->nLevelDiff != 0xff && abs(nLevel - pGame->nMakerLevel) > pGame->nLevelDiff) {
        return 0x2c;
    }
    /* A seat this character still holds in the game is the one it takes back. */
    auto itSeat = gaSeats.find(Lower(tConn.sCharacter));
    const int nOwn = itSeat != gaSeats.end() && itSeat->second == pGame->nId;
    if (Players(pGame->nId) - nOwn >= pGame->nMaxPlayers) {
        return 0x2b;
    }
    /* One join at a time for a character: an ask replaces the one before, which its player
       left unused. A character belongs to one account, and that to one logon. */
    const std::string sCharacter = Lower(tConn.sCharacter);
    gaTickets.remove_if([&sCharacter](const Ticket& t) { return Lower(t.sCharacter) == sCharacter; });
    Ticket tTicket;
    tTicket.nGame = pGame->nId;
    do {
        RandomBytes(&tTicket.nHash, sizeof(tTicket.nHash));
    } while (!tTicket.nHash);
    tTicket.sCharacter = tConn.sCharacter;
    tTicket.sAccount = tConn.sAccount;
    tTicket.nExpiresMs = NowMs() + kJoinMs;
    gaTickets.push_back(tTicket);
    nId = tTicket.nGame;
    nHash = tTicket.nHash;
    return 0;
}

std::vector<GameEntry> ListGames(const Conn& tConn) {
    std::vector<GameEntry> aList;
    uint32_t nStatus;
    int nProgression, nLevel;
    if (!Character(tConn, nStatus, nProgression, nLevel)) {
        return aList;
    }
    for (const Game& tGame : gaGames) {
        if (tGame.sPassword.empty() && !((nStatus ^ tGame.nStatus) & kStatusKind) && aList.size() < 32) {
            aList.push_back({tGame.nId, Players(tGame.nId), tGame.sName, tGame.sDescription});
        }
    }
    return aList;
}

bool DescribeGame(const std::string& sName, GameDetails& tDetails) {
    const Game* pGame = FindGame(sName);
    if (!pGame) {
        return false;
    }
    od2_game_info tInfo;
    memset(&tInfo, 0, sizeof(tInfo));
    if (od2_game_get_ex(gpServer, pGame->nId, &tInfo, sizeof(tInfo)) == OD2_OK) {
        tDetails.nSeconds = tInfo.game_seconds;
    }
    tDetails.nId = pGame->nId;
    tDetails.nMakerLevel = pGame->nMakerLevel;
    tDetails.nLevelDiff = pGame->nLevelDiff;
    tDetails.nMaxPlayers = pGame->nMaxPlayers;
    tDetails.sDescription = pGame->sDescription;
    if (pGame->sPassword.empty()) {
        tDetails.aPlayers = pGame->aPlayers;
    }
    return true;
}

std::string GameOf(const std::string& sCharacter, bool& bPrivate) {
    const std::string sName = Lower(sCharacter);
    uint32_t nGame = 0;
    auto it = gaSeats.find(sName);
    if (it != gaSeats.end()) {
        nGame = it->second;
    }
    for (const Ticket& tTicket : gaTickets) {
        if (Lower(tTicket.sCharacter) == sName) {
            nGame = tTicket.nGame; /* let in, and on the way */
        }
    }
    for (const Game& tGame : gaGames) {
        if (tGame.nId == nGame) {
            bPrivate = !tGame.sPassword.empty();
            return tGame.sName;
        }
    }
    return std::string();
}

int GameCount() { return (int)gaGames.size(); }

std::vector<GameView> AllGames() {
    std::vector<GameView> aList;
    for (const Game& tGame : gaGames) {
        od2_game_info tInfo;
        memset(&tInfo, 0, sizeof(tInfo));
        GameView tView;
        if (od2_game_get_ex(gpServer, tGame.nId, &tInfo, sizeof(tInfo)) == OD2_OK) {
            tView.nSeconds = tInfo.game_seconds;
        }
        tView.sName = tGame.sName;
        tView.sDescription = tGame.sDescription;
        tView.nDifficulty = tGame.nDifficulty;
        tView.nStatus = tGame.nStatus;
        tView.nMaxPlayers = tGame.nMaxPlayers;
        tView.bPrivate = !tGame.sPassword.empty();
        tView.aPlayers = tGame.aPlayers;
        aList.push_back(tView);
    }
    return aList;
}

bool KickCharacter(const std::string& sCharacter) {
    const std::string sName = Lower(sCharacter);
    const size_t nTickets = gaTickets.size();
    gaTickets.remove_if([&sName](const Ticket& t) { return Lower(t.sCharacter) == sName; });
    /* The engine knows the character by the name it plays under, and finds it in any case. */
    return (gaSeats.count(sName) && od2_player_kick(gpServer, sCharacter.c_str()) == OD2_OK) || gaTickets.size() != nTickets;
}

void EndLadderGames() {
    std::vector<uint32_t> aEnd; /* closing one takes it from the list */
    for (const Game& tGame : gaGames) {
        if (tGame.nStatus & 0x40) {
            aEnd.push_back(tGame.nId);
        }
    }
    for (uint32_t nId : aEnd) {
        gaTickets.remove_if([nId](const Ticket& t) { return t.nGame == nId; });
        od2_game_close(gpServer, nId);
    }
}

bool EndGame(const std::string& sName) {
    const Game* pGame = FindGame(sName);
    if (!pGame) {
        return false;
    }
    const uint32_t nId = pGame->nId; /* closing it takes it off the list */
    gaTickets.remove_if([nId](const Ticket& t) { return t.nGame == nId; });
    return od2_game_close(gpServer, nId) == OD2_OK;
}

bool KickEveryone() {
    gaTickets.clear();
    std::vector<std::string> aSeated; /* a leave takes its seat from the map */
    for (const auto& tSeat : gaSeats) {
        aSeated.push_back(tSeat.first);
    }
    for (const std::string& sName : aSeated) {
        od2_player_kick(gpServer, sName.c_str());
    }
    return gaSeats.empty();
}

bool CharacterBusy(const std::string& sCharacter) {
    DropExpired();
    const std::string sName = Lower(sCharacter);
    for (const Ticket& tTicket : gaTickets) {
        if (Lower(tTicket.sCharacter) == sName) {
            return true;
        }
    }
    return gaSeats.count(sName) != 0;
}

bool SharedStashHeld(const std::string& sAccount, int nKind) {
    const std::string sLower = Lower(sAccount);
    for (const auto& t : gaPages) {
        if (t.second.bShared && t.second.nKind == nKind && t.second.sAccount == sLower) {
            return true;
        }
    }
    return false;
}

int RunServer(const Config& tConfig) {
    od2_server_config tServer;
    od2_server_config_init(&tServer);
    tServer.data_dir = tConfig.sMpq.empty() ? nullptr : tConfig.sMpq.c_str();
    tServer.listen_address = tConfig.sListen.c_str();
    /* The engine sees a proxy's players as one address: the proxy limits each instead. */
    tServer.connections_per_ip = tConfig.aTrustedProxies.empty() ? tConfig.nMaxPerIp : -1;
    tServer.log = &OnLog;

    od2_realm_callbacks tRealm;
    memset(&tRealm, 0, sizeof(tRealm));
    tRealm.validate_join = &ValidateJoin;
    tRealm.release_stale_seat = &ReleaseStaleSeat;
    tRealm.load_character = &LoadCharacter;
    tRealm.save_character = &SaveCharacter;
    tRealm.on_player_enter = &OnEnter;
    tRealm.on_player_leave = &OnLeave;
    tRealm.release_character = &OnRelease;
    tRealm.on_join_refused = &OnRefused;
    tRealm.on_game_close = &OnClose;
    tRealm.on_tick = &OnTick;
    tRealm.save_character_with_pages = &SaveCharacterPages;
    tServer.stash_pages = Rules().bStashPages;
    tServer.stash_own_max = Rules().nStashOwn;
    tServer.stash_shared_max = Rules().nStashShared;
    tServer.auto_gold = Rules().bAutoGold;
    tServer.ladder_items = Rules().bLadderItems;
    tServer.pandemonium_event = Rules().bPandemonium;
    tServer.immunity_charms = Rules().bImmunityCharms;
    tServer.terror_zones = Rules().bTerrorZones;
    tServer.tall_view = Rules().bTallView;

    od2_result nResult = od2_server_create(&tServer, &tRealm, &gpServer);
    if (nResult == OD2_OK) {
        nResult = od2_server_run(gpServer);
        od2_server_destroy(gpServer);
        gpServer = nullptr;
    }
    if (nResult != OD2_OK) {
        Log("game server: %s", od2_result_string(nResult));
    }
    return nResult != OD2_OK;
}

}  // namespace Realm
