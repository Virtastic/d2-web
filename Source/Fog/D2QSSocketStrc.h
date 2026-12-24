#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2QSQueueEntryStrc;
#ifndef D2_DEFINED_FN_fpD2QSSocketPacketHandler
#define D2_DEFINED_FN_fpD2QSSocketPacketHandler
typedef int (__fastcall *fpD2QSSocketPacketHandler)(uint8_t * pPacketBuf, int nPacketSize, void * pContext);
#endif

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