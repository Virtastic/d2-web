/*
 * What d2realm keeps on disk, under its data folder:
 *   accounts/<account>.acct    the SRP salt and verifier, 64 bytes
 *   accounts/<account>.<what>  what else the account has: profile, friends, e-mail, a ban
 *   banned-addresses           the addresses banned with an account (Account.cpp)
 *
 * A file name is only ever made from a name that passed its rules below, lower-cased, so no
 * name a client sends can leave the folder or collide with another by case.
 */
#ifndef D2REALM_STORE_H
#define D2REALM_STORE_H

#include <stdint.h>

#include <string>
#include <vector>

namespace Realm {

/* 2 to 15 letters, digits, '-' and '_', at least one of them a letter. */
bool ValidAccountName(const std::string& sName);
std::string Lower(const std::string& s);
std::string Upper(const std::string& s);

bool StoreOpen(const std::string& sFolder);
bool LoadAccount(const std::string& sName, uint8_t aSalt[32], uint8_t aVerifier[32]);

enum StoreResult { STORE_OK, STORE_EXISTS, STORE_FAILED };
StoreResult CreateAccount(const std::string& sName, const uint8_t aSalt[32], const uint8_t aVerifier[32]);

/* A new password's salt and verifier for an account that exists, all or nothing. */
bool ChangeAccount(const std::string& sName, const uint8_t aSalt[32], const uint8_t aVerifier[32]);

/* Characters:
 *   names/<character>                 the account that owns the name (names are realm-wide)
 *   chars/<account>/<character>.d2s   the save, as the game server last stored it
 */
constexpr int kMaxCharacters = 8; /* what the client's list asks for (McpConnect.cpp SendCharList2) */

/* 2 to 15 letters, with at most one '-' or '_' inside. */
bool ValidCharacterName(const std::string& sName);
/* A new character: a save that is the header alone, marked new, which the game server turns
   into a level 1 character (PlayerSave2.cpp ParseHeaderAndCreateUnit). nStatus is the client's
   hardcore 0x04, expansion 0x20 and ladder 0x40 bits. */
StoreResult CreateCharacter(const std::string& sAccount, const std::string& sName, int nClass,
    uint32_t nStatus);
bool DeleteCharacter(const std::string& sAccount, const std::string& sName);
std::vector<std::string> ListCharacters(const std::string& sAccount);
bool LoadCharacterSave(const std::string& sAccount, const std::string& sName, std::vector<uint8_t>& aData);
/* Replaces the save of a character that exists, all or nothing. */
bool StoreCharacterSave(const std::string& sAccount, const std::string& sName, const void* pData, size_t nSize);
/* The character as the client's lists and chat draw it (CharSel.cpp sSaveFileParseSaveData):
   looks, class, level and flags, no zero byte. Empty when there is no such character. */
std::string CharacterPortrait(const std::string& sAccount, const std::string& sName);

/* One line of the ladder board: the client's stats word is class (bits 0-3), died (4),
   hardcore (5), expansion (6), acts passed (8-12) and level (16-23). */
struct LadderRow {
    std::string sName;
    uint64_t nExperience = 0;
    uint32_t nStats = 0;
};

/* The ladder characters of one kind (0x04 hardcore, 0x20 expansion), most experience first;
   nClass -1 for all. The saves are read at most twice a minute. */
std::vector<LadderRow> Ladder(uint32_t nKind, int nClass);

/* A classic character becomes an expansion one, for good. */
bool UpgradeCharacter(const std::string& sAccount, const std::string& sName);

/* What is kept beside an account, as accounts/<account><suffix>: empty when there is none, and
   writing an empty one removes it. Never written for an account that does not exist. */
std::string ReadAccountFile(const std::string& sAccount, const char* szSuffix);
bool WriteAccountFile(const std::string& sAccount, const char* szSuffix, const std::string& sData);
/* Whether the host has banned it (Account.h). */
bool Banned(const std::string& sAccount);
/* A file of the host's own in the data folder, such as motd.txt; writing an empty one removes it. */
std::string ReadHostFile(const char* szName, size_t nMax = 1024);
bool WriteHostFile(const char* szName, const std::string& sData);

/* For the host (Admin.cpp). Accounts by name, in lower case. */
std::vector<std::string> ListAccounts();
/* The account a character belongs to, or empty. */
std::string OwnerOf(const std::string& sCharacter);
/* When one of its characters was last stored, in seconds since 1970; 0 without a character. */
int64_t LastPlayed(const std::string& sAccount);
/* The account, its characters and all that is kept beside it, for good. None of them may be in
   a game. */
bool DeleteAccount(const std::string& sAccount);
/* Every file and folder of the data, by its path in it (a folder's ends with a slash, and comes
   before what is in it), and one of them with the time it was written. */
std::vector<std::string> DataFiles();
bool ReadDataFile(const std::string& sPath, std::string& sData, int64_t& nTime);

/* Whom a limit counts: an IPv4 address, or the /64 a player has of IPv6. */
std::string Guesser(const std::string& sIp);
/* At most nMax events for one key in nWindowMs: false once that many have been counted. */
bool Allow(const std::string& sKey, int nMax, int64_t nWindowMs);
/* Counts nothing; false when Allow would refuse. */
bool Allowed(const std::string& sKey, int nMax, int64_t nWindowMs);
/* The most keys counted at once, and how many are now. */
constexpr size_t kMaxLimits = 50000;
size_t LimitKeys();

}  // namespace Realm

#endif
