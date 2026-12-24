/*
 * Getting back into an account. A reset is a one-time code the host passes on (or the realm
 * mails): the player gives it as the old password on the client's "Change Password" screen. The
 * realm keeps it only as a salt and verifier, beside the account's own, which still logs on.
 */
#include <time.h>

#include "Account.h"
#include "Realm.h"
#include "Srp.h"
#include "Store.h"

namespace Realm {

namespace {

constexpr int64_t kResetSeconds = 24 * 60 * 60;
constexpr size_t kResetSize = 32 + 32 + 8; /* salt, verifier, the time it ends */

}  // namespace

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
