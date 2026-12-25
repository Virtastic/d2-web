#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Storm.h"

// Forward declarations
struct D2QServerStrc;
struct D2QServerWorkerTelemetryStrc;
struct SGAMEDATA;
typedef uint32_t eD2GSConnectionType;
typedef uint32_t eD2GSGameType;
#ifndef D2_DEFINED_FN_fpD2QServerLineHook
#define D2_DEFINED_FN_fpD2QServerLineHook
typedef void (__fastcall *fpD2QServerLineHook)(uint32_t nIpAddress, char * szFile, int nLine);
#endif
#ifndef D2_DEFINED_FN_fpD2QServerPacketClassifier
#define D2_DEFINED_FN_fpD2QServerPacketClassifier
typedef int32_t (__fastcall *fpD2QServerPacketClassifier)(uint8_t * pbPacket, size_t nSize, uint32_t * pnPacketSize, int * pnUnknown, int * pnPacketClass, int * pnTimeoutMs, uint32_t dwClientToken, uint32_t dwServerToken, uint32_t dwClientIpAddress);
#endif
#ifndef D2_DEFINED_FN_fpD2QServerSinglePlayerSendHook
#define D2_DEFINED_FN_fpD2QServerSinglePlayerSendHook
typedef int32_t (__fastcall *fpD2QServerSinglePlayerSendHook)(struct D2QServerStrc * pQServer, char * pBytes, uint32_t nSize);
#endif
#ifndef D2_DEFINED_FN_fpD2QServerSourceLineHook
#define D2_DEFINED_FN_fpD2QServerSourceLineHook
typedef int32_t (__fastcall *fpD2QServerSourceLineHook)(struct D2QServerStrc * pQServer, uint32_t nClientId, char * pszSourceFile, int nLine);
#endif

struct D2QServerClientConnectionStrc;
struct D2TSExplicitListHeadStrc;

struct D2QServerClientListStrc {
    struct D2QServerClientConnectionStrc * pQServerClient[16];
};

#ifndef D2_DEFINED_D2QServerClientPacketStrc
#define D2_DEFINED_D2QServerClientPacketStrc
struct D2QServerClientPacketStrc {
    uint32_t nPacketSize; // payload byte count; WriteFile(socket, aBytes, nPacketSize) in BeginAsyncWriteForClient
    struct D2QServerClientPacketStrc * pQServerClientPacketNext;
};

#endif // D2_DEFINED_D2QServerClientPacketStrc
struct D2QServerField0x20 {
    uint8_t field_0x0;
    uint8_t field_0x1;
    uint8_t field_0x2;
    uint8_t field_0x3;
    uint8_t field_0x4;
    uint8_t field_0x5;
    uint8_t field_0x6;
    uint8_t field_0x7;
    uint8_t field_0x8;
    uint8_t field_0x9;
    uint8_t field_0xa;
    uint8_t field_0xb;
    uint8_t field_0xc;
    uint8_t field_0xd;
    uint8_t field_0xe;
    uint8_t field_0xf;
    uint8_t field_0x10;
    uint8_t field_0x11;
    uint8_t field_0x12;
    uint8_t field_0x13;
    uint8_t field_0x14;
    uint8_t field_0x15;
    uint8_t field_0x16;
    uint8_t field_0x17;
    uint8_t field_0x18;
    uint8_t field_0x19;
    uint8_t field_0x1a;
    uint8_t field_0x1b;
    uint8_t field_0x1c;
    uint8_t field_0x1d;
    uint8_t field_0x1e;
    uint8_t field_0x1f;
    uint8_t field_0x20;
    uint8_t field_0x21;
    uint8_t field_0x22;
    uint8_t field_0x23;
    uint8_t field_0x24;
    uint8_t field_0x25;
    uint8_t field_0x26;
    uint8_t field_0x27;
    uint8_t field_0x28;
    uint8_t field_0x29;
    uint8_t field_0x2a;
    uint8_t field_0x2b;
    uint8_t field_0x2c;
    uint8_t field_0x2d;
    uint8_t field_0x2e;
    uint8_t field_0x2f;
    uint8_t field_0x30;
    uint8_t field_0x31;
    uint8_t field_0x32;
    uint8_t field_0x33;
    uint8_t field_0x34;
    uint8_t field_0x35;
    uint8_t field_0x36;
    uint8_t field_0x37;
    uint8_t field_0x38;
    uint8_t field_0x39;
    uint8_t field_0x3a;
    uint8_t field_0x3b;
    uint8_t field_0x3c;
    uint8_t field_0x3d;
    uint8_t field_0x3e;
    uint8_t field_0x3f;
    uint8_t field_0x40;
    uint8_t field_0x41;
    uint8_t field_0x42;
    uint8_t field_0x43;
    uint8_t field_0x44;
    uint8_t field_0x45;
    uint8_t field_0x46;
    uint8_t field_0x47;
    uint8_t field_0x48;
    uint8_t field_0x49;
    uint8_t field_0x4a;
    uint8_t field_0x4b;
    uint8_t field_0x4c;
    uint8_t field_0x4d;
    uint8_t field_0x4e;
    uint8_t field_0x4f;
    uint8_t field_0x50;
    uint8_t field_0x51;
    uint8_t field_0x52;
    uint8_t field_0x53;
    uint8_t field_0x54;
    uint8_t field_0x55;
    uint8_t field_0x56;
    uint8_t field_0x57;
    uint8_t field_0x58;
    uint8_t field_0x59;
    uint8_t field_0x5a;
    uint8_t field_0x5b;
    uint8_t field_0x5c;
    uint8_t field_0x5d;
    uint8_t field_0x5e;
    uint8_t field_0x5f;
    uint8_t field_0x60;
    uint8_t field_0x61;
    uint8_t field_0x62;
    uint8_t field_0x63;
};

struct D2QServerField17Strc {
    uint8_t field_0x0;
    uint8_t field_0x1;
    uint8_t field_0x2;
    uint8_t field_0x3;
    uint8_t field_0x4;
    uint8_t field_0x5;
    uint8_t field_0x6;
    uint8_t field_0x7;
    uint8_t field_0x8;
    uint8_t field_0x9;
    uint8_t field_0xa;
    uint8_t field_0xb;
    uint8_t field_0xc;
    uint8_t field_0xd;
    uint8_t field_0xe;
    uint8_t field_0xf;
    uint8_t field_0x10;
    uint8_t field_0x11;
    uint8_t field_0x12;
    uint8_t field_0x13;
    uint8_t field_0x14;
    uint8_t field_0x15;
    uint8_t field_0x16;
    uint8_t field_0x17;
    uint8_t field_0x18;
    uint8_t field_0x19;
    uint8_t field_0x1a;
    uint8_t field_0x1b;
    uint8_t field_0x1c;
    uint8_t field_0x1d;
    uint8_t field_0x1e;
    uint8_t field_0x1f;
    uint8_t field_0x20;
    uint8_t field_0x21;
    uint8_t field_0x22;
    uint8_t field_0x23;
    uint8_t field_0x24;
    uint8_t field_0x25;
    uint8_t field_0x26;
    uint8_t field_0x27;
    uint8_t field_0x28;
    uint8_t field_0x29;
    uint8_t field_0x2a;
    uint8_t field_0x2b;
    uint8_t field_0x2c;
    uint8_t field_0x2d;
    uint8_t field_0x2e;
    uint8_t field_0x2f;
    uint8_t field_0x30;
    uint8_t field_0x31;
    uint8_t field_0x32;
    uint8_t field_0x33;
    uint8_t field_0x34;
    uint8_t field_0x35;
    uint8_t field_0x36;
    uint8_t field_0x37;
    uint8_t field_0x38;
    uint8_t field_0x39;
    uint8_t field_0x3a;
    uint8_t field_0x3b;
    uint8_t field_0x3c;
    uint8_t field_0x3d;
    uint8_t field_0x3e;
    uint8_t field_0x3f;
    uint8_t field_0x40;
    uint8_t field_0x41;
    uint8_t field_0x42;
    uint8_t field_0x43;
};

struct D2QServerField7StrcWrapper {
    struct D2TSExplicitListHeadStrc * arr;
};

#ifndef D2_DEFINED_D2QServerHacklistEntryStrc
#define D2_DEFINED_D2QServerHacklistEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QServerHacklistEntryStrc {
    in_addr ipAddress;
    int nPrimaryTtlSec;
    int nSecondaryTtlSec;
    struct D2QServerHacklistEntryStrc * pNext; // Next hacklist entry
}; D2_PACKED_END

#endif // D2_DEFINED_D2QServerHacklistEntryStrc
#ifndef D2_DEFINED_D2QServerIpConnCountEntryStrc
#define D2_DEFINED_D2QServerIpConnCountEntryStrc
struct D2QServerIpConnCountEntryStrc {
    uint32_t nIpAddress; // IPv4 address key (network order)
    int nActiveConnectionCount; // Active connection count for this IP
    struct D2QServerIpConnCountEntryStrc * pNext; // Next node in bucket chain
};

#endif // D2_DEFINED_D2QServerIpConnCountEntryStrc
#ifndef D2_DEFINED_D2QServerIpRateEntryStrc
#define D2_DEFINED_D2QServerIpRateEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QServerIpRateEntryStrc {
    in_addr ipAddress;
    uint32_t dwLastAttemptTick;
    int nAttemptsInWindow;
    struct D2QServerIpRateEntryStrc * pNext; // Next IP-rate entry
}; D2_PACKED_END

#endif // D2_DEFINED_D2QServerIpRateEntryStrc
#ifndef D2_DEFINED_D2QServerModePacketNodeStrc
#define D2_DEFINED_D2QServerModePacketNodeStrc
struct D2QServerModePacketNodeStrc {
    int nClientToken;
    uint8_t aPacketPayload[1456];
    int nPacketPayloadSize;
    uint32_t dwEnqueueTick;
    struct D2QServerModePacketNodeStrc * pNext; // Next queued packet node
};

#endif // D2_DEFINED_D2QServerModePacketNodeStrc
struct D2QServerTokenHashMapData {
    int nSizeMaybe;
    struct SGAMEDATA * pGameStrc;
};

#ifndef D2_DEFINED_D2SockaddrInStrc
#define D2_DEFINED_D2SockaddrInStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SockaddrInStrc {
    u_short sin_family;
    u_short sin_port;
    in_addr sin_addr;
    char sin_zero[8];
}; D2_PACKED_END

#endif // D2_DEFINED_D2SockaddrInStrc
#ifndef D2_DEFINED_D2TSExplicitListHeadStrc
#define D2_DEFINED_D2TSExplicitListHeadStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TSExplicitListHeadStrc {
    int nLinkOffset; // Byte offset of the link node within each element (4 or 16 by list kind); the element's link is (char*)pElement + nLinkOffset, as in D2StormListHead
    StormLinkStrc sTerminator; // The head's own link: sTerminator.pPrevLink = last link (self when empty), sTerminator.pNext = first element or ~&sTerminator when empty
}; D2_PACKED_END

#endif // D2_DEFINED_D2TSExplicitListHeadStrc
struct FogCritSectLockStrc {
    LPCRITICAL_SECTION pCriticalSection;
};

#ifndef D2_DEFINED_D2QServerClientConnectionStrc
#define D2_DEFINED_D2QServerClientConnectionStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QServerClientConnectionStrc {
    int nClientToken;
    struct D2QServerClientConnectionStrc * pNextByToken;
    int nRefCount;
    int bClosePending;
    SOCKET socket;
    int nWorkerIndex;
    in_addr ipAddress;
    struct D2QServerClientConnectionStrc * pNextByIpHash;
    uint32_t nServerToken;
    uint32_t dwSpamWindowStartTick;
    int nSpamBytesAccum;
    CRITICAL_SECTION clientLock;
    _OVERLAPPED ovRead;
    D2QServerClientReadFlags dwReadFlags;
    _OVERLAPPED ovWrite;
    D2QServerClientWriteFlags dwWriteFlags;
    struct D2QServerClientPacketStrc * pSendQueueHead;
    D2SockaddrInStrc localSockaddr;
    D2SockaddrInStrc peerSockaddr;
    uint32_t dwCreatedTick;
    uint32_t dwLastRecvTick;
    uint32_t dwLastSendTick;
    uint32_t dwReservedInitTickA4;
    int nBytesRead;
    uint32_t dwReadTransferSize;
    char aRecvBuffer[1460];
}; D2_PACKED_END

#endif // D2_DEFINED_D2QServerClientConnectionStrc
struct D2QServerClientContainerStrc {
    D2QServerClientConnectionStrc client;
};

namespace Fog::Src {

int __stdcall GetConnectedClients(struct D2QServerStrc * pQServer);
void __stdcall SetPerIpConnectionLimit(struct D2QServerStrc * pQServer, int nPerIpConnectionLimit);
int __stdcall DequeueModePacket(struct D2QServerStrc * pQServer, int nMode, char * pBytes, uint32_t nSize);
void __stdcall GetClientIpStringByClientId(struct D2QServerStrc * pQServer, int nClientId, char * szIpAddress, int nBufferSize);
uint32_t __stdcall GetClientIpByToken(struct D2QServerStrc * pQServer, uint32_t nToken);
SOCKET __stdcall GetClientSocketByToken(struct D2QServerStrc * pQServer, uint32_t nClientToken);
void __stdcall QSHackUnlistIP(struct D2QServerStrc * pQServer, in_addr pIp, char * szFile2, uint32_t nLine);
void __stdcall SetHacklistLineHook(struct D2QServerStrc * pQServer, fpD2QServerLineHook pfnHook);
void __stdcall SetReservedHook(struct D2QServerStrc * pQServer, void * pfnHook);
void __stdcall SetClientServerTokenByClientId(struct D2QServerStrc * pQServer, int nClientId, uint32_t nServerToken);
uint32_t __stdcall GetClientServerTokenByClientId(struct D2QServerStrc * pQServer, uint32_t nClientId);
int __stdcall EnqueueClientPacket(struct D2QServerStrc * pQServer, char * pBytes, int nSize, int nClientId);
void __stdcall SetHackMode(struct D2QServerStrc * pQServer, BOOL bUseQServerHack);
void __stdcall NoOpQServer(struct D2QServerStrc * pQServer);
void __stdcall NoOpQServerDword2(struct D2QServerStrc * pQServer, uint32_t dwUnused);
// Adds a token-filter entry (expected masked token + mask-table index) to QServer's game-token filter table.
void __fastcall AddGameTokenFilter(struct D2QServerStrc * pQServer, uint32_t nMaskTableIndex, uint32_t nExpectedMaskedToken);
int __fastcall MatchesGameTokenFilterThunk(struct D2QServerStrc * pQServer, uint32_t nValue);
struct D2QServerStrc * __stdcall QSInit(eD2GSConnectionType neD2GSConnectionType, int nType, int nPort, eD2GSGameType eD2GameType, fpD2QServerPacketClassifier pfnPacketClassifier, fpD2QServerSourceLineHook pfnOnClientAcceptedHook, fpD2QServerSourceLineHook pfnOnClientFreedHook, fpD2QServerSinglePlayerSendHook pfnSinglePlayerSendHook);
int __stdcall Shutdown(struct D2QServerStrc * pQServer, char * pBytes, int nSize);
int __stdcall SendPacketByClientId(struct D2QServerStrc * pQServer, int nClientId, char * pBytes, uint32_t nSize);
void __stdcall QSHackList(struct D2QServerStrc * pQServer, int nClientId, char * szFile, int nLine);
void __stdcall QSHackListIP(struct D2QServerStrc * pQServer, uint32_t nIpAddress, char * szFile, int nLine);
void __stdcall QSrvCloseRemoteConnectionThunk(struct D2QServerStrc * pQServer, int nClientId, char * szText, int nLine);
void __stdcall QSDisconnectIP(struct D2QServerStrc * pQServer, in_addr addr, char * szText, int nLine);
void __stdcall NoOpQServerDword1(struct D2QServerStrc * pQServer, uint32_t dwUnused);
void __stdcall NoOpDword(uint32_t dwUnused);
void __cdecl TraceError(const char* szModule, const char* szFormat, ...);
void Log(char * szModul, char * szFormatString, ...);
BOOL __stdcall ClearModePacketQueues(struct D2QServerStrc * pQServer);
uint32_t __stdcall IsSingleplayer(struct D2QServerStrc * pQServer);
struct D2QServerClientConnectionStrc * __fastcall FindClientByClientId(struct D2QServerStrc * pQServer, int nClientId);
struct D2QServerClientConnectionStrc * __fastcall FindClientBySocket(struct D2QServerStrc * pQServer, SOCKET Socket);
void __fastcall IncrementClientRefCount(struct D2QServerStrc * pQServer, struct D2QServerClientConnectionStrc * pQServerClient);
void __stdcall LogHackList(int nHacklistSize);
void __fastcall SweepExpiredHackEntries(struct D2QServerStrc * pQServer);
void __fastcall HacklRemoveIpFromHacklist(struct D2QServerStrc * pQServer, char * szFile, uint32_t nIpAddress, uint32_t nLine);
int __thiscall HacklCheckAndResetHacklistEntry(struct D2QServerStrc * pQServer, uint32_t nIpAddress);
// Checks whether the given IP currently has at least the configured per-IP connection limit.
BOOL __fastcall IsPerIpLimitReached(struct D2QServerStrc * pQServer, in_addr * pClientIp);
int __stdcall CountQueuedPacketsInMode(struct D2QServerStrc * pQServer, int nMode);
struct D2QServerClientConnectionStrc * __fastcall GetTokenHashMapByTokenId(struct D2QServerStrc * pQServer, uint32_t nToken, struct D2TSExplicitListHeadStrc * * pBucket);
uint32_t __stdcall GetClientLocalIpByToken(struct D2QServerStrc * pQServer, uint32_t nToken);
uint16_t __stdcall GetClientPeerPortByToken(struct D2QServerStrc * pQServer, uint32_t nToken);
void __stdcall QSHackListSize(struct D2QServerStrc * pQServer, char * szFile, uint32_t nLine);
void __fastcall CloseAllConnections(struct D2QServerStrc * pQServer);
int __stdcall CountAllQueuedPackets(struct D2QServerStrc * pQServer);
// Checks whether a value matches any configured game-token filter entry.
int __thiscall MatchesGameTokenFilter(struct D2QServerStrc * pQServer, uint32_t nValue);
void __stdcall NoOpFirstWorker();
int __stdcall BroadcastToAllClients(struct D2QServerStrc * pQServer, char * pBytes, int nSize);
struct D2QServerClientContainerStrc * __fastcall QSrvAddClient(struct D2QServerStrc * pQServer, SOCKET pSock, uint32_t nIp);
void __fastcall BanIpAddress(struct D2QServerStrc * pQServer, char * szFile, uint32_t nIpAddress, int nLine);
int __fastcall CheckIpConnectionRate(struct D2QServerStrc * pQServer, in_addr * pIpAddress);
void __fastcall RemoveClientAndClearLog(struct D2QServerStrc * pQServer, struct D2QServerClientConnectionStrc * pClient);
void __fastcall QSrvCloseRemoteConnection(struct D2QServerStrc * pQServer, int nClientId, char * szFile, int nLine);
int __fastcall QSBanByAddr(struct D2QServerStrc * pQServer, in_addr * pAddr, char * szFile, int32_t nLine);
void __fastcall QSrvProcessMsg(struct D2QServerStrc * pQServer, struct D2QServerClientConnectionStrc * pClient);
// 10 internal functions (defined in .cpp)

} // namespace Fog::Src