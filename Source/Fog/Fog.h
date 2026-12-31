// Public interface of Fog: the functions, globals and types the other modules use.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Storm.h"
#include "OpenD2/Server/include/opend2/server.h"

// Forward declarations
struct D2ArchiveStrc;
struct D2AsyncDataCallbackStrc;
struct D2AsyncDataSlotStrc;
struct D2AsyncData_Line0x128;
struct D2BinFieldExcelStrc;
struct D2BinFieldInputStrc;
struct D2BitBufferStrc;
struct D2DataArrayStrc;
struct D2ItemsEventMethodStrc;
struct D2MPQFileStrc;
struct D2MercSaveDataStrc;
struct D2NetDataStrc;
struct D2PoolBlockEntryStrc;
struct D2PoolBlockStrc;
struct D2PoolManagerStrc;
struct D2PoolStrc;
struct D2QSQueueEntryStrc;
struct D2QSQueueStrc;
struct D2QSSocketStrc;
struct D2QServerClientConnectionStrc;
struct D2QServerClientPacketStrc;
struct D2QServerHacklistEntryStrc;
struct D2QServerIpConnCountEntryStrc;
struct D2QServerIpRateEntryStrc;
struct D2QServerModePacketNodeStrc;
struct D2QServerStrc;
struct D2QServerTokenFilterEntryStrc;
struct D2QServerWorkerTelemetryStrc;
struct D2SaveHandSkillStrc;
struct D2SaveHotKeyStrc;
struct D2SockaddrInStrc;
struct D2StormAsyncCompletionStrc;
struct D2SystemInfoStrc;
struct D2TxtLinkStrc;
struct deflate_state;

#ifndef D2_DEFINED_FN_CONTAINER_TypeInitialValue
#define D2_DEFINED_FN_CONTAINER_TypeInitialValue
typedef void (__fastcall *CONTAINER_TypeInitialValue)(void * pBuffer);
#endif
#ifndef D2_DEFINED_FN_CalcGetFunctionParameterCount_t
#define D2_DEFINED_FN_CalcGetFunctionParameterCount_t
typedef int (__fastcall *CalcGetFunctionParameterCount_t)(int nFunctionIndex);
#endif
#ifndef D2_DEFINED_FN_CalcGetKeyWordToNumber_t
#define D2_DEFINED_FN_CalcGetKeyWordToNumber_t
typedef int (__fastcall *CalcGetKeyWordToNumber_t)(char * szKey);
#endif
#ifndef D2_DEFINED_FN_CalcGetLinkerIndex_t
#define D2_DEFINED_FN_CalcGetLinkerIndex_t
typedef int (__fastcall *CalcGetLinkerIndex_t)(char * szText, int * pOutHasResolvedToConstant, int nAST, int nKeywordNumber);
#endif
#ifndef D2_DEFINED_FN_fnSkillCalcMethod
#define D2_DEFINED_FN_fnSkillCalcMethod
typedef int (__fastcall *fnSkillCalcMethod)(int32_t nCalcCode, void * pContext);
#endif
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

#ifndef D2_DEFINED_D2AsyncDataCallbackStrc
#define D2_DEFINED_D2AsyncDataCallbackStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2AsyncDataCallbackStrc {
    uint32_t (__stdcall *pfnCallback)(void *, uint32_t, struct D2AsyncDataCallbackStrc *); // called with (pReadBuffer, nReadSize, &tCallback) when the read completes
    uint32_t aUserData[6]; // the D2CMP request keeps two pointers and two ints here (D2SpriteDecodeRequestStrc)
    void * pResultBuffer; // non-NULL after the callback: replaces the read buffer
    size_t nResultSize; // becomes nReadSize with pResultBuffer
}; D2_PACKED_END
#endif // D2_DEFINED_D2AsyncDataCallbackStrc
#ifndef D2_DEFINED_D2AsyncData_Line0x128
#define D2_DEFINED_D2AsyncData_Line0x128
D2_PACKED_BEGIN struct __attribute__((packed)) D2AsyncData_Line0x128 {
    struct D2MPQFileStrc * pFile; // open MPQ file handle (set by SFileOpenFileThunk, read as struct D2MPQFileStrc* for seek/read/close)
    struct D2PoolManagerStrc * pMemory;
    _OVERLAPPED tOverlapped; // Offset = file position, hEvent = slot event
    D2AsyncDataCallbackStrc tCallback; // copy of the caller's completion block
    struct D2AsyncDataSlotStrc * pSlot;
    void * pReadBuffer; // result/read buffer; GetResult returns this. Also the key SetRequestPriorityByBuffer matches against each Storm request's buffer base (IssueRequest)
    uint32_t nReadSize;
    int nPriority; // Storm read priority, always <= 0 here (SetPriority halts on > 0); WaitForCompletion passes 1 directly to SetRequestPriorityByBuffer to mark the reads urgent.
    int nFlags;
    int nPriorityBeforeDefer; // nPriority saved when SetPriority defers a change; DeferPriorityUpdates re-applies nPriority on flush only if it differs
    struct D2AsyncData_Line0x128 * pNextDeferred; // Next entry in the gpAsyncDataDeferredList list of deferred requests (nFlags & 8): pushed, unlinked by Free, walked
}; D2_PACKED_END
#endif // D2_DEFINED_D2AsyncData_Line0x128
#ifndef D2_DEFINED_D2AsyncDataSlotStrc
#define D2_DEFINED_D2AsyncDataSlotStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2AsyncDataSlotStrc {
    HANDLE hEvent;
    BOOL bFree;
    struct D2AsyncData_Line0x128 * pRequest;
}; D2_PACKED_END
#endif // D2_DEFINED_D2AsyncDataSlotStrc
#ifndef D2_DEFINED_D2BinFieldInputStrc
#define D2_DEFINED_D2BinFieldInputStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2BinFieldInputStrc {
    char * szName;
    eD2BinFieldInputType eType;
    uint32_t nSize;
    int nOffset;
    void * fpLinker; // by eType: struct D2TxtLinkStrc** (CODE*/NAME*), PFN_TxtKeyToWord* (KEY_WORD), PFN_TxtFieldLinker* (LINKER_*)
}; D2_PACKED_END
#endif // D2_DEFINED_D2BinFieldInputStrc
#ifndef D2_DEFINED_D2DataArrayStrc
#define D2_DEFINED_D2DataArrayStrc
struct D2DataArrayStrc {
    char szName[256];
    int numObjects; // Total capacity
    int nObjectSize; // Size of each element in bytes
    int bInitialized; // 0=uninitialized, 1=initialized; InitDataArray checks this
    int nNextFreeIndex; // Zeroed on init
    int nHighestUsedIndex; // Set to -1 on init (free list head?)
    int nUsedCount; // Zeroed on init
    short nMagic; // Set to 0x8000 on init
    short pad_0x11A; // Padding
    uint8_t * pData; // Points to inline data buffer (allocated at this+1 in CreateDataArray)
};
#endif // D2_DEFINED_D2DataArrayStrc
#ifndef D2_DEFINED_D2FogArchiveStrc
#define D2_DEFINED_D2FogArchiveStrc
struct D2FogArchiveStrc {
    struct D2ArchiveStrc * hArchive; // Storm archive opened by FindMpqFromDiskOrCd; ArchiveFreeMpqFile passes it to SFileCloseArchive
    char szArchivePath[260]; // full path FindMpqFromDiskOrCd resolved (written at +4)
};
#endif // D2_DEFINED_D2FogArchiveStrc
#ifndef D2_DEFINED_D2FogDebugModuleEntryStrc
#define D2_DEFINED_D2FogDebugModuleEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2FogDebugModuleEntryStrc {
    void * pImageBase; // %p in DBG-MODULE line
    uint32_t nImageSize; // %08x
    char szModuleName[256]; // "%s"
    char szImagePath[256];
    uint32_t dwPdbSignature; // %u
    GUID guidPdb;
    uint32_t dwPdbAge; // %u
    uint32_t dwImageTimeDateStamp; // %u
    uint32_t dwTimestamp; // printed as ' %8x' when nonzero
}; D2_PACKED_END
#endif // D2_DEFINED_D2FogDebugModuleEntryStrc
#ifndef D2_DEFINED_D2HighResTimestampStrc
#define D2_DEFINED_D2HighResTimestampStrc
struct D2HighResTimestampStrc {
    D2HighResTimestampStrc() = default;
    D2HighResTimestampStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2HighResTimestampStrc(uint32_t dwSeconds, DWORD dwTickCount) : nSeconds(dwSeconds), dwTick(dwTickCount) {}

    uint32_t nSeconds; // _time32(NULL) at the refresh
    DWORD dwTick; // GetTickCount() at the same refresh
};
#endif // D2_DEFINED_D2HighResTimestampStrc
#ifndef D2_DEFINED_D2PoolStrc
#define D2_DEFINED_D2PoolStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2PoolStrc {
    CRITICAL_SECTION pSync;
    uint32_t nBlockSize;
    int32_t nBlocks;
    uint32_t nSize;
    size_t nAllocBlock;
    struct D2PoolBlockStrc * pBlocks;
    struct D2PoolBlockStrc * pTail;
}; D2_PACKED_END
#endif // D2_DEFINED_D2PoolStrc
#ifndef D2_DEFINED_D2PoolManagerStrc
#define D2_DEFINED_D2PoolManagerStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2PoolManagerStrc {
    int nPoolId; // related to pool count..
    CRITICAL_SECTION pSync;
    uint32_t nPools;
    D2PoolStrc pPools[40];
    uint32_t nBlocks;
    uint32_t nTotalBlocks;
    struct D2PoolBlockEntryStrc * pBlocks;
    BYTE * pOverflow[1023];
    DWORD dwMemory;
    char szName[32];
}; D2_PACKED_END
#endif // D2_DEFINED_D2PoolManagerStrc
#ifndef D2_DEFINED_D2MemoryManagerStrc
#define D2_DEFINED_D2MemoryManagerStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2MemoryManagerStrc {
    BOOL bInit;
    CRITICAL_SECTION pSync;
    D2PoolManagerStrc pManagers[OD2_ENGINE_MAX_GAMES + 1];  /* the global one and one a game */
    int nManagers;
    size_t nManagerIndex[OD2_ENGINE_MAX_GAMES + 1];
    size_t nFreeManagerIndex;
}; D2_PACKED_END
#endif // D2_DEFINED_D2MemoryManagerStrc
#ifndef D2_DEFINED_D2MercSaveDataStrc
#define D2_DEFINED_D2MercSaveDataStrc
struct D2MercSaveDataStrc {
    uint32_t dwFlags;
    uint32_t dwSeed;
    uint16_t wNameIndex;
    uint16_t wHirelingId;
    uint32_t dwExperience;
    uint32_t adwUnknown10[4];
};
#endif // D2_DEFINED_D2MercSaveDataStrc
#ifndef D2_DEFINED_D2NetDataStrc
#define D2_DEFINED_D2NetDataStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2NetDataStrc {
    BOOL bConnected;
    BOOL bInit;
    SOCKET hSocket;
    CRITICAL_SECTION pSync;
    HANDLE hSocketThread;
    void * lpThreadId;
    BOOL bBlocked;
    int nError;
    int nWSALastError;
    char szHost[64];
}; D2_PACKED_END
#endif // D2_DEFINED_D2NetDataStrc
#ifndef D2_DEFINED_D2PoolBlockEntryStrc
#define D2_DEFINED_D2PoolBlockEntryStrc
struct D2PoolBlockEntryStrc {
    struct D2PoolBlockStrc * pBlock;
    void * pCommit;
};
#endif // D2_DEFINED_D2PoolBlockEntryStrc
#ifndef D2_DEFINED_D2PoolBlockStrc
#define D2_DEFINED_D2PoolBlockStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2PoolBlockStrc {
    BYTE * pCommit;
    DWORD * pUsage;
    uint32_t nBlocks;
    struct D2PoolBlockStrc * pPrev;
    struct D2PoolBlockStrc * pNext;
    struct D2PoolStrc * pPool;
}; D2_PACKED_END
#endif // D2_DEFINED_D2PoolBlockStrc
#ifndef D2_DEFINED_D2SockaddrInStrc
#define D2_DEFINED_D2SockaddrInStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SockaddrInStrc {
    u_short sin_family;
    u_short sin_port;
    in_addr sin_addr;
    char sin_zero[8];
}; D2_PACKED_END
#endif // D2_DEFINED_D2SockaddrInStrc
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
#ifndef D2_DEFINED_D2QServerClientIpHashBucketTable
#define D2_DEFINED_D2QServerClientIpHashBucketTable
typedef struct D2QServerClientConnectionStrc * * D2QServerClientIpHashBucketTable;
#endif // D2_DEFINED_D2QServerClientIpHashBucketTable
#ifndef D2_DEFINED_D2QServerClientPacketStrc
#define D2_DEFINED_D2QServerClientPacketStrc
struct D2QServerClientPacketStrc {
    uint32_t nPacketSize; // payload byte count; WriteFile(socket, aBytes, nPacketSize) in BeginAsyncWriteForClient
    struct D2QServerClientPacketStrc * pQServerClientPacketNext;
};
#endif // D2_DEFINED_D2QServerClientPacketStrc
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
#ifndef D2_DEFINED_D2QServerTokenFilterEntryStrc
#define D2_DEFINED_D2QServerTokenFilterEntryStrc
struct D2QServerTokenFilterEntryStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    uint32_t nExpectedMaskedToken; // Expected value after mask application
    uint32_t nMaskTableIndex; // Prefix length 0..32: index into gadwQServerPrefixMasks
};
#endif // D2_DEFINED_D2QServerTokenFilterEntryStrc
#ifndef D2_DEFINED_D2QServerWorkerTelemetryStrc
#define D2_DEFINED_D2QServerWorkerTelemetryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QServerWorkerTelemetryStrc {
    LARGE_INTEGER qpcAcceptLoopAccum;
    LARGE_INTEGER qpcReserved08; // Reserved/unused in current analysis
    LARGE_INTEGER qpcStageAcceptCallAccum;
    LARGE_INTEGER qpcStageHacklistAccum;
    LARGE_INTEGER qpcStageConnLimitAccum;
    LARGE_INTEGER qpcStageIpRateAccum;
    LARGE_INTEGER qpcStageAddClientAccum;
    LARGE_INTEGER qpcStageAttachIocpAccum;
    LARGE_INTEGER qpcStageBeginReadAccum;
    LARGE_INTEGER qpcStagePostAcceptHookAccum;
    LARGE_INTEGER qpcStampStart;
    LARGE_INTEGER qpcStampAfterAccept;
    LARGE_INTEGER qpcStampAfterHacklist;
    LARGE_INTEGER qpcStampAfterConnLimit;
    LARGE_INTEGER qpcStampAfterIpRate;
    LARGE_INTEGER qpcStampAfterAddClient;
    LARGE_INTEGER qpcStampAfterAttachIocp;
    LARGE_INTEGER qpcStampAfterBeginRead;
    LARGE_INTEGER qpcStampAfterAcceptHook;
    int nAcceptAttempts;
    int nAcceptSocketErrors;
    int nAcceptPolicyRejects;
    int nAcceptBeginReadFailures;
    int nAcceptedClients;
    uint32_t dwWorkerSlotValue; // Mirrored from D2QServerStrc.aWorkerSlotValues[i] in CopyWorkerTelemetrySnapshot
}; D2_PACKED_END
#endif // D2_DEFINED_D2QServerWorkerTelemetryStrc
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
#ifndef D2_DEFINED_D2QSQueueEntryStrc
#define D2_DEFINED_D2QSQueueEntryStrc
struct D2QSQueueEntryStrc {
    uint16_t wMsgSize; // payload byte count; payload follows the 8-byte header
    uint16_t wPad;
    struct D2QSQueueEntryStrc * pNext;
};
#endif // D2_DEFINED_D2QSQueueEntryStrc
#ifndef D2_DEFINED_D2QSQueueStrc
#define D2_DEFINED_D2QSQueueStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QSQueueStrc {
    int32_t bOverflow; // set when a dequeued message exceeds the caller's buffer
    CRITICAL_SECTION csLock;
    struct D2QSQueueEntryStrc * pHead;
    struct D2QSQueueEntryStrc * pTail;
}; D2_PACKED_END
#endif // D2_DEFINED_D2QSQueueStrc
#ifndef D2_DEFINED_D2QSSocketStrc
#define D2_DEFINED_D2QSSocketStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QSSocketStrc {
    HANDLE hThread;
    DWORD dwThreadId; // thread id written by CreateThread (passed as its lpThreadId out argument)
    char szIpAddress[260];
    int nPort;
    struct D2NetDataStrc * pSafesock;
    HANDLE pEvent;
    int nHeaderSize; // Bytes of framing header stripped before the payload is enqueued. D2QSSocketInit sets 2; ProcessReceivedData uses it as the payload offset.
    int nSizeFieldOffset; // Byte offset within the frame of the ushort total-length field. Init sets 0. ProcessReceivedData reads *(ushort*)(pBuf + this).
    int nHeaderLeadByte; // Third argument of SetCallbackHandler2; no use site found.
    int bStopRequested; // Set to 1 by BlockSocket; polled by ReceiveLoopCallback to exit the receive loop.
    char szName[64]; // SStrCopy target in D2QSSocketInit; defaults to "UNKNOWN". Runs to 0x168.
    int (__fastcall *pfnPacketHandler)(uint8_t *, int, void *); // Set by SetCallbackHandler1. When non-null ProcessReceivedData calls it with pHandlerContext; a zero return means "not consumed, enqueue it".
    void * pHandlerContext; // Second argument of SetCallbackHandler1; the sole argument passed to pfnPacketHandler.
    D2QSQueueStrc aQueue; // Inbound message queue. Init(&this) in D2QSSocketInit, EnqueueMessage(&this,...) in ProcessReceivedData, D2QSQueue::Free(&this) in FreeD2QSSocket. Runs to the 0x194 allocation size; no named struct exists for it yet.
}; D2_PACKED_END
#endif // D2_DEFINED_D2QSSocketStrc
#ifndef D2_DEFINED_D2SaveHandSkillStrc
#define D2_DEFINED_D2SaveHandSkillStrc
struct D2SaveHandSkillStrc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    short nSkillId;
    short nItemIndex;
};
#endif // D2_DEFINED_D2SaveHandSkillStrc
#ifndef D2_DEFINED_D2SaveHotKeyStrc
#define D2_DEFINED_D2SaveHotKeyStrc
struct D2SaveHotKeyStrc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint16_t nSkillIdAndHand;
    short nItemIndex;
};
#endif // D2_DEFINED_D2SaveHotKeyStrc
#ifndef D2_DEFINED_D2SaveFileHeaderStrc
#define D2_DEFINED_D2SaveFileHeaderStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SaveFileHeaderStrc {
    uint32_t dwHeader;
    uint32_t dwFileVersion;
    uint32_t nFileSize; // total .d2s file size; file-bound (save header), 4 bytes on disk
    uint32_t dwChecksum;
    uint32_t dwWeaponSwapFlags; // flags dword: bit 0 = weapon set swapped
    char szCharacterName[16];
    uint32_t dwCharacterStatus;
    uint8_t nPlayerClassId;
    uint8_t nConst16;
    uint8_t nMaxSkillsCount;
    uint8_t bCharacterLevel;
    __time32_t nCreateTime;
    int nTime32;
    int nTimeEx;
    D2SaveHotKeyStrc pHotKeys[16];
    D2SaveHandSkillStrc pLeftHand;
    D2SaveHandSkillStrc pRightHand;
    D2SaveHandSkillStrc pLeftSwapHand;
    D2SaveHandSkillStrc pRightSwapHand;
    char pAppearance1[16];
    char pAppearance2[16];
    uint8_t pDifficulty[3];
    int nInitSeed;
    D2MercSaveDataStrc sMerc; // Reserved merc block padding (copied by LoadMerc but never written by SaveMercData)
    uint8_t nGuildInfo[3];
    uint8_t nReserved[125]; // Unused header padding bytes (zeroed on save, never read)
}; D2_PACKED_END
static_assert(sizeof(D2SaveFileHeaderStrc) == 0x14F, "the .d2s header is 0x14F bytes on every ABI");
#endif // D2_DEFINED_D2SaveFileHeaderStrc
#ifndef D2_DEFINED_D2SFileSignatureKeyStrc
#define D2_DEFINED_D2SFileSignatureKeyStrc
struct D2SFileSignatureKeyStrc {
    char * szKeyResourceName; // resource name of the public key blob passed to FindResourceA ("BLIZZARDKEY")
    uint32_t dwAuthResult; // value written to *pdwAuthResult when the signature verifies with this key (5)
};
#endif // D2_DEFINED_D2SFileSignatureKeyStrc
#ifndef D2_DEFINED_D2SSCompDeflateBlockEntryStrc
#define D2_DEFINED_D2SSCompDeflateBlockEntryStrc
struct D2SSCompDeflateBlockEntryStrc {
    uint16_t good_length; // zlib configuration_table.good_length -> deflate_state.good_match
    uint16_t max_lazy; // zlib configuration_table.max_lazy -> deflate_state.max_lazy_match
    uint16_t nice_length; // zlib configuration_table.nice_length -> deflate_state.nice_match
    uint16_t max_chain; // zlib configuration_table.max_chain -> deflate_state.max_chain_length
    int32_t (__fastcall *func)(deflate_state *, int32_t);
};
#endif // D2_DEFINED_D2SSCompDeflateBlockEntryStrc
#ifndef D2_DEFINED_D2SystemInfoStrc
#define D2_DEFINED_D2SystemInfoStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SystemInfoStrc {
    int bInitialized; // set to 1 at the end of InitializeSystemInfo; GetGlobalPointer hands out the struct only when set
    float fOSVersion; // major + minor/100 from GetVersionExA
    uint32_t dwTotalPhysicalMemory; // MEMORYSTATUS.dwTotalPhys
    uint32_t dwLogicalMemorySize;
    _SYSTEM_INFO sWinSystemInfo; // GetSystemInfo result
}; D2_PACKED_END
#endif // D2_DEFINED_D2SystemInfoStrc
#ifndef D2_DEFINED_D2TSExplicitListHeadStrc
#define D2_DEFINED_D2TSExplicitListHeadStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TSExplicitListHeadStrc {
    int nLinkOffset; // Byte offset of the link node within each element (4 or 16 by list kind); the element's link is (char*)pElement + nLinkOffset, as in D2StormListHead
    StormLinkStrc sTerminator; // The head's own link: sTerminator.pPrevLink = last link (self when empty), sTerminator.pNext = first element or ~&sTerminator when empty
}; D2_PACKED_END
#endif // D2_DEFINED_D2TSExplicitListHeadStrc
#ifndef D2_DEFINED_EHExceptionRecord
#define D2_DEFINED_EHExceptionRecord
struct EHExceptionRecord {
    DWORD ExceptionCode;
    DWORD ExceptionFlags;
    struct _EXCEPTION_RECORD * ExceptionRecord;
    void * ExceptionAddress;
    DWORD NumberParameters;
    DWORD magicNumber; // params.magicNumber
    void * pExceptionObject; // params.pExceptionObject
    void * pThrowInfo; // params.pThrowInfo (ThrowInfo not in the program)
};
#endif // D2_DEFINED_EHExceptionRecord
#ifndef D2_DEFINED_EHRegistrationNode
#define D2_DEFINED_EHRegistrationNode
struct EHRegistrationNode {
};
#endif // D2_DEFINED_EHRegistrationNode
#ifndef D2_DEFINED_QServer
#define D2_DEFINED_QServer
struct QServer {
};
#endif // D2_DEFINED_QServer

// Functions
namespace Fog {
BOOL __stdcall D2CheckExpansionGame();
int32_t __stdcall GetAsyncFileCount();
void __stdcall NoOp6();
float __stdcall MathSinTableF32GetOffset(int32_t findex);
float __stdcall MathSinTableF32Get(uint32_t findex);
void __fastcall ThreadingDeleteCriticalSectionThunk(void * pElement);
} // namespace Fog
namespace Fog::BitBuffer {
void __stdcall SetBitAtOffset(char * pBuffer, uint32_t nOffset);
BOOL __stdcall CheckBitAtOffset(char * pBuffer, int32_t nOffset);
void __stdcall UnsetBitAtOffset(char * pBuffer, int32_t nOffset);
void __stdcall InitBitBuffer(struct D2BitBufferStrc * pBitBuffer, uint8_t * pBytes, uint32_t nSize);
int32_t __stdcall GetNextPositon(struct D2BitBufferStrc * pBitBuffer);
void __stdcall WriteValueToBitBuffer(struct D2BitBufferStrc * pBitBuffer, int32_t nValue, int32_t nSizeInBits);
uint32_t __stdcall ReadUnsigned(struct D2BitBufferStrc * pBitBuffer, int32_t nSize);
int32_t __stdcall ReadSigned(struct D2BitBufferStrc * pBitBuffer, int32_t nSize);
void __stdcall BitBufferEndCurrentByte(struct D2BitBufferStrc * pBitBuffer);
} // namespace Fog::BitBuffer
namespace Fog::File {
void __stdcall CONTAINER_InitializeBuffer(void * pBuffer, int32_t nTypeSize, int32_t nBufferSize, CONTAINER_TypeInitialValue fpInitValueCallback);
} // namespace Fog::File
namespace Fog::_3rdparty::crashy {
void __stdcall Initialize();
} // namespace Fog::_3rdparty::crashy
namespace Fog::_3rdparty::crashy::internal {
int snprintf(char * szDest, int32_t nDestSize, char * szFormat, ...);
bool __stdcall MakeDir(LPCSTR szPathName);
} // namespace Fog::_3rdparty::crashy::internal
namespace Fog::Memory {
void InitMemoryManagers(struct D2PoolManagerStrc * pMemory);
void FreeMemoryPool(struct D2PoolManagerStrc * pMemory);
int InitPoolSystem(struct D2PoolManagerStrc * * pPoolManager, char * szName, int32_t nMaxBlockSize, int nUnused);
void SetPoolIdForMemoryManager(struct D2PoolManagerStrc * pMemory, int32_t nPoolId);
DWORD GetMemory(struct D2PoolManagerStrc * pMemory);
void * __fastcall AllocClientMemory(size_t nAllocSize, char * szFile, int32_t nLine, int32_t nNull);
BOOL __fastcall FreeClientMemory(void * pMemoryToFree, char * szFile, int32_t nLine, int32_t nNull);
// Allocates server-side memory from the pool manager. Returns void* to allocated memory. Calls ErrorHandler on allocation failure.
void * __fastcall AllocServerMemory(struct D2PoolManagerStrc * pPoolManagerStrc, size_t nSize, char * szFile, int32_t nLine, int32_t nNull);
BOOL __fastcall FreeServerMemory(struct D2PoolManagerStrc * pPoolManagerStrc, void * pMemoryToFree, char * szFile, int32_t nLine, int32_t nNull);
// Reallocates server-side memory to a new size. Returns void* to reallocated memory block. Calls ErrorHandler on reallocation failure.
void * __fastcall ReAllocServerMemory(struct D2PoolManagerStrc * pPoolManagerStrc, void * pMemory, size_t nNewSize, char * szFile, int nLine, int nUnused);
} // namespace Fog::Memory
namespace Fog::Save {
DWORD __stdcall CalcChecksum(uint8_t * pSaveFile, int32_t nSize);
int32_t __stdcall CalcChecksum2(uint8_t * pbData, int32_t nSize);
int __stdcall ReadEncodedInt14Bit(uint8_t * pBuffer);
void __stdcall WriteEncodedInt14Bit(uint8_t * pBuffer, uint32_t nValue);
} // namespace Fog::Save
namespace Fog::Skills {
// Stack-based bytecode evaluator for compiled skill and missile calc formulas. The 64-entry value stack keeps
// its count in the 65th slot, which is why it is one int[65] local and
// not a head plus a separate counter.
uint32_t __stdcall EvaluateCalcExpression(uint32_t * pFormula, int nFormulaSize, fnSkillCalcMethod pFunction, struct D2ItemsEventMethodStrc * pFunctionArray, int32_t nFunctionArraySize, void * pContext);
// Parse calc expression from skill desc into bytecode formula
int __stdcall ParseCalcExpression(char * szExpressionString, uint8_t * pbByteCodeOutput, int nMaxOutputSize, CalcGetKeyWordToNumber_t pDescTable, CalcGetFunctionParameterCount_t pOpcodeInfo, CalcGetLinkerIndex_t pfnGetLinkerIndex);
} // namespace Fog::Skills
namespace Fog::SMem {
int32_t __stdcall GetLowestSetBitIndex(uint32_t dwBits);
DWORD __stdcall SMemGetTickCount();
uint16_t __stdcall HashForName(char * szText);
} // namespace Fog::SMem
namespace Fog::Source::SFile {
void __fastcall InitFileSystem(BOOL bResult, BOOL bSeekOptimization);
int32_t __fastcall SFileOpenFileThunk(char * szFilename, struct D2MPQFileStrc * * ppFile);
void __fastcall ErrorManagerFCloseFile(struct D2MPQFileStrc * pMPQFile);
int __fastcall ErrorManagerFReadFile(struct D2MPQFileStrc * pFileHandle, void * pOutputBuffer, uint32_t nBytesToRead, uint32_t * pBytesRead, LPOVERLAPPED lpOverlapped, struct D2StormAsyncCompletionStrc * pCompletion, int dwReadFlags);
// Thunk to Storm's SFILE_GetFileSize.
DWORD __fastcall ErrorManagerFGetFileSize(struct D2MPQFileStrc * pFileHandle, LPDWORD pdwFileSize);
DWORD __fastcall SetFilePointerThunk(struct D2MPQFileStrc * pFileHandle, int32_t nOffset, int * pnOffsetHigh, uint32_t dwMoveMethod);
HANDLE __fastcall CreateFileAThunk(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
void __fastcall DeleteFileAThunk(LPCSTR szText);
BOOL __fastcall Win32CloseHandle(HANDLE hObject);
BOOL __fastcall ReadFileThunk(HANDLE hFile, LPVOID lpBuffer, DWORD nNumberOfBytesToRead, LPDWORD lpNumberOfBytesRead, LPOVERLAPPED lpOverlapped);
BOOL __fastcall WriteFileThunk(HANDLE hFile, LPCVOID lpBuffer, DWORD nNumberOfBytesToWrite, LPDWORD lpNumberOfBytesWritten, LPOVERLAPPED lpOverlapped);
DWORD __fastcall Win32SetFilePointer(HANDLE hFile, LONG lDistanceToMove, PLONG lpDistanceToMoveHigh, DWORD dwMoveMethod);
int __fastcall SafeCreateDirectoryTree(char * szPath);
int __fastcall GetExecutableDirectory(char * szText, DWORD nSize);
int __fastcall GetInstallPath(LPSTR lpFilename, DWORD nSize);
int __fastcall GetBlizzardAppDataPath(char * szOutPath, uint32_t nMaxLen);
BOOL __stdcall GetUseDirectCommand();
// FOG_GetInstallPath and FOG_AppendBackslash are its helpers.
BOOL FOG_GetInstallPath(char * szPath, size_t nSize);
BOOL FOG_AppendBackslash(char * szPath, size_t nSize);
int FOG_GetSavePath(char * szPath, size_t nSize);
#define GetAndCreateSavePath FOG_GetSavePath
struct D2SystemInfoStrc * __stdcall GetGlobalPointer();
void __fastcall FileToolsSetLogFilePathWithoutDateAndExtension2(char * szSuffix);
} // namespace Fog::Source::SFile
namespace Fog::Source::SSComp {
BOOL __fastcall CompressBuildHuffmanDecodeTable(uint8_t * pCodeLengths);
} // namespace Fog::Source::SSComp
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
#if D2_TARGET_SERVER
// Whether the client's connection is open. A connection the peer closed stays in the
// table, closed (bClosePending), until the game lets go of it; this says no for it.
BOOL __stdcall IsClientConnectionOpen(struct D2QServerStrc * pQServer, uint32_t nClientId);
// The IPv4 address (network order) the server's listener binds; 0, the default, is
// every interface, as the engine binds. Set before the listener is made.
void __stdcall SetServerBindAddress(uint32_t nAddress);
uint32_t __stdcall GetServerBindAddress();
#endif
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
} // namespace Fog::Src
namespace Fog::Src::AsyncData {
void __fastcall AllocAsyncData(int32_t nEnable, int32_t nReserved);
void __stdcall FreeAsyncData();
struct D2AsyncData_Line0x128 * __fastcall AllocAsyncDataLine0x128(struct D2PoolManagerStrc * pMemory, char * szText1, int32_t bAsync, uint32_t nFileOffset, uint32_t nReadSize, void * pReadBuffer, struct D2AsyncDataCallbackStrc * pCallback, int nPriority, char * szText2, int32_t nLine);
uint32_t __fastcall IsComplete(struct D2AsyncData_Line0x128 * pAsyncData);
void * __fastcall GetResult(struct D2AsyncData_Line0x128 * pAsyncData);
uint32_t __fastcall GetReadSize(struct D2AsyncData_Line0x128 * pAsyncData);
void __fastcall Free(struct D2AsyncData_Line0x128 * pAsyncData);
} // namespace Fog::Src::AsyncData
namespace Fog::Src::D2Net {
void __stdcall SentPacketLogClear();
void __fastcall LogSentPacket(char * pBytes, uint32_t nSize);
uint32_t __fastcall CompressPacket(char * pBuffer, uint32_t nBufferSize, char * pBytes, uint32_t nBytesSize);
int32_t __fastcall DecompressPacket(char * pBuffer, uint32_t nBufferSize, char * pBytes, uint32_t nBytesSize);
} // namespace Fog::Src::D2Net
namespace Fog::Src::D2QSSocket {
void __stdcall SetCallbackHandler1(struct D2QSSocketStrc * pQSSocket, void * fpCallback, void * pContext);
BOOL __stdcall SendWithTimeout(struct D2QSSocketStrc * pQSSocket, char * pBuffer, uint16_t nLength);
int __stdcall ReadBytesFromSocket(struct D2QSSocketStrc * pMCPQSocket, char * pOutBuf, int nMaxBytes);
void __stdcall MCPCreateConnectionThread(struct D2QSSocketStrc * NET_MCP_CLIENT_D2QSSocket);
void __stdcall BlockSocketIfValid(struct D2QSSocketStrc * pQSSocket);
struct D2QSSocketStrc * __stdcall D2QSSocketInit(char * szIpAddress, int nPort, char * szName);
void __stdcall FreeD2QSSocket(struct D2QSSocketStrc * pSocket);
struct D2NetDataStrc * __stdcall GetSafesock(struct D2QSSocketStrc * pQSSocket);
int32_t __stdcall MCPSend(struct D2QSSocketStrc * pQSocket, char * pBytes, uint16_t nDataSizeNoHeader);
} // namespace Fog::Src::D2QSSocket
namespace Fog::Src::DataArrays {
struct D2DataArrayStrc * __fastcall CreateDataArray(char * pszName, int numObjects, int nObjectSize);
void __fastcall FreeWeatherPointer(void * pDataArray);
void __fastcall InitDataArray(struct D2DataArrayStrc * pDataArray);
uint32_t __fastcall GetMissileField(struct D2DataArrayStrc * pMissilesTxt);
void __fastcall CloseDataArray(struct D2DataArrayStrc * pDataArray);
void __fastcall ArrayFreeAtIndex(struct D2DataArrayStrc * pDataArray, int nHandle);
void __fastcall FillArrayWithRandomInts(int nArrayOffset, uint32_t * pArrayData, double fLinearPercent, int nElementSize, int nCount, int nMaxValue);
} // namespace Fog::Src::DataArrays
namespace Fog::Src::ErrorManager {
void __stdcall CrashGame();
uint32_t __stdcall GetErrorState();
// Takes NO arguments: the RET (not RET 4) leaves the caller's stack untouched, and the DWORD after the call
// is the __LINE__ value the caller pushed for the assert/halt call that follows.
void * __stdcall GetInstructionPointer();
void ErrorHandler(eFOG_ErrorType eErrorType, char * szFile, int32_t nLine, char * szReasonFormat, ...);
// Tail-calls ErrorHandler(ERROR_Halt=6, "", nLine, "Unrecoverable internal error %08x", nAddress).
void UnrecoverableInternalErrorHalt(char * szMessage, void * nAddress, int32_t nLine);
// Initializes Fog error manager and debugging subsystems on first call. Sets up project metadata (ID 0x108,
// "Diablo II", version "D2 1.14d"), retrieves executable directory via GetExecutableDirectory into a
// 4096-byte buffer, initializes two critical sections for thread safety, starts the log writer thread,
// validates gadwBitMasks/gadwInvBitMasks lookup tables, and registers the exit handler. On subsequent calls
// with bLogGameStrartupInfo=TRUE, only logs startup info via LogFileStoreGameStartupInfo.
void __fastcall InitErrorManager(char * dwUnused1, char * szText, BOOL bLogGameStrartupInfo);
} // namespace Fog::Src::ErrorManager
namespace Fog::Src::Excel {
void __stdcall FreeBinFieldExcel(struct D2BinFieldExcelStrc * pBinFieldExcel);
uint32_t __stdcall GetLinesCountFromBinFieldExcel(struct D2BinFieldExcelStrc * pBinFieldExcel);
struct D2TxtLinkStrc * __stdcall CreateTxtLinkStrc(char * szFile, int nLine);
void __stdcall FreeTxtLink(struct D2TxtLinkStrc * pTxtLink);
int32_t __stdcall GetClassIdFromName(struct D2TxtLinkStrc * pTxtLink, uint32_t pItemsTxt, uint32_t dwUnused);
BOOL __stdcall GetTxtLinkRecord(struct D2TxtLinkStrc * pTxtLink, int nRecordId, char * pResult);
uint32_t __stdcall AddTxtLinkRecord(struct D2TxtLinkStrc * pTxtLink, uint32_t nItemCode);
int32_t __stdcall GetLinkNodeIndex(struct D2TxtLinkStrc * pLink, char * szItemCode, uint32_t dwUnused);
int __stdcall ParseStringField(struct D2TxtLinkStrc * pTxtLink, char * szText);
struct D2BinFieldExcelStrc * __stdcall CreateBinFieldExcelAndFillData(char * pD2Archive, size_t nSize);
void __stdcall ParseDataAndPutIntoStructure(struct D2BinFieldExcelStrc * pBinFieldExcel, struct D2BinFieldInputStrc * pBinFieldInput, char * pRecord, uint32_t nLinesCount, int nEndOffset);
} // namespace Fog::Src::Excel
namespace Fog::Src::LogManager {
BOOL __stdcall GetLoggerState();
void * __fastcall InitCriticalSection(void * pElement);
extern "C" void LogFileWriteStringToFile(char * Format, ...);
extern "C" void TraceToModuleLog(char * szModule, char * szFormatString, ...);
uint32_t GetHighResolutionTime();
} // namespace Fog::Src::LogManager
namespace Fog::Src::Safesock {
int __fastcall CloseSocket(SOCKET hSocket);
BOOL __stdcall StartUp();
int __stdcall WSACleanup();
struct D2NetDataStrc * __fastcall Create(char * szHostName, u_short nPort, LPTHREAD_START_ROUTINE pThreadProc, LPVOID pThreadParam, char * szConnectionAlias, uint32_t dwFlags);
void __fastcall Free(struct D2NetDataStrc * pNetData);
int32_t __fastcall WSASocket2Read(struct D2NetDataStrc * pNetData, char * pBuffer, uint32_t nSize);
int32_t __fastcall WSASocket2Send(struct D2NetDataStrc * pNetData, char * pBytes, uint32_t nSize);
int __fastcall PollReadReady(struct D2NetDataStrc * pNetData);
int32_t __fastcall GetPeerNameDoesReturn(struct D2NetDataStrc * pNetData, sockaddr * pName, int * pNameLen);
uint32_t __fastcall GetSockNameDoesReturn(struct D2NetDataStrc * pNetData, sockaddr * pName, int * pNameLen);
char * __stdcall GetLocalIp();
char * __fastcall MakeIPV4AddressHumanFriendly(uint32_t sAddr);
int __fastcall GetSocketStatusAndWsaResultToArguments(struct D2NetDataStrc * pNetData, int * dwSocketStatus, int * dwWSAResult);
char * __fastcall InetNameToIp(char * szText);
int __fastcall SetSocketNonBlocking(struct D2NetDataStrc * pNetData, u_long bNonBlocking);
} // namespace Fog::Src::Safesock
namespace Fog::Src::String::FogString {
void __stdcall SMemTitleCaseString(char * pMcpData);
} // namespace Fog::Src::String::FogString

namespace Fog::BitBuffer {
// Bit masks 1<<n for n=0..31 (0x1..0x80000000), to set a bit or test it
// test one (e.g. SetControlVisible); InitErrorManager checks every entry against 1<<n at startup.
extern uint32_t gadwBitMasks[32];
// Inverted bit masks ~(1<<n) for n=0..31 (0xfffffffe..0x7fffffff), to
// clear a bit (e.g. SetControlVisible).
extern uint32_t gadwInvBitMasks[32];
} // namespace Fog::BitBuffer
