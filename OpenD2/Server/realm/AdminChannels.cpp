/*
 * The host's channel (Admin.cpp): the chat's channels, and who may keep order in them.
 *
 *   channels                           who is where, who is silenced, the helpers
 *   channel-move <account> <channel>
 *   channel-throw <account>
 *   channel-close <channel>            those in it go to the arrival channel
 *   channel-open <channel>
 *   channel-arrival <channel>
 *   channel-unban <channel> <account>
 *   silence <account> <minutes>        0 ends it
 *   chat-helper <account> <0|1>
 */
#include <stdlib.h>
#include <time.h>

#include <algorithm>

#include "AdminParts.h"
#include "Channels.h"
#include "Store.h"

namespace Realm {

namespace {

constexpr char kFile[] = "channels.txt";
constexpr size_t kMaxFile = 64 * 1024;
constexpr long kMaxSilenceMinutes = 30 * 24 * 60;

bool Same(const std::string& a, const std::string& b) { return Lower(a) == Lower(b); }

bool Has(const std::vector<std::string>& a, const std::string& s) {
    return std::any_of(a.begin(), a.end(), [&](const std::string& t) { return Same(s, t); });
}

void Remove(std::vector<std::string>& a, const std::string& s) {
    a.erase(std::remove_if(a.begin(), a.end(), [&](const std::string& t) { return Same(s, t); }), a.end());
}

bool Exists(const std::string& sAccount) {
    uint8_t aSalt[32], aVerifier[32];
    return LoadAccount(sAccount, aSalt, aVerifier);
}

/* The logons of an account that are in a channel. */
std::vector<Conn*> InChannels(const std::string& sAccount) {
    std::vector<Conn*> a;
    for (Conn& tConn : Connections()) {
        if (!tConn.bDead && !tConn.sChannel.empty() && Same(tConn.sAccount, sAccount)) {
            a.push_back(&tConn);
        }
    }
    return a;
}

std::string List(const std::vector<std::string>& a) {
    std::string s;
    for (const std::string& t : a) {
        s += (s.empty() ? "" : ",") + Quote(t);
    }
    return "[" + s + "]";
}

std::string Channels() {
    const ChannelRules tRules = LoadChannelRules();
    std::vector<std::string> aNames = {tRules.sArrival};
    auto Add = [&](const std::string& s) {
        if (!s.empty() && !Has(aNames, s)) {
            aNames.push_back(s);
        }
    };
    for (const Conn& tConn : Connections()) {
        if (!tConn.bDead) {
            Add(tConn.sChannel);
        }
    }
    for (const std::string& s : tRules.aClosed) {
        Add(s);
    }
    for (const auto& tBan : tRules.aBans) {
        Add(tBan.first);
    }
    std::sort(aNames.begin() + 1, aNames.end(), [](const std::string& a, const std::string& b) { return Lower(a) < Lower(b); });
    std::string sChannels;
    for (const std::string& sName : aNames) {
        std::string sUsers;
        for (const Conn& tConn : Connections()) {
            if (tConn.bDead || tConn.sChannel.empty() || !Same(tConn.sChannel, sName)) {
                continue;
            }
            sUsers += (sUsers.empty() ? "" : ",") + ("{\"account\":" + Quote(tConn.sAccount)) + ",\"name\":" +
                Quote(tConn.sChatName) + ",\"character\":" + Quote(tConn.sCharacter) + ",\"helper\":" +
                Bool(tRules.Helper(tConn.sAccount)) + ",\"silenced\":" +
                std::to_string(tRules.Silenced(tConn.sAccount)) + "}";
        }
        std::vector<std::string> aBanned;
        for (const auto& tBan : tRules.aBans) {
            if (Same(tBan.first, sName)) {
                aBanned.push_back(tBan.second);
            }
        }
        sChannels += (sChannels.empty() ? "" : ",") + ("{\"name\":" + Quote(sName)) + ",\"closed\":" +
            Bool(tRules.Closed(sName)) + ",\"users\":[" + sUsers + "],\"banned\":" + List(aBanned) + "}";
    }
    std::string sSilenced;
    for (const auto& tSilence : tRules.aSilences) {
        const int64_t nLeft = tRules.Silenced(tSilence.first);
        if (nLeft) {
            sSilenced += (sSilenced.empty() ? "" : ",") + ("{\"account\":" + Quote(tSilence.first)) + ",\"seconds\":" +
                std::to_string(nLeft) + "}";
        }
    }
    std::vector<std::string> aHelpers;
    for (const std::string& s : tRules.aHelpers) {
        if (tRules.Helper(s)) {
            aHelpers.push_back(s);
        }
    }
    return "{\"arrival\":" + Quote(tRules.sArrival) + ",\"channels\":[" + sChannels + "],\"silenced\":[" + sSilenced +
        "],\"helpers\":" + List(aHelpers) + "}";
}

std::string Kept(const ChannelRules& tRules) {
    return SaveChannelRules(tRules) ? "{}" : Error("It could not be written.");
}

std::string Move(const std::string& sAccount, const std::string& sAsked) {
    const std::string sChannel = ChannelName(sAsked);
    if (sChannel.empty()) {
        return Error("Name a channel.");
    }
    if (LoadChannelRules().Closed(sChannel)) {
        return Error("That channel is closed.");
    }
    const std::vector<Conn*> aConns = InChannels(sAccount);
    if (aConns.empty()) {
        return Error("They are not in a channel.");
    }
    for (Conn* pConn : aConns) {
        if (!Same(pConn->sChannel, sChannel) && !PutInChannel(*pConn, sChannel, "The host moved you to this channel.")) {
            return Error("That channel is full.");
        }
    }
    Log("admin: moved %s to %s", sAccount.c_str(), sChannel.c_str());
    return "{}";
}

std::string Throw(const std::string& sAccount) {
    const std::vector<Conn*> aConns = InChannels(sAccount);
    if (aConns.empty()) {
        return Error("They are not in a channel.");
    }
    for (Conn* pConn : aConns) {
        PutOut(*pConn, "The host has thrown you out of the channel.");
    }
    Log("admin: threw %s out of the channel", sAccount.c_str());
    return "{}";
}

std::string Close(const std::string& sAsked) {
    const std::string sChannel = ChannelName(sAsked);
    ChannelRules tRules = LoadChannelRules();
    if (sChannel.empty()) {
        return Error("Name a channel.");
    }
    if (Same(sChannel, tRules.sArrival)) {
        return Error("People arrive in that channel. Choose another one for that first.");
    }
    if (Same(sChannel, kVoid)) {
        return Error("That channel cannot be closed.");
    }
    if (!tRules.Closed(sChannel)) {
        if (tRules.aClosed.size() >= kMaxClosed) {
            return Error("Too many channels are closed. Open one first.");
        }
        tRules.aClosed.push_back(sChannel);
    }
    if (!SaveChannelRules(tRules)) {
        return Error("It could not be written.");
    }
    for (Conn& tConn : Connections()) {
        if (!tConn.bDead && !tConn.sChannel.empty() && Same(tConn.sChannel, sChannel)) {
            PutOut(tConn, "The host has closed the channel " + sChannel + ".");
        }
    }
    Log("admin: closed the channel %s", sChannel.c_str());
    return "{}";
}

std::string Arrival(const std::string& sAsked) {
    const std::string sChannel = ChannelName(sAsked);
    ChannelRules tRules = LoadChannelRules();
    if (sChannel.empty() || Same(sChannel, kVoid)) {
        return Error("Name a channel.");
    }
    if (tRules.Closed(sChannel)) {
        return Error("That channel is closed. Open it first.");
    }
    tRules.sArrival = sChannel;
    Log("admin: people arrive in %s", sChannel.c_str());
    return Kept(tRules);
}

std::string Silence(const std::string& sAccount, const std::string& sMinutes) {
    char* pEnd = nullptr;
    const long nMinutes = strtol(sMinutes.c_str(), &pEnd, 10);
    if (sMinutes.empty() || *pEnd || nMinutes < 0 || nMinutes > kMaxSilenceMinutes) {
        return Error("A silence lasts from 1 minute to 30 days.");
    }
    if (!Exists(sAccount)) {
        return Error("There is no such account.");
    }
    const std::string sKey = Lower(sAccount);
    ChannelRules tRules = LoadChannelRules();
    const bool bWas = tRules.Silenced(sKey) > 0;
    auto& a = tRules.aSilences;
    a.erase(std::remove_if(a.begin(), a.end(), [&](const std::pair<std::string, int64_t>& t) {
        return t.first == sKey || !tRules.Silenced(t.first);
    }), a.end());
    if (nMinutes) {
        if (a.size() >= kMaxSilences) {
            return Error("Too many accounts are silenced.");
        }
        a.emplace_back(sKey, (int64_t)time(nullptr) + nMinutes * 60);
    }
    if (!SaveChannelRules(tRules)) {
        return Error("It could not be written.");
    }
    for (Conn& tConn : Connections()) {
        if (!tConn.bDead && !tConn.sChatName.empty() && Lower(tConn.sAccount) == sKey && (nMinutes || bWas)) {
            Tell(tConn, nMinutes ? "The host has silenced you for " + Minutes(nMinutes * 60) + "."
                                 : std::string("You may talk again."));
        }
    }
    Log("admin: %s is silenced for %ld minutes", sAccount.c_str(), nMinutes);
    return "{}";
}

std::string Helper(const std::string& sAccount, bool bOn) {
    if (bOn && !Exists(sAccount)) {
        return Error("There is no such account.");
    }
    const std::string sKey = Lower(sAccount);
    ChannelRules tRules = LoadChannelRules();
    Remove(tRules.aHelpers, sKey);
    if (bOn) {
        /* A name whose account is in the bin keeps its place, to be a helper again when it
           comes back, unless the place is needed. */
        for (size_t i = tRules.aHelpers.size(); i-- > 0 && tRules.aHelpers.size() >= kMaxHelpers;) {
            if (!tRules.Helper(tRules.aHelpers[i])) {
                tRules.aHelpers.erase(tRules.aHelpers.begin() + i);
            }
        }
        if (tRules.aHelpers.size() >= kMaxHelpers) {
            return Error("There are too many helpers already.");
        }
        tRules.aHelpers.push_back(sKey);
    }
    if (Exists(sAccount) && !WriteAccountFile(sAccount, ".helper", bOn ? "1\n" : "")) {
        return Error("It could not be written.");
    }
    if (!SaveChannelRules(tRules)) {
        return Error("It could not be written.");
    }
    ShowFlags(sAccount);
    for (Conn& tConn : Connections()) {
        if (!tConn.bDead && !tConn.sChatName.empty() && Lower(tConn.sAccount) == sKey) {
            Tell(tConn, bOn ? "You are a chat helper now: /kick, /ban and /unban work for you."
                            : "You are no longer a chat helper.");
        }
    }
    Log("admin: %s is %s chat helper", sAccount.c_str(), bOn ? "a" : "no longer a");
    return "{}";
}

}  // namespace

bool ChannelRules::Closed(const std::string& sChannel) const { return Has(aClosed, sChannel); }

bool ChannelRules::Banned(const std::string& sChannel, const std::string& sAccount) const {
    return std::any_of(aBans.begin(), aBans.end(), [&](const std::pair<std::string, std::string>& t) {
        return Same(t.first, sChannel) && Same(t.second, sAccount);
    });
}

bool ChannelRules::Unban(const std::string& sChannel, const std::string& sAccount) {
    const size_t nWas = aBans.size();
    aBans.erase(std::remove_if(aBans.begin(), aBans.end(), [&](const std::pair<std::string, std::string>& t) {
        return Same(t.first, sChannel) && Same(t.second, sAccount);
    }), aBans.end());
    return aBans.size() != nWas;
}

bool ChannelRules::Helper(const std::string& sAccount) const {
    return Has(aHelpers, sAccount) && !ReadAccountFile(sAccount, ".helper").empty();
}

int64_t ChannelRules::Silenced(const std::string& sAccount) const {
    for (const auto& t : aSilences) {
        if (Same(t.first, sAccount)) {
            return std::max<int64_t>(t.second - (int64_t)time(nullptr), 0);
        }
    }
    return 0;
}

/* One line for each thing, its words between tabs, which no name holds. */
ChannelRules LoadChannelRules() {
    ChannelRules tRules;
    const std::string s = ReadHostFile(kFile, kMaxFile);
    for (size_t nAt = 0, nEnd; (nEnd = s.find('\n', nAt)) != std::string::npos; nAt = nEnd + 1) {
        Words a(1);
        for (char c : s.substr(nAt, nEnd - nAt)) {
            if (c == '\t') {
                a.emplace_back();
            } else {
                a.back() += c;
            }
        }
        if (a.size() == 2 && a[0] == "arrival") {
            tRules.sArrival = a[1];
        } else if (a.size() == 2 && a[0] == "closed") {
            tRules.aClosed.push_back(a[1]);
        } else if (a.size() == 2 && a[0] == "helper") {
            tRules.aHelpers.push_back(a[1]);
        } else if (a.size() == 3 && a[0] == "ban") {
            tRules.aBans.emplace_back(a[1], a[2]);
        } else if (a.size() == 3 && a[0] == "silence") {
            tRules.aSilences.emplace_back(a[1], strtoll(a[2].c_str(), nullptr, 10));
        }
    }
    return tRules;
}

bool SaveChannelRules(const ChannelRules& tRules) {
    std::string s = "arrival\t" + tRules.sArrival + "\n";
    for (const std::string& t : tRules.aClosed) {
        s += "closed\t" + t + "\n";
    }
    for (const std::string& t : tRules.aHelpers) {
        s += "helper\t" + t + "\n";
    }
    for (const auto& t : tRules.aBans) {
        s += "ban\t" + t.first + "\t" + t.second + "\n";
    }
    for (const auto& t : tRules.aSilences) {
        s += "silence\t" + t.first + "\t" + std::to_string(t.second) + "\n";
    }
    return s.size() <= kMaxFile && WriteHostFile(kFile, s);
}

std::string ChannelName(const std::string& sAsked) {
    std::string r;
    for (char c : sAsked) {
        if ((uint8_t)c >= 0x20 && c != 0x7f && r.size() < kMaxChannelName) {
            r += c;
        }
    }
    return Same(r, kVoid) ? std::string(kVoid) : r;
}

std::string Minutes(int64_t nSeconds) {
    auto Count = [](int64_t n, const char* szWhat) { return std::to_string(n) + " " + szWhat + (n == 1 ? "" : "s"); };
    const int64_t nMinutes = (nSeconds + 59) / 60;
    if (nMinutes < 60) {
        return Count(nMinutes, "minute");
    }
    const std::string sHours = Count(nMinutes / 60, "hour");
    return nMinutes % 60 ? sHours + " and " + Count(nMinutes % 60, "minute") : sHours;
}

bool AnswerChannels(const Words& a, std::string& sOut) {
    const std::string& sWhat = a[0];
    if (sWhat == "channels" && a.size() == 1) {
        sOut = Channels();
    } else if (sWhat == "channel-move" && a.size() == 3) {
        sOut = Move(a[1], a[2]);
    } else if (sWhat == "channel-throw" && a.size() == 2) {
        sOut = Throw(a[1]);
    } else if (sWhat == "channel-close" && a.size() == 2) {
        sOut = Close(a[1]);
    } else if (sWhat == "channel-open" && a.size() == 2) {
        ChannelRules tRules = LoadChannelRules();
        Remove(tRules.aClosed, ChannelName(a[1]));
        Log("admin: opened the channel %s", ChannelName(a[1]).c_str());
        sOut = Kept(tRules);
    } else if (sWhat == "channel-arrival" && a.size() == 2) {
        sOut = Arrival(a[1]);
    } else if (sWhat == "channel-unban" && a.size() == 3) {
        ChannelRules tRules = LoadChannelRules();
        if (!tRules.Unban(ChannelName(a[1]), a[2])) {
            sOut = Error("They are not banned from that channel.");
        } else {
            sOut = Kept(tRules);
        }
    } else if (sWhat == "silence" && a.size() == 3) {
        sOut = Silence(a[1], a[2]);
    } else if (sWhat == "chat-helper" && a.size() == 3 && (a[2] == "0" || a[2] == "1")) {
        sOut = Helper(a[1], a[2] == "1");
    } else {
        return false;
    }
    return true;
}

void TickChannels() {}

}  // namespace Realm
