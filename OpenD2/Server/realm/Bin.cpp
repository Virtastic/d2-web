/*
 * The bin of what the host deleted (Bin.h). Things are moved, not copied: a rename is whole or
 * not at all, and an account's characters go as one folder.
 */
#include "Bin.h"

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include <algorithm>

#include "Account.h"
#include "AdminParts.h"
#include "Realm.h"
#include "Store.h"

namespace Realm {

namespace {

constexpr int kExpireAtOnce = 20;

std::string Data(const std::string& sPath) { return Settings().sData + "/" + sPath; }

bool Exists(const std::string& sPath) {
    struct stat t;
    return !lstat(Data(sPath).c_str(), &t);
}

bool Folder(const std::string& sPath) { return !mkdir(Data(sPath).c_str(), 0700) || errno == EEXIST; }

bool Move(const std::string& sFrom, const std::string& sTo) {
    if (!rename(Data(sFrom).c_str(), Data(sTo).c_str())) {
        return true;
    }
    Log("bin: cannot move %s: %s", sFrom.c_str(), strerror(errno));
    return false;
}

std::vector<std::string> Names(const std::string& sFolder) {
    std::vector<std::string> aNames;
    DIR* pFolder = opendir(Data(sFolder).c_str());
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

/* The character a save's file is named after, or empty. */
std::string SaveName(const std::string& sFile) {
    if (sFile.size() <= 4 || sFile.compare(sFile.size() - 4, 4, ".d2s")) {
        return std::string();
    }
    const std::string s = sFile.substr(0, sFile.size() - 4);
    return ValidCharacterName(s) && s == Lower(s) ? s : std::string();
}

/* A new file that says whose it is; false when there is one already. */
bool WriteNew(const std::string& sPath, const std::string& sData) {
    const int nFd = open(Data(sPath).c_str(), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0600);
    if (nFd < 0) {
        return false;
    }
    bool bOk = write(nFd, sData.data(), sData.size()) == (ssize_t)sData.size() && !fsync(nFd);
    bOk = !close(nFd) && bOk;
    if (!bOk) {
        unlink(Data(sPath).c_str());
    }
    return bOk;
}

void Remove(const std::string& sPath) {
    struct stat t;
    if (lstat(Data(sPath).c_str(), &t)) {
        return;
    }
    if (S_ISDIR(t.st_mode)) {
        for (const std::string& s : Names(sPath)) {
            Remove(sPath + "/" + s);
        }
        rmdir(Data(sPath).c_str());
    } else {
        unlink(Data(sPath).c_str());
    }
}

/* A new entry's folder, with its info; empty when it cannot be made. */
std::string Open(const char* szKind, const std::string& sAccount, const std::string& sName) {
    if (!Folder("bin")) {
        return std::string();
    }
    const std::string sNow = std::to_string((long long)time(nullptr));
    for (int i = 0; i < 1000; i++) {
        const std::string sId = sNow + "-" + std::to_string(i);
        if (mkdir(Data("bin/" + sId).c_str(), 0700)) {
            if (errno == EEXIST) {
                continue;
            }
            break;
        }
        if (WriteNew("bin/" + sId + "/info", std::string(szKind) + "\n" + Lower(sAccount) + "\n" + sName + "\n")) {
            return sId;
        }
        Remove("bin/" + sId);
        break;
    }
    Log("bin: cannot make an entry: %s", strerror(errno));
    return std::string();
}

bool ValidId(const std::string& sId) {
    const size_t nDash = sId.find('-');
    if (nDash == 0 || nDash == std::string::npos || nDash + 1 == sId.size() || sId.size() > 32) {
        return false;
    }
    for (size_t i = 0; i < sId.size(); i++) {
        if (i != nDash && (sId[i] < '0' || sId[i] > '9')) {
            return false;
        }
    }
    return true;
}

/* The account's own name is taken from the file that holds it. */
void FreeName(const std::string& sName, const std::string& sAccount) {
    if (OwnerOf(sName) == Lower(sAccount)) {
        unlink(Data("names/" + Lower(sName)).c_str());
    }
}

}  // namespace

bool BinCharacter(const std::string& sAccount, const std::string& sName) {
    if (!ValidAccountName(sAccount) || !ValidCharacterName(sName)) {
        return false;
    }
    const std::string sFile = Lower(sName) + ".d2s";
    const std::string sFrom = "chars/" + Lower(sAccount) + "/" + sFile;
    if (!RecoverSaves("chars/" + Lower(sAccount)) || !Exists(sFrom)) {
        return false;
    }
    const std::string sId = Open("character", sAccount, sName);
    if (sId.empty()) {
        return false;
    }
    if (!Move(sFrom, "bin/" + sId + "/" + sFile)) {
        Remove("bin/" + sId);
        return false;
    }
    /* Its own stash pages after it: a stop in between leaves them in place, where the character
       finds them when it is brought back. */
    const std::string sPages = Lower(sName) + ".d2x";
    const std::string sFromPages = "chars/" + Lower(sAccount) + "/" + sPages;
    if (Exists(sFromPages) && !Move(sFromPages, "bin/" + sId + "/" + sPages)) {
        if (Move("bin/" + sId + "/" + sFile, sFrom)) {
            Remove("bin/" + sId);
        }
        return false;
    }
    FreeName(sName, sAccount);
    return true;
}

bool BinAccount(const std::string& sAccount) {
    if (!ValidAccountName(sAccount)) {
        return false;
    }
    const std::string sLower = Lower(sAccount);
    const std::string sId = Open("account", sAccount, "");
    if (sId.empty()) {
        return false;
    }
    const std::string sEntry = "bin/" + sId;
    if (!RecoverSaves("chars/" + sLower)) {
        Remove(sEntry);
        return false;
    }
    /* The bans of the address end with the account; the ban of the account, with its end and
       reason, is kept with it. */
    const std::string sBan = Banned(sAccount) ? ReadAccountFile(sAccount, ".banned") : std::string();
    if (!Unban(sAccount) || (!sBan.empty() && !WriteAccountFile(sAccount, ".banned", sBan)) ||
        !Folder(sEntry + "/accounts") || (Exists("chars/" + sLower) && !Move("chars/" + sLower, sEntry + "/chars"))) {
        Remove(sEntry);
        return false;
    }
    for (const std::string& s : Names(sEntry + "/chars")) {
        const std::string sName = SaveName(s);
        if (!sName.empty()) {
            FreeName(sName, sAccount);
        }
    }
    /* No account's name has a dot in it, so these are this one's. */
    bool bOk = true;
    for (const std::string& s : Names("accounts")) {
        if (!s.compare(0, sLower.size() + 1, sLower + ".")) {
            bOk = Move("accounts/" + s, sEntry + "/accounts/" + s) && bOk;
        }
    }
    return bOk;
}

std::vector<std::string> BinIds() {
    std::vector<std::string> aIds;
    for (const std::string& s : Names("bin")) {
        if (ValidId(s)) {
            aIds.push_back(s);
        }
    }
    std::sort(aIds.begin(), aIds.end(), [](const std::string& x, const std::string& y) {
        const long long a = atoll(x.c_str()), b = atoll(y.c_str());
        return a != b ? a > b : atoll(x.c_str() + x.find('-') + 1) > atoll(y.c_str() + y.find('-') + 1);
    });
    return aIds;
}

bool BinRead(const std::string& sId, BinEntry& tEntry) {
    if (!ValidId(sId)) {
        return false;
    }
    const std::string sEntry = "bin/" + sId;
    const std::string s = ReadHostFile((sEntry + "/info").c_str(), 128);
    const size_t nKind = s.find('\n');
    const size_t nAccount = nKind == std::string::npos ? nKind : s.find('\n', nKind + 1);
    const size_t nName = nAccount == std::string::npos ? nAccount : s.find('\n', nAccount + 1);
    if (nName == std::string::npos) {
        return false;
    }
    tEntry = BinEntry();
    tEntry.sId = sId;
    tEntry.bAccount = s.substr(0, nKind) == "account";
    tEntry.sAccount = s.substr(nKind + 1, nAccount - nKind - 1);
    tEntry.sName = s.substr(nAccount + 1, nName - nAccount - 1);
    tEntry.nDeleted = atoll(sId.c_str());
    if (!ValidAccountName(tEntry.sAccount) || (!tEntry.bAccount && !ValidCharacterName(tEntry.sName))) {
        return false;
    }
    if (tEntry.bAccount) {
        for (const std::string& sFile : Names(sEntry + "/chars")) {
            if (!SaveName(sFile).empty()) {
                tEntry.aSaves.push_back(sEntry + "/chars/" + sFile);
            }
        }
    } else {
        tEntry.aSaves.push_back(sEntry + "/" + Lower(tEntry.sName) + ".d2s");
    }
    return true;
}

std::string BinRestore(const std::string& sId) {
    BinEntry t;
    if (!BinRead(sId, t)) {
        return "That is not in the bin any more.";
    }
    const std::string sEntry = "bin/" + sId;
    const std::string sLower = Lower(t.sAccount);
    const std::string sFolder = "chars/" + sLower;
    const std::string sFailed = "It could not be brought back. The realm's log says why.";
    uint8_t aSalt[32], aVerifier[32];
    if (!t.bAccount) {
        const std::string sName = Lower(t.sName);
        if (!LoadAccount(t.sAccount, aSalt, aVerifier)) {
            return "The account " + t.sAccount + " is gone. Bring the account back first.";
        }
        if (Exists("names/" + sName) || Exists(sFolder + "/" + sName + ".d2s")) {
            return "Somebody has made a character named " + t.sName + " since. It cannot come back while that one exists.";
        }
        if ((int)ListCharacters(t.sAccount).size() >= kMaxCharacters) {
            return "The account " + t.sAccount + " is full: it has " + std::to_string(kMaxCharacters) + " characters.";
        }
        /* Changed while still in the bin, so that it is whole wherever it is found. */
        if (!LeaveEndedSeason(sEntry + "/" + sName + ".d2s") || !Folder(sFolder) || !WriteNew("names/" + sName, sLower)) {
            return sFailed;
        }
        const std::string sPages = sName + ".d2x";
        if ((Exists(sEntry + "/" + sPages) && !Move(sEntry + "/" + sPages, sFolder + "/" + sPages)) ||
            !Move(sEntry + "/" + sName + ".d2s", sFolder + "/" + sName + ".d2s")) {
            unlink(Data("names/" + sName).c_str());
            return sFailed;
        }
        Remove(sEntry);
        return std::string();
    }
    if (LoadAccount(t.sAccount, aSalt, aVerifier)) {
        return "Somebody has made an account named " + t.sAccount + " since. This one cannot come back while that one exists.";
    }
    std::vector<std::string> aNames;
    for (const std::string& sPath : t.aSaves) {
        const std::string sName = SaveName(sPath.substr(sPath.rfind('/') + 1));
        if (Exists("names/" + sName)) {
            return "Somebody has made a character named " + sName + " since. The account cannot come back while that one exists.";
        }
        aNames.push_back(sName);
    }
    for (const std::string& sPath : t.aSaves) {
        if (!LeaveEndedSeason(sPath)) {
            return sFailed;
        }
    }
    if (Exists(sEntry + "/chars") && !LeaveEndedSeasonStash(sEntry + "/chars")) {
        return sFailed;
    }
    rmdir(Data(sFolder).c_str()); /* an empty one, if any */
    if (Exists(sEntry + "/chars") && !Move(sEntry + "/chars", sFolder)) {
        return sFailed;
    }
    for (const std::string& sName : aNames) {
        if (!WriteNew("names/" + sName, sLower)) {
            return sFailed;
        }
    }
    /* The account's own file last: it logs on once all of it is back. */
    bool bOk = true;
    for (const std::string& s : Names(sEntry + "/accounts")) {
        if (s != sLower + ".acct") {
            bOk = Move(sEntry + "/accounts/" + s, "accounts/" + s) && bOk;
        }
    }
    if (!bOk || !Move(sEntry + "/accounts/" + sLower + ".acct", "accounts/" + sLower + ".acct")) {
        return sFailed;
    }
    Remove(sEntry);
    return std::string();
}

bool BinDelete(const std::string& sId) {
    if (!ValidId(sId) || !Exists("bin/" + sId)) {
        return false;
    }
    Remove("bin/" + sId);
    return !Exists("bin/" + sId);
}

void BinExpire() {
    const long long nOld = (long long)time(nullptr) - (long long)kBinDays * 24 * 60 * 60;
    int nGone = 0;
    for (const std::string& sId : BinIds()) {
        if (atoll(sId.c_str()) <= nOld && nGone < kExpireAtOnce && BinDelete(sId)) {
            Log("bin: %s was there %d days and is gone", sId.c_str(), kBinDays);
            nGone++;
        }
    }
}

}  // namespace Realm
