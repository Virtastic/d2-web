#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_BnMessQueue
#define D2_DEFINED_BnMessQueue
D2_PACKED_BEGIN struct __attribute__((packed)) BnMessQueue {
    int nZero;
    char bBuffer[288];
    uint32_t nDataSize;
    struct BnMessQueue * pNext;
}; D2_PACKED_END

#endif // D2_DEFINED_BnMessQueue
namespace Bnclient {

// Initializes Battle.net message queue. Resets global queue
// pointers (nLobbyChatCurrentMessage, nLobbyChatQueueMessages), connection state flag, and critical section
// for thread-safe queue access.
void __stdcall Init();
// Shuts down Battle.net message queue. Deletes critical section at gBnMessQueueCritSect.
void __stdcall Shutdown();
int __fastcall EnqueueBytes(int32_t nEventType, char * pBytes, uint32_t nSize);
BOOL __fastcall EnqueueString(int32_t nEventType, char * szMessage);
uint32_t __fastcall DequeueMessage(int * pMessageTypeOut, void * pBufferOut);
int __stdcall ClearAll();
BOOL __fastcall SetStateIfZero(int32_t nState);
int __fastcall SetStateWithString(int32_t nState, char * szMessage);
BOOL __fastcall SetStateFlag1(int32_t nState);
int __fastcall SetStateFlag2(uintptr_t nData);

} // namespace Bnclient