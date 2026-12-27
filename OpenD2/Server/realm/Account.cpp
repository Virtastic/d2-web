/*
 * Getting back into an account. A reset is a one-time code the host passes on (or the realm
 * mails): the player gives it as the old password on the client's "Change Password" screen. The
 * realm keeps it only as a salt and verifier, beside the account's own, which still logs on.
 */
#include <stdlib.h>
#include <time.h>

#include <vector>

#include "Account.h"
#include "Realm.h"
#include "Srp.h"
#include "Store.h"

namespace Realm {

namespace {

constexpr int64_t kResetSeconds = 24 * 60 * 60;
constexpr size_t kResetSize = 32 + 32 + 8; /* salt, verifier, the time it ends */

/* The banned addresses, each with the account it was banned with and, where the ban ends, the
   time: a line each, "address account [until]", of a file in the data folder. In memory, because
   every connection is looked up. */
constexpr char kAddressFile[] = "banned-addresses";
constexpr size_t kMaxAddresses = 256 * 1024;

std::vector<BannedAddress>& Addresses() {
    static std::vector<BannedAddress> aBanned;
    static bool bRead = false;
    static uint32_t nData = 0;
    if (!bRead || nData != DataGeneration()) {
        bRead = true;
        nData = DataGeneration();
        aBanned.clear();
        const std::string s = ReadHostFile(kAddressFile, kMaxAddresses);
        for (size_t nAt = 0, nEnd; (nEnd = s.find('\n', nAt)) != std::string::npos; nAt = nEnd + 1) {
            const size_t nSpace = s.find(' ', nAt);
            if (nSpace >= nEnd) {
                continue;
            }
            BannedAddress tBanned;
            tBanned.sFrom = s.substr(nAt, nSpace - nAt);
            tBanned.sAccount = s.substr(nSpace + 1, nEnd - nSpace - 1);
            const size_t nUntil = tBanned.sAccount.find(' ');
            if (nUntil != std::string::npos) {
                tBanned.nUntil = strtoll(tBanned.sAccount.c_str() + nUntil, nullptr, 10);
                tBanned.sAccount.resize(nUntil);
            }
            aBanned.push_back(tBanned);
        }
    }
    return aBanned;
}

bool Running(const BannedAddress& tBanned) { return !tBanned.nUntil || (int64_t)time(nullptr) < tBanned.nUntil; }

/* Those that have run out are left out of what is written. */
bool WriteAddresses(const std::vector<BannedAddress>& aBanned) {
    std::string s;
    std::vector<BannedAddress> aKept;
    for (const BannedAddress& tBanned : aBanned) {
        if (Running(tBanned)) {
            aKept.push_back(tBanned);
            s += tBanned.sFrom + " " + tBanned.sAccount +
                (tBanned.nUntil ? " " + std::to_string(tBanned.nUntil) : std::string()) + "\n";
        }
    }
    if (s.size() > kMaxAddresses || !WriteHostFile(kAddressFile, s)) {
        return false;
    }
    Addresses().swap(aKept);
    return true;
}

}  // namespace

bool AddressBanned(const std::string& sIp) {
    const auto& aBanned = Addresses();
    if (aBanned.empty()) {
        return false;
    }
    const std::string sFrom = Guesser(sIp);
    for (const BannedAddress& tBanned : aBanned) {
        if (tBanned.sFrom == sFrom && Running(tBanned)) {
            return true;
        }
    }
    return false;
}

bool Ban(const std::string& sAccount, const std::string& sIp, int nMinutes, const std::string& sReason) {
    const int64_t nUntil = nMinutes > 0 ? (int64_t)time(nullptr) + (int64_t)nMinutes * 60 : 0;
    const std::string sFile = nUntil || !sReason.empty() ? "banned\n" + std::to_string(nUntil) + "\n" + sReason
                                                          : "banned\n";
    if (!WriteAccountFile(sAccount, ".banned", sFile)) {
        return false;
    }
    /* The addresses banned with the account before end when it does now. */
    auto aBanned = Addresses();
    bool bChanged = false, bThere = false;
    const std::string sFrom = sIp.empty() ? std::string() : Guesser(sIp);
    for (BannedAddress& tBanned : aBanned) {
        if (tBanned.sAccount == Lower(sAccount)) {
            bChanged = bChanged || tBanned.nUntil != nUntil;
            tBanned.nUntil = nUntil;
            bThere = bThere || tBanned.sFrom == sFrom;
        }
    }
    if (!sFrom.empty() && !bThere) {
        aBanned.push_back({sFrom, Lower(sAccount), nUntil});
        bChanged = true;
    }
    return !bChanged || WriteAddresses(aBanned);
}

bool Unban(const std::string& sAccount) {
    std::vector<BannedAddress> aLeft;
    for (const BannedAddress& tBanned : Addresses()) {
        if (tBanned.sAccount != Lower(sAccount)) {
            aLeft.push_back(tBanned);
        }
    }
    return (aLeft.size() == Addresses().size() || WriteAddresses(aLeft)) &&
        WriteAccountFile(sAccount, ".banned", std::string());
}

std::vector<BannedAddress> BannedAddresses() {
    std::vector<BannedAddress> aRunning;
    for (const BannedAddress& tBanned : Addresses()) {
        if (Running(tBanned)) {
            aRunning.push_back(tBanned);
        }
    }
    return aRunning;
}

bool UnbanAddress(const std::string& sFrom) {
    std::vector<BannedAddress> aLeft;
    for (const BannedAddress& tBanned : Addresses()) {
        if (tBanned.sFrom != sFrom) {
            aLeft.push_back(tBanned);
        }
    }
    return aLeft.size() != Addresses().size() && WriteAddresses(aLeft);
}

std::string BanNotice(const std::string& sAccount) {
    AccountBan tBan;
    ReadBan(sAccount, tBan);
    std::string s = "This account is banned from this server";
    if (tBan.nUntil) {
        const time_t nUntil = (time_t)tBan.nUntil;
        struct tm t = {};
        char sz[32];
        gmtime_r(&nUntil, &t);
        strftime(sz, sizeof(sz), "%d %b %Y %H:%M UTC", &t);
        s += " until " + std::string(sz);
    }
    s += tBan.sReason.empty() ? "." : ". Reason: " + tBan.sReason;
    return s.substr(0, 127);
}

std::string IssueReset(const std::string& sAccount) {
    /* 32 characters, so five bits of a byte each with none left over; none that reads as
       another. The client takes no case in a password. */
    static const char kLetters[] = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
    uint8_t aRandom[10];
    RandomBytes(aRandom, sizeof(aRandom));
    std::string sCode;
    for (uint8_t n : aRandom) {
        sCode += kLetters[n & 31];
    }
    uint8_t a[kResetSize];
    RandomBytes(a, 32);
    SrpVerifier(sAccount, sCode, a, a + 32);
    const int64_t nEnds = (int64_t)time(nullptr) + kResetSeconds;
    memcpy(a + 64, &nEnds, sizeof(nEnds));
    return WriteAccountFile(sAccount, ".reset", std::string((const char*)a, sizeof(a))) ? sCode : std::string();
}

bool LoadReset(const std::string& sAccount, uint8_t aSalt[32], uint8_t aVerifier[32]) {
    const std::string s = ReadAccountFile(sAccount, ".reset");
    int64_t nEnds = 0;
    if (s.size() != kResetSize) {
        return false;
    }
    memcpy(&nEnds, s.data() + 64, sizeof(nEnds));
    if ((int64_t)time(nullptr) >= nEnds) {
        ClearReset(sAccount);
        return false;
    }
    memcpy(aSalt, s.data(), 32);
    memcpy(aVerifier, s.data() + 32, 32);
    return true;
}

void ClearReset(const std::string& sAccount) {
    if (!ReadAccountFile(sAccount, ".reset").empty()) {
        WriteAccountFile(sAccount, ".reset", std::string());
    }
}

/* Plain text enough to be a line of a file: one '@', no space or control character. */
bool ValidEmail(const std::string& s) {
    const size_t nAt = s.find('@');
    if (s.size() > 254 || nAt == 0 || nAt == std::string::npos || nAt + 1 == s.size() || s.find('@', nAt + 1) != std::string::npos) {
        return false;
    }
    for (char c : s) {
        if ((uint8_t)c <= 0x20 || (uint8_t)c >= 0x7f) {
            return false;
        }
    }
    return true;
}

bool HasEmail(const std::string& sAccount) { return !ReadAccountFile(sAccount, ".email").empty(); }

bool SetEmail(const std::string& sAccount, const std::string& sEmail) {
    return (sEmail.empty() || ValidEmail(sEmail)) && WriteAccountFile(sAccount, ".email", sEmail);
}

bool ChangeEmail(const std::string& sAccount, const std::string& sOld, const std::string& sNew) {
    const std::string sKept = ReadAccountFile(sAccount, ".email");
    return !sKept.empty() && Lower(sKept) == Lower(sOld) && ValidEmail(sNew) && SetEmail(sAccount, sNew);
}

}  // namespace Realm
