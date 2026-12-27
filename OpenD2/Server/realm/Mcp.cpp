/*
 * d2realm's realm service. Every format is the 1.14d client's, from Source/D2MCPClient
 * (ToMCP.cpp sends, McpConnect.cpp receives). A frame is its length with itself, an id and
 * the body (Fog D2QSSocket MCPSend).
 */
#include <arpa/inet.h>
#include <string.h>

#include <map>

#include "Games.h"
#include "Realm.h"
#include "Rules.h"
#include "Store.h"

namespace Realm {

namespace {

constexpr int64_t kTicketMs = 60 * 1000;
constexpr uint32_t kResultNoCharacter = 0x46;
constexpr uint32_t kResultNameTaken = 0x14;
constexpr uint32_t kResultBadName = 0x15;

struct Ticket {
    uint32_t aWords[16];
    uint32_t nBncsConn;
    std::string sAccount;
    std::string sIp;
    int64_t nExpiresMs;
};

/* By BNCS connection: a second realm logon replaces the first. */
std::map<uint32_t, Ticket> gaTickets;

/* MCP_STARTUP (SendStartUp): cookie, status, two words, twelve words, the unique name. */
bool Startup(Conn& tConn, Reader& tBody) {
    uint32_t aWords[16];
    for (uint32_t& n : aWords) {
        n = tBody.U32();
    }
    tBody.Str(31);
    if (!tBody.Ok() || !tConn.sAccount.empty()) {
        return false;
    }
    Writer tReply;
    for (auto it = gaTickets.begin(); it != gaTickets.end(); ++it) {
        uint32_t nDiffer = 0;
        for (int i = 0; i < 16; i++) {
            nDiffer |= aWords[i] ^ it->second.aWords[i];
        }
        if (!nDiffer && it->second.sIp == tConn.sIp && NowMs() < it->second.nExpiresMs &&
            FindConn(it->second.nBncsConn)) {
            tConn.sAccount = it->second.sAccount;
            tConn.nBncsConn = it->second.nBncsConn;
            gaTickets.erase(it);
            tReply.U32(0);
            SendMcp(tConn, 0x01, tReply);
            Log("#%u %s on the realm", tConn.nId, tConn.sAccount.c_str());
            return true;
        }
    }
    LogRefused(tConn.sIp, "realm logon");
    tReply.U32(0x02);
    SendMcp(tConn, 0x01, tReply);
    tConn.bClosing = true;
    return true;
}

/* MCP_CHARLIST2 (SendCharList2 -> CharSel.cpp ParseRealmCharList): asked, total, sent, then
   for each an expiry time, the name and the portrait. MCP_CHARLIST is the same without the
   time. */
bool CharList(Conn& tConn, uint8_t nId, Reader& tBody) {
    uint32_t nAsked = tBody.U32();
    if (!tBody.Ok()) {
        return false;
    }
    std::vector<std::string> aNames = ListCharacters(tConn.sAccount);
    if (aNames.size() > (size_t)kMaxCharacters) {
        aNames.resize(kMaxCharacters);
    }
    if (nAsked < aNames.size()) {
        aNames.resize(nAsked);
    }
    Writer tReply;
    tReply.U16(kMaxCharacters).U32((uint32_t)aNames.size()).U16((uint32_t)aNames.size());
    for (const std::string& sName : aNames) {
        if (nId == 0x19) {
            tReply.U32(0x7fffffff); /* does not expire */
        }
        tReply.Str(sName).Str(CharacterPortrait(tConn.sAccount, sName));
    }
    SendMcp(tConn, nId, tReply);
    return true;
}

/* The character this logon plays from here on: on both of its connections. */
void Choose(Conn& tConn, const std::string& sName) {
    tConn.sCharacter = sName;
    if (Conn* pBncs = FindConn(tConn.nBncsConn)) {
        pBncs->sCharacter = sName;
    }
}

/* MCP_CHARLOGON (SendCharLogon): the name, answered with a result. */
bool CharLogon(Conn& tConn, Reader& tBody) {
    std::string sName = tBody.Str(31);
    if (!tBody.Ok()) {
        return false;
    }
    std::vector<uint8_t> aData;
    Writer tReply;
    if (FindConn(tConn.nBncsConn) && LoadCharacterSave(tConn.sAccount, sName, aData)) {
        Choose(tConn, sName);
        tReply.U32(0);
        Log("#%u %s plays %s", tConn.nId, tConn.sAccount.c_str(), sName.c_str());
    } else {
        tReply.U32(kResultNoCharacter);
    }
    SendMcp(tConn, 0x07, tReply);
    return true;
}

/* MCP_CHARCREATE (SendCharCreate2): class, flags, name, answered with a result. */
bool CharCreate(Conn& tConn, Reader& tBody) {
    uint32_t nClass = tBody.U32();
    uint32_t nFlags = tBody.U16();
    std::string sName = tBody.Str(31);
    if (!tBody.Ok()) {
        return false;
    }
    uint32_t nResult = kResultBadName;
    const RealmRules& tRules = Rules();
    /* A kind the rules take no new characters of: the client has words for a name that is taken
       and for one it could not make, and this is the second. */
    const bool bClosed = ((nFlags & 0x40) && !tRules.bLadderCharacters) ||
        ((nFlags & 0x04) && !tRules.bHardcoreCharacters) || (!(nFlags & 0x20) && !tRules.bClassicCharacters);
    if (!bClosed && ValidCharacterName(sName) && nClass <= 6 &&
        Allow("character " + Guesser(tConn.sIp), 30, 60 * 60 * 1000)) {
        StoreResult eResult = CreateCharacter(tConn.sAccount, sName, (int)nClass, nFlags);
        nResult = eResult == STORE_OK ? 0 : eResult == STORE_EXISTS ? kResultNameTaken : kResultBadName;
    }
    /* The client goes on to the lobby with its new character, with no logon of its own. */
    if (!nResult) {
        Choose(tConn, sName);
    }
    Log("#%u character %s class %u flags %x: %s", tConn.nId,
        ValidCharacterName(sName) ? sName.c_str() : "(bad name)", nClass, nFlags, nResult ? "not made" : "made");
    Writer tReply;
    tReply.U32(nResult);
    SendMcp(tConn, 0x02, tReply);
    return true;
}

/* MCP_CHARDELETE (SendCharDelete): request id, name; answered with the id and a result. */
bool CharDelete(Conn& tConn, Reader& tBody) {
    uint16_t nRequest = tBody.U16();
    std::string sName = tBody.Rest(31);
    if (!tBody.Ok()) {
        return false;
    }
    Writer tReply;
    bool bDone = !CharacterBusy(sName) && DeleteCharacter(tConn.sAccount, sName);
    tReply.U16(nRequest).U32(bDone ? 0 : 0x49);
    SendMcp(tConn, 0x0a, tReply);
    return true;
}

/* The ladder board. Its modes run overall and then the seven classes, in four blocks (ChatDlg.cpp
   sGetLadderFilterForTab). */
struct LadderBlock {
    uint32_t nFirst, nKind; /* 0x04 hardcore, 0x20 expansion */
};
const LadderBlock kLadderBlocks[] = {{0, 0x04}, {9, 0}, {0x13, 0x24}, {0x1b, 0x20}};
constexpr size_t kLadderPage = 16;

/* MCP_LADDERDATA (ReceiveLadderData): mode, total size, this part's size and offset, then the
   first rank, the count, the name field's size and the rows. All sizes zero: not on it. */
void SendLadder(Conn& tConn, uint8_t nMode, const std::vector<LadderRow>& aRows, size_t nStart) {
    Writer tData;
    if (nStart < aRows.size()) {
        const size_t nCount = aRows.size() - nStart < kLadderPage ? aRows.size() - nStart : kLadderPage;
        tData.U32((uint32_t)nStart).U32((uint32_t)nCount).U32(16);
        for (size_t i = nStart; i < nStart + nCount; i++) {
            char szName[16] = {0};
            strncpy(szName, aRows[i].sName.c_str(), sizeof(szName) - 1);
            tData.U32((uint32_t)aRows[i].nExperience).U32((uint32_t)(aRows[i].nExperience >> 32));
            tData.U32(aRows[i].nStats).Raw(szName, sizeof(szName));
        }
    }
    Writer tReply;
    tReply.U8(nMode).U16((uint32_t)tData.a.size()).U16((uint32_t)tData.a.size()).U16(0);
    tReply.Raw(tData.a.data(), tData.a.size());
    SendMcp(tConn, 0x11, tReply);
}

/* MCP_REQUESTLADDERDATA: mode, first rank. Past the last there is no answer: the board keeps
   its dashes, where an empty one would name somebody as not on the ladder. */
bool LadderData(Conn& tConn, Reader& tBody) {
    const uint8_t nMode = tBody.U8();
    const uint16_t nStart = tBody.U16();
    if (!tBody.Ok()) {
        return false;
    }
    for (const LadderBlock& tBlock : kLadderBlocks) {
        if (nMode >= tBlock.nFirst && nMode < tBlock.nFirst + 8) {
            const std::vector<LadderRow> aRows = Ladder(tBlock.nKind, (int)(nMode - tBlock.nFirst) - 1);
            if (nStart < aRows.size() && Allow("ladder " + std::to_string(tConn.nId), 30, 10 * 1000)) {
                SendLadder(tConn, nMode, aRows, nStart);
            }
        }
    }
    return true;
}

/* MCP_CHARRANK (SendCharRank): hardcore, expansion, a name. Answered with the page it is on. */
bool CharRank(Conn& tConn, Reader& tBody) {
    const uint32_t nKind = (tBody.U32() ? 0x04u : 0) | (tBody.U32() ? 0x20u : 0);
    const std::string sName = tBody.Str(31);
    if (!tBody.Ok()) {
        return false;
    }
    if (!Allow("ladder " + std::to_string(tConn.nId), 30, 10 * 1000)) {
        return true;
    }
    for (const LadderBlock& tBlock : kLadderBlocks) {
        if (tBlock.nKind == nKind) {
            const std::vector<LadderRow> aRows = Ladder(nKind, -1);
            size_t nRank = 0;
            while (nRank < aRows.size() && Lower(aRows[nRank].sName) != Lower(sName)) {
                nRank++;
            }
            SendLadder(tConn, (uint8_t)tBlock.nFirst, aRows,
                nRank < aRows.size() ? nRank - nRank % kLadderPage : aRows.size());
        }
    }
    return true;
}

/* MCP_CHARUPGRADE (SendCharUpgrade -> ReceiveCharUpgrade): the name, answered with a result,
   which the client waits for. */
bool CharUpgrade(Conn& tConn, Reader& tBody) {
    std::string sName = tBody.Str(31);
    if (!tBody.Ok()) {
        return false;
    }
    const bool bDone = !CharacterBusy(sName) && UpgradeCharacter(tConn.sAccount, sName);
    Log("#%u %s: %s to the expansion", tConn.nId, tConn.sAccount.c_str(), bDone ? "converted" : "not converted");
    Writer tReply;
    tReply.U32(bDone ? 0 : kResultNoCharacter);
    SendMcp(tConn, 0x18, tReply);
    return true;
}

/* MCP_CREATEGAME (SendCreateGame): request id, flags (difficulty in bits 12-14), a one, the
   level difference, the most players, then name, password, description. The answer
   (ReceiveCreateGame): request id, the game's token, a zero word, a result. */
bool GameCreate(Conn& tConn, Reader& tBody) {
    uint16_t nRequest = tBody.U16();
    uint32_t nFlags = tBody.U32();
    tBody.U8();
    GameParams tParams;
    tParams.nLevelDiff = tBody.U8();
    tParams.nMaxPlayers = tBody.U8();
    tParams.sName = tBody.Str(31);
    tParams.sPassword = tBody.Str(31);
    tParams.sDescription = tBody.Str(63);
    if (!tBody.Ok()) {
        return false;
    }
    tParams.nDifficulty = (nFlags >> 12) & 7;
    uint32_t nId = 0;
    std::string sWhy;
    uint32_t nResult = CreateGame(tConn, tParams, nId, &sWhy);
    Conn* pBncs = sWhy.empty() ? nullptr : FindConn(tConn.nBncsConn);
    if (pBncs) {
        Notice(*pBncs, sWhy);
    }
    Writer tReply;
    tReply.U16(nRequest).U16(nId).U16(0).U32(nResult);
    SendMcp(tConn, 0x03, tReply);
    return true;
}

/* MCP_JOINGAME (SendJoinGame): request id, name, password. The answer (ReceiveJoinGame):
   request id, the game's token, its server's address, the hash the game logon carries, a
   result. */
bool GameJoin(Conn& tConn, Reader& tBody) {
    uint16_t nRequest = tBody.U16();
    std::string sName = tBody.Str(31);
    std::string sPassword = tBody.Str(31);
    if (!tBody.Ok()) {
        return false;
    }
    uint32_t nId = 0, nHash = 0;
    uint32_t nResult = JoinGame(tConn, sName, sPassword, nId, nHash);
    uint8_t aIp[4] = {0};
    if (!nResult) {
        inet_pton(AF_INET, Settings().sPublicIp.c_str(), aIp);
    }
    Writer tReply;
    tReply.U16(nRequest).U32(nId).Raw(aIp, 4).U32(nHash).U32(nResult);
    SendMcp(tConn, 0x04, tReply);
    if (nResult) {
        Log("#%u %s not let into a game: %x", tConn.nId, tConn.sAccount.c_str(), nResult);
    }
    return true;
}

/* MCP_GAMEINFO (SendGameInfo -> ReceiveGameInfo), for the panel beside the game list: request id,
   token (-1: there is no such game), seconds it has run, the maker's level, the level
   difference, the most players, how many are in it, sixteen classes, sixteen levels, then the
   description and the players' names. */
bool GameInfo(Conn& tConn, Reader& tBody) {
    uint16_t nRequest = tBody.U16();
    std::string sName = tBody.Str(31);
    if (!tBody.Ok()) {
        return false;
    }
    GameDetails tGame;
    const bool bFound = DescribeGame(sName, tGame);
    const size_t nPlayers = tGame.aPlayers.size() < 16 ? tGame.aPlayers.size() : 16;
    Writer tReply;
    tReply.U16(nRequest).U32(bFound ? tGame.nId : 0xffffffffu).U32(tGame.nSeconds);
    tReply.U8(tGame.nMakerLevel).U8(tGame.nLevelDiff).U8(tGame.nMaxPlayers).U8((uint32_t)nPlayers);
    for (size_t i = 0; i < 16; i++) {
        tReply.U8(i < nPlayers ? tGame.aPlayers[i].nClass : 0);
    }
    for (size_t i = 0; i < 16; i++) {
        tReply.U8(i < nPlayers ? tGame.aPlayers[i].nLevel : 0);
    }
    tReply.Str(tGame.sDescription);
    for (size_t i = 0; i < nPlayers; i++) {
        tReply.Str(tGame.aPlayers[i].sName);
    }
    SendMcp(tConn, 0x06, tReply);
    return true;
}

/* MCP_GAMELIST (SendGameList -> ReceiveGameList): a packet for each game (request id, index,
   players, a token, name, description) and one with token -2, which draws the list. */
bool GameList(Conn& tConn, Reader& tBody) {
    uint16_t nRequest = tBody.U16();
    if (!tBody.Ok()) {
        return false;
    }
    for (const GameEntry& tGame : ListGames(tConn)) {
        Writer tReply;
        tReply.U16(nRequest).U32(tGame.nId).U8(tGame.nPlayers).U32(0).Str(tGame.sName).Str(tGame.sDescription);
        SendMcp(tConn, 0x05, tReply);
    }
    Writer tEnd;
    tEnd.U16(nRequest).U32(0).U8(0).U32(0xfffffffeu).Str("").Str("");
    SendMcp(tConn, 0x05, tEnd);
    return true;
}

}  // namespace

void IssueTicket(const Conn& tBncs, uint32_t aWords[16]) {
    RandomBytes(aWords, 16 * sizeof(uint32_t));
    aWords[1] = 0; /* the status word: the client takes the answer as a failure when short */
    for (auto it = gaTickets.begin(); it != gaTickets.end();) {
        it = NowMs() < it->second.nExpiresMs ? std::next(it) : gaTickets.erase(it);
    }
    Ticket& tTicket = gaTickets[tBncs.nId];
    memcpy(tTicket.aWords, aWords, sizeof(tTicket.aWords));
    tTicket.nBncsConn = tBncs.nId;
    tTicket.sAccount = tBncs.sAccount;
    tTicket.sIp = tBncs.sIp;
    tTicket.nExpiresMs = NowMs() + kTicketMs;
}

bool HandleMcp(Conn& tConn, uint8_t nId, Reader& tBody) {
    if (nId == 0x01) {
        return Startup(tConn, tBody);
    }
    if (tConn.sAccount.empty()) {
        return false;
    }
    switch (nId) {
        case 0x02:
            return CharCreate(tConn, tBody);
        case 0x03:
            return GameCreate(tConn, tBody);
        case 0x04:
            return GameJoin(tConn, tBody);
        case 0x05:
            return GameList(tConn, tBody);
        case 0x06:
            return GameInfo(tConn, tBody);
        case 0x07:
            return CharLogon(tConn, tBody);
        case 0x0a:
            return CharDelete(tConn, tBody);
        case 0x17:
        case 0x19:
            return CharList(tConn, nId, tBody);
        case 0x11:
            return LadderData(tConn, tBody);
        case 0x16:
            return CharRank(tConn, tBody);
        case 0x18:
            return CharUpgrade(tConn, tBody);
        case 0x12: {
            /* MCP_MOTD (SendMotd -> ReceiveMotd): a zero, then the text the lobby shows. */
            Writer tReply;
            tReply.U8(0).Str(Motd());
            SendMcp(tConn, 0x12, tReply);
            return true;
        }
    }
    Log("#%u mcp %02x ignored (%zu bytes)", tConn.nId, nId, tBody.Left());
    return true;
}

}  // namespace Realm
