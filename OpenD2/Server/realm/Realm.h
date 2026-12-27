/*
 * d2realm: the services a 1.14d client meets before a game - the chat and login service (BNCS),
 * the realm service (MCP) - and the game server on the server library, in one process.
 *
 * Every length read from a socket goes through Reader, which never reads past the frame and
 * remembers that it was asked to. Packet formats are the client's own; each handler names the
 * sender or parser in the tree it was taken from.
 */
#ifndef D2REALM_REALM_H
#define D2REALM_REALM_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <list>
#include <set>
#include <string>
#include <vector>

#include "Srp.h"

namespace Realm {

typedef std::vector<uint8_t> Bytes;

/* A bounded view of one frame's body. */
class Reader {
public:
    Reader(const uint8_t* pData, size_t nSize) : mpData(pData), mnSize(nSize) {}

    bool Ok() const { return mbOk; }
    size_t Left() const { return mnSize - mnPos; }

    uint8_t U8() { uint8_t n = 0; Raw(&n, 1); return n; }
    uint16_t U16() {
        uint8_t a[2] = {0};
        Raw(a, 2);
        return (uint16_t)(a[0] | a[1] << 8);
    }
    uint32_t U32() {
        uint8_t a[4] = {0};
        Raw(a, 4);
        return (uint32_t)a[0] | (uint32_t)a[1] << 8 | (uint32_t)a[2] << 16 | (uint32_t)a[3] << 24;
    }
    void Raw(void* pOut, size_t n) {
        if (n > Left()) {
            mbOk = false;
            mnPos = mnSize;
            memset(pOut, 0, n);
            return;
        }
        memcpy(pOut, mpData + mnPos, n);
        mnPos += n;
    }
    /* A NUL terminated string of at most nMax bytes; longer or unterminated fails the frame. */
    std::string Str(size_t nMax) {
        const uint8_t* pStart = mpData + mnPos;
        const void* pEnd = Left() ? memchr(pStart, 0, Left()) : nullptr;
        if (!pEnd || (size_t)((const uint8_t*)pEnd - pStart) > nMax) {
            mbOk = false;
            mnPos = mnSize;
            return std::string();
        }
        std::string s((const char*)pStart, (const char*)pEnd);
        mnPos += s.size() + 1;
        return s;
    }
    /* What is left, up to the first NUL (a chat line is sent without one). */
    std::string Rest(size_t nMax) {
        std::string s;
        while (Left()) {
            char c = (char)U8();
            if (!c) {
                break;
            }
            if (s.size() < nMax) {
                s += c;
            }
        }
        return s;
    }

private:
    const uint8_t* mpData;
    size_t mnSize;
    size_t mnPos = 0;
    bool mbOk = true;
};

/* A frame's body being built. */
struct Writer {
    Bytes a;

    Writer& U8(uint32_t n) {
        a.push_back((uint8_t)n);
        return *this;
    }
    Writer& U16(uint32_t n) { return U8(n).U8(n >> 8); }
    Writer& U32(uint32_t n) { return U16(n).U16(n >> 16); }
    Writer& Raw(const void* p, size_t n) {
        a.insert(a.end(), (const uint8_t*)p, (const uint8_t*)p + n);
        return *this;
    }
    Writer& Str(const std::string& s) { return Raw(s.c_str(), s.size() + 1); }
};

/* SERVICE_FILE is a BNCS port connection whose protocol byte asked for a file. */
enum Service { SERVICE_BNCS, SERVICE_MCP, SERVICE_FILE };

/* One connection to either service. */
struct Conn {
    int nFd = -1;
    Service eService = SERVICE_BNCS;
    uint32_t nId = 0;
    std::string sIp;
    Bytes aIn;
    Bytes aOut;
    int64_t nOpenedMs = 0;
    int64_t nLastRxMs = 0;
    int64_t nPingMs = 0; /* BNCS: when SID_PING was last sent */
    bool bSelector = false; /* the protocol byte has arrived */
    bool bAwaitProxy = false; /* from a trusted proxy, whose PROXY line comes first */
    bool bClosing = false;  /* close once aOut is sent */
    bool bDead = false;
    bool bAnnounced = false; /* has sent a whole good frame: it is logged from then on */
    int64_t nHoldUntilMs = 0; /* nothing is sent before this */

    /* BNCS */
    uint32_t nServerToken = 0;
    bool bExpansion = false;
    bool bVersionChecked = false;
    std::string sAccount; /* set once the logon proof matched */
    std::string sLogonName; /* the account the running proof is for */
    SrpSession tSrp;
    bool bSrpChanges = false; /* the running proof is for a new password, not a logon */
    bool bSrpReset = false;   /* and asks for a reset code, not the password */
    std::string sMade;        /* the account made on this connection: asked for an e-mail */
    std::string sRefused;     /* the account not made, new ones being closed: told at its logon */

    /* The character chosen on the realm: on the MCP connection, and copied to its BNCS one. */
    std::string sCharacter;
    uint32_t nBncsConn = 0; /* MCP: the logon this connection belongs to */

    /* Chat */
    std::string sChatName; /* unique among those in chat; empty before SID_ENTERCHAT */
    std::string sStatstring;
    std::string sChannel;
    bool bAway = false, bDnd = false; /* /away, /dnd, with what was said */
    std::string sAway, sDnd;
};

struct Config {
    std::string sListen = "127.0.0.1";
    std::string sPublicIp; /* what clients are told to connect to; empty: sListen */
    std::string sData = "realm-data";
    std::string sMpq; /* the folder with the 1.14d archives; empty: the engine's own search */
    uint16_t nBncsPort = 6112;
    uint16_t nMcpPort = 6113;
    int nMaxConnections = 256;
    /* Addresses whose PROXY protocol line is believed: the bridge in front of the realm. With
       one set, the game server's own limit per address is off, and the proxy does that. */
    std::set<std::string> aTrustedProxies;
    int nMaxPerIp = 8;
    std::string sAdmin; /* the host's channel (Admin.cpp), a Unix socket's path; empty: none */
    int nIdleSeconds = 15 * 60; /* a connection that sends nothing for this long is dropped */
};

int64_t NowMs();
void Log(const char* szFormat, ...) __attribute__((format(printf, 1, 2)));
void RandomBytes(void* p, size_t n);
/* Something of sWho's was refused. A line for the first, then at most one a minute with the
   count of the others (Net.cpp), so a flood cannot fill the disk. sWhy is one of a few
   texts. */
void LogRefused(const std::string& sWho, const std::string& sWhy);

/* Queue a frame on a connection (Net.cpp adds nothing: the caller built the header). */
void SendBncs(Conn& tConn, uint8_t nId, const Writer& tBody);

void SendMcp(Conn& tConn, uint8_t nId, const Writer& tBody);
std::list<Conn>& Connections();
Conn* FindConn(uint32_t nId);
const Config& Settings();

/* A whole BNCS or MCP frame's body; false closes the connection. */
bool HandleBncs(Conn& tConn, uint8_t nId, Reader& tBody);
bool HandleMcp(Conn& tConn, uint8_t nId, Reader& tBody);
/* A BNCS connection is going: it leaves its channel. */
void LeaveChat(Conn& tConn);
/* The chat's messages (Chat.cpp). */
bool EnterChat(Conn& tConn);
bool ChannelList(Conn& tConn);
/* nFlags: SID_JOINCHANNEL's; 0 is a name somebody asked for. */
bool JoinChannel(Conn& tConn, const std::string& sAsked, uint32_t nFlags);
bool ChatCommand(Conn& tConn, Reader& tBody);
bool NewsInfo(Conn& tConn);
/* The host's motd.txt in the data folder, or a line that points to /help. */
std::string Motd();
/* A line in the player's chat, where the client shows one in the lobby. */
void Notice(Conn& tTo, const std::string& sText);

/* SID_LOGONREALMEX: the words the client gives the realm service to show who it is. Good for
   one MCP logon from the same address within a minute. */
void IssueTicket(const Conn& tBncs, uint32_t aWords[16]);

/* A file request's body (after its length); false closes the connection. */
bool HandleFileRequest(Conn& tConn, Reader& tBody);

/* The services without a loop of their own: listen, then serve what is ready, waiting at
   most nTimeoutMs. PollServices is false once a signal asked to stop. */
bool OpenServices(const Config& tConfig);
bool PollServices(int nTimeoutMs);
void CloseServices();

}  // namespace Realm

#endif
