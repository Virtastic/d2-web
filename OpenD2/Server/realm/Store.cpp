/*
 * d2realm's files and rate limits.
 */
#include "Store.h"

#include <arpa/inet.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include <algorithm>
#include <deque>
#include <map>

#include "Realm.h"
#include "Source/D2Game/Player/StashFile.h"

namespace Realm {

namespace StashFile = D2Game::PLAYER::StashFile;

void (*gpfnStoreStep)() = nullptr;

namespace {

struct Limit {
    std::deque<int64_t> aTimes;
    int64_t nWindowMs;
};

std::string gsFolder;
std::map<std::string, Limit> gaEvents;
int64_t gnSweptMs = 0;

bool Letter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }

bool MakeFolder(const std::string& sPath) {
    if (mkdir(sPath.c_str(), 0700) && errno != EEXIST) {
        Log("cannot make %s: %s", sPath.c_str(), strerror(errno));
        return false;
    }
    return true;
}

/* Drops the events older than their window; true when none is left. */
bool Expire(Limit& tLimit, int64_t nNow) {
    while (!tLimit.aTimes.empty() && nNow - tLimit.aTimes.front() >= tLimit.nWindowMs) {
        tLimit.aTimes.pop_front();
    }
    return tLimit.aTimes.empty();
}

/* A stranger chooses some keys (account names), so the table is bounded: what has expired
   goes, and a limit still running never does. Swept when it is full, at most once a second. */
void Sweep(int64_t nNow) {
    if (gaEvents.size() < kMaxLimits || nNow - gnSweptMs < 1000) {
        return;
    }
    gnSweptMs = nNow;
    for (auto it = gaEvents.begin(); it != gaEvents.end();) {
        it = Expire(it->second, nNow) ? gaEvents.erase(it) : std::next(it);
    }
}

std::string AccountPath(const std::string& sName) {
    return gsFolder + "/accounts/" + Lower(sName) + ".acct";
}

}  // namespace

bool ValidAccountName(const std::string& sName) {
    if (sName.size() < 2 || sName.size() > 15) {
        return false;
    }
    bool bLetter = false;
    for (char c : sName) {
        if (!Letter(c) && !(c >= '0' && c <= '9') && c != '-' && c != '_') {
            return false;
        }
        bLetter = bLetter || Letter(c);
    }
    return bLetter;
}

std::string Lower(const std::string& s) {
    std::string r = s;
    for (char& c : r) {
        if (c >= 'A' && c <= 'Z') {
            c = (char)(c + 32);
        }
    }
    return r;
}

std::string Upper(const std::string& s) {
    std::string r = s;
    for (char& c : r) {
        if (c >= 'a' && c <= 'z') {
            c = (char)(c - 32);
        }
    }
    return r;
}

namespace {
void RecoverAll();
}

bool StoreOpen(const std::string& sFolder) {
    gsFolder = sFolder;
    if (!(MakeFolder(gsFolder) && MakeFolder(gsFolder + "/accounts") && MakeFolder(gsFolder + "/chars") &&
            MakeFolder(gsFolder + "/names") && MakeFolder(gsFolder + "/seasons"))) {
        return false;
    }
    RecoverAll();
    return true;
}

bool SeasonChanging() { return !access((gsFolder + "/seasons/journal").c_str(), F_OK); }

bool LoadAccount(const std::string& sName, uint8_t aSalt[32], uint8_t aVerifier[32]) {
    if (!ValidAccountName(sName)) {
        return false;
    }
    int nFd = open(AccountPath(sName).c_str(), O_RDONLY | O_CLOEXEC);
    if (nFd < 0) {
        return false;
    }
    uint8_t a[64];
    bool bOk = read(nFd, a, sizeof(a)) == (ssize_t)sizeof(a);
    close(nFd);
    if (bOk) {
        memcpy(aSalt, a, 32);
        memcpy(aVerifier, a + 32, 32);
    }
    return bOk;
}

StoreResult CreateAccount(const std::string& sName, const uint8_t aSalt[32], const uint8_t aVerifier[32]) {
    if (!ValidAccountName(sName)) {
        return STORE_FAILED;
    }
    const std::string sPath = AccountPath(sName);
    int nFd = open(sPath.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0600);
    if (nFd < 0) {
        return errno == EEXIST ? STORE_EXISTS : STORE_FAILED;
    }
    uint8_t a[64];
    memcpy(a, aSalt, 32);
    memcpy(a + 32, aVerifier, 32);
    bool bOk = write(nFd, a, sizeof(a)) == (ssize_t)sizeof(a);
    bOk = !close(nFd) && bOk;
    if (!bOk) {
        unlink(sPath.c_str());
    }
    return bOk ? STORE_OK : STORE_FAILED;
}

namespace {

constexpr size_t kHeaderSize = 0x14f; /* D2SaveFileHeaderStrc (Fog/Fog.h) */
constexpr size_t kMaxSave = 8192;     /* OD2_CHARACTER_SAVE_MAX */

std::string AccountFolder(const std::string& sAccount) {
    return gsFolder + "/chars/" + Lower(sAccount);
}

std::string SavePath(const std::string& sAccount, const std::string& sName) {
    return AccountFolder(sAccount) + "/" + Lower(sName) + ".d2s";
}

std::string NamePath(const std::string& sName) { return gsFolder + "/names/" + Lower(sName); }

std::string OwnStashPath(const std::string& sAccount, const std::string& sName) {
    return AccountFolder(sAccount) + "/" + Lower(sName) + ".d2x";
}

void Put32(uint8_t* p, uint32_t n) {
    for (int i = 0; i < 4; i++) {
        p[i] = (uint8_t)(n >> (8 * i));
    }
}

/* The .d2s checksum (Fog/Save.cpp CalcChecksum), taken with its own field zero. */
uint32_t Checksum(const uint8_t* p, size_t n) {
    uint32_t nSum = 0;
    for (size_t i = 0; i < n; i++) {
        nSum = (nSum << 1 | nSum >> 31) + p[i];
    }
    return nSum;
}

/* Writes beside the file and renames over it: a crash leaves the old save or the new one. */
bool WriteWhole(const std::string& sPath, const void* pData, size_t nSize) {
    const std::string sTemp = sPath + ".new";
    int nFd = open(sTemp.c_str(), O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0600);
    if (nFd < 0) {
        return false;
    }
    bool bOk = write(nFd, pData, nSize) == (ssize_t)nSize && !fsync(nFd);
    bOk = !close(nFd) && bOk;
    bOk = bOk && !rename(sTemp.c_str(), sPath.c_str());
    if (!bOk) {
        unlink(sTemp.c_str());
    }
    return bOk;
}

constexpr char kJournal[] = "/.journal";

void Step() {
    if (gpfnStoreStep) {
        gpfnStoreStep();
    }
}

bool SyncFolder(const std::string& sFolder) {
    const int nFd = open(sFolder.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (nFd < 0) {
        return false;
    }
    const bool bOk = !fsync(nFd);
    close(nFd);
    return bOk;
}

bool WriteSynced(const std::string& sPath, const void* pData, size_t nSize) {
    const int nFd = open(sPath.c_str(), O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0600);
    if (nFd < 0) {
        return false;
    }
    bool bOk = write(nFd, pData, nSize) == (ssize_t)nSize && !fsync(nFd);
    return !close(nFd) && bOk;
}

/* Does what a folder's journal says is left to do: a line "w <file>" moves <file>.new over the
   file, when it has not been moved yet, and "d <file>" removes the file. */
bool Recover(const std::string& sFolder) {
    const std::string sJournal = sFolder + kJournal;
    const int nFd = open(sJournal.c_str(), O_RDONLY | O_CLOEXEC);
    if (nFd < 0) {
        return errno == ENOENT || errno == ENOTDIR;
    }
    std::string s;
    char a[512];
    ssize_t n;
    while ((n = read(nFd, a, sizeof(a))) > 0) {
        s.append(a, (size_t)n);
    }
    close(nFd);
    bool bOk = !n;
    for (size_t i = 0, nEnd; bOk && (nEnd = s.find('\n', i)) != std::string::npos; i = nEnd + 1) {
        const std::string sLine = s.substr(i, nEnd - i);
        if (sLine.size() < 3 || sLine[1] != ' ' || sLine.find('/') != std::string::npos) {
            bOk = false;
            break;
        }
        const std::string sFile = sFolder + "/" + sLine.substr(2);
        if (sLine[0] == 'w') {
            bOk = !rename((sFile + ".new").c_str(), sFile.c_str()) || errno == ENOENT;
        } else {
            bOk = !unlink(sFile.c_str()) || errno == ENOENT;
        }
        Step();
    }
    bOk = bOk && SyncFolder(sFolder) && !unlink(sJournal.c_str()) && SyncFolder(sFolder);
    if (!bOk) {
        Log("cannot finish the save in %s: %s", sFolder.c_str(), strerror(errno));
    }
    return bOk;
}

struct FileChange {
    std::string sFile;
    FileBytes tData; /* null: the file is removed */
};

/* Changes several files of a folder together. False: none of them changed. True: the journal is
   on the disk, so they all will have, at the latest before the folder is next read. */
bool Commit(const std::string& sFolder, const std::vector<FileChange>& aChanges) {
    if (!Recover(sFolder)) {
        return false;
    }
    std::string sLines;
    bool bOk = true;
    for (const FileChange& t : aChanges) {
        sLines += (t.tData.p ? "w " : "d ") + t.sFile + "\n";
        if (t.tData.p) {
            bOk = bOk && WriteSynced(sFolder + "/" + t.sFile + ".new", t.tData.p, t.tData.n);
            Step();
        }
    }
    /* The new files' names are on the disk before a journal that speaks of them. */
    bOk = bOk && SyncFolder(sFolder);
    Step();
    const std::string sJournal = sFolder + kJournal;
    bOk = bOk && WriteSynced(sJournal + ".new", sLines.data(), sLines.size());
    Step();
    bOk = bOk && !rename((sJournal + ".new").c_str(), sJournal.c_str());
    if (!bOk) {
        unlink((sJournal + ".new").c_str());
        for (const FileChange& t : aChanges) {
            unlink((sFolder + "/" + t.sFile + ".new").c_str());
        }
        return false;
    }
    SyncFolder(sFolder);
    Step();
    Recover(sFolder);
    return true;
}

}  // namespace

bool ChangeAccount(const std::string& sName, const uint8_t aSalt[32], const uint8_t aVerifier[32]) {
    if (!ValidAccountName(sName) || access(AccountPath(sName).c_str(), F_OK)) {
        return false;
    }
    uint8_t a[64];
    memcpy(a, aSalt, 32);
    memcpy(a + 32, aVerifier, 32);
    return WriteWhole(AccountPath(sName), a, sizeof(a));
}

bool ValidCharacterName(const std::string& sName) {
    if (sName.size() < 2 || sName.size() > 15) {
        return false;
    }
    int nMarks = 0;
    for (size_t i = 0; i < sName.size(); i++) {
        char c = sName[i];
        if (c == '-' || c == '_') {
            if (!i || i == sName.size() - 1 || ++nMarks > 1) {
                return false;
            }
        } else if (!Letter(c)) {
            return false;
        }
    }
    return true;
}

StoreResult CreateCharacter(const std::string& sAccount, const std::string& sName, int nClass,
    uint32_t nStatus) {
    if (!ValidAccountName(sAccount) || !ValidCharacterName(sName) || nClass < 0 || nClass > 6 ||
        (int)ListCharacters(sAccount).size() >= kMaxCharacters) {
        return STORE_FAILED;
    }
    /* The assassin and the druid are the expansion's. */
    if (nClass >= 5 && !(nStatus & 0x20)) {
        return STORE_FAILED;
    }
    if (!MakeFolder(AccountFolder(sAccount))) {
        return STORE_FAILED;
    }
    int nFd = open(NamePath(sName).c_str(), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0600);
    if (nFd < 0) {
        return errno == EEXIST ? STORE_EXISTS : STORE_FAILED;
    }
    const std::string sOwner = Lower(sAccount);
    bool bOk = write(nFd, sOwner.data(), sOwner.size()) == (ssize_t)sOwner.size();
    bOk = !close(nFd) && bOk;

    /* Pages a character of this name left are not this one's. */
    bOk = bOk && (!unlink(OwnStashPath(sAccount, sName).c_str()) || errno == ENOENT);

    uint8_t a[kHeaderSize] = {0};
    Put32(a + 0x00, 0xaa55aa55);
    Put32(a + 0x04, 0x60);
    Put32(a + 0x08, kHeaderSize);
    memcpy(a + 0x14, sName.data(), sName.size());
    Put32(a + 0x24, (nStatus & 0x64) | 0x01 /* new */);
    a[0x28] = (uint8_t)nClass;
    a[0x29] = 0x10;
    a[0x2a] = 30;
    a[0x2b] = 1; /* level */
    Put32(a + 0x2c, (uint32_t)time(nullptr));
    Put32(a + 0x30, (uint32_t)time(nullptr));
    memset(a + 0x88, 0xff, 32); /* wearing nothing */
    Put32(a + 0x0c, Checksum(a, sizeof(a)));
    bOk = bOk && WriteWhole(SavePath(sAccount, sName), a, sizeof(a));
    /* One made while a season ends belongs to the next, and keeps its ladder flag. */
    if (bOk && SeasonChanging()) {
        bOk = AppendHostFile("seasons/born", Lower(sName) + "\n");
    }
    if (!bOk) {
        unlink(NamePath(sName).c_str());
    }
    return bOk ? STORE_OK : STORE_FAILED;
}

bool DeleteCharacter(const std::string& sAccount, const std::string& sName) {
    if (!ValidAccountName(sAccount) || !ValidCharacterName(sName) || !Recover(AccountFolder(sAccount)) ||
        unlink(SavePath(sAccount, sName).c_str())) {
        return false;
    }
    unlink(OwnStashPath(sAccount, sName).c_str());
    unlink(NamePath(sName).c_str());
    return true;
}

std::vector<std::string> ListCharacters(const std::string& sAccount) {
    std::vector<std::string> aNames;
    if (!ValidAccountName(sAccount)) {
        return aNames;
    }
    DIR* pFolder = opendir(AccountFolder(sAccount).c_str());
    if (!pFolder) {
        return aNames;
    }
    while (dirent* pEntry = readdir(pFolder)) {
        std::string s = pEntry->d_name;
        if (s.size() > 4 && !s.compare(s.size() - 4, 4, ".d2s") && ValidCharacterName(s.substr(0, s.size() - 4))) {
            s.resize(s.size() - 4);
            /* The save's own spelling, where it is the same name. */
            std::vector<uint8_t> aData;
            if (LoadCharacterSave(sAccount, s, aData)) {
                std::string sSpelled((const char*)aData.data() + 0x14, strnlen((const char*)aData.data() + 0x14, 15));
                aNames.push_back(Lower(sSpelled) == s ? sSpelled : s);
            }
        }
    }
    closedir(pFolder);
    std::sort(aNames.begin(), aNames.end());
    return aNames;
}

bool LoadCharacterSave(const std::string& sAccount, const std::string& sName, std::vector<uint8_t>& aData) {
    aData.clear();
    if (!ValidAccountName(sAccount) || !ValidCharacterName(sName) || !Recover(AccountFolder(sAccount))) {
        return false;
    }
    int nFd = open(SavePath(sAccount, sName).c_str(), O_RDONLY | O_CLOEXEC);
    if (nFd < 0) {
        return false;
    }
    aData.resize(kMaxSave + 1);
    ssize_t n = read(nFd, aData.data(), aData.size());
    close(nFd);
    if (n < (ssize_t)kHeaderSize || n > (ssize_t)kMaxSave) {
        aData.clear();
        return false;
    }
    aData.resize((size_t)n);
    return true;
}

bool StoreCharacterSave(const std::string& sAccount, const std::string& sName, const void* pData, size_t nSize) {
    if (!ValidAccountName(sAccount) || !ValidCharacterName(sName) || nSize < kHeaderSize || nSize > kMaxSave ||
        !Recover(AccountFolder(sAccount)) || access(SavePath(sAccount, sName).c_str(), F_OK)) {
        return false;
    }
    return WriteWhole(SavePath(sAccount, sName), pData, nSize);
}

namespace {

const char* const kSharedStash[kStashKinds] = {"softcore.sss", "hardcore.sss", "ladder.sss", "ladder-hardcore.sss"};

/* True with no bytes when there is no file. */
bool ReadStash(const std::string& sPath, std::vector<uint8_t>& aData) {
    aData.clear();
    const int nFd = open(sPath.c_str(), O_RDONLY | O_CLOEXEC);
    if (nFd < 0) {
        return errno == ENOENT;
    }
    struct stat t;
    bool bOk = !fstat(nFd, &t) && S_ISREG(t.st_mode) && (uint64_t)t.st_size <= StashFile::kFileBytesMax;
    if (bOk) {
        aData.resize((size_t)t.st_size);
        bOk = read(nFd, aData.data(), aData.size()) == (ssize_t)aData.size();
    }
    close(nFd);
    if (!bOk) {
        aData.clear();
    }
    return bOk;
}

/* "ended-<season>[.<n>]-softcore.sss" or "-hardcore.sss"; the season, or 0. */
long EndedSeason(const std::string& sFile, bool& bHardcore) {
    if (sFile.compare(0, 6, "ended-") || sFile.size() > 40) {
        return 0;
    }
    char* pEnd = nullptr;
    const long nSeason = strtol(sFile.c_str() + 6, &pEnd, 10);
    if (sFile[6] < '1' || sFile[6] > '9') {
        return 0;
    }
    if (*pEnd == '.') {
        pEnd++;
        while (*pEnd >= '0' && *pEnd <= '9') {
            pEnd++;
        }
    }
    const std::string sRest = pEnd;
    bHardcore = sRest == "-hardcore.sss";
    return bHardcore || sRest == "-softcore.sss" ? nSeason : 0;
}

}  // namespace

int StashKind(uint32_t nStatus) {
    return nStatus & 0x20 ? (nStatus & 0x04 ? 1 : 0) + (nStatus & 0x40 ? 2 : 0) : -1;
}

bool SharedStashName(const std::string& sFile) {
    bool bHardcore;
    return std::find(kSharedStash, kSharedStash + kStashKinds, sFile) != kSharedStash + kStashKinds ||
        EndedSeason(sFile, bHardcore) != 0;
}

bool LoadOwnStash(const std::string& sAccount, const std::string& sName, std::vector<uint8_t>& aData) {
    aData.clear();
    return ValidAccountName(sAccount) && ValidCharacterName(sName) && Recover(AccountFolder(sAccount)) &&
        ReadStash(OwnStashPath(sAccount, sName), aData);
}

bool LoadSharedStash(const std::string& sAccount, int nKind, std::vector<uint8_t>& aData) {
    aData.clear();
    return ValidAccountName(sAccount) && nKind >= 0 && nKind < kStashKinds && Recover(AccountFolder(sAccount)) &&
        ReadStash(AccountFolder(sAccount) + "/" + kSharedStash[nKind], aData);
}

bool StoreCharacterStash(const std::string& sAccount, const std::string& sName, const void* pSave, size_t nSize,
    FileBytes tOwn, int nKind, FileBytes tShared) {
    if (!ValidAccountName(sAccount) || !ValidCharacterName(sName) || nSize < kHeaderSize || nSize > kMaxSave ||
        tOwn.n > StashFile::kFileBytesMax || tShared.n > StashFile::kFileBytesMax ||
        (tShared.p && (nKind < 0 || nKind >= kStashKinds)) || !Recover(AccountFolder(sAccount)) ||
        access(SavePath(sAccount, sName).c_str(), F_OK)) {
        return false;
    }
    if (!tOwn.p && !tShared.p) {
        return WriteWhole(SavePath(sAccount, sName), pSave, nSize);
    }
    std::vector<FileChange> aChanges = {{Lower(sName) + ".d2s", {(const uint8_t*)pSave, nSize}}};
    if (tOwn.p) {
        aChanges.push_back({Lower(sName) + ".d2x", tOwn});
    }
    if (tShared.p) {
        aChanges.push_back({kSharedStash[nKind], tShared});
    }
    return Commit(AccountFolder(sAccount), aChanges);
}

bool RecoverSaves(const std::string& sFolder) { return Recover(gsFolder + "/" + sFolder); }

bool SetAsideLadderStash(const std::string& sFolder, int nSeason) {
    const std::string sPath = gsFolder + "/" + sFolder;
    if (!Recover(sPath)) {
        return false;
    }
    bool bMoved = false;
    for (int i = 0; i < 2; i++) {
        const std::string sFrom = sPath + "/" + kSharedStash[2 + i];
        if (access(sFrom.c_str(), F_OK)) {
            continue;
        }
        const std::string sKind = i ? "-hardcore.sss" : "-softcore.sss";
        std::string sTo = sPath + "/ended-" + std::to_string(nSeason) + sKind;
        /* A season's number comes again after a backup from before its end was put back. */
        for (int n = 2; !access(sTo.c_str(), F_OK); n++) {
            sTo = sPath + "/ended-" + std::to_string(nSeason) + "." + std::to_string(n) + sKind;
        }
        if (rename(sFrom.c_str(), sTo.c_str())) {
            Log("cannot put %s aside: %s", sFrom.c_str(), strerror(errno));
            return false;
        }
        bMoved = true;
    }
    return !bMoved || SyncFolder(sPath);
}

bool MergeEndedStash(const std::string& sFolder, bool bHardcore) {
    const std::string sPath = gsFolder + "/" + sFolder;
    if (!Recover(sPath)) {
        return false;
    }
    std::vector<std::pair<long, std::string>> aEnded;
    if (DIR* pFolder = opendir(sPath.c_str())) {
        while (dirent* pEntry = readdir(pFolder)) {
            bool bKind;
            const long nSeason = EndedSeason(pEntry->d_name, bKind);
            if (nSeason && bKind == bHardcore) {
                aEnded.push_back({nSeason, pEntry->d_name});
            }
        }
        closedir(pFolder);
    }
    std::sort(aEnded.begin(), aEnded.end());
    const std::string sTarget = kSharedStash[bHardcore ? 1 : 0];
    for (const auto& t : aEnded) {
        std::vector<uint8_t> aFrom, aTo;
        StashFile::Book tFrom, tTo;
        if (!ReadStash(sPath + "/" + t.second, aFrom) || !ReadStash(sPath + "/" + sTarget, aTo) ||
            !StashFile::Read(StashFile::SHARED, aFrom.data(), aFrom.size(), nullptr, tFrom) ||
            !StashFile::Read(StashFile::SHARED, aTo.data(), aTo.size(), nullptr, tTo)) {
            Log("%s/%s stays as it is: it or %s cannot be read", sFolder.c_str(), t.second.c_str(), sTarget.c_str());
            continue;
        }
        std::vector<FileChange> aChanges;
        std::vector<uint8_t> aBoth;
        if (!tFrom.aPages.empty() || tFrom.nGold) {
            tTo.aPages.insert(tTo.aPages.end(), tFrom.aPages.begin(), tFrom.aPages.end());
            tTo.nGold += std::min(tFrom.nGold, UINT32_MAX - tTo.nGold);
            aBoth = StashFile::Write(StashFile::SHARED, tTo);
            StashFile::Book tCheck;
            if (!StashFile::Read(StashFile::SHARED, aBoth.data(), aBoth.size(), nullptr, tCheck)) {
                Log("%s/%s stays as it is: %s has no room for it", sFolder.c_str(), t.second.c_str(), sTarget.c_str());
                continue;
            }
            aChanges.push_back({sTarget, {aBoth.data(), aBoth.size()}});
        }
        aChanges.push_back({t.second, {}});
        if (!Commit(sPath, aChanges)) {
            return false;
        }
    }
    return true;
}

bool AccountFiles(const std::string& sFolder, std::vector<std::string>& aPaths) {
    aPaths.clear();
    if (!Recover(gsFolder + "/" + sFolder)) {
        return false;
    }
    if (DIR* pFolder = opendir((gsFolder + "/" + sFolder).c_str())) {
        while (dirent* pEntry = readdir(pFolder)) {
            const std::string s = pEntry->d_name;
            struct stat t;
            if (s[0] != '.' && !(s.size() > 4 && !s.compare(s.size() - 4, 4, ".new")) &&
                !lstat((gsFolder + "/" + sFolder + s).c_str(), &t) && S_ISREG(t.st_mode)) {
                aPaths.push_back(sFolder + s);
            }
        }
        closedir(pFolder);
    }
    std::sort(aPaths.begin(), aPaths.end());
    return true;
}

std::string CharacterPortrait(const std::string& sAccount, const std::string& sName) {
    std::vector<uint8_t> a;
    if (!LoadCharacterSave(sAccount, sName, a)) {
        return std::string();
    }
    /* Two bytes of seven bits each with the top bit set, so no byte is zero (Fog/Save.cpp
       WriteEncodedInt14Bit). */
    auto Int14 = [](std::string& s, uint32_t n) {
        s += (char)(n | 0x80);
        s += (char)((n >> 7) | 0x80);
    };
    auto Looks = [&a](std::string& s, size_t nAt) {
        for (int i = 0; i < 11; i++) {
            s += (char)(a[nAt + i] ? a[nAt + i] : 0xff);
        }
    };
    const uint32_t nStatus = a[0x24] & 0x6c; /* hardcore, died, expansion, ladder */
    const uint32_t nProgression = a[0x25] & 0x1f;
    std::string s;
    Int14(s, 1);
    Looks(s, 0x88);
    s += (char)(a[0x28] + 1);
    Looks(s, 0x98);
    s += (char)(a[0x2b] ? a[0x2b] : 1);
    Int14(s, nStatus | nProgression << 8);
    Int14(s, 0);
    s += "\xff\xff\xff";
    return s;
}

namespace {

std::string ReadWhole(const std::string& sPath, size_t nMax) {
    std::string s;
    int nFd = open(sPath.c_str(), O_RDONLY | O_CLOEXEC);
    if (nFd < 0) {
        return s;
    }
    s.resize(nMax);
    ssize_t n = read(nFd, &s[0], nMax);
    close(nFd);
    s.resize(n > 0 ? (size_t)n : 0);
    return s;
}

}  // namespace

std::string ReadAccountFile(const std::string& sAccount, const char* szSuffix) {
    return ValidAccountName(sAccount) ? ReadWhole(gsFolder + "/accounts/" + Lower(sAccount) + szSuffix, 4096)
                                      : std::string();
}

bool WriteAccountFile(const std::string& sAccount, const char* szSuffix, const std::string& sData) {
    if (!ValidAccountName(sAccount) || sData.size() > 4096 || access(AccountPath(sAccount).c_str(), F_OK)) {
        return false;
    }
    const std::string sPath = gsFolder + "/accounts/" + Lower(sAccount) + szSuffix;
    if (sData.empty()) {
        return !unlink(sPath.c_str()) || errno == ENOENT;
    }
    return WriteWhole(sPath, sData.data(), sData.size());
}

/* "banned\n", as 1.1.3 wrote it and as a ban without end or reason still is, or "banned", the
   time it ends (0: never) and the reason, a line each. */
bool ReadBan(const std::string& sAccount, AccountBan& tBan) {
    const std::string s = ReadAccountFile(sAccount, ".banned");
    tBan = AccountBan();
    if (s.empty()) {
        return false;
    }
    const size_t nUntil = s.find('\n');
    if (nUntil != std::string::npos && nUntil + 1 < s.size()) {
        tBan.nUntil = strtoll(s.c_str() + nUntil + 1, nullptr, 10);
        const size_t nReason = s.find('\n', nUntil + 1);
        if (nReason != std::string::npos) {
            tBan.sReason = s.substr(nReason + 1);
        }
    }
    return !tBan.nUntil || (int64_t)time(nullptr) < tBan.nUntil;
}

bool Banned(const std::string& sAccount) {
    AccountBan tBan;
    return ReadBan(sAccount, tBan);
}

std::string ReadHostFile(const char* szName, size_t nMax) { return ReadWhole(gsFolder + "/" + szName, nMax); }

bool WriteHostFile(const char* szName, const std::string& sData) {
    const std::string sPath = gsFolder + "/" + szName;
    if (sData.empty()) {
        return !unlink(sPath.c_str()) || errno == ENOENT;
    }
    return WriteWhole(sPath, sData.data(), sData.size());
}

namespace {

/* The names in a folder, sorted, without "." and "..". */
std::vector<std::string> Entries(const std::string& sFolder) {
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

bool EndsWith(const std::string& s, const std::string& sEnd) {
    return s.size() >= sEnd.size() && !s.compare(s.size() - sEnd.size(), sEnd.size(), sEnd);
}

void RecoverAll() {
    for (const std::string& s : Entries(gsFolder + "/chars")) {
        Recover(gsFolder + "/chars/" + s);
    }
}

void Gather(const std::string& sUnder, std::vector<std::string>& aPaths) {
    for (const std::string& sName : Entries(gsFolder + "/" + sUnder)) {
        struct stat t;
        /* .restore: a restore's own (Restore.cpp). */
        if ((sUnder.empty() && (sName == ".restore" || sName == "lost+found")) ||
            lstat((gsFolder + "/" + sUnder + sName).c_str(), &t)) {
            continue;
        }
        /* A season's copies of the saves as they were (AdminSeason.cpp) are in no backup. */
        if (sName == "before" && !sUnder.compare(0, 8, "seasons/")) {
            continue;
        }
        if (S_ISDIR(t.st_mode)) {
            aPaths.push_back(sUnder + sName + "/");
            Gather(sUnder + sName + "/", aPaths);
        } else if (S_ISREG(t.st_mode) && !EndsWith(sName, ".new")) { /* a write that is under way */
            aPaths.push_back(sUnder + sName);
        }
    }
}

}  // namespace

std::vector<std::string> BanFiles() {
    std::vector<std::string> aNames;
    for (const std::string& s : Entries(gsFolder + "/accounts")) {
        if (EndsWith(s, ".banned") && ValidAccountName(s.substr(0, s.size() - 7))) {
            aNames.push_back(s.substr(0, s.size() - 7));
        }
    }
    return aNames;
}

std::vector<std::string> ListAccounts() {
    std::vector<std::string> aNames;
    for (const std::string& s : Entries(gsFolder + "/accounts")) {
        if (EndsWith(s, ".acct") && ValidAccountName(s.substr(0, s.size() - 5))) {
            aNames.push_back(s.substr(0, s.size() - 5));
        }
    }
    return aNames;
}

std::string OwnerOf(const std::string& sCharacter) {
    return ValidCharacterName(sCharacter) ? ReadWhole(NamePath(sCharacter), 15) : std::string();
}

int64_t LastPlayed(const std::string& sAccount) {
    int64_t nLast = 0;
    for (const std::string& sName : ListCharacters(sAccount)) {
        struct stat t;
        if (!stat(SavePath(sAccount, sName).c_str(), &t)) {
            nLast = std::max(nLast, (int64_t)t.st_mtime);
        }
    }
    return nLast;
}

bool DeleteAccount(const std::string& sAccount) {
    if (!ValidAccountName(sAccount)) {
        return false;
    }
    for (const std::string& sName : ListCharacters(sAccount)) {
        if (!DeleteCharacter(sAccount, sName)) {
            return false;
        }
    }
    for (const std::string& s : Entries(AccountFolder(sAccount))) {
        if (EndsWith(s, ".sss") || EndsWith(s, ".d2x") || EndsWith(s, ".new")) {
            unlink((AccountFolder(sAccount) + "/" + s).c_str());
        }
    }
    if (rmdir(AccountFolder(sAccount).c_str()) && errno != ENOENT) {
        return false; /* a save too damaged to be listed */
    }
    /* No account's name has a dot in it, so these are this one's. The account itself goes last. */
    const std::string sStart = Lower(sAccount) + ".";
    for (const std::string& s : Entries(gsFolder + "/accounts")) {
        if (!s.compare(0, sStart.size(), sStart) && s != sStart + "acct" && unlink((gsFolder + "/accounts/" + s).c_str())) {
            return false;
        }
    }
    return !unlink(AccountPath(sAccount).c_str());
}

namespace {
uint32_t gnData = 0;
}
uint32_t DataGeneration() { return gnData; }
void DataReplaced() { gnData++; }

std::vector<std::string> DataFiles() {
    RecoverAll();
    std::vector<std::string> aPaths;
    Gather("", aPaths);
    return aPaths;
}

bool ReadDataFile(const std::string& sPath, std::string& sData, int64_t& nTime) {
    struct stat t;
    if (stat((gsFolder + "/" + sPath).c_str(), &t)) {
        return false;
    }
    nTime = (int64_t)t.st_mtime;
    sData.clear();
    if (S_ISREG(t.st_mode)) {
        sData = ReadWhole(gsFolder + "/" + sPath, (size_t)t.st_size);
        return sData.size() == (size_t)t.st_size;
    }
    return true;
}

bool UpgradeCharacter(const std::string& sAccount, const std::string& sName) {
    std::vector<uint8_t> a;
    if (!LoadCharacterSave(sAccount, sName, a) || (a[0x24] & 0x20)) {
        return false;
    }
    /* What the client does to a save of its own (Launcher.cpp UpdateSaveFileToExpansion): the
       expansion bit, and the checksum again. */
    a[0x24] |= 0x20;
    Put32(a.data() + 0x0c, 0);
    Put32(a.data() + 0x0c, Checksum(a.data(), a.size()));
    return WriteWhole(SavePath(sAccount, sName), a.data(), a.size());
}

namespace {

/* The experience in a save's "gf" section: after the header, quests, waypoints and NPCs, so at
   one place; then 9 bits of a stat's number and its value, until number 0x1ff. 0 when there is
   none. */
uint32_t Experience(const std::vector<uint8_t>& a) {
    constexpr size_t kStats = kHeaderSize + 298 + 80 + 52;
    static const uint8_t kWidths[16] = {10, 10, 10, 10, 10, 8, 21, 21, 21, 21, 21, 21, 7, 32, 25, 25};
    if (a.size() < kStats + 2 || a[kStats] != 'g' || a[kStats + 1] != 'f') {
        return 0;
    }
    size_t nBit = (kStats + 2) * 8;
    auto Bits = [&a, &nBit](int nCount, uint32_t& nValue) {
        nValue = 0;
        for (int i = 0; i < nCount; i++, nBit++) {
            if (nBit / 8 >= a.size()) {
                return false;
            }
            nValue |= (uint32_t)((a[nBit / 8] >> (nBit % 8)) & 1) << i;
        }
        return true;
    };
    for (uint32_t nStat, nValue; Bits(9, nStat) && nStat < 16 && Bits(kWidths[nStat], nValue);) {
        if (nStat == 13) {
            return nValue;
        }
    }
    return 0;
}

std::vector<LadderRow> gaLadder;
std::string gsLadderFolder;
int64_t gnLadderMs = 0;
uint32_t gnLadderData = 0;

std::vector<LadderRow> ReadLadder() {
    std::vector<LadderRow> aRows;
    DIR* pFolder = opendir((gsFolder + "/chars").c_str());
    if (!pFolder) {
        return aRows;
    }
    while (dirent* pEntry = readdir(pFolder)) {
        const std::string sAccount = pEntry->d_name;
        for (const std::string& sName : ListCharacters(sAccount)) {
            std::vector<uint8_t> a;
            LadderRow tRow;
            if (LoadCharacterSave(sAccount, sName, a) && LadderRowOf(sName, a, tRow)) {
                aRows.push_back(tRow);
            }
        }
    }
    closedir(pFolder);
    std::sort(aRows.begin(), aRows.end(), LadderBefore);
    return aRows;
}

}  // namespace

bool LadderRowOf(const std::string& sName, const std::vector<uint8_t>& a, LadderRow& tRow) {
    if (a.size() < kHeaderSize || !(a[0x24] & 0x40) || a[0x28] > 6) {
        return false;
    }
    tRow.sName = sName;
    tRow.nExperience = Experience(a);
    tRow.nStats = a[0x28] | ((a[0x24] & 0x08) << 1) | ((a[0x24] & 0x04) << 3) | ((a[0x24] & 0x20) << 1) |
        (uint32_t)(a[0x25] & 0x1f) << 8 | (uint32_t)(a[0x2b] ? a[0x2b] : 1) << 16;
    return true;
}

bool LadderBefore(const LadderRow& x, const LadderRow& y) {
    if (x.nExperience != y.nExperience) {
        return x.nExperience > y.nExperience;
    }
    if ((x.nStats >> 16) != (y.nStats >> 16)) {
        return (x.nStats >> 16) > (y.nStats >> 16);
    }
    return Lower(x.sName) < Lower(y.sName);
}

bool LadderKind(const LadderRow& tRow, uint32_t nKind, int nClass) {
    const uint32_t nOwn = ((tRow.nStats >> 3) & 0x04) | ((tRow.nStats >> 1) & 0x20);
    return nOwn == (nKind & 0x24) && (nClass < 0 || (tRow.nStats & 0xf) == (uint32_t)nClass);
}

std::map<std::string, std::string> OffLadder() {
    std::map<std::string, std::string> aOff;
    std::string sData;
    int64_t nTime = 0;
    if (ReadDataFile("seasons/off", sData, nTime)) {
        for (size_t i = 0, nEnd; (nEnd = sData.find('\n', i)) != std::string::npos; i = nEnd + 1) {
            const size_t nSpace = sData.find(' ', i);
            if (nSpace < nEnd) {
                aOff[sData.substr(i, nSpace - i)] = sData.substr(nSpace + 1, nEnd - nSpace - 1);
            }
        }
    }
    return aOff;
}

void ForgetLadder() { gsLadderFolder.clear(); }

std::vector<LadderRow> Ladder(uint32_t nKind, int nClass) {
    std::vector<LadderRow> aRows;
    if (SeasonChanging()) {
        return aRows; /* between two seasons the board is empty */
    }
    if (gsLadderFolder != gsFolder || gnLadderData != DataGeneration() || NowMs() - gnLadderMs >= 30 * 1000) {
        gnLadderData = DataGeneration();
        gaLadder = ReadLadder();
        gsLadderFolder = gsFolder;
        gnLadderMs = NowMs();
    }
    const std::map<std::string, std::string> aOff = OffLadder();
    for (const LadderRow& tRow : gaLadder) {
        if (!LadderKind(tRow, nKind, nClass)) {
            continue;
        }
        const auto it = aOff.find(Lower(tRow.sName));
        if (it == aOff.end() || it->second != OwnerOf(tRow.sName)) {
            aRows.push_back(tRow);
        }
    }
    return aRows;
}

bool EndLadder(const std::string& sPath) {
    const std::string sFile = gsFolder + "/" + sPath;
    std::string s;
    int64_t nTime = 0;
    struct stat t;
    if (!Recover(sFile.substr(0, sFile.rfind('/'))) || !ReadDataFile(sPath, s, nTime) || s.size() < kHeaderSize ||
        s.size() > kMaxSave || stat(sFile.c_str(), &t)) {
        return false;
    }
    std::vector<uint8_t> a(s.begin(), s.end());
    a[0x24] &= (uint8_t)~0x40;
    Put32(a.data() + 0x0c, 0);
    Put32(a.data() + 0x0c, Checksum(a.data(), a.size()));
    if (!WriteWhole(sFile, a.data(), a.size())) {
        return false;
    }
    /* "Last saved" stays when the player last played. */
    const timespec aTimes[2] = {t.st_atim, t.st_mtim};
    utimensat(AT_FDCWD, sFile.c_str(), aTimes, 0);
    return true;
}

bool MakeHostFolder(const std::string& sName) { return MakeFolder(gsFolder + "/" + sName); }

bool LinkHostFile(const std::string& sFrom, const std::string& sTo) {
    return !link((gsFolder + "/" + sFrom).c_str(), (gsFolder + "/" + sTo).c_str()) || errno == EEXIST;
}

bool RemoveHostFolder(const std::string& sName, int64_t nUntilMs) {
    const std::string sPath = gsFolder + "/" + sName;
    if (DIR* pFolder = opendir(sPath.c_str())) {
        while (dirent* pEntry = NowMs() < nUntilMs ? readdir(pFolder) : nullptr) {
            unlinkat(dirfd(pFolder), pEntry->d_name, 0); /* not "." and "..", which are folders */
        }
        closedir(pFolder);
    }
    return !rmdir(sPath.c_str()) || errno == ENOENT;
}

bool AppendHostFile(const std::string& sName, const std::string& sData) {
    const int nFd = open((gsFolder + "/" + sName).c_str(), O_WRONLY | O_CREAT | O_APPEND | O_CLOEXEC, 0600);
    if (nFd < 0) {
        return false;
    }
    bool bOk = write(nFd, sData.data(), sData.size()) == (ssize_t)sData.size() && !fsync(nFd);
    return !close(nFd) && bOk;
}

std::string Guesser(const std::string& sIp) {
    uint8_t a[16];
    if (inet_pton(AF_INET6, sIp.c_str(), a) != 1) {
        return sIp;
    }
    memset(a + 8, 0, 8);
    char szIp[INET6_ADDRSTRLEN];
    return inet_ntop(AF_INET6, a, szIp, sizeof(szIp)) ? std::string(szIp) + "/64" : sIp;
}

/* A question makes no entry. With the table full of running limits, a key it does not hold
   cannot be counted and so is refused. */
bool Allowed(const std::string& sKey, int nMax, int64_t) {
    int64_t nNow = NowMs();
    auto it = gaEvents.find(sKey);
    if (it == gaEvents.end()) {
        Sweep(nNow);
        return gaEvents.size() < kMaxLimits;
    }
    Expire(it->second, nNow);
    return (int)it->second.aTimes.size() < nMax;
}

bool Allow(const std::string& sKey, int nMax, int64_t nWindowMs) {
    if (!Allowed(sKey, nMax, nWindowMs)) {
        return false;
    }
    Limit& tLimit = gaEvents[sKey];
    tLimit.nWindowMs = nWindowMs;
    tLimit.aTimes.push_back(NowMs());
    return true;
}

size_t LimitKeys() { return gaEvents.size(); }

}  // namespace Realm
