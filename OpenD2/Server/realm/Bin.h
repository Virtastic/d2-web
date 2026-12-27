/*
 * What the host deleted, kept for kBinDays in bin/<id>/ in the data folder:
 *   info                    "character" or "account", the account, the character: a line each
 *   <character>.d2s         a character's save
 *   chars/, accounts/       an account's characters and what was kept beside it
 * An id is "<seconds since 1970>-<number>". All on the server's thread.
 */
#ifndef D2REALM_BIN_H
#define D2REALM_BIN_H

#include <stdint.h>

#include <string>
#include <vector>

namespace Realm {

constexpr int kBinDays = 30;

struct BinEntry {
    std::string sId, sAccount, sName; /* sName: the character; empty for an account */
    int64_t nDeleted = 0;
    /* The saves in it, as paths from the data folder. */
    std::vector<std::string> aSaves;
    bool bAccount = false;
};

/* The character must be in no game. Its name is free again afterwards. */
bool BinCharacter(const std::string& sAccount, const std::string& sName);
/* The account, with its characters and all that is kept beside it. None may be in a game. */
bool BinAccount(const std::string& sAccount);

std::vector<std::string> BinIds(); /* newest first */
bool BinRead(const std::string& sId, BinEntry& tEntry);
/* Empty when it is back, else a sentence that says why not. */
std::string BinRestore(const std::string& sId);
bool BinDelete(const std::string& sId);
/* Removes what has been there longer than kBinDays, a few at a time. */
void BinExpire();

}  // namespace Realm

#endif
