/*
 * The host's channel (Admin.cpp): bans, new accounts, limits, the realm's name and its numbers.
 *
 *   rules                              every setting (Rules.h)
 *   rules-set <name> <value>...        one or more of them, all or nothing
 *   ban <account> <address> <minutes> <reason>   minutes 0: for good; reason may be empty
 *   bans                               the bans that run, and the banned addresses
 *   address-unban <address>
 *   numbers                            accounts, characters, the most online by day
 *
 * Admin.cpp answers "ban" of two words, for good, and "unban".
 */
#include <stdlib.h>
#include <time.h>

#include <map>

#include "Account.h"
#include "AdminParts.h"
#include "Rules.h"
#include "Store.h"

namespace Realm {

namespace {

constexpr int kMaxMinutes = 5 * 366 * 24 * 60;
constexpr size_t kMaxReason = 80;
constexpr size_t kListed = 500; /* of bans and of addresses, in one answer */

constexpr int kAccountsATick = 4;
constexpr int64_t kCountedMs = 5 * 60 * 1000; /* a count this young is not taken again */
constexpr int kClasses = 7;
constexpr int kBands = 6; /* levels 1-9, 10-29, 30-49, 50-69, 70-89, 90-99 */
constexpr int64_t kDays = 90;
constexpr char kDaysFile[] = "players-by-day"; /* a line each: days since 1970, the most */

struct Count {
    int anCharacters[kClasses][kBands] = {};
};

/* A count of the characters, a few accounts at each tick, and the last one finished. */
std::vector<std::string> gaToCount;
size_t gnCounted = 0;
bool gbCounting = false;
Count gtRunning, gtDone;
int64_t gnDoneMs = 0, gnDone = 0; /* when, on each clock */

/* A count of the data as it was before a backup was put back is thrown away. */
void StartCount() {
    static uint32_t nData = 0;
    if (nData != DataGeneration()) {
        nData = DataGeneration();
        gbCounting = false;
        gaToCount.clear();
        gtDone = Count();
        gnDoneMs = gnDone = 0;
    }
    if (gbCounting || (gnDoneMs && NowMs() - gnDoneMs < kCountedMs)) {
        return;
    }
    gaToCount = ListAccounts();
    gnCounted = 0;
    gtRunning = Count();
    gbCounting = true;
}

int Band(int nLevel) { return nLevel < 10 ? 0 : nLevel >= 90 ? 5 : (nLevel - 10) / 20 + 1; }

void CountSome() {
    for (int i = 0; i < kAccountsATick && gnCounted < gaToCount.size(); i++, gnCounted++) {
        for (const std::string& sName : ListCharacters(gaToCount[gnCounted])) {
            std::vector<uint8_t> a;
            if (LoadCharacterSave(gaToCount[gnCounted], sName, a) && a[0x28] < kClasses) {
                gtRunning.anCharacters[a[0x28]][Band(a[0x2b] ? a[0x2b] : 1)]++;
            }
        }
    }
    if (gnCounted == gaToCount.size()) {
        gtDone = gtRunning;
        gaToCount.clear();
        gbCounting = false;
        gnDoneMs = NowMs();
        gnDone = (int64_t)time(nullptr);
    }
}

std::map<int64_t, int>& Days() {
    static std::map<int64_t, int> aDays;
    static bool bRead = false;
    static uint32_t nData = 0;
    if (!bRead || nData != DataGeneration()) {
        bRead = true;
        nData = DataGeneration();
        aDays.clear();
        const std::string s = ReadHostFile(kDaysFile, 4096);
        for (size_t nAt = 0, nEnd; (nEnd = s.find('\n', nAt)) != std::string::npos; nAt = nEnd + 1) {
            char* pMost = nullptr;
            const long long nDay = strtoll(s.c_str() + nAt, &pMost, 10);
            if (nDay > (int64_t)time(nullptr) / 86400 - kDays) {
                aDays[nDay] = atoi(pMost);
            }
        }
    }
    return aDays;
}

int Online() {
    int n = 0;
    for (const Conn& tConn : Connections()) {
        n += tConn.eService == SERVICE_BNCS && !tConn.bDead && !tConn.sAccount.empty();
    }
    return n;
}

/* Written only when a day's most goes up. */
void NoteOnline() {
    const int nOnline = Online();
    if (nOnline <= 0) {
        return;
    }
    const int64_t nToday = (int64_t)time(nullptr) / 86400;
    auto& aDays = Days();
    if (aDays.count(nToday) && aDays[nToday] >= nOnline) {
        return;
    }
    aDays[nToday] = nOnline;
    while (!aDays.empty() && aDays.begin()->first <= nToday - kDays) {
        aDays.erase(aDays.begin());
    }
    std::string s;
    for (const auto& tDay : aDays) {
        s += std::to_string(tDay.first) + " " + std::to_string(tDay.second) + "\n";
    }
    WriteHostFile(kDaysFile, s);
}

std::string RulesAnswer() {
    const std::string s = RulesText(Rules());
    std::string sList;
    for (size_t nAt = 0, nEnd; (nEnd = s.find('\n', nAt)) != std::string::npos; nAt = nEnd + 1) {
        const size_t nSpace = s.find(' ', nAt);
        sList += (sList.empty() ? "" : ",") + Quote(s.substr(nAt, nSpace - nAt)) + ":" +
            Quote(s.substr(nSpace + 1, nEnd - nSpace - 1));
    }
    return "{\"rules\":{" + sList + "}}";
}

std::string SetRules(const Words& a) {
    RealmRules tNext = Rules();
    for (size_t i = 1; i + 1 < a.size(); i += 2) {
        if (!SetRule(tNext, a[i], a[i + 1])) {
            if (a[i] == "name") {
                return Error("The name needs 1 to 15 letters, digits, spaces or - _ . ', with a letter, "
                             "and no space at an end.");
            }
            return Error("The realm does not take that value for " + a[i] + ".");
        }
    }
    if (!WriteHostFile("rules", RulesText(tNext))) {
        return Error("The rules could not be written.");
    }
    LiveRules() = tNext;
    Log("admin: the rules changed");
    return RulesAnswer();
}

std::string BanWith(const Words& a) {
    const std::string& sAccount = a[1];
    uint8_t aSalt[32], aVerifier[32];
    if (!LoadAccount(sAccount, aSalt, aVerifier)) {
        return Error("There is no such account.");
    }
    char* pEnd = nullptr;
    const long nMinutes = strtol(a[3].c_str(), &pEnd, 10);
    if (a[3].empty() || *pEnd || nMinutes < 0 || nMinutes > kMaxMinutes) {
        return Error("A ban lasts from a minute to five years, or for good.");
    }
    std::string sReason;
    for (char c : a[4]) {
        if ((uint8_t)c >= 0x20 && c != 0x7f) {
            sReason += c;
        }
    }
    if (sReason.size() > kMaxReason) {
        return Error("The reason can have " + std::to_string(kMaxReason) + " letters.");
    }
    const Conn* pLogon = LogonOf(sAccount);
    const std::string sAddress = a[2] == "1" && pLogon ? pLogon->sIp : std::string();
    if (!Ban(sAccount, sAddress, (int)nMinutes, sReason)) {
        return Error("The ban could not be written.");
    }
    KickAccount(sAccount);
    Log("admin: banned %s%s%s for %ld minutes", sAccount.c_str(), sAddress.empty() ? "" : " and ",
        sAddress.c_str(), nMinutes);
    return std::string("{\"address\":") + Bool(!sAddress.empty()) + "}";
}

std::string Bans() {
    std::string sBans, sAddresses;
    size_t nBans = 0, nAddresses = 0;
    for (const std::string& sAccount : BanFiles()) {
        AccountBan tBan;
        if (!ReadBan(sAccount, tBan)) {
            WriteAccountFile(sAccount, ".banned", std::string()); /* it has run out */
        } else if (nBans++ < kListed) {
            sBans += (sBans.empty() ? "" : ",") + ("{\"account\":" + Quote(sAccount)) + ",\"until\":" +
                std::to_string(tBan.nUntil) + ",\"reason\":" + Quote(tBan.sReason) + "}";
        }
    }
    for (const BannedAddress& tBanned : BannedAddresses()) {
        if (nAddresses++ < kListed) {
            sAddresses += (sAddresses.empty() ? "" : ",") + ("{\"address\":" + Quote(tBanned.sFrom)) +
                ",\"account\":" + Quote(tBanned.sAccount) + ",\"until\":" + std::to_string(tBanned.nUntil) + "}";
        }
    }
    return "{\"all\":" + std::to_string(nBans) + ",\"bans\":[" + sBans + "],\"allAddresses\":" +
        std::to_string(nAddresses) + ",\"addresses\":[" + sAddresses + "]}";
}

std::string Numbers() {
    StartCount();
    std::string sClasses, sDays;
    for (const auto& anClass : gtDone.anCharacters) {
        std::string sBands;
        for (int n : anClass) {
            sBands += (sBands.empty() ? "" : ",") + std::to_string(n);
        }
        sClasses += (sClasses.empty() ? "" : ",") + ("[" + sBands + "]");
    }
    for (const auto& tDay : Days()) {
        sDays += (sDays.empty() ? "" : ",") + ("[" + std::to_string(tDay.first) + "," + std::to_string(tDay.second) + "]");
    }
    return "{\"accounts\":" + std::to_string(ListAccounts().size()) + ",\"online\":" + std::to_string(Online()) +
        ",\"today\":" + std::to_string((int64_t)time(nullptr) / 86400) + ",\"counted\":" + std::to_string(gnDone) +
        ",\"counting\":" + Bool(gbCounting) + ",\"characters\":[" + sClasses + "],\"days\":[" + sDays + "]}";
}

}  // namespace

bool AnswerRules(const Words& a, std::string& sOut) {
    const std::string& sWhat = a[0];
    if (sWhat == "rules" && a.size() == 1) {
        sOut = RulesAnswer();
    } else if (sWhat == "rules-set" && a.size() >= 3 && a.size() % 2 == 1) {
        sOut = SetRules(a);
    } else if (sWhat == "ban" && a.size() == 5) {
        sOut = BanWith(a);
    } else if (sWhat == "bans" && a.size() == 1) {
        sOut = Bans();
    } else if (sWhat == "address-unban" && a.size() == 2) {
        const bool bOk = UnbanAddress(a[1]);
        Log("admin: %s %s", a[1].c_str(), bOk ? "is no longer banned" : "was not lifted");
        sOut = bOk ? "{}" : Error("That address is not banned, or the list could not be written.");
    } else if (sWhat == "numbers" && a.size() == 1) {
        sOut = Numbers();
    } else {
        return false;
    }
    return true;
}

void TickRules() {
    static int64_t nLookedMs = 0;
    if (gbCounting) {
        CountSome();
    }
    if (NowMs() - nLookedMs >= 1000) {
        nLookedMs = NowMs();
        NoteOnline();
    }
}

}  // namespace Realm
