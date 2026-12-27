/*
 * d2realm's chat: channels, what is typed at them and in a game, and who is about. The formats
 * are the 1.14d client's, from Source/Bnclient and D2Multi (ComCallback.cpp, ChatDlg.cpp) and,
 * in a game, D2Client/UI/Chat.cpp. The client handles /r, /ignore, /squelch, /filtermsg and
 * /home itself when they are typed in a channel; its squelch buttons send theirs here.
 *
 * What the host and the chat helpers decide is kept by AdminChannels.cpp. Somebody is moved by
 * what a join of their own would have told them: the client empties its list at the channel's
 * name and fills it from the users that follow (ComCallback.cpp HandleJoinedChannel).
 */
#include <stdio.h>
#include <time.h>

#include "Account.h"
#include "Channels.h"
#include "Games.h"
#include "Realm.h"
#include "Rules.h"
#include "Store.h"

namespace Realm {

namespace {

/* Chat event ids, as ComCallback.cpp dispatches them. */
enum {
    EID_SHOWUSER = 1,
    EID_JOIN = 2,
    EID_LEAVE = 3,
    EID_WHISPER = 4,
    EID_TALK = 5,
    EID_CHANNEL = 7,
    EID_USERFLAGS = 9,
    EID_WHISPERSENT = 10,
    EID_INFO = 18,
    EID_ERROR = 19,
    EID_EMOTE = 23
};

constexpr size_t kMaxChannelUsers = 40;
constexpr size_t kMaxLine = 223;
constexpr size_t kMaxAway = 80;
/* A user's flag for the channel's operator: the client draws them as one and lists them first
   (ComCallback.cpp sCreateChannelUser, UpdateChannelUserList). */
constexpr uint32_t kOperator = 0x02;

/* SID_CHATEVENT: id, flags, ping, address, account, authority, user, text. */
void ChatEvent(Conn& tTo, uint32_t nEvent, const std::string& sUser, const std::string& sText, uint32_t nFlags = 0) {
    Writer tReply;
    tReply.U32(nEvent).U32(nFlags).U32(0).U32(0).U32(0).U32(0).Str(sUser).Str(sText);
    SendBncs(tTo, 0x0f, tReply);
}

uint32_t Flags(const ChannelRules& tRules, const Conn& tConn) {
    return tRules.Helper(tConn.sAccount) ? kOperator : 0;
}

void Info(Conn& tTo, const std::string& sText) { ChatEvent(tTo, EID_INFO, tTo.sChatName, sText); }
void Error(Conn& tTo, const std::string& sText) { ChatEvent(tTo, EID_ERROR, tTo.sChatName, sText); }

/* No control characters, and no longer than a chat line. */
std::string Clean(const std::string& s, size_t nMax) {
    std::string r;
    for (char c : s) {
        if ((uint8_t)c >= 0x20 && c != 0x7f && r.size() < nMax) {
            r += c;
        }
    }
    return r;
}

bool IsVoid(const std::string& sChannel) { return Lower(sChannel) == Lower(kVoid); }

/* Who is heard there: nobody in the Void. */
std::vector<Conn*> Members(const std::string& sChannel) {
    std::vector<Conn*> aMembers;
    if (IsVoid(sChannel)) {
        return aMembers;
    }
    for (Conn& tConn : Connections()) {
        if (!tConn.bDead && !tConn.sChannel.empty() && Lower(tConn.sChannel) == Lower(sChannel)) {
            aMembers.push_back(&tConn);
        }
    }
    return aMembers;
}

/* The logon that has taken this name in chat, wherever it is now. */
Conn* ByChatName(const std::string& sName) {
    for (Conn& tConn : Connections()) {
        if (!tConn.bDead && !tConn.sChatName.empty() && Lower(tConn.sChatName) == Lower(sName)) {
            return &tConn;
        }
    }
    return nullptr;
}

/* Somebody a line can reach: in a channel, or in a game, where the client shows it too. */
bool Present(const Conn& tConn) {
    return !tConn.sChannel.empty() || CharacterBusy(tConn.sCharacter);
}

/* "*account", or a name that is an account or, failing that, a character. */
Conn* FindUser(const std::string& sAsked) {
    const bool bAccount = !sAsked.empty() && sAsked[0] == '*';
    const std::string sName = bAccount ? sAsked.substr(1) : sAsked;
    Conn* pFound = ByChatName(sName);
    if (pFound && Present(*pFound)) {
        return pFound;
    }
    if (!bAccount && !sName.empty()) {
        for (Conn& tConn : Connections()) {
            if (!tConn.bDead && !tConn.sChatName.empty() && Lower(tConn.sCharacter) == Lower(sName) && Present(tConn)) {
                return &tConn;
            }
        }
    }
    return nullptr;
}

/* "Name (*account)", or the account alone before a character is chosen. */
std::string Who(const Conn& tConn) {
    return tConn.sCharacter.empty() ? tConn.sChatName : tConn.sCharacter + " (*" + tConn.sChatName + ")";
}

std::string Where(const Conn& tConn) {
    bool bPrivate = false;
    const std::string sGame = GameOf(tConn.sCharacter, bPrivate);
    if (!sGame.empty()) {
        return bPrivate ? "in a private game" : "in the game " + sGame;
    }
    return tConn.sChannel.empty() ? "on the way into a game" : "in channel " + tConn.sChannel;
}

/* What others draw this user from: the product, then realm, character and portrait. */
std::string Statstring(const Conn& tConn) {
    std::string s = tConn.bExpansion ? "PX2D" : "VD2D";
    if (!tConn.sCharacter.empty()) {
        std::string sPortrait = CharacterPortrait(tConn.sAccount, tConn.sCharacter);
        if (!sPortrait.empty()) {
            s += Rules().sName + "," + tConn.sCharacter + "," + sPortrait;
        }
    }
    return s;
}

/* The first word, and what follows it. */
std::string Split(std::string& sRest) {
    const size_t nSpace = sRest.find(' ');
    std::string sWord = sRest.substr(0, nSpace);
    sRest = nSpace == std::string::npos ? std::string() : sRest.substr(nSpace + 1);
    return sWord;
}

/* True, and told how long still, when the host has silenced them. */
bool Silenced(Conn& tConn) {
    const int64_t nLeft = LoadChannelRules().Silenced(tConn.sAccount);
    if (nLeft) {
        Error(tConn, "You are silenced. You can talk again in " + Minutes(nLeft) + ".");
    }
    return nLeft > 0;
}

/* Why they may not be in that channel, or nullptr. */
const char* Refused(const ChannelRules& tRules, const Conn& tConn, const std::string& sChannel) {
    if (IsVoid(sChannel)) {
        return nullptr;
    }
    if (tRules.Closed(sChannel)) {
        return "That channel is closed.";
    }
    if (tRules.Banned(sChannel, tConn.sAccount)) {
        return "You are banned from that channel.";
    }
    return Members(sChannel).size() >= kMaxChannelUsers ? "That channel is full." : nullptr;
}

void Enter(Conn& tConn, const ChannelRules& tRules, std::string sChannel) {
    std::vector<Conn*> aMembers = Members(sChannel);
    if (!aMembers.empty()) {
        sChannel = aMembers.front()->sChannel;
    }
    LeaveChat(tConn);
    tConn.sChannel = sChannel;
    ChatEvent(tConn, EID_CHANNEL, tConn.sChatName, sChannel);
    if (IsVoid(sChannel)) {
        ChatEvent(tConn, EID_SHOWUSER, tConn.sChatName, tConn.sStatstring, Flags(tRules, tConn));
    }
    const uint32_t nOwn = Flags(tRules, tConn);
    for (Conn* pMember : Members(sChannel)) {
        ChatEvent(tConn, EID_SHOWUSER, pMember->sChatName, pMember->sStatstring, Flags(tRules, *pMember));
        if (pMember != &tConn) {
            ChatEvent(*pMember, EID_JOIN, tConn.sChatName, tConn.sStatstring, nOwn);
        }
    }
    Log("#%u %s joined %s", tConn.nId, tConn.sChatName.c_str(), sChannel.c_str());
}

/* Into the arrival channel, or the next of its number when it is full; the Void when they are
   leaving it or may not be there. */
void Land(Conn& tConn, const ChannelRules& tRules, const std::string& sWhy) {
    std::string sTo = kVoid;
    const std::string& sArrival = tRules.sArrival;
    if (Lower(tConn.sChannel) != Lower(sArrival) && !tRules.Banned(sArrival, tConn.sAccount)) {
        for (int i = 1; i < 100; i++) {
            const std::string s = i == 1 ? sArrival : sArrival.substr(0, kMaxChannelName - 3) + "-" + std::to_string(i);
            if (!Refused(tRules, tConn, s)) {
                sTo = s;
                break;
            }
        }
    }
    Enter(tConn, tRules, sTo);
    Info(tConn, sWhy);
}

/* false: the other does not take whispers now, and tFrom has been told. */
bool Whisper(Conn& tFrom, Conn& tTo, const std::string& sText) {
    if (tTo.bDnd) {
        Info(tFrom, Who(tTo) + " is unavailable (" + tTo.sDnd + ")");
        return false;
    }
    ChatEvent(tTo, EID_WHISPER, tFrom.sChatName, sText);
    ChatEvent(tFrom, EID_WHISPERSENT, tTo.sChatName, sText);
    if (tTo.bAway) {
        Info(tFrom, Who(tTo) + " is away (" + tTo.sAway + ")");
    }
    return true;
}

/* /away and /dnd: with words it marks, without it marks or clears. */
void Mark(Conn& tConn, bool& bOn, std::string& sWords, const std::string& sRest, const char* szDefault,
    const char* szWhat) {
    if (bOn && sRest.empty()) {
        bOn = false;
        Info(tConn, std::string("You are no longer marked as ") + szWhat + ".");
        return;
    }
    bOn = true;
    sWords = sRest.empty() ? szDefault : sRest.substr(0, kMaxAway);
    Info(tConn, std::string("You are now marked as ") + szWhat + ".");
}

/* Friends are account names, one to a line in accounts/<account>.friends. A name is taken
   without asking whether there is such an account, so the list tells nobody that there is. */
constexpr size_t kMaxFriends = 25;

std::vector<std::string> LoadFriends(const std::string& sAccount) {
    std::vector<std::string> aFriends;
    const std::string s = ReadAccountFile(sAccount, ".friends");
    for (size_t nAt = 0, nEnd; (nEnd = s.find('\n', nAt)) != std::string::npos; nAt = nEnd + 1) {
        aFriends.push_back(s.substr(nAt, nEnd - nAt));
    }
    return aFriends;
}

/* Where that account is to be found, or nullptr. */
Conn* Friend(const std::string& sAccount) {
    for (Conn& tConn : Connections()) {
        if (!tConn.bDead && !tConn.sChatName.empty() && Lower(tConn.sAccount) == Lower(sAccount) && Present(tConn)) {
            return &tConn;
        }
    }
    return nullptr;
}

/* /f add|remove|list|msg */
void Friends(Conn& tConn, std::string sRest) {
    const std::string sWhat = Lower(Split(sRest));
    std::vector<std::string> aFriends = LoadFriends(tConn.sAccount);
    if (sWhat == "add" || sWhat == "a" || sWhat == "remove" || sWhat == "r" || sWhat == "del") {
        std::string sName = Split(sRest);
        if (!sName.empty() && sName[0] == '*') {
            sName.erase(0, 1);
        }
        if (!ValidAccountName(sName)) {
            Error(tConn, "Name an account.");
            return;
        }
        size_t nAt = 0;
        while (nAt < aFriends.size() && Lower(aFriends[nAt]) != Lower(sName)) {
            nAt++;
        }
        const bool bAdd = sWhat[0] == 'a';
        if (bAdd && Lower(sName) == Lower(tConn.sAccount)) {
            Error(tConn, "You cannot add yourself.");
            return;
        }
        if (bAdd != (nAt == aFriends.size())) {
            Error(tConn, sName + (bAdd ? " is already on your friends list." : " is not on your friends list."));
            return;
        }
        if (bAdd && aFriends.size() >= kMaxFriends) {
            Error(tConn, "Your friends list is full.");
            return;
        }
        if (bAdd) {
            aFriends.push_back(sName);
        } else {
            aFriends.erase(aFriends.begin() + nAt);
        }
        std::string s;
        for (const std::string& sFriend : aFriends) {
            s += sFriend + "\n";
        }
        if (!WriteAccountFile(tConn.sAccount, ".friends", s)) {
            Error(tConn, "The list could not be kept.");
            return;
        }
        Info(tConn, sName + (bAdd ? " was added to your friends list." : " was removed from your friends list."));
    } else if (sWhat == "list" || sWhat == "l" || sWhat.empty()) {
        if (aFriends.empty()) {
            Info(tConn, "Your friends list is empty. /f add name");
        }
        for (const std::string& sFriend : aFriends) {
            const Conn* pFriend = Friend(sFriend);
            Info(tConn, sFriend + (pFriend ? ": " + Where(*pFriend) : std::string(": offline")));
        }
    } else if (sWhat == "msg" || sWhat == "m") {
        if (Silenced(tConn)) {
            return;
        }
        int nReached = 0;
        for (const std::string& sFriend : aFriends) {
            Conn* pFriend = Friend(sFriend);
            if (pFriend && !sRest.empty()) {
                nReached += Whisper(tConn, *pFriend, sRest);
            }
        }
        if (!nReached) {
            Error(tConn, "None of your friends can take that.");
        }
    } else {
        Error(tConn, "/f add name, /f remove name, /f list, /f msg message");
    }
}

const char* const kHelp[] = {
    "Commands of this realm:",
    "/w name message  (*account), /r reply",
    "/f add name, /f remove name, /f list, /f msg text",
    "/who channel, /whois name, /whoami, /users, /time",
    "/away message, /dnd message, /me text",
    "/join channel, /home channel, /email",
    "/ignore name, /unignore name, /filtermsg word",
};

/* Somebody in the channel: by the name in chat, "*account", account or character. */
Conn* InChannel(const std::string& sChannel, const std::string& sName) {
    const bool bAccount = !sName.empty() && sName[0] == '*';
    const std::string sAsked = Lower(bAccount ? sName.substr(1) : sName);
    /* Not the empty name, which is the character of whoever has chosen none. */
    const std::vector<Conn*> aMembers = sAsked.empty() ? std::vector<Conn*>() : Members(sChannel);
    for (Conn* pMember : aMembers) {
        if (Lower(pMember->sChatName) == sAsked) {
            return pMember;
        }
    }
    for (Conn* pMember : aMembers) {
        if (Lower(pMember->sAccount) == sAsked || (!bAccount && Lower(pMember->sCharacter) == sAsked)) {
            return pMember;
        }
    }
    return nullptr;
}

void Announce(const std::string& sChannel, const std::string& sText) {
    for (Conn* pMember : Members(sChannel)) {
        Info(*pMember, sText);
    }
}

/* /kick, /ban and /unban: a chat helper's, in the channel they are in. */
void Moderate(Conn& tConn, const std::string& sCommand, std::string sRest) {
    ChannelRules tRules = LoadChannelRules();
    if (!tRules.Helper(tConn.sAccount)) {
        Error(tConn, tRules.aHelpers.empty() ? "This realm has no channel operators. /ignore hides somebody from you."
                                             : "Only a chat helper can do that. /ignore hides somebody from you.");
        return;
    }
    const std::string sChannel = tConn.sChannel;
    if (sChannel.empty() || IsVoid(sChannel)) {
        Error(tConn, "Use it in a chat channel.");
        return;
    }
    const std::string sName = Split(sRest);
    const std::string sReason = sRest.empty() ? std::string() : " (" + sRest.substr(0, kMaxAway) + ")";
    Conn* pTarget = InChannel(sChannel, sName);
    const Conn* pUser = pTarget ? pTarget : FindUser(sName);
    std::string sAccount = pUser ? pUser->sAccount : sName.substr(!sName.empty() && sName[0] == '*');
    if (!pUser && !ValidAccountName(sAccount)) {
        Error(tConn, "Name somebody: /" + sCommand + " name");
        return;
    }
    sAccount = Lower(sAccount);
    const std::string sShown = pTarget ? pTarget->sChatName : sAccount;
    if (sCommand == "unban") {
        if (!tRules.Unban(sChannel, sAccount)) {
            Error(tConn, sShown + " is not banned from this channel.");
        } else if (!SaveChannelRules(tRules)) {
            Error(tConn, "It could not be written.");
        } else {
            Announce(sChannel, sShown + " was unbanned by " + tConn.sChatName + ".");
            Log("chat: %s unbanned %s from %s", tConn.sAccount.c_str(), sAccount.c_str(), sChannel.c_str());
        }
        return;
    }
    if (sAccount == Lower(tConn.sAccount)) {
        Error(tConn, "You cannot do that to yourself.");
    } else if (tRules.Helper(sAccount)) {
        Error(tConn, sShown + " is a chat helper too.");
    } else if (sCommand == "kick") {
        if (!pTarget) {
            Error(tConn, "They are not in this channel.");
            return;
        }
        PutOut(*pTarget, tConn.sChatName + " kicked you out of the channel." + sReason);
        Announce(sChannel, sShown + " was kicked out of the channel by " + tConn.sChatName + "." + sReason);
        Log("chat: %s kicked %s out of %s", tConn.sAccount.c_str(), sAccount.c_str(), sChannel.c_str());
    } else {
        if (tRules.Banned(sChannel, sAccount)) {
            Error(tConn, sShown + " is banned from this channel already.");
            return;
        }
        if (tRules.aBans.size() >= kMaxChannelBans) {
            Error(tConn, "Too many are banned. /unban somebody first.");
            return;
        }
        tRules.aBans.emplace_back(sChannel, sAccount);
        if (!SaveChannelRules(tRules)) {
            Error(tConn, "It could not be written.");
            return;
        }
        for (Conn* pMember : Members(sChannel)) {
            if (Lower(pMember->sAccount) == sAccount) {
                PutOut(*pMember, tConn.sChatName + " banned you from the channel." + sReason);
            }
        }
        Announce(sChannel, sShown + " was banned from the channel by " + tConn.sChatName + "." + sReason);
        Log("chat: %s banned %s from %s", tConn.sAccount.c_str(), sAccount.c_str(), sChannel.c_str());
    }
}

void Command(Conn& tConn, const std::string& sCommand, std::string sRest) {
    if (sCommand == "help" || sCommand == "?") {
        for (const char* szLine : kHelp) {
            Info(tConn, szLine);
        }
        if (LoadChannelRules().Helper(tConn.sAccount)) {
            Info(tConn, "Chat helper: /kick name [why], /ban name [why], /unban name");
        }
    } else if (sCommand == "w" || sCommand == "m" || sCommand == "msg" || sCommand == "whisper") {
        const std::string sTo = Split(sRest);
        Conn* pTo = FindUser(sTo);
        if (!pTo) {
            Error(tConn, "That user is not logged on.");
        } else if (sRest.empty()) {
            Error(tConn, "What do you want to say?");
        } else if (!Silenced(tConn)) {
            Whisper(tConn, *pTo, sRest);
        }
    } else if (sCommand == "whois" || sCommand == "whereis" || sCommand == "where") {
        const Conn* pUser = FindUser(sRest);
        if (pUser) {
            Info(tConn, Who(*pUser) + " is " + Where(*pUser) + ".");
        } else {
            Error(tConn, "That user is not logged on.");
        }
    } else if (sCommand == "whoami") {
        Info(tConn, "You are " + Who(tConn) + ", " + Where(tConn) + ".");
    } else if (sCommand == "who") {
        const std::string sChannel = sRest.empty() ? tConn.sChannel : sRest;
        const std::vector<Conn*> aMembers = Members(sChannel);
        if (aMembers.empty()) {
            Error(tConn, IsVoid(sChannel) ? "Nobody sees anybody in The Void." : "There is nobody in that channel.");
            return;
        }
        std::string sLine = "In channel " + aMembers.front()->sChannel + ":";
        for (const Conn* pMember : aMembers) {
            if (sLine.size() + pMember->sChatName.size() > 60) {
                Info(tConn, sLine);
                sLine.clear();
            }
            sLine += " " + pMember->sChatName;
        }
        Info(tConn, sLine);
    } else if (sCommand == "users") {
        int nUsers = 0;
        for (const Conn& tOther : Connections()) {
            nUsers += !tOther.bDead && tOther.eService == SERVICE_BNCS && !tOther.sAccount.empty();
        }
        Info(tConn, std::to_string(nUsers) + " logged on, " + std::to_string(GameCount()) + " games.");
    } else if (sCommand == "time") {
        char szTime[64];
        const time_t nNow = time(nullptr);
        tm tNow;
        gmtime_r(&nNow, &tNow);
        strftime(szTime, sizeof(szTime), "Realm time: %a %d %b %H:%M UTC", &tNow);
        Info(tConn, szTime);
    } else if ((sCommand == "away" || sCommand == "dnd") && !sRest.empty() && Silenced(tConn)) {
        /* What they would write there is shown to whoever whispers. */
    } else if (sCommand == "away") {
        Mark(tConn, tConn.bAway, tConn.sAway, sRest, "Away", "being away");
    } else if (sCommand == "dnd") {
        Mark(tConn, tConn.bDnd, tConn.sDnd, sRest, "Do not disturb", "do not disturb");
    } else if (sCommand == "me" || sCommand == "emote") {
        if (tConn.sChannel.empty()) {
            Error(tConn, "Emotes are seen in chat channels only.");
        } else if (!sRest.empty() && !Silenced(tConn)) {
            for (Conn* pMember : Members(tConn.sChannel)) {
                ChatEvent(*pMember, EID_EMOTE, tConn.sChatName, sRest);
            }
        }
    } else if (sCommand == "email") {
        /* For an account from before the client asked, or one that said no. */
        if (sRest.empty()) {
            Info(tConn, HasEmail(tConn.sAccount) ? "An e-mail address is registered. /email none removes it."
                                                 : "No e-mail address is registered. /email name@host adds one.");
        } else if (Lower(sRest) == "none") {
            SetEmail(tConn.sAccount, std::string());
            Info(tConn, "No e-mail address is registered now.");
        } else if (SetEmail(tConn.sAccount, sRest)) {
            Info(tConn, "The e-mail address is registered.");
        } else {
            Error(tConn, "That is not an e-mail address.");
        }
    } else if (sCommand == "f" || sCommand == "friends") {
        Friends(tConn, sRest);
    } else if (sCommand == "squelch" || sCommand == "ignore" || sCommand == "unsquelch" || sCommand == "unignore") {
        /* The client keeps the list and does the hiding (IgnoreList). */
        std::string sName = Split(sRest);
        if (!sName.empty() && sName[0] == '*') {
            sName.erase(0, 1);
        }
        if (sName.empty()) {
            Error(tConn, "Name somebody.");
        } else if (Lower(sName) == Lower(tConn.sChatName) || Lower(sName) == Lower(tConn.sCharacter)) {
            Error(tConn, "You cannot squelch yourself.");
        } else {
            Info(tConn, sName + (sCommand[0] == 'u' ? " is no longer squelched." : " has been squelched."));
        }
    } else if (sCommand == "kick" || sCommand == "ban" || sCommand == "unban") {
        Moderate(tConn, sCommand, sRest);
    } else if (sCommand == "designate" || sCommand == "rejoin_op" || sCommand == "op" || sCommand == "topic") {
        Error(tConn, "This realm has no channel operators. /ignore hides somebody from you.");
    } else {
        Error(tConn, "That command is not available on this realm. /help lists what is.");
    }
}

}  // namespace

/* SID_ENTERCHAT (BnSend.cpp SendGetChannelList0x0AEnterChat -> IncomingEnterChat): answered
   with the name in chat, the statstring and the account. */
bool EnterChat(Conn& tConn) {
    LeaveChat(tConn);
    tConn.sChatName.clear();
    std::string sName = tConn.sAccount;
    for (int i = 2; ByChatName(sName); i++) {
        sName = tConn.sAccount + "#" + std::to_string(i);
    }
    tConn.sChatName = sName;
    tConn.sStatstring = Statstring(tConn);
    Writer tReply;
    tReply.Str(tConn.sChatName).Str(tConn.sStatstring).Str(tConn.sAccount);
    SendBncs(tConn, 0x0a, tReply);
    return true;
}

/* SID_GETCHANNELLIST (BnSend.cpp SendGetChannelList): names, then an empty one. */
bool ChannelList(Conn& tConn) {
    const ChannelRules tRules = LoadChannelRules();
    std::vector<std::string> aNames = {tRules.sArrival};
    for (const char* szName : {"Diablo II", "Trade"}) {
        if (Lower(szName) != Lower(tRules.sArrival) && !tRules.Closed(szName)) {
            aNames.push_back(szName);
        }
    }
    Writer tReply;
    for (const std::string& sName : aNames) {
        tReply.Str(sName);
    }
    tReply.Str("");
    SendBncs(tConn, 0x0b, tReply);
    return true;
}

void Notice(Conn& tTo, const std::string& sText) { Info(tTo, sText); }

std::string Motd() {
    /* The client's screens show no description of a realm: it heads the news. */
    const std::string sAbout = Rules().sDescription.empty() ? "" : Rules().sDescription + "\n";
    std::string s;
    for (char c : ReadHostFile("motd.txt")) {
        if (((uint8_t)c >= 0x20 && c != 0x7f) || c == '\n') {
            s += c;
        }
    }
    s = s.substr(0, 511 - sAbout.size()); /* the client's panel takes 511 */
    while (!s.empty() && s.back() == '\n') {
        s.pop_back();
    }
    return sAbout + (s.empty() ? "Welcome. Type /help for the commands of this realm." : s);
}

/* SID_NEWS_INFO (BNNews.cpp ReceiveNewsInfo), which fills the panel beside "Enter Chat": count,
   three times, then entries of a number and a text. Number 0 is the message of the day. */
bool NewsInfo(Conn& tConn) {
    Writer tReply;
    tReply.U8(1).U32(0).U32(0).U32(0).U32(0).Str(Motd());
    SendBncs(tConn, 0x46, tReply);
    return true;
}

/* SID_JOINCHANNEL (BnSend.cpp SendJoinChannel): flags, name. Bit 1 is the client's first
   join, 2 its way back to the channel it was in; a name somebody typed or picked has neither. */
bool JoinChannel(Conn& tConn, const std::string& sAsked, uint32_t nFlags) {
    std::string sChannel = ChannelName(sAsked);
    if (tConn.sChatName.empty() || sChannel.empty()) {
        return true;
    }
    /* Every join is told to both channels: without a limit one player re-joining fills
       everybody else's chat, and their connection with it. */
    if (!Allow("join " + std::to_string(tConn.nId), 10, 5000)) {
        Error(tConn, "You are changing channels too fast.");
        return true;
    }
    const ChannelRules tRules = LoadChannelRules();
    if (nFlags & 1) {
        sChannel = tRules.sArrival;
    }
    const char* szWhy = Refused(tRules, tConn, sChannel);
    if (!szWhy) {
        Enter(tConn, tRules, sChannel);
    } else if (nFlags & 3) {
        /* The client waits for a channel here, and has none without one. */
        Land(tConn, tRules, szWhy);
    } else {
        Error(tConn, szWhy);
    }
    return true;
}

void Tell(Conn& tConn, const std::string& sText) { Info(tConn, sText); }

bool PutInChannel(Conn& tConn, const std::string& sChannel, const std::string& sWhy) {
    if (!IsVoid(sChannel) && Members(sChannel).size() >= kMaxChannelUsers) {
        return false;
    }
    Enter(tConn, LoadChannelRules(), sChannel);
    Info(tConn, sWhy);
    return true;
}

void PutOut(Conn& tConn, const std::string& sWhy) { Land(tConn, LoadChannelRules(), sWhy); }

void ShowFlags(const std::string& sAccount) {
    const ChannelRules tRules = LoadChannelRules();
    for (Conn& tConn : Connections()) {
        if (!tConn.bDead && !tConn.sChannel.empty() && Lower(tConn.sAccount) == Lower(sAccount)) {
            for (Conn* pMember : Members(tConn.sChannel)) {
                ChatEvent(*pMember, EID_USERFLAGS, tConn.sChatName, tConn.sStatstring, Flags(tRules, tConn));
            }
        }
    }
}

/* SID_CHATCOMMAND (BnSend.cpp SendChatCommand): a line, or a command starting with '/', from a
   channel or from a game. The client shows its own lines itself. */
bool ChatCommand(Conn& tConn, Reader& tBody) {
    const std::string sLine = Clean(tBody.Rest(512), kMaxLine);
    if (sLine.empty() || tConn.sChatName.empty()) {
        return true;
    }
    if (!Allow("chat " + std::to_string(tConn.nId), 10, 5000)) {
        Error(tConn, "You are sending messages too fast.");
        return true;
    }
    if (sLine[0] != '/') {
        if (Silenced(tConn)) {
            return true;
        }
        if (IsVoid(tConn.sChannel)) {
            Error(tConn, "Nobody hears you in The Void. /join a channel.");
        }
        for (Conn* pMember : Members(tConn.sChannel)) {
            if (pMember != &tConn) {
                ChatEvent(*pMember, EID_TALK, tConn.sChatName, sLine);
            }
        }
        return true;
    }
    std::string sRest = sLine.substr(1);
    const std::string sCommand = Lower(Split(sRest));
    if (sCommand == "join" || sCommand == "j" || sCommand == "channel") {
        return JoinChannel(tConn, sRest, 0);
    }
    Command(tConn, sCommand, sRest);
    return true;
}

void LeaveChat(Conn& tConn) {
    if (tConn.sChannel.empty()) {
        return;
    }
    std::vector<Conn*> aMembers = Members(tConn.sChannel);
    tConn.sChannel.clear();
    for (Conn* pMember : aMembers) {
        if (pMember != &tConn) {
            ChatEvent(*pMember, EID_LEAVE, tConn.sChatName, "");
        }
    }
}

}  // namespace Realm
