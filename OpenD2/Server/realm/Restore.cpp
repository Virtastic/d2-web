/*
 * Putting a backup back. The tar is unpacked into <data>/.restore/new as it arrives, a little at
 * each tick. Only when all of it is here and right are the players it touches put out. Once their
 * characters are stored the realm says {"ready":true} and lets nobody back until the caller says
 * "go" (in between it takes a backup of what is there now). Then the folders change places:
 *
 *   .restore/journal   "out" or "in", then a line "o <path>" or "i <path>" each
 *   out                every o path moves to .restore/old
 *   in                 every i path moves from .restore/new to where it belongs
 *
 * Every move is a rename and the journal says which half is under way, so a realm that is killed
 * does the rest when it starts again. Without a journal nothing of the data has moved.
 */
#include "Restore.h"

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <unistd.h>

#include <algorithm>

#include "Account.h"
#include "AdminParts.h"
#include "Games.h"
#include "Realm.h"
#include "Store.h"
#include "Source/D2Game/Player/StashFile.h"

namespace Realm {

namespace {

constexpr uint64_t kMaxTar = 1024ull * 1024 * 1024;
constexpr uint64_t kMaxFile = 16 * 1024 * 1024;
constexpr uint64_t kSpare = 64 * 1024 * 1024; /* left free on the disk */
constexpr size_t kReadATick = 1024 * 1024;
constexpr int kFilesATick = 64;
constexpr int kDepth = 6;
constexpr int64_t kStalledMs = 60 * 1000;    /* without a byte of the file */
constexpr int64_t kSettleMs = 60 * 1000;     /* for the characters to be stored */
constexpr int64_t kGoMs = 30 * 60 * 1000;    /* for the caller's own backup */

bool Component(const std::string& s) {
    if (s.empty() || s.size() > 64 || s[0] == '.') {
        return false;
    }
    for (char c : s) {
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '.' || c == '-' || c == '_')) {
            return false;
        }
    }
    return true;
}

bool Ends(const std::string& s, const char* szEnd) {
    const size_t n = strlen(szEnd);
    return s.size() > n && !s.compare(s.size() - n, n, szEnd);
}

bool AccountWord(const std::string& s) { return ValidAccountName(s) && s == Lower(s); }
bool CharacterWord(const std::string& s) { return ValidCharacterName(s) && s == Lower(s); }

bool Exists(const std::string& sPath) {
    struct stat t;
    return !lstat(sPath.c_str(), &t);
}

std::vector<std::string> Names(const std::string& sFolder) {
    std::vector<std::string> aNames;
    DIR* pFolder = opendir(sFolder.c_str());
    if (!pFolder) {
        return aNames;
    }
    while (dirent* pEntry = readdir(pFolder)) {
        const std::string s = pEntry->d_name;
        if (s != "." && s != "..") {
            aNames.push_back(s);
        }
    }
    closedir(pFolder);
    std::sort(aNames.begin(), aNames.end());
    return aNames;
}

void RemoveTree(const std::string& sPath) {
    struct stat t;
    if (lstat(sPath.c_str(), &t)) {
        return;
    }
    if (S_ISDIR(t.st_mode)) {
        for (const std::string& s : Names(sPath)) {
            RemoveTree(sPath + "/" + s);
        }
        rmdir(sPath.c_str());
    } else {
        unlink(sPath.c_str());
    }
}

/* The folders of sPath below sRoot; its last part too when it ends with a slash. */
bool MakeFolders(const std::string& sRoot, const std::string& sPath) {
    for (size_t i = sPath.find('/'); i != std::string::npos; i = sPath.find('/', i + 1)) {
        if (mkdir((sRoot + "/" + sPath.substr(0, i)).c_str(), 0700) && errno != EEXIST) {
            return false;
        }
    }
    return true;
}

bool WriteNewFile(const std::string& sPath, const char* pData, size_t nSize, int64_t nTime, bool bSync) {
    const int nFd = open(sPath.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0600);
    if (nFd < 0) {
        return false;
    }
    bool bOk = write(nFd, pData, nSize) == (ssize_t)nSize;
    if (nTime) {
        const timespec aTimes[2] = {{(time_t)nTime, 0}, {(time_t)nTime, 0}};
        futimens(nFd, aTimes);
    }
    bOk = (!bSync || !fsync(nFd)) && bOk;
    return !close(nFd) && bOk;
}

void Sync(const std::string& sPath, bool bAll) {
    const int nFd = open(sPath.c_str(), O_RDONLY | O_CLOEXEC);
    if (nFd >= 0) {
        if (bAll) {
            syncfs(nFd);
        } else {
            fsync(nFd);
        }
        close(nFd);
    }
}

bool WriteJournal(const std::string& sData, const char* szPhase, const std::string& sMoves) {
    const std::string sFolder = sData + "/.restore";
    const std::string sText = std::string(szPhase) + "\n" + sMoves;
    unlink((sFolder + "/journal.new").c_str());
    if (!WriteNewFile(sFolder + "/journal.new", sText.data(), sText.size(), 0, true) ||
        rename((sFolder + "/journal.new").c_str(), (sFolder + "/journal").c_str())) {
        return false;
    }
    Sync(sFolder, false);
    return true;
}

bool Move(const std::string& sFromRoot, const std::string& sToRoot, const std::string& sPath) {
    const std::string sFrom = sFromRoot + "/" + sPath;
    if (!Exists(sFrom)) {
        return true; /* moved already */
    }
    if (!MakeFolders(sToRoot, sPath) || rename(sFrom.c_str(), (sToRoot + "/" + sPath).c_str())) {
        Log("restore: cannot move %s: %s", sPath.c_str(), strerror(errno));
        return false;
    }
    return true;
}

/* Does what the journal says is left to do. */
bool RunJournal(const std::string& sData) {
    const std::string sFolder = sData + "/.restore";
    const int nFd = open((sFolder + "/journal").c_str(), O_RDONLY | O_CLOEXEC);
    if (nFd < 0) {
        return false;
    }
    std::string s;
    char a[4096];
    for (ssize_t n; (n = read(nFd, a, sizeof(a))) > 0;) {
        s.append(a, (size_t)n);
    }
    close(nFd);
    std::vector<std::string> aOut, aIn;
    const std::string sPhase = s.substr(0, s.find('\n'));
    for (size_t i = sPhase.size() + 1, nEnd; (nEnd = s.find('\n', i)) != std::string::npos; i = nEnd + 1) {
        (s[i] == 'o' ? aOut : aIn).push_back(s.substr(i + 2, nEnd - i - 2));
    }
    if (sPhase == "out") {
        if (mkdir((sFolder + "/old").c_str(), 0700) && errno != EEXIST) {
            return false;
        }
        for (const std::string& sPath : aOut) {
            if (!Move(sData, sFolder + "/old", sPath)) {
                return false;
            }
        }
        Sync(sData, true);
        if (!WriteJournal(sData, "in", s.substr(sPhase.size() + 1))) {
            return false;
        }
    } else if (sPhase != "in") {
        return false;
    }
    for (const std::string& sPath : aIn) {
        if (!Move(sFolder + "/new", sData, sPath)) {
            return false;
        }
    }
    Sync(sData, true);
    if (unlink((sFolder + "/journal").c_str())) {
        return false;
    }
    Sync(sFolder, false);
    return true;
}

}  // namespace

bool DataPath(const std::string& sPath, uint64_t nSize) {
    const bool bFolder = !sPath.empty() && sPath.back() == '/';
    if (sPath.empty() || sPath.size() > 100 || nSize > kMaxFile || (bFolder && nSize)) {
        return false;
    }
    std::vector<std::string> a(1);
    for (size_t i = 0; i < sPath.size() - bFolder; i++) {
        if (sPath[i] == '/') {
            a.emplace_back();
        } else {
            a.back() += sPath[i];
        }
    }
    if (a.size() > kDepth || !std::all_of(a.begin(), a.end(), Component) || (!bFolder && Ends(a.back(), ".new"))) {
        return false;
    }
    const std::string& sTop = a[0];
    if (sTop == "accounts") {
        if (a.size() == 1 || bFolder || a.size() > 2) {
            return a.size() == 1 && bFolder;
        }
        const size_t nDot = a[1].find('.');
        if (nDot == std::string::npos || !AccountWord(a[1].substr(0, nDot))) {
            return false;
        }
        const std::string sWhat = a[1].substr(nDot + 1);
        return !sWhat.empty() && sWhat.size() <= 16 &&
            std::all_of(sWhat.begin(), sWhat.end(), [](char c) { return c >= 'a' && c <= 'z'; }) && nSize <= 4096;
    }
    if (sTop == "chars") {
        if (bFolder) {
            return a.size() == 1 || (a.size() == 2 && AccountWord(a[1]));
        }
        if (a.size() != 3 || !AccountWord(a[1])) {
            return false;
        }
        if (SharedStashName(a[2])) {
            return nSize <= D2Game::PLAYER::StashFile::kFileBytesMax;
        }
        const bool bPages = Ends(a[2], ".d2x");
        return (bPages || Ends(a[2], ".d2s")) && CharacterWord(a[2].substr(0, a[2].size() - 4)) &&
            nSize <= (bPages ? D2Game::PLAYER::StashFile::kFileBytesMax : 8192);
    }
    if (sTop == "names") {
        return bFolder ? a.size() == 1 : a.size() == 2 && CharacterWord(a[1]) && nSize <= 15;
    }
    if (sTop == "bin" || sTop == "seasons") {
        return bFolder || a.size() > 1;
    }
    /* The host's own files: motd.txt, banned-addresses, channels, rules. */
    return !bFolder && a.size() == 1 && nSize <= 1024 * 1024;
}

bool RestoreRecover(const std::string& sData) {
    const std::string sFolder = sData + "/.restore";
    if (Exists(sFolder + "/journal")) {
        Log("restore: finishing what was under way");
        if (!RunJournal(sData)) {
            Log("restore: the data in %s is between two states and cannot be made whole", sData.c_str());
            return false;
        }
    }
    RemoveTree(sFolder);
    return true;
}

class Restore {
public:
    enum Phase { RECEIVE, SETTLE, READY };

    std::string sData, sFolder, sAccount; /* sAccount: empty for everything */
    Phase ePhase = RECEIVE;
    uint64_t nLeft = 0;
    std::string sIn, sError;
    /* The entry whose bytes are expected. */
    std::string sName;
    uint64_t nSize = 0;
    int64_t nTime = 0;
    bool bFile = false;
    int nZeros = 0;
    bool bAccounts = false;
    size_t nFiles = 0;
    int64_t nSinceMs = 0;
    bool bOwns = false; /* of the folder, and the only one running */

    ~Restore();

    void Parse(int& nBudget);
    void Header(const uint8_t* a);
    /* Why the account cannot be put back, or empty. */
    std::string Refusal() const;
    bool Hold();
    std::string Swap();
};

namespace {

bool gbRunning = false;

/* The characters of an account in a folder of data. */
std::vector<std::string> Saves(const std::string& sRoot, const std::string& sAccount) {
    std::vector<std::string> aNames;
    for (const std::string& s : Names(sRoot + "/chars/" + sAccount)) {
        if (Ends(s, ".d2s") && CharacterWord(s.substr(0, s.size() - 4))) {
            aNames.push_back(s.substr(0, s.size() - 4));
        }
    }
    return aNames;
}

}  // namespace

Restore::~Restore() {
    if (bOwns) {
        gbRunning = false;
        if (!Exists(sFolder + "/journal")) {
            RemoveTree(sFolder);
        }
    }
}

void Restore::Header(const uint8_t* a) {
    auto Octal = [a](size_t nAt, size_t nWidth, uint64_t& nValue) {
        nValue = 0;
        size_t i = 0;
        for (; i < nWidth && a[nAt + i] >= '0' && a[nAt + i] <= '7'; i++) {
            nValue = nValue * 8 + (a[nAt + i] - '0');
        }
        return i && (i == nWidth || a[nAt + i] == 0 || a[nAt + i] == ' ');
    };
    uint64_t nSum = 0, nSaid = 0, nWritten = 0;
    for (size_t i = 0; i < 512; i++) {
        nSum += i >= 148 && i < 156 ? ' ' : a[i];
    }
    sName.assign((const char*)a, strnlen((const char*)a, 100));
    const char cType = (char)a[156];
    if (!Octal(148, 8, nSaid) || nSaid != nSum || memcmp(a + 257, "ustar", 5) || a[345] || !Octal(124, 12, nSize) ||
        !Octal(136, 12, nWritten)) {
        sError = "The file is damaged, or it is not one of this server's backups.";
        return;
    }
    nTime = (int64_t)nWritten;
    const bool bSlash = !sName.empty() && sName.back() == '/';
    if ((cType == '5' ? !bSlash : (cType != '0' && cType != 0) || bSlash) || !DataPath(sName, nSize)) {
        sError = "The file holds something the realm never writes. Nothing was changed.";
        return;
    }
    if (cType == '5') {
        if (!MakeFolders(sFolder + "/new", sName)) {
            sError = "The backup could not be unpacked.";
        }
        bAccounts = bAccounts || sName == "accounts/";
    } else {
        bFile = true;
    }
}

void Restore::Parse(int& nBudget) {
    size_t nAt = 0;
    while (sError.empty() && nBudget > 0) {
        if (bFile) {
            const uint64_t nPadded = (nSize + 511) & ~511ull;
            if (sIn.size() - nAt < nPadded) {
                break;
            }
            const char* p = sIn.data() + nAt;
            const bool bName = !sName.compare(0, 6, "names/");
            /* The number of a season: 1 to 9999, as AdminSeason.cpp takes it, on a line of its own.
               The last one does not end, so no journal has it. */
            const bool bSeason = sName == "seasons/current" || sName == "seasons/journal";
            const size_t nDigits = bSeason ? std::find_if(p, p + nSize, [](char c) { return c < '0' || c > '9'; }) - p : 0;
            if (bSeason && (nDigits < 1 || nDigits > 4 || nDigits == nSize || p[nDigits] != '\n' || p[0] == '0' ||
                    (sName == "seasons/journal" && !strncmp(p, "9999\n", 5)))) {
                sError = "The file holds something the realm never writes. Nothing was changed.";
            } else if (bName && !std::all_of(p, p + nSize, [](char c) {
                    return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '_';
                })) {
                sError = "The file holds something the realm never writes. Nothing was changed.";
            } else if (!MakeFolders(sFolder + "/new", sName) ||
                !WriteNewFile(sFolder + "/new/" + sName, p, nSize, nTime, false)) {
                sError = "The backup could not be unpacked: it holds a file twice, or the disk is full.";
            }
            nAt += nPadded;
            bFile = false;
            nFiles++;
            nBudget--;
            continue;
        }
        if (sIn.size() - nAt < 512) {
            break;
        }
        const uint8_t* a = (const uint8_t*)sIn.data() + nAt;
        nAt += 512;
        if (std::all_of(a, a + 512, [](uint8_t c) { return !c; })) {
            nZeros++;
        } else if (nZeros) {
            sError = "The file goes on after its end.";
        } else {
            Header(a);
            nBudget--;
        }
    }
    sIn.erase(0, sError.empty() ? nAt : sIn.size());
}

std::string Restore::Refusal() const {
    if (sAccount.empty()) {
        return std::string();
    }
    const std::string sNew = sFolder + "/new";
    if (!Exists(sNew + "/accounts/" + sAccount + ".acct")) {
        return "The backup has no account named " + sAccount + ".";
    }
    for (const std::string& s : Saves(sNew, sAccount)) {
        const std::string sOwner = OwnerOf(s);
        if (!sOwner.empty() && sOwner != sAccount) {
            return "The character name " + s + " belongs to another account now. Nothing was changed.";
        }
    }
    return std::string();
}

/* Puts out whom the restore touches; true once none of their characters is in a game. */
bool Restore::Hold() {
    if (sAccount.empty()) {
        for (Conn& tConn : Connections()) {
            tConn.bDead = true;
        }
        return KickEveryone();
    }
    KickAccount(sAccount);
    for (const std::string& s : ListCharacters(sAccount)) {
        if (CharacterBusy(s)) {
            return false;
        }
    }
    return true;
}

std::string Restore::Swap() {
    const std::string sNew = sFolder + "/new";
    std::string sMoves;
    auto Out = [&](const std::string& s) { sMoves += "o " + s + "\n"; };
    auto In = [&](const std::string& s) { sMoves += "i " + s + "\n"; };
    if (sAccount.empty()) {
        for (const std::string& s : Names(sData)) {
            struct stat t; /* a socket or a link is nobody's data */
            if (s != ".restore" && s != "lost+found" && s.find('\n') == std::string::npos &&
                !lstat((sData + "/" + s).c_str(), &t) && (S_ISREG(t.st_mode) || S_ISDIR(t.st_mode))) {
                Out(s);
            }
        }
        for (const std::string& s : Names(sNew)) {
            In(s);
        }
    } else {
        const std::string sStart = sAccount + ".";
        for (const std::string& s : Names(sData + "/accounts")) {
            if (!s.compare(0, sStart.size(), sStart)) {
                Out("accounts/" + s);
            }
        }
        for (const std::string& s : Saves(sData, sAccount)) {
            if (OwnerOf(s) == sAccount) {
                Out("names/" + s);
            }
        }
        Out("chars/" + sAccount);
        for (const std::string& s : Names(sNew + "/accounts")) {
            if (!s.compare(0, sStart.size(), sStart)) {
                In("accounts/" + s);
            }
        }
        In("chars/" + sAccount);
        if (!LeaveEndedSeasonStash(".restore/new/chars/" + sAccount)) {
            return "The backup could not be unpacked. Nothing was changed.";
        }
        for (const std::string& s : Saves(sNew, sAccount)) {
            const std::string sPath = sNew + "/names/" + s;
            unlink(sPath.c_str());
            if (!LeaveEndedSeason(".restore/new/chars/" + sAccount + "/" + s + ".d2s") || !MakeFolders(sNew, "names/") ||
                !WriteNewFile(sPath, sAccount.data(), sAccount.size(), 0, false)) {
                return "The backup could not be unpacked. Nothing was changed.";
            }
            In("names/" + s);
        }
    }
    Sync(sData, true);
    if (!WriteJournal(sData, "out", sMoves)) {
        return "The restore could not be started. Nothing was changed.";
    }
    if (!RunJournal(sData)) {
        /* Neither the old nor the new: not a realm to play on. The next start does the rest. */
        Log("restore: stopping, to finish it at the next start");
        _exit(1);
    }
    MakeHostFolder("seasons"); /* a backup from before there were any has none */
    DataReplaced();
    if (!sAccount.empty() && !Banned(sAccount)) {
        Unban(sAccount); /* the addresses that went with a ban it no longer has */
    }
    return std::string();
}

std::shared_ptr<Restore> StartRestore(const std::vector<std::string>& a, std::string sAhead, std::string& sOut) {
    const bool bAccount = a[0] == "restore-account";
    char* pEnd = nullptr;
    const uint64_t nBytes = a.size() == (bAccount ? 3u : 2u) ? strtoull(a.back().c_str(), &pEnd, 10) : 0;
    if (!nBytes || *pEnd || nBytes > kMaxTar) {
        sOut = Error("The file is too large, or the request is not one the realm understands.");
        return nullptr;
    }
    auto p = std::make_shared<Restore>();
    p->sData = Settings().sData;
    p->sFolder = p->sData + "/.restore";
    p->nLeft = nBytes;
    p->sIn = std::move(sAhead);
    p->nSinceMs = NowMs();
    if (p->sIn.size() > nBytes) {
        p->sIn.resize((size_t)nBytes);
    }
    p->nLeft -= p->sIn.size();
    /* A request refused here still takes its file, so that the caller reads the answer. */
    if (bAccount && !ValidAccountName(a[1])) {
        p->sError = "There is no account of that name.";
    } else if (gbRunning) {
        p->sError = "Another restore is under way. Try again in a moment.";
    } else if (SeasonChanging() && !SeasonStuck()) {
        p->sError = "The season is ending. Try again when it has.";
    } else if (SeasonChanging() && bAccount) {
        p->sError = "The season cannot finish. Until it has, only a full backup can be restored.";
    } else {
        p->sAccount = bAccount ? Lower(a[1]) : "";
        gbRunning = p->bOwns = true;
        RemoveTree(p->sFolder);
        struct statvfs t;
        if (!statvfs(p->sData.c_str(), &t) && (uint64_t)t.f_bavail * t.f_frsize < nBytes + kSpare) {
            p->sError = "There is not enough room on the server's disk to restore this.";
        } else if (mkdir(p->sFolder.c_str(), 0700) || mkdir((p->sFolder + "/new").c_str(), 0700)) {
            p->sError = "The realm cannot write its data folder.";
        }
    }
    Log("restore: %llu bytes, %s%s", (unsigned long long)nBytes, bAccount ? "account " : "everything",
        bAccount ? p->sAccount.c_str() : "");
    return p;
}

bool RestoreRunning() { return gbRunning; }

bool StepRestore(Restore& t, int nFd, std::string& sOut) {
    auto Over = [&](const std::string& sWhat) {
        Log("restore: %s", sWhat.empty() ? "done" : sWhat.c_str());
        sOut += sWhat.empty() ? std::string("{\"restored\":true}") : Error(sWhat);
        return false;
    };
    static char a[64 * 1024];
    bool bGone = false;
    if (t.ePhase == Restore::RECEIVE) {
        int nBudget = kFilesATick;
        for (size_t nRead = 0; t.nLeft && nRead < kReadATick && nBudget > 0;) {
            const ssize_t n = recv(nFd, a, (size_t)std::min<uint64_t>(t.nLeft, sizeof(a)), 0);
            if (n <= 0) {
                bGone = !n || (errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR);
                break;
            }
            t.nSinceMs = NowMs();
            t.nLeft -= (uint64_t)n;
            nRead += (size_t)n;
            t.sIn.append(a, (size_t)n);
            t.Parse(nBudget);
        }
        t.Parse(nBudget);
        if (t.nLeft) {
            return bGone || NowMs() - t.nSinceMs > kStalledMs ? Over("The file did not arrive whole. Nothing was changed.")
                                                              : true;
        }
        if (nBudget <= 0) {
            return true; /* more of it next tick */
        }
        if (t.sError.empty() && (t.bFile || !t.sIn.empty() || t.nZeros < 2 || !t.bAccounts)) {
            t.sError = "The file is cut short, or it is not one of this server's backups. Nothing was changed.";
        }
        if (t.sError.empty()) {
            t.sError = t.Refusal();
        }
        if (!t.sError.empty()) {
            return Over(t.sError);
        }
        Log("restore: %zu files are here and right", t.nFiles);
        t.ePhase = Restore::SETTLE;
        t.nSinceMs = NowMs();
        return true;
    }
    std::string sGo;
    const ssize_t n = recv(nFd, a, sizeof(a), 0);
    if (n > 0) {
        sGo.assign(a, (size_t)n);
    }
    if (!n || (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR)) {
        return Over("The restore was given up. Nothing was changed.");
    }
    const bool bEmpty = t.Hold();
    if (t.ePhase == Restore::SETTLE) {
        if (bEmpty) {
            sOut += "{\"ready\":true}\n";
            t.ePhase = Restore::READY;
            t.nSinceMs = NowMs();
        } else if (NowMs() - t.nSinceMs > kSettleMs) {
            return Over("A character could not be taken out of its game. Nothing was changed.");
        }
        return true;
    }
    t.sIn += sGo;
    if (t.sIn.compare(0, 3, "go\n") || !bEmpty) {
        return NowMs() - t.nSinceMs > kGoMs || t.sIn.size() > 3 ? Over("The restore was given up. Nothing was changed.") : true;
    }
    std::string sWhy = t.Refusal();
    if (sWhy.empty()) {
        sWhy = t.Swap();
    }
    return Over(sWhy);
}

}  // namespace Realm
