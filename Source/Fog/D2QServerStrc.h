#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2QServerClientIpHashBucketTable
#define D2_DEFINED_D2QServerClientIpHashBucketTable
typedef struct D2QServerClientConnectionStrc * * D2QServerClientIpHashBucketTable;

#endif // D2_DEFINED_D2QServerClientIpHashBucketTable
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