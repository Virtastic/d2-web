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

#include <map>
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
/* A save's line, when it is a ladder character's; the board's order; and whether a line is of a kind and class. */
bool LadderRowOf(const std::string& sName, const std::vector<uint8_t>& aData, LadderRow& tRow);
bool LadderBefore(const LadderRow& x, const LadderRow& y);
bool LadderKind(const LadderRow& tRow, uint32_t nKind, int nClass);
/* The characters the host keeps off the board (seasons/off), by name, with whose they were. */
std::map<std::string, std::string> OffLadder();
/* The board is read anew when next asked for. */
void ForgetLadder();
/* Whether a season is ending (AdminSeason.cpp). */
bool SeasonChanging();
/* Takes the ladder flag from a save, by its path in the data folder; every other byte and its time
   stay as they were. */
bool EndLadder(const std::string& sPath);

/* A classic character becomes an expansion one, for good. */
bool UpgradeCharacter(const std::string& sAccount, const std::string& sName);

/* Stash pages (Source/D2Game/Player/StashFile.h). A character's own are beside its save, and an
   account's characters of one kind share one file:
     chars/<account>/<character>.d2x
     chars/<account>/softcore.sss, hardcore.sss, ladder.sss, ladder-hardcore.sss
     chars/<account>/ended-<season>-softcore.sss (or -hardcore): a season's ladder pages that are
                     still to be added to the others
   Files that change together are written through a journal, chars/<account>/.journal, so that
   after a stop at any point they are all as before or all as after. Whatever reads or writes an
   account's files finishes a journal that was left first. */
constexpr int kStashKinds = 4;
/* The kind of shared pages a character of this status has (bit 0 hardcore, bit 1 ladder), or -1:
   classic characters have no pages. */
int StashKind(uint32_t nStatus);
bool SharedStashName(const std::string& sFile);
/* True with no bytes when there is no file; false when there is one and it cannot be read. */
bool LoadOwnStash(const std::string& sAccount, const std::string& sName, std::vector<uint8_t>& aData);
bool LoadSharedStash(const std::string& sAccount, int nKind, std::vector<uint8_t>& aData);

struct FileBytes {
    const uint8_t* p = nullptr; /* null: that file is left as it is */
    size_t n = 0;
};
/* The save of a character that exists and its pages, all or nothing. */
bool StoreCharacterStash(const std::string& sAccount, const std::string& sName, const void* pSave, size_t nSize,
    FileBytes tOwn, int nKind, FileBytes tShared);

/* The next three take a folder of saves by its path in the data folder.
   Finishes what a journal there says; false when it cannot. */
bool RecoverSaves(const std::string& sFolder);
/* The ladder's shared pages are of a season that has ended: they are put aside, to be added to
   the others. Repeating it changes nothing. */
bool SetAsideLadderStash(const std::string& sFolder, int nSeason);
/* Adds what was put aside to the softcore (or hardcore) shared pages, which nobody may hold
   meanwhile. Pages that cannot be read or do not fit stay where they are. False when the disk
   failed, to be tried again. */
bool MergeEndedStash(const std::string& sFolder, bool bHardcore);
/* The files of a folder of saves as they are at this moment, by their paths in the data folder. */
bool AccountFiles(const std::string& sFolder, std::vector<std::string>& aPaths);

/* Called between the steps of a journalled write: a test stops the process there. */
extern void (*gpfnStoreStep)();

/* What is kept beside an account, as accounts/<account><suffix>: empty when there is none, and
   writing an empty one removes it. Never written for an account that does not exist. */
std::string ReadAccountFile(const std::string& sAccount, const char* szSuffix);
bool WriteAccountFile(const std::string& sAccount, const char* szSuffix, const std::string& sData);
/* Whether the host has banned it (Account.h), and until when (0: for good) and why. */
struct AccountBan {
    int64_t nUntil = 0;
    std::string sReason;
};
bool ReadBan(const std::string& sAccount, AccountBan& tBan);
bool Banned(const std::string& sAccount);
/* The accounts a ban is kept for, those that have run out included. */
std::vector<std::string> BanFiles();
/* A file of the host's own in the data folder, such as motd.txt; writing an empty one removes it. */
std::string ReadHostFile(const char* szName, size_t nMax = 1024);
bool WriteHostFile(const char* szName, const std::string& sData);
bool MakeHostFolder(const std::string& sName);
/* Adds to the end of one, on the disk when it returns. */
bool AppendHostFile(const std::string& sName, const std::string& sData);
/* Removes a folder of files, as much of it as there is time for until nUntilMs (NowMs); true once
   it is gone. */
bool RemoveHostFolder(const std::string& sName, int64_t nUntilMs);
/* A second name in the data folder for a file that is there; true also when the name is taken. */
bool LinkHostFile(const std::string& sFrom, const std::string& sTo);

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
/* The files have been put back from a backup, or a season has begun to end: whatever keeps some
   of them in memory reads them again once this number has changed. */
uint32_t DataGeneration();
void DataReplaced();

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
