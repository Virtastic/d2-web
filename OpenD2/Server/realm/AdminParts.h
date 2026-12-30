/*
 * What the parts of the host's channel (Admin.cpp) share. A part answers the requests it knows:
 * a[0] is the request, the rest its words. It returns false for one that is not its own.
 */
#ifndef D2REALM_ADMIN_PARTS_H
#define D2REALM_ADMIN_PARTS_H

#include <string>
#include <vector>

#include "Realm.h"

namespace Realm {

using Words = std::vector<std::string>;

/* A JSON string. Bytes past ASCII, which a game's name may have, go as Latin-1. */
std::string Quote(const std::string& s);
const char* Bool(bool b);
/* {"error":"..."}: a sentence for the host to read. */
std::string Error(const std::string& sWhat);

/* The logon an account has now, or null. */
Conn* LogonOf(const std::string& sAccount);
/* A character as the save's header has it, as a JSON object; empty when there is none. */
std::string CharacterJson(const std::string& sAccount, const std::string& sName);
/* Ends an account's connections and takes its characters out of their games, saved as when a
   player leaves. False when it had none. */
bool KickAccount(const std::string& sAccount);

/* A save put back from the bin or a backup (by its path in the data folder) that was on the ladder
   of a season which has ended since (AdminSeason.cpp), and the taking of its ladder flag, which
   does nothing to any other save and is false when it cannot be written. */
bool OfEndedSeason(const std::string& sPath);
bool LeaveEndedSeason(const std::string& sPath);
/* The same for the ladder stash pages of a folder of saves, by its path in the data folder. */
bool LeaveEndedSeasonStash(const std::string& sFolder);

/* Whether a season's end has kept failing for a while: a backup may then be taken, and a full one
   restored (AdminSeason.cpp). It waits while either runs. */
bool SeasonStuck();
bool BackupRunning(); /* Admin.cpp */

bool AnswerPlayers(const Words& a, std::string& sOut);  /* characters, games, messages, the bin */
bool AnswerSeason(const Words& a, std::string& sOut);   /* the ladder and its seasons */
bool AnswerChannels(const Words& a, std::string& sOut); /* chat channels and who may keep order */
bool AnswerRules(const Words& a, std::string& sOut);    /* bans, new accounts, limits, name, numbers */

/* Each is run from the server's loop, whether or not there is a host's channel, and sees to its
   own pace. */
void TickPlayers();
void TickSeason();
void TickChannels();
void TickRules();

}  // namespace Realm

#endif
