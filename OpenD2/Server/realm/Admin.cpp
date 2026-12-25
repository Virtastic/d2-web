/*
 * The host's own channel into a running realm: a Unix socket, which only what shares its folder
 * can open (selfhost/compose.yaml: the web server, whose admin page asks the host for a secret).
 * Off unless --admin names it.
 *
 * One request for each connection, a line of words between spaces, each percent-encoded:
 *
 *   state                              who is online, the games, the news
 *   accounts <from> <query> <banned>   50 accounts from the one numbered <from>; a query is part of
 *                                      an account's name or a character's whole one; banned: 0 or 1
 *   reset <account>                    a one-time code, as d2realm --reset-password gives
 *   kick <account>
 *   ban <account> <address>            address: 1 bans where they are connected from as well
 *   unban <account>
 *   delete <account>                   with its characters, for good
 *   news <text>                        motd.txt; empty removes it
 *   backup                             the data folder, as a tar file
 *
 * The answer is JSON (but for backup), then the connection closes. {"error":"..."} is for the host
 * to read. It all runs on the server's thread, from its tick, and never waits.
 */
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <time.h>
#include <unistd.h>

#include <algorithm>
#include <list>

#include "Account.h"
#include "Admin.h"
#include "Games.h"
#include "Realm.h"
#include "Store.h"

namespace Realm {

namespace {

constexpr size_t kMaxRequest = 4096;
constexpr size_t kMaxCallers = 8;
constexpr int64_t kSilentMs = 10 * 1000;  /* for a line */
constexpr int64_t kStalledMs = 60 * 1000; /* for taking more of the answer */
constexpr size_t kPage = 50;
constexpr size_t kAhead = 256 * 1024;   /* of a backup, held for a caller to take */
constexpr int kFilesATick = 32;

struct Caller {
    int nFd;
    int64_t nMovedMs; /* when it last sent or took something */
    std::string sIn, sOut;
    bool bAnswered = false;
    bool bBackup = false;
    std::vector<std::string> aFiles; /* still to go into the backup, the next one last */
};

int gnListener = -1;
std::string gsPath;
std::list<Caller> gaCallers;

/* A JSON string. Bytes past ASCII, which a game's name may have, go as Latin-1. */
std::string Quote(const std::string& s) {
    std::string r = "\"";
    for (char c : s) {
        const uint8_t n = (uint8_t)c;
        if (n < 0x20 || n >= 0x7f || c == '"' || c == '\\') {
            char sz[8];
            snprintf(sz, sizeof(sz), "\\u%04x", n);
            r += sz;
        } else {
            r += c;
        }
    }
    return r + "\"";
}

const char* Bool(bool b) { return b ? "true" : "false"; }

std::string Error(const std::string& sWhat) { return "{\"error\":" + Quote(sWhat) + "}"; }

std::vector<std::string> Words(const std::string& sLine) {
    std::vector<std::string> aWords(1);
    auto Hex = [](char c) { return c >= '0' && c <= '9' ? c - '0' : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1; };
    for (size_t i = 0; i < sLine.size(); i++) {
        if (sLine[i] == ' ') {
            aWords.emplace_back();
        } else if (sLine[i] == '%' && i + 2 < sLine.size() && Hex(sLine[i + 1]) >= 0 && Hex(sLine[i + 2]) >= 0) {
            aWords.back() += (char)(Hex(sLine[i + 1]) << 4 | Hex(sLine[i + 2]));
            i += 2;
        } else {
            aWords.back() += sLine[i];
        }
    }
    return aWords;
}

/* The logon an account has now, or null. */
Conn* LogonOf(const std::string& sAccount) {
    for (Conn& tConn : Connections()) {
        if (tConn.eService == SERVICE_BNCS && !tConn.bDead && Lower(tConn.sAccount) == Lower(sAccount)) {
            return &tConn;
        }
    }
    return nullptr;
}

/* A character as the save's header has it; empty when there is none. */
std::string Character(const std::string& sAccount, const std::string& sName) {
    std::vector<uint8_t> a;
    if (!LoadCharacterSave(sAccount, sName, a)) {
        return std::string();
    }
    return "{\"name\":" + Quote(sName) + ",\"class\":" + std::to_string(a[0x28]) + ",\"level\":" +
        std::to_string(a[0x2b] ? a[0x2b] : 1) + ",\"hardcore\":" + Bool(a[0x24] & 0x04) + ",\"died\":" +
        Bool(a[0x24] & 0x08) + ",\"expansion\":" + Bool(a[0x24] & 0x20) + ",\"ladder\":" + Bool(a[0x24] & 0x40) + "}";
}

std::string State() {
    std::string sOnline, sGames;
    for (const Conn& tConn : Connections()) {
        if (tConn.eService != SERVICE_BNCS || tConn.bDead || tConn.sAccount.empty()) {
            continue;
        }
        bool bPrivate = false;
        const std::string sCharacter = tConn.sCharacter.empty() ? "" : Character(tConn.sAccount, tConn.sCharacter);
        const std::string sGame = tConn.sCharacter.empty() ? "" : GameOf(tConn.sCharacter, bPrivate);
        sOnline += (sOnline.empty() ? "" : ",") + ("{\"account\":" + Quote(tConn.sAccount)) + ",\"address\":" +
            Quote(tConn.sIp) + ",\"character\":" + (sCharacter.empty() ? "null" : sCharacter) + ",\"channel\":" +
            Quote(tConn.sChannel) + ",\"game\":" + Quote(sGame) + ",\"seconds\":" +
            std::to_string((NowMs() - tConn.nOpenedMs) / 1000) + "}";
    }
    for (const GameView& tGame : AllGames()) {
        std::string sPlayers;
        for (const GamePlayer& tPlayer : tGame.aPlayers) {
            sPlayers += (sPlayers.empty() ? "" : ",") + ("{\"name\":" + Quote(tPlayer.sName)) + ",\"account\":" +
                Quote(OwnerOf(tPlayer.sName)) + ",\"class\":" +
                std::to_string(tPlayer.nClass) + ",\"level\":" + std::to_string(tPlayer.nLevel) + "}";
        }
        sGames += (sGames.empty() ? "" : ",") + ("{\"name\":" + Quote(tGame.sName)) + ",\"description\":" +
            Quote(tGame.sDescription) + ",\"difficulty\":" + std::to_string(tGame.nDifficulty) + ",\"private\":" +
            Bool(tGame.bPrivate) + ",\"hardcore\":" + Bool(tGame.nStatus & 0x04) + ",\"expansion\":" +
            Bool(tGame.nStatus & 0x20) + ",\"ladder\":" + Bool(tGame.nStatus & 0x40) + ",\"max\":" +
            std::to_string(tGame.nMaxPlayers) + ",\"seconds\":" + std::to_string(tGame.nSeconds) + ",\"players\":[" +
            sPlayers + "]}";
    }
    return "{\"online\":[" + sOnline + "],\"games\":[" + sGames + "],\"news\":" + Quote(ReadHostFile("motd.txt")) + "}";
}

std::string Accounts(size_t nFrom, const std::string& sQuery, bool bBanned) {
    const std::string sPart = Lower(sQuery);
    const std::string sOwner = OwnerOf(sQuery);
    std::vector<std::string> aFound = ListAccounts();
    const size_t nAll = aFound.size();
    aFound.erase(std::remove_if(aFound.begin(), aFound.end(), [&](const std::string& s) {
        return (s.find(sPart) == std::string::npos && s != sOwner) || (bBanned && !Banned(s));
    }), aFound.end());
    std::string sList;
    for (size_t i = nFrom; i < aFound.size() && i - nFrom < kPage; i++) {
        std::string sCharacters;
        for (const std::string& sName : ListCharacters(aFound[i])) {
            const std::string s = Character(aFound[i], sName);
            sCharacters += (sCharacters.empty() || s.empty() ? "" : ",") + s;
        }
        sList += (sList.empty() ? "" : ",") + ("{\"name\":" + Quote(aFound[i])) + ",\"online\":" +
            Bool(LogonOf(aFound[i]) != nullptr) + ",\"banned\":" + Bool(Banned(aFound[i])) + ",\"played\":" +
            std::to_string(LastPlayed(aFound[i])) + ",\"characters\":[" + sCharacters + "]}";
    }
    return "{\"all\":" + std::to_string(nAll) + ",\"found\":" + std::to_string(aFound.size()) + ",\"from\":" +
        std::to_string(nFrom) + ",\"accounts\":[" + sList + "]}";
}

/* Ends an account's connections and takes its characters out of their games, saved as when a
   player leaves. False when it had none. */
bool Kick(const std::string& sAccount) {
    bool bAny = false;
    for (Conn& tConn : Connections()) {
        if (!tConn.bDead && !tConn.sAccount.empty() && Lower(tConn.sAccount) == Lower(sAccount)) {
            tConn.bDead = bAny = true;
        }
    }
    for (const std::string& sName : ListCharacters(sAccount)) {
        bAny = KickCharacter(sName) || bAny;
    }
    return bAny;
}

/* A file's place in a tar archive (POSIX ustar): its header, its bytes, and zeros to a whole
   block. A folder's name ends with a slash. */
void TarEntry(std::string& sOut, const std::string& sName, const std::string& sData, int64_t nTime) {
    if (sName.size() > 100) {
        Log("admin: %s is not in the backup: its name is too long", sName.c_str());
        return; /* not one of the realm's own */
    }
    char a[512] = {0};
    const bool bFolder = !sName.empty() && sName.back() == '/';
    memcpy(a, sName.data(), sName.size());
    snprintf(a + 100, 8, "%07o", bFolder ? 0700 : 0600);
    snprintf(a + 108, 8, "%07o", (unsigned)getuid() & 07777777);
    snprintf(a + 116, 8, "%07o", (unsigned)getgid() & 07777777);
    snprintf(a + 124, 12, "%011llo", (unsigned long long)sData.size());
    snprintf(a + 136, 12, "%011llo", (unsigned long long)nTime);
    memset(a + 148, ' ', 8);
    a[156] = bFolder ? '5' : '0';
    memcpy(a + 257, "ustar", 6);
    memcpy(a + 263, "00", 2);
    unsigned nSum = 0;
    for (char c : a) {
        nSum += (uint8_t)c;
    }
    snprintf(a + 148, 8, "%06o", nSum);
    sOut.append(a, sizeof(a));
    sOut += sData;
    sOut.append((512 - sData.size() % 512) % 512, '\0');
}

std::string Answer(const std::vector<std::string>& a) {
    const std::string& sWhat = a[0];
    if (sWhat == "state" && a.size() == 1) {
        return State();
    }
    if (sWhat == "accounts" && a.size() == 4) {
        return Accounts(strtoul(a[1].c_str(), nullptr, 10), a[2], a[3] == "1");
    }
    if (sWhat == "news" && a.size() == 2) {
        const bool bOk = a[1].size() <= 500 && WriteHostFile("motd.txt", a[1]);
        Log("admin: news %s", bOk ? "changed" : "not changed");
        return bOk ? "{}" : Error("The news could not be written.");
    }
    if (a.size() < 2) {
        return Error("The realm did not understand.");
    }
    const std::string& sAccount = a[1];
    uint8_t aSalt[32], aVerifier[32];
    if (!LoadAccount(sAccount, aSalt, aVerifier)) {
        return Error("There is no such account.");
    }
    if (sWhat == "reset" && a.size() == 2) {
        const std::string sCode = IssueReset(sAccount);
        Log("admin: reset code for %s", sAccount.c_str());
        return sCode.empty() ? Error("The code could not be written.") : "{\"code\":" + Quote(sCode) + "}";
    }
    if (sWhat == "kick" && a.size() == 2) {
        const bool bAny = Kick(sAccount);
        Log("admin: kicked %s", sAccount.c_str());
        return std::string("{\"kicked\":") + Bool(bAny) + "}";
    }
    if (sWhat == "ban" && a.size() == 3) {
        const Conn* pLogon = LogonOf(sAccount);
        const std::string sAddress = a[2] == "1" && pLogon ? pLogon->sIp : std::string();
        if (!Ban(sAccount, sAddress)) {
            return Error("The ban could not be written.");
        }
        Kick(sAccount);
        Log("admin: banned %s%s%s", sAccount.c_str(), sAddress.empty() ? "" : " and ", sAddress.c_str());
        return std::string("{\"address\":") + Bool(!sAddress.empty()) + "}";
    }
    if (sWhat == "unban" && a.size() == 2) {
        const bool bOk = Unban(sAccount);
        Log("admin: %s is %s banned", sAccount.c_str(), bOk ? "no longer" : "still");
        return bOk ? "{}" : Error("The ban could not be removed.");
    }
    if (sWhat == "delete" && a.size() == 2) {
        Kick(sAccount);
        /* A game stores a character as it leaves, a moment after it was told to go. */
        for (const std::string& sName : ListCharacters(sAccount)) {
            if (CharacterBusy(sName)) {
                return "{\"busy\":true}";
            }
        }
        const bool bOk = Unban(sAccount) && DeleteAccount(sAccount);
        Log("admin: account %s %s", sAccount.c_str(), bOk ? "deleted" : "NOT deleted");
        return bOk ? "{}" : Error("Not all of the account could be deleted.");
    }
    return Error("The realm did not understand.");
}

void Take(Caller& tCaller) {
    char a[1024];
    for (ssize_t n; (n = recv(tCaller.nFd, a, sizeof(a), 0)) != 0;) {
        if (n < 0) {
            if (errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR) {
                tCaller.bAnswered = true;
            }
            return;
        }
        tCaller.nMovedMs = NowMs();
        tCaller.sIn.append(a, (size_t)n);
        const size_t nEnd = tCaller.sIn.find('\n');
        if (nEnd == std::string::npos && tCaller.sIn.size() <= kMaxRequest) {
            continue;
        }
        tCaller.bAnswered = true;
        const std::string sLine = tCaller.sIn.substr(0, nEnd);
        if (nEnd == std::string::npos || nEnd > kMaxRequest) {
            tCaller.sOut = Error("The request is too long.");
        } else if (sLine == "backup") {
            tCaller.bBackup = true;
            tCaller.aFiles = DataFiles();
            std::reverse(tCaller.aFiles.begin(), tCaller.aFiles.end());
            Log("admin: backup of %zu files", tCaller.aFiles.size());
        } else {
            tCaller.sOut = Answer(Words(sLine));
        }
        return;
    }
    tCaller.bAnswered = true; /* gone before its line was whole */
}

/* The next files of a backup, a few at each tick so that no game waits for the disk. */
void MoreBackup(Caller& tCaller) {
    for (int i = 0; i < kFilesATick && !tCaller.aFiles.empty() && tCaller.sOut.size() < kAhead; i++) {
        std::string sData;
        int64_t nTime = 0;
        if (ReadDataFile(tCaller.aFiles.back(), sData, nTime)) { /* or deleted meanwhile */
            TarEntry(tCaller.sOut, tCaller.aFiles.back(), sData, nTime);
        }
        tCaller.aFiles.pop_back();
    }
    if (tCaller.aFiles.empty()) {
        tCaller.sOut.append(1024, '\0'); /* the end of the archive: without it, it is cut short */
        tCaller.bBackup = false;
    }
}

}  // namespace

void OpenAdmin(const std::string& sPath) {
    sockaddr_un tAddr = {};
    tAddr.sun_family = AF_UNIX;
    if (sPath.empty() || sPath.size() >= sizeof(tAddr.sun_path)) {
        return;
    }
    memcpy(tAddr.sun_path, sPath.c_str(), sPath.size());
    /* What a realm that was killed left there. */
    unlink(sPath.c_str());
    const mode_t nMask = umask(0177);
    gnListener = socket(AF_UNIX, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0);
    const bool bOk = gnListener >= 0 && !bind(gnListener, (sockaddr*)&tAddr, sizeof(tAddr)) && !listen(gnListener, 8);
    const int nError = errno;
    umask(nMask);
    if (!bOk) {
        /* The players' realm is worth more than the host's page. */
        Log("no admin channel at %s: %s", sPath.c_str(), strerror(nError));
        if (gnListener >= 0) {
            close(gnListener);
        }
        gnListener = -1;
        return;
    }
    gsPath = sPath;
}

void PollAdmin() {
    if (gnListener < 0) {
        return;
    }
    while (gaCallers.size() < kMaxCallers) {
        const int nFd = accept4(gnListener, nullptr, nullptr, SOCK_NONBLOCK | SOCK_CLOEXEC);
        if (nFd < 0) {
            break;
        }
        gaCallers.emplace_back();
        gaCallers.back().nFd = nFd;
        gaCallers.back().nMovedMs = NowMs();
    }
    for (auto it = gaCallers.begin(); it != gaCallers.end();) {
        Caller& tCaller = *it;
        if (!tCaller.bAnswered) {
            Take(tCaller);
        }
        if (tCaller.bBackup) {
            MoreBackup(tCaller);
        }
        bool bGone = false;
        while (!tCaller.sOut.empty()) {
            const ssize_t n = send(tCaller.nFd, tCaller.sOut.data(), tCaller.sOut.size(), MSG_NOSIGNAL);
            if (n <= 0) {
                bGone = n < 0 && errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR;
                break;
            }
            tCaller.sOut.erase(0, (size_t)n);
            tCaller.nMovedMs = NowMs();
        }
        const bool bDone = tCaller.bAnswered && tCaller.sOut.empty() && !tCaller.bBackup;
        if (bDone || bGone || NowMs() - tCaller.nMovedMs > (tCaller.bAnswered ? kStalledMs : kSilentMs)) {
            close(tCaller.nFd);
            it = gaCallers.erase(it);
        } else {
            ++it;
        }
    }
}

void CloseAdmin() {
    for (Caller& tCaller : gaCallers) {
        close(tCaller.nFd);
    }
    gaCallers.clear();
    if (gnListener >= 0) {
        close(gnListener);
        unlink(gsPath.c_str());
        gnListener = -1;
    }
}

}  // namespace Realm
