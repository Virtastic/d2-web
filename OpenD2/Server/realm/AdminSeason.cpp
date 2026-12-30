/*
 * The host's channel (Admin.cpp): the ladder and its seasons.
 *
 *   ladder <kind> <class> <from>   the board as the game shows it, 50 rows from <from>. kind: 0x04
 *                                  hardcore, 0x20 expansion, as a number; class -1 for all
 *   ladder-off <character>         keeps it off the board; it stays a ladder character
 *   ladder-on <character>
 *   season                         the season, the date set for its end, those kept off the board
 *   season-name <name>
 *   season-date <seconds> [<next>] ends it then; 0 takes the date back
 *   season-end <next>              ends it now
 *   seasons                        those that have ended
 *   season-standings <id> <kind> <class> <from>
 *
 * A season ends a few characters at a tick: the ladder's games are closed and their players saved,
 * then each ladder character made before loses its ladder flag and nothing else. The data folder:
 *   seasons/current        id, when it began, name
 *   seasons/date           when it is to end, and the next one's name
 *   seasons/off            the characters kept off the board, each with its account
 *   seasons/journal        there while a season ends: id, when that began, the next name
 *   seasons/born           the characters made meanwhile, which belong to the next
 *   seasons/<id>/rows      the standings as they are gathered
 *   seasons/<id>/before/   each save as it was, by a hard link
 *   seasons/<id>/standings, seasons/<id>/about
 * The journal goes last, so a realm that stops in the middle goes on when it starts again.
 * Meanwhile there is no backup and no restore (Admin.cpp, Restore.cpp), so none holds half a
 * season's end, and none begins while a restore runs. A change that keeps failing to write lets
 * both again: it waits while they run, and a full restore puts another season's files in place.
 *
 * The before/ copies are in no backup, and go 30 days after their season ended.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include <algorithm>
#include <deque>
#include <map>
#include <set>

#include "AdminParts.h"
#include "Games.h"
#include "Restore.h"
#include "Store.h"

namespace Realm {

namespace {

constexpr size_t kRows = 50;
constexpr int64_t kTickBudgetMs = 10;
constexpr int64_t kStuckMs = 10 * 1000; /* of failing, for backups and restores to be let again */
constexpr int64_t kKeptSecs = 30 * 24 * 60 * 60; /* the before/ copies */
constexpr size_t kMaxName = 30;
constexpr long kMaxSeason = 9999; /* one a day for 27 years; a restore refuses more (Restore.cpp) */

struct Season {
    int nId = 1;
    int64_t nStarted = 0;
    std::string sName = "Season 1";
};

/* The end of a season, as far as this run of the realm has come with it. */
struct Change {
    bool bOpen = false;
    std::deque<std::string> aAccounts;
    std::string sAccount;
    std::vector<std::string> aNames; /* of that account, still to see to */
    bool bPages = false;             /* its ladder stash pages too */
    size_t nAll = 0;
    int64_t nWaitMs = 0;
    uint32_t nData = 0; /* DataGeneration() when it was opened */
    std::string sTrouble; /* what could not be done last, for the host */
    int64_t nFailingMs = 0; /* since when nothing could be, or 0 */
} gtChange;

int64_t gnPurgeMs = 0; /* when the before/ copies are next looked at */

void Fail(const std::string& sTrouble, int64_t nWaitMs) {
    Log("admin: %s Trying again.", sTrouble.c_str());
    gtChange.sTrouble = sTrouble;
    gtChange.nWaitMs = NowMs() + nWaitMs;
    if (!gtChange.nFailingMs) {
        gtChange.nFailingMs = NowMs();
    }
}

void Going() {
    gtChange.sTrouble.clear();
    gtChange.nFailingMs = 0;
}

std::string Read(const std::string& sPath) {
    std::string s;
    int64_t nTime = 0;
    return ReadDataFile(sPath, s, nTime) ? s : std::string();
}

std::vector<std::string> Lines(const std::string& s) {
    std::vector<std::string> aLines;
    for (size_t i = 0, nEnd; (nEnd = s.find('\n', i)) != std::string::npos; i = nEnd + 1) {
        aLines.push_back(s.substr(i, nEnd - i));
    }
    return aLines;
}

/* id, a time and a name: the current season, or the one in the journal. */
bool Load(const std::string& sPath, Season& tSeason) {
    const std::vector<std::string> a = Lines(Read(sPath));
    if (a.size() < 3) {
        return false;
    }
    /* The past seasons are looked through from this number down. */
    const long nId = strtol(a[0].c_str(), nullptr, 10);
    if (nId < 1 || nId > kMaxSeason) {
        return false;
    }
    tSeason.nId = (int)nId;
    tSeason.nStarted = strtoll(a[1].c_str(), nullptr, 10);
    tSeason.sName = a[2];
    return true;
}

bool Save(const char* szPath, const Season& tSeason) {
    return WriteHostFile(szPath, std::to_string(tSeason.nId) + "\n" + std::to_string(tSeason.nStarted) + "\n" +
        tSeason.sName + "\n");
}

Season Current() {
    Season tSeason;
    Load("seasons/current", tSeason);
    return tSeason;
}

std::string Folder(int nId) { return "seasons/" + std::to_string(nId); }

bool ValidSeasonName(const std::string& s) {
    if (s.size() > kMaxName || s.find_first_not_of(' ') == std::string::npos) {
        return false;
    }
    for (char c : s) {
        if ((uint8_t)c < 0x20 || c == 0x7f) {
            return false;
        }
    }
    return true;
}

bool Begin(const std::string& sNext) {
    const int nId = Current().nId;
    if (nId >= kMaxSeason || !MakeHostFolder(Folder(nId)) || !MakeHostFolder(Folder(nId) + "/before") ||
        !WriteHostFile((Folder(nId) + "/rows").c_str(), "") || !WriteHostFile("seasons/born", "")) {
        return false;
    }
    /* Before the time is taken: whatever is saved after it is of the next season. */
    EndLadderGames();
    if (!Save("seasons/journal", {nId, (int64_t)time(nullptr), sNext})) {
        return false;
    }
    WriteHostFile("seasons/date", "");
    DataReplaced(); /* a backup half taken is cut short */
    gtChange = Change();
    Log("admin: season %d is ending; the next is %s", nId, sNext.c_str());
    return true;
}

std::string Line(const LadderRow& tRow) {
    return tRow.sName + " " + std::to_string(tRow.nStats) + " " + std::to_string(tRow.nExperience);
}

bool Parse(const std::string& sLine, LadderRow& tRow) {
    char szName[16];
    unsigned nStats;
    unsigned long long nExperience;
    if (sscanf(sLine.c_str(), "%15s %u %llu", szName, &nStats, &nExperience) != 3) {
        return false;
    }
    tRow.sName = szName;
    tRow.nStats = nStats;
    tRow.nExperience = nExperience;
    return true;
}

/* The standings' lines for an account, before any of its saves is changed. A line cut short by a
   crash is closed by the next one's first newline and, without its dot, not read. */
bool Record(int nId, const std::string& sAccount, const std::vector<std::string>& aNames) {
    std::string sRows;
    for (const std::string& sName : aNames) {
        std::vector<uint8_t> a;
        LadderRow tRow;
        if (LoadCharacterSave(sAccount, sName, a) && LadderRowOf(sName, a, tRow)) {
            sRows += "\n" + Line(tRow) + " .";
        }
    }
    return sRows.empty() || AppendHostFile(Folder(nId) + "/rows", sRows + "\n");
}

enum Done { DONE, BUSY, FAILED }; /* the last two to be tried again */

Done Convert(int nId, const std::string& sAccount, const std::string& sName) {
    std::vector<uint8_t> a;
    if (!LoadCharacterSave(sAccount, sName, a) || !(a[0x24] & 0x40)) {
        return DONE; /* done already, or none of the ladder's */
    }
    /* One in a game is changed once it has been stored as it left. The save as it was stays
       under before/: a second name for the same file, which the new one does not write over. */
    const std::string sSave = "chars/" + sAccount + "/" + Lower(sName) + ".d2s";
    if (CharacterBusy(sName)) {
        return BUSY;
    }
    return LinkHostFile(sSave, Folder(nId) + "/before/" + sAccount + "." + Lower(sName) + ".d2s") && EndLadder(sSave)
        ? DONE : FAILED;
}

/* The ladder's shared stash pages of an account are put aside and added to the others, at once or,
   while a character holds those, when they are next loaded. */
Done ConvertPages(int nId, const std::string& sAccount) {
    if (SharedStashHeld(sAccount, 2) || SharedStashHeld(sAccount, 3)) {
        return BUSY;
    }
    const std::string sFolder = "chars/" + sAccount;
    if (!SetAsideLadderStash(sFolder, nId)) {
        return FAILED;
    }
    for (int nHardcore = 0; nHardcore < 2; nHardcore++) {
        if (!SharedStashHeld(sAccount, nHardcore) && !MergeEndedStash(sFolder, nHardcore != 0)) {
            return FAILED;
        }
    }
    return DONE;
}

/* The standings from the rows, then the next season. */
bool Finish(const Season& tEnding) {
    const Season tOld = Current();
    const std::string sFolder = Folder(tEnding.nId);
    if (tOld.nId <= tEnding.nId) {
        const std::map<std::string, std::string> aOff = OffLadder();
        std::map<std::string, LadderRow> aByName;
        for (const std::string& sLine : Lines(Read(sFolder + "/rows"))) {
            LadderRow tRow;
            if (sLine.size() > 2 && !sLine.compare(sLine.size() - 2, 2, " .") && Parse(sLine, tRow)) {
                const auto it = aOff.find(Lower(tRow.sName));
                if (it == aOff.end() || it->second != OwnerOf(tRow.sName)) {
                    aByName[Lower(tRow.sName)] = tRow;
                }
            }
        }
        std::vector<LadderRow> aRows;
        for (const auto& t : aByName) {
            aRows.push_back(t.second);
        }
        std::sort(aRows.begin(), aRows.end(), LadderBefore);
        std::string sAll;
        for (const LadderRow& tRow : aRows) {
            sAll += Line(tRow) + "\n";
        }
        const std::string sAbout = std::to_string(tOld.nStarted) + "\n" + std::to_string(tEnding.nStarted) + "\n" +
            tOld.sName + "\n";
        if (!WriteHostFile((sFolder + "/standings").c_str(), sAll) ||
            !WriteHostFile((sFolder + "/about").c_str(), sAbout) ||
            !Save("seasons/current", {tEnding.nId + 1, tEnding.nStarted, tEnding.sName})) {
            return false;
        }
    }
    if (!WriteHostFile((sFolder + "/rows").c_str(), "") || !WriteHostFile("seasons/off", "") ||
        !WriteHostFile("seasons/born", "") || !WriteHostFile("seasons/journal", "")) {
        return false;
    }
    gtChange = Change();
    ForgetLadder();
    Log("admin: season %d has ended", tEnding.nId);
    return true;
}

void Advance() {
    Season tEnding;
    /* Held while a restore or a backup runs, which only one that is stuck lets happen. */
    if (NowMs() < gtChange.nWaitMs || RestoreRunning() || BackupRunning()) {
        return;
    }
    if (!Load("seasons/journal", tEnding)) {
        Fail("The season's journal cannot be read.", 5000);
        return;
    }
    const int64_t nStart = NowMs();
    EndLadderGames();
    if (!gtChange.bOpen || gtChange.nData != DataGeneration()) {
        /* A journal that came back with a restored data folder is finished like any other. */
        MakeHostFolder(Folder(tEnding.nId));
        MakeHostFolder(Folder(tEnding.nId) + "/before");
        const std::vector<std::string> aAccounts = ListAccounts();
        const std::string sTrouble = gtChange.sTrouble;
        const int64_t nFailingMs = gtChange.nFailingMs;
        gtChange = Change();
        gtChange.sTrouble = sTrouble;
        gtChange.nFailingMs = nFailingMs;
        gtChange.bOpen = true;
        gtChange.nData = DataGeneration();
        gtChange.aAccounts.assign(aAccounts.begin(), aAccounts.end());
        gtChange.nAll = aAccounts.size();
        ForgetLadder();
    }
    std::set<std::string> aBorn;
    for (const std::string& s : Lines(Read("seasons/born"))) {
        aBorn.insert(s);
    }
    bool bDid = false;
    do {
        if (gtChange.aNames.empty()) {
            if (gtChange.bPages) {
                const Done nDone = ConvertPages(tEnding.nId, gtChange.sAccount);
                if (nDone == BUSY) {
                    gtChange.nWaitMs = NowMs() + 1000;
                    return;
                }
                if (nDone == FAILED) {
                    Fail("The stash pages of " + gtChange.sAccount + " cannot be written.", 1000);
                    return;
                }
                Going();
                gtChange.bPages = false;
                bDid = true;
                continue;
            }
            if (gtChange.aAccounts.empty()) {
                if (bDid) {
                    break; /* the end has a tick to itself */
                }
                if (!Finish(tEnding)) {
                    Fail("The season's files cannot be written.", 5000);
                }
                return;
            }
            const std::string sAccount = gtChange.aAccounts.front();
            std::vector<std::string> aNames = ListCharacters(sAccount);
            aNames.erase(std::remove_if(aNames.begin(), aNames.end(),
                [&aBorn](const std::string& s) { return aBorn.count(Lower(s)) != 0; }), aNames.end());
            if (!Record(tEnding.nId, sAccount, aNames)) {
                Fail("The standings cannot be written.", 5000);
                return;
            }
            gtChange.sAccount = sAccount;
            gtChange.aNames = aNames;
            gtChange.bPages = true;
            gtChange.aAccounts.pop_front();
            continue;
        }
        const std::string sName = gtChange.aNames.back();
        const Done nDone = Convert(tEnding.nId, gtChange.sAccount, sName);
        if (nDone == BUSY) {
            gtChange.nWaitMs = NowMs() + 1000;
            return;
        }
        if (nDone == FAILED) {
            Fail("The save of " + sName + " cannot be written.", 1000);
            return;
        }
        Going();
        gtChange.aNames.pop_back();
        bDid = true;
    } while (NowMs() - nStart < kTickBudgetMs);
    /* A slow disk makes each write long: the games get at least as long again. */
    gtChange.nWaitMs = NowMs() + (NowMs() - nStart);
}

/* The before/ copies of the seasons that ended long enough ago, a little at each tick. */
void Purge() {
    if (NowMs() < gnPurgeMs) {
        return;
    }
    const int64_t nUntil = NowMs() + kTickBudgetMs;
    for (int nId = Current().nId - 1; nId > 0; nId--) {
        const std::vector<std::string> a = Lines(Read(Folder(nId) + "/about"));
        if (a.size() >= 3 && (long long)time(nullptr) - strtoll(a[1].c_str(), nullptr, 10) >= kKeptSecs &&
            !RemoveHostFolder(Folder(nId) + "/before", nUntil)) {
            gnPurgeMs = NowMs() + 100;
            return;
        }
    }
    gnPurgeMs = NowMs() + 60 * 60 * 1000;
}

std::string Page(const std::vector<LadderRow>& aRows, size_t nFrom) {
    std::string sRows;
    for (size_t i = nFrom; i < aRows.size() && i - nFrom < kRows; i++) {
        const uint32_t n = aRows[i].nStats;
        sRows += (sRows.empty() ? "" : ",") + ("{\"rank\":" + std::to_string(i + 1)) + ",\"name\":" +
            Quote(aRows[i].sName) + ",\"class\":" + std::to_string(n & 0xf) + ",\"level\":" +
            std::to_string(n >> 16 & 0xff) + ",\"experience\":" + std::to_string(aRows[i].nExperience) +
            ",\"died\":" + Bool(n & 0x10) + "}";
    }
    return "{\"found\":" + std::to_string(aRows.size()) + ",\"from\":" + std::to_string(nFrom) + ",\"rows\":[" + sRows + "]}";
}

std::string Info() {
    const Season tSeason = Current();
    const std::vector<std::string> aDate = Lines(Read("seasons/date"));
    Season tEnding;
    const bool bChanging = Load("seasons/journal", tEnding);
    std::string sOff;
    for (const auto& t : OffLadder()) {
        sOff += (sOff.empty() ? "" : ",") + ("{\"name\":" + Quote(t.first)) + ",\"account\":" + Quote(t.second) + "}";
    }
    return "{\"id\":" + std::to_string(tSeason.nId) + ",\"name\":" + Quote(tSeason.sName) + ",\"started\":" +
        std::to_string(tSeason.nStarted) + ",\"date\":" + (aDate.size() < 2 ? "0" : std::to_string(strtoll(aDate[0].c_str(), nullptr, 10))) +
        ",\"next\":" + Quote(bChanging ? tEnding.sName : aDate.size() < 2 ? "" : aDate[1]) + ",\"changing\":" +
        Bool(bChanging) + ",\"trouble\":" + Quote(gtChange.sTrouble) + ",\"stuck\":" + Bool(SeasonStuck()) + ",\"done\":" + std::to_string(gtChange.bOpen ? gtChange.nAll - gtChange.aAccounts.size() : 0) +
        ",\"all\":" + std::to_string(gtChange.bOpen ? gtChange.nAll : 0) + ",\"off\":[" + sOff + "]}";
}

std::string Past() {
    std::string sList;
    for (int nId = Current().nId - 1; nId > 0; nId--) {
        const std::vector<std::string> a = Lines(Read(Folder(nId) + "/about"));
        if (a.size() >= 3) {
            sList += (sList.empty() ? "" : ",") + ("{\"id\":" + std::to_string(nId)) + ",\"name\":" + Quote(a[2]) +
                ",\"started\":" + std::to_string(strtoll(a[0].c_str(), nullptr, 10)) + ",\"ended\":" +
                std::to_string(strtoll(a[1].c_str(), nullptr, 10)) + "}";
        }
    }
    return "{\"seasons\":[" + sList + "]}";
}

std::string Off(const std::string& sName, bool bOff) {
    if (SeasonChanging()) {
        return Error("The season is ending. Try again when it has.");
    }
    std::map<std::string, std::string> aOff = OffLadder();
    if (bOff) {
        const std::string sOwner = OwnerOf(sName);
        std::vector<uint8_t> a;
        LadderRow tRow;
        if (!LoadCharacterSave(sOwner, sName, a) || !LadderRowOf(sName, a, tRow)) {
            return Error("There is no ladder character of that name.");
        }
        aOff[Lower(sName)] = sOwner;
    } else if (!aOff.erase(Lower(sName))) {
        return Error("That character was not taken off.");
    }
    std::string sAll;
    for (const auto& t : aOff) {
        sAll += t.first + " " + t.second + "\n";
    }
    if (!WriteHostFile("seasons/off", sAll)) {
        return Error("The list could not be written.");
    }
    Log("admin: %s is %s the ladder's board", sName.c_str(), bOff ? "off" : "back on");
    return "{}";
}

size_t Number(const std::string& s) { return strtoul(s.c_str(), nullptr, 10); }

}  // namespace

/* A save of the present season is newer than its start: ladder characters of the one before
   lost their flag then, so an older save that still has it was put away before. */
bool OfEndedSeason(const std::string& sPath) {
    std::string s;
    int64_t nSaved = 0;
    Season tSeason;
    if (!Load("seasons/journal", tSeason)) {
        tSeason = Current();
    }
    /* One too short to be a save is left alone. */
    return ReadDataFile(sPath, s, nSaved) && s.size() >= 0x14f && s.size() <= 8192 && (s[0x24] & 0x40) &&
        nSaved <= tSeason.nStarted;
}

bool LeaveEndedSeason(const std::string& sPath) { return !OfEndedSeason(sPath) || EndLadder(sPath); }

/* The same for a folder's ladder stash pages; they are added to the others when next loaded. */
bool LeaveEndedSeasonStash(const std::string& sFolder) {
    Season tSeason;
    const bool bChanging = Load("seasons/journal", tSeason);
    if (!bChanging) {
        tSeason = Current();
    }
    if (!RecoverSaves(sFolder)) {
        return false;
    }
    for (const char* szFile : {"/ladder.sss", "/ladder-hardcore.sss"}) {
        std::string s;
        int64_t nSaved = 0;
        if (ReadDataFile(sFolder + szFile, s, nSaved) && nSaved <= tSeason.nStarted) {
            return SetAsideLadderStash(sFolder, std::max(tSeason.nId - (bChanging ? 0 : 1), 1));
        }
    }
    return true;
}

bool SeasonStuck() { return SeasonChanging() && gtChange.nFailingMs && NowMs() - gtChange.nFailingMs >= kStuckMs; }

bool AnswerSeason(const Words& a, std::string& sOut) {
    const std::string& sWhat = a[0];
    if (sWhat == "ladder" && a.size() == 4) {
        sOut = Page(Ladder((uint32_t)Number(a[1]), atoi(a[2].c_str())), Number(a[3]));
    } else if (sWhat == "season-standings" && a.size() == 5) {
        std::vector<LadderRow> aRows;
        const size_t nId = Number(a[1]);
        for (const std::string& sLine : Lines(Read(Folder((int)nId) + "/standings"))) {
            LadderRow tRow;
            if (Parse(sLine, tRow) && LadderKind(tRow, (uint32_t)Number(a[2]), atoi(a[3].c_str()))) {
                aRows.push_back(tRow);
            }
        }
        sOut = Page(aRows, Number(a[4]));
    } else if ((sWhat == "ladder-off" || sWhat == "ladder-on") && a.size() == 2) {
        sOut = Off(a[1], sWhat == "ladder-off");
    } else if (sWhat == "season" && a.size() == 1) {
        sOut = Info();
    } else if (sWhat == "seasons" && a.size() == 1) {
        sOut = Past();
    } else if (sWhat == "season-name" && a.size() == 2) {
        Season tSeason = Current();
        tSeason.sName = a[1];
        sOut = !ValidSeasonName(a[1]) ? Error("A season's name has 1 to 30 letters.")
            : SeasonChanging() ? Error("The season is ending. Try again when it has.")
            : Save("seasons/current", tSeason) ? "{}" : Error("The name could not be written.");
    } else if (sWhat == "season-date" && (a.size() == 2 || a.size() == 3)) {
        const long long nDate = strtoll(a[1].c_str(), nullptr, 10);
        const std::string sNext = a.size() == 3 && !a[2].empty() ? a[2] : "Season " + std::to_string(Current().nId + 1);
        gtChange.sTrouble = SeasonChanging() ? gtChange.sTrouble : "";
        if (!nDate) {
            sOut = WriteHostFile("seasons/date", "") ? "{}" : Error("The date could not be removed.");
        } else if (!ValidSeasonName(sNext)) {
            sOut = Error("A season's name has 1 to 30 letters.");
        } else if (SeasonChanging()) {
            sOut = Error("The season is ending already.");
        } else if (nDate <= (long long)time(nullptr)) {
            sOut = Error("That date has passed.");
        } else {
            sOut = WriteHostFile("seasons/date", std::to_string(nDate) + "\n" + sNext + "\n") ? "{}"
                : Error("The date could not be written.");
            Log("admin: the season ends at %lld", nDate);
        }
    } else if (sWhat == "season-end" && a.size() == 2) {
        sOut = !ValidSeasonName(a[1]) ? Error("A season's name has 1 to 30 letters.")
            : SeasonChanging() ? Error("The season is ending already.")
            : RestoreRunning() ? Error("A backup is being restored. Try again when it is done.")
            : Current().nId >= kMaxSeason ? Error("This is the last season there can be.")
            : Begin(a[1]) ? "{}" : Error("The season could not be ended: its journal cannot be written.");
    } else {
        return false;
    }
    return true;
}

void TickSeason() {
    static int64_t nLookedMs = 0;
    static int64_t nLongestMs = 0;
    static uint32_t nData = 0;
    if (nData != DataGeneration()) {
        nData = DataGeneration();
        /* A restore may have put another season in place: nothing of the last one's holds. */
        gtChange = Change();
        gnPurgeMs = 0;
        /* A restore ends no season by itself: a date the backup held that has passed since is
           dropped. */
        const std::vector<std::string> aDate = Lines(Read("seasons/date"));
        if (aDate.size() >= 2 && strtoll(aDate[0].c_str(), nullptr, 10) <= (long long)time(nullptr)) {
            WriteHostFile("seasons/date", "");
            Log("admin: the restored date for the season's end has passed, and is dropped");
        }
    }
    if (SeasonChanging()) {
        const int64_t nStart = NowMs();
        Advance();
        nLongestMs = std::max(nLongestMs, NowMs() - nStart);
        if (!SeasonChanging()) {
            Log("admin: the longest tick of the season's end took %lld ms", (long long)nLongestMs);
            nLongestMs = 0;
        }
        return;
    }
    if (RestoreRunning()) {
        return;
    }
    Purge();
    if (NowMs() < nLookedMs) {
        return;
    }
    nLookedMs = NowMs() + 1000;
    const std::vector<std::string> aDate = Lines(Read("seasons/date"));
    if (aDate.size() >= 2 && strtoll(aDate[0].c_str(), nullptr, 10) <= (long long)time(nullptr) && !Begin(aDate[1])) {
        gtChange.sTrouble = "The season could not be ended on its date.";
        nLookedMs = NowMs() + 60 * 1000; /* each try closes the ladder's games */
    }
}

}  // namespace Realm
