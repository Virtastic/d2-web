/*
 * Getting back into an account. A reset is a one-time code the host passes on (or the realm
 * mails): the player gives it as the old password on the client's "Change Password" screen. The
 * realm keeps it only as a salt and verifier, beside the account's own, which still logs on.
 */
#include <time.h>

#include <utility>
#include <vector>

#include "Account.h"
#include "Realm.h"
#include "Srp.h"
#include "Store.h"

namespace Realm {

namespace {

constexpr int64_t kResetSeconds = 24 * 60 * 60;
constexpr size_t kResetSize = 32 + 32 + 8; /* salt, verifier, the time it ends */

/* The banned addresses, each with the account it was banned with: a line each, "address account",
   of a file in the data folder. In memory, because every connection is looked up. */
constexpr char kAddressFile[] = "banned-addresses";
constexpr size_t kMaxAddresses = 256 * 1024;

std::vector<std::pair<std::string, std::string>>& Addresses() {
    static std::vector<std::pair<std::string, std::string>> aBanned;
    static bool bRead = false;
    if (!bRead) {
        bRead = true;
        const std::string s = ReadHostFile(kAddressFile, kMaxAddresses);
        for (size_t nAt = 0, nEnd; (nEnd = s.find('\n', nAt)) != std::string::npos; nAt = nEnd + 1) {
            const size_t nSpace = s.find(' ', nAt);
            if (nSpace < nEnd) {
                aBanned.emplace_back(s.substr(nAt, nSpace - nAt), s.substr(nSpace + 1, nEnd - nSpace - 1));
            }
        }
    }
    return aBanned;
}

bool WriteAddresses(std::vector<std::pair<std::string, std::string>> aBanned) {
    std::string s;
    for (const auto& tBanned : aBanned) {
        s += tBanned.first + " " + tBanned.second + "\n";
    }
    if (s.size() > kMaxAddresses || !WriteHostFile(kAddressFile, s)) {
        return false;
    }
    Addresses().swap(aBanned);
    return true;
}

}  // namespace

bool AddressBanned(const std::string& sIp) {
    const auto& aBanned = Addresses();
    if (aBanned.empty()) {
        return false;
    }
    const std::string sFrom = Guesser(sIp);
    for (const auto& tBanned : aBanned) {
        if (tBanned.first == sFrom) {
            return true;
        }
    }
    return false;
}

bool Ban(const std::string& sAccount, const std::string& sIp) {
    if (!WriteAccountFile(sAccount, ".banned", "banned\n")) {
        return false;
    }
    if (sIp.empty()) {
        return true;
    }
    auto aBanned = Addresses();
    const std::pair<std::string, std::string> tNew(Guesser(sIp), Lower(sAccount));
    for (const auto& tBanned : aBanned) {
        if (tBanned == tNew) {
            return true;
        }
    }
    aBanned.push_back(tNew);
    return WriteAddresses(aBanned);
}

bool Unban(const std::string& sAccount) {
    std::vector<std::pair<std::string, std::string>> aLeft;
    for (const auto& tBanned : Addresses()) {
        if (tBanned.second != Lower(sAccount)) {
            aLeft.push_back(tBanned);
        }
    }
    return (aLeft.size() == Addresses().size() || WriteAddresses(aLeft)) &&
        WriteAccountFile(sAccount, ".banned", std::string());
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
