#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Fog/D2QServerStrc.h"

// Forward declarations
struct D2QServerClientConnectionStrc;
struct D2QServerClientPacketStrc;
struct D2QServerHacklistEntryStrc;
struct D2QServerIpConnCountEntryStrc;
struct D2QServerIpRateEntryStrc;
struct D2QServerModePacketNodeStrc;
struct sockaddr;
struct D2QServerStrc;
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

#ifndef D2_DEFINED_D2QServerStrc
#define D2_DEFINED_D2QServerStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QServerStrc {
    int bUseNtLocalMode; // BOOL - 0 = Online (Winsock sockets), 1 = Local (NT pipes/IPC for singleplayer/LAN)
    int clientsCount;
    int nClientBucketCount; // Number of client-hash buckets / per-bucket locks used by token and socket lookups
    uint32_t nClientHashMask; // Mask for client token/IP hash buckets
    uint32_t nIpConnCountModulo; // Modulo base used for per-IP active connection hash buckets
    struct D2QServerClientConnectionStrc * * pQServerClientList; // token hash buckets: QSInit allocs TokenHashMapBucketSize*4 bytes; each slot heads a client chain
    int nClientBucketCountForScan; // Client bucket count used by socket-thread bucket wrap/scan logic
    CRITICAL_SECTION * pClientBucketLocks; // Array of CRITICAL_SECTION entries, one per client bucket
    D2QServerClientIpHashBucketTable pIpHashBuckets; // Heads indexed by (ip & nMask15)
    uint32_t nGameTokenHashMask; // Mask used by game-token hash map lookup
    CRITICAL_SECTION csTokenHash; // Protects token/ip hash tables
    struct D2QServerIpConnCountEntryStrc * * ppIpConnCountBuckets; // Hash bucket heads for per-IP active connection counts
    int nIpConnCountBucketCount; // Number of entries in ppIpConnCountBuckets
    D2QServerTokenFilterEntryStrc aGameTokenFilters[256]; // Token filter entries used by ReindexTokens/QSERVER_MatchesGameTokenFilter
    int nGameTokenFilterCount; // Active entries in aGameTokenFilters
    struct D2QServerIpRateEntryStrc * pIpRateListHead; // Head of per-IP connection-rate tracking list
    struct D2QServerIpRateEntryStrc * pIpRateListTail; // Tail of per-IP connection-rate tracking list
    CRITICAL_SECTION csClientLifecycle; // Protects client add/remove and thread-stop flags
    eD2GSConnectionType neD2GSConnectionType;
    struct D2QServerModePacketNodeStrc * * ppModePacketQueueHeads; // Per-mode queue heads for pending packets
    struct D2QServerModePacketNodeStrc * * ppModePacketQueueTails; // Per-mode queue tails for pending packets
    struct D2QServerModePacketNodeStrc * pModePacketFreeList; // Free-list for D2QServerModePacketNodeStrc nodes
    int nModeCount; // Number of mode entries allocated for per-mode arrays
    int nConnectedClients; // Current active client count
    int nPerIpConnectionLimit; // Max simultaneous connections allowed per IP
    uint32_t dwLastHacklistSweepTick; // GetTickCount snapshot used by NET_HACK_HackList
    struct D2QServerHacklistEntryStrc * pHacklistEntryFreeList; // Free-list for D2QServerHacklistEntryStrc nodes
    int nHacklistSize;
    CRITICAL_SECTION csHacklist; // Protects hacklist and ban/rate-limit related state
    struct D2QServerHacklistEntryStrc * * ppHacklistBuckets; // Hash buckets of active hacklist entries
    uint32_t nHacklistBucketCount; // Number of entries in ppHacklistBuckets
    CRITICAL_SECTION csWorkerTelemetry; // Protects worker telemetry snapshots and accept-stage counters
    D2QServerWorkerTelemetryStrc aWorkerTelemetry[4]; // Per-worker accept/IO telemetry records
    int nListeningWorkers; // Number of initialized listener workers
    SOCKET aListenSockets[4];
    u_short aListenPorts[4];
    int aWorkerSlotValues[4]; // Externally swappable per-worker slot value
    void (__fastcall *pfnOnHacklistAddLineHook)(uint32_t, char *, int); // Optional hook invoked when adding an IP to the hacklist: (IP, source file, line)
    void * pfnReservedHook0xBBC; // Reserved callback slot; setter exposed via NET_QServer_SetReservedHook0xBBC
    int32_t (__fastcall *pfnPacketClassifier)(uint8_t *, size_t, uint32_t *, int *, int *, int *, uint32_t, uint32_t, uint32_t); // Inbound packet classifier/parser callback
    int32_t (__fastcall *pfnOnClientAcceptedHook)(struct D2QServerStrc *, uint32_t, char *, int); // Optional source-line hook on successful accept
    int32_t (__fastcall *pfnOnClientFreedHook)(struct D2QServerStrc *, uint32_t, char *, int); // Optional source-line hook before client free
    int32_t (__fastcall *pfnSinglePlayerSendHook)(struct D2QServerStrc *, char *, uint32_t); // Singleplayer packet-send callback
    int bUseQServerHack; // BOOL - use QServer hack mode
    HANDLE hEmptyEvent;
    HANDLE aAcceptThreadHandles[4];
    uint32_t aAcceptThreadIds[4];
    int aAcceptThreadStopFlags[4]; // BOOL[4] - per-worker stop flags
    HANDLE aIoCompletionPorts[4];
    int bUseDedicatedIoWorkers; // BOOL - 0 = pump IO from caller thread, non-zero = dedicated IO worker threads
    HANDLE aIoWorkerThreadHandles[4];
    uint32_t aIoWorkerThreadIds[4];
    int aIoWorkerStopFlags[4]; // BOOL[4] - per-IO-worker stop flags
}; D2_PACKED_END

#endif // D2_DEFINED_D2QServerStrc
struct D2QServerWorkerThreadContextStrc {
    struct D2QServerStrc * pQServer;
    int nWorkerIndex;
};

namespace Fog::Src::QServer::QServerNT {

void __fastcall AwaitAndClose(struct D2QServerStrc * pQserver);
DWORD __stdcall AcceptThreadMain(struct D2QServerWorkerThreadContextStrc * lpThreadParam);
BOOL __fastcall SendToClientLocal(struct D2QServerStrc * pQServer, struct D2QServerClientConnectionStrc * pQServerClient, char * pBytes, int nSize);
int __fastcall NTRdQ(struct D2QServerStrc * pQServer, int nWorkerIndex, uint32_t dwTimeoutMs);
// lpStartAddress parameter of CreateThread
DWORD __stdcall IoWorkerThreadMain(struct D2QServerWorkerThreadContextStrc * lpThreadParam);
SOCKET __fastcall QSNTInit(struct D2QServerStrc * pQServer, uint32_t nPort);
SOCKET __fastcall CreateSocketLocal(struct D2QServerStrc * pQServer, int nPort);
// 5 internal functions (defined in .cpp)

} // namespace Fog::Src::QServer::QServerNT