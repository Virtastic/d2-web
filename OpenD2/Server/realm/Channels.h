/*
 * What the host and the chat helpers have decided about the channels (AdminChannels.cpp), and
 * what the chat (Chat.cpp) does to people because of it.
 */
#ifndef D2REALM_CHANNELS_H
#define D2REALM_CHANNELS_H

#include <stdint.h>

#include <string>
#include <utility>
#include <vector>

#include "Realm.h"

namespace Realm {

/* Where one goes who is thrown out of the arrival channel, as on Battle.net: nobody sees or
   hears anybody there. */
constexpr char kVoid[] = "The Void";
constexpr size_t kMaxChannelName = 31;

/* Kept in channels.txt in the data folder. Accounts are in lower case. */
struct ChannelRules {
    std::string sArrival = "Diablo II";
    std::vector<std::string> aClosed;
    std::vector<std::string> aHelpers;
    std::vector<std::pair<std::string, std::string>> aBans;  /* channel, account */
    std::vector<std::pair<std::string, int64_t>> aSilences;  /* account, until when */

    bool Closed(const std::string& sChannel) const;
    bool Banned(const std::string& sChannel, const std::string& sAccount) const;
    bool Unban(const std::string& sChannel, const std::string& sAccount);
    /* Listed, and the account is still the one that was named. */
    bool Helper(const std::string& sAccount) const;
    /* Seconds left, or 0. */
    int64_t Silenced(const std::string& sAccount) const;
};

constexpr size_t kMaxClosed = 50;
constexpr size_t kMaxHelpers = 50;
constexpr size_t kMaxChannelBans = 200;
constexpr size_t kMaxSilences = 200;

ChannelRules LoadChannelRules();
bool SaveChannelRules(const ChannelRules& tRules);

/* A channel's name as it is taken: no control characters, not too long. */
std::string ChannelName(const std::string& sAsked);
/* "4 minutes", "1 hour and 5 minutes". */
std::string Minutes(int64_t nSeconds);

/* Chat.cpp. Puts a logon that is in chat into that channel, told why. False when it is full. */
bool PutInChannel(Conn& tConn, const std::string& sChannel, const std::string& sWhy);
/* Out of its channel and into the arrival one, or the Void when that is the one it leaves. */
void PutOut(Conn& tConn, const std::string& sWhy);
/* A line of the realm's own to one logon. */
void Tell(Conn& tConn, const std::string& sText);
/* The others see again whether this account is a helper. */
void ShowFlags(const std::string& sAccount);

}  // namespace Realm

#endif
