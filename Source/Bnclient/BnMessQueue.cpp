#include "Source/Bnclient/BnMessQueue.h"
#include "Source/Fog/Fog.h"
#include "Source/Bnclient/Bnclient.globals.h"
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_AT
#define D2_NEW_AT(T, szFile, nLine) ((T*)D2_ALLOC_AT(sizeof(T), (szFile), (nLine)))
#endif

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

::BnMessQueue * nLobbyChatCurrentMessage = 0;
::BnMessQueue * nLobbyChatQueueMessages = 0;

namespace Bnclient {

// Initializes Battle.net message queue. Resets global queue pointers (nLobbyChatCurrentMessage,
// nLobbyChatQueueMessages), connection state flag, and critical section for thread-safe queue access.
void __stdcall Init() {
    nLobbyChatCurrentMessage = 0;
    nLobbyChatQueueMessages = 0;
    g_nBattleNetConnectionState = 0;
    InitializeCriticalSection(&gBnMessQueueCritSect);
}

// Shuts down Battle.net message queue. Deletes critical section at gBnMessQueueCritSect.
void __stdcall Shutdown() {
    DeleteCriticalSection(&gBnMessQueueCritSect);
}

int __fastcall EnqueueBytes(int32_t nEventType, char * pBytes, uint32_t nSize) {
    // The original game queues the first 0x120 bytes of whatever a server sent: a chat
    // event (type 0) is six words and then two strings, and its readers take both as ended. A
    // shorter one is dropped, a longer one is cut where both NULs still fit.
    if (!nEventType) {
      if (nSize < 6 * sizeof(uint32_t)) {
        return 1;
      }
      if (nSize > 0x120 - 2) {
        nSize = 0x120 - 2;
      }
    }
    ::BnMessQueue* pNewMessage = D2_NEW_AT(::BnMessQueue, ".\\BnMessQueue.cpp", 0x37);
    if (nSize > 0x120) {
      nSize = 0x120;
    }
    if (nSize) {
      memcpy(pNewMessage->bBuffer, pBytes, nSize);
    } else {
      pNewMessage->bBuffer[0] = '\0';
    }
    if (!nEventType) {
      pNewMessage->bBuffer[nSize] = '\0';
      pNewMessage->bBuffer[nSize + 1] = '\0';
      nSize += 2;
    }

    pNewMessage->nDataSize = nSize;
    pNewMessage->nZero = nEventType;
    pNewMessage->pNext = 0;
    if (nSize > 0x120) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x44);
      exit(-1);
    }

    EnterCriticalSection(&gBnMessQueueCritSect);
    if (!nLobbyChatCurrentMessage) {
      nLobbyChatCurrentMessage = pNewMessage;
    } else {
      nLobbyChatQueueMessages->pNext = pNewMessage;
    }

    nLobbyChatQueueMessages = pNewMessage;
    LeaveCriticalSection(&gBnMessQueueCritSect);
    return 1;
}

BOOL __fastcall EnqueueString(int32_t nEventType, char * szMessage) {
    ::BnMessQueue* pNewMessage = D2_NEW_AT(::BnMessQueue, ".\\BnMessQueue.cpp", 0x5c);
    Storm::Source::SSTR::SStrCopy(pNewMessage->bBuffer, szMessage, sizeof(pNewMessage->bBuffer));
    size_t nDataSize = strlen(pNewMessage->bBuffer) + 1;
    pNewMessage->nDataSize = (uint32_t)nDataSize;
    pNewMessage->nZero = nEventType;
    pNewMessage->pNext = 0;
    if (nDataSize > 0x120) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x62);
      exit(-1);
    }

    EnterCriticalSection(&gBnMessQueueCritSect);
    if (!nLobbyChatCurrentMessage) {
      nLobbyChatCurrentMessage = pNewMessage;
    } else {
      nLobbyChatQueueMessages->pNext = pNewMessage;
    }

    nLobbyChatQueueMessages = pNewMessage;
    LeaveCriticalSection(&gBnMessQueueCritSect);
    return 1;
}

// Dequeues next Battle.net lobby chat message. Thread-safe dequeue from global linked list
// (nLobbyChatCurrentMessage). Copies message buffer to output, returns data size. Returns 0 if queue empty.
uint32_t __fastcall DequeueMessage(int * pMessageTypeOut, void * pBufferOut) {
    uint32_t nMessageSize;
    EnterCriticalSection(&gBnMessQueueCritSect);
    ::BnMessQueue* pMessage = nLobbyChatCurrentMessage;
    if (pMessage) {
      memcpy(pBufferOut, pMessage->bBuffer, pMessage->nDataSize);
      *pMessageTypeOut = pMessage->nZero;
      nMessageSize = pMessage->nDataSize;
      ::BnMessQueue* pNext = pMessage->pNext;
      D2_FREE_AT(nLobbyChatCurrentMessage, ".\\BnMessQueue.cpp", 0x86);
      nLobbyChatCurrentMessage = pNext;
    } else {
      nMessageSize = 0;
    }

    LeaveCriticalSection(&gBnMessQueueCritSect);
    return nMessageSize;
}

int __stdcall ClearAll() {
    EnterCriticalSection(&gBnMessQueueCritSect);
    ::BnMessQueue* pNextMessage = nLobbyChatCurrentMessage;
    while (nLobbyChatCurrentMessage) {
      pNextMessage = pNextMessage->pNext;
      D2_FREE_AT(nLobbyChatCurrentMessage, ".\\BnMessQueue.cpp", 0x9f);
      nLobbyChatCurrentMessage = pNextMessage;
    }

    LeaveCriticalSection(&gBnMessQueueCritSect);
    return 1;
}

BOOL __fastcall SetStateIfZero(int32_t nState) {
    EnterCriticalSection(&gBnMessQueueCritSect);
    if (!g_nBattleNetConnectionState) {
      g_nBattleNetConnectionState = nState;
    }

    LeaveCriticalSection(&gBnMessQueueCritSect);
    return 1;
}

int __fastcall SetStateWithString(int32_t nState, char * szMessage) {
    EnterCriticalSection(&gBnMessQueueCritSect);
    if (!g_nBattleNetConnectionState) {
      g_nBattleNetConnectionState = nState;
      Storm::Source::SSTR::SStrCopy(_net_sid::g_szBnetConnectionStateString, szMessage, 0x80);
    }

    LeaveCriticalSection(&gBnMessQueueCritSect);
    return 1;
}

BOOL __fastcall SetStateFlag1(int32_t nState) {
    EnterCriticalSection(&gBnMessQueueCritSect);
    g_nBattleNetConnectionState = nState;
    LeaveCriticalSection(&gBnMessQueueCritSect);
    return 1;
}

int __fastcall SetStateFlag2(uintptr_t nData) {
    EnterCriticalSection(&gBnMessQueueCritSect);
    _net_sid::g_nBattleNetConnectionData = nData;
    LeaveCriticalSection(&gBnMessQueueCritSect);
    return 1;
}

} // namespace Bnclient

namespace Bnclient::_net_sid {

int __fastcall GetStateAndClear(intptr_t * pOutState) {
    if (!pOutState) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xe2);
      exit(-1);
    }

    EnterCriticalSection(&gBnMessQueueCritSect);
    *pOutState = g_nBattleNetConnectionState;
    pOutState[1] = (intptr_t)g_nBattleNetConnectionData;
    if (g_nBattleNetConnectionState == 0x1b) {
      pOutState[1] = (intptr_t)g_szBnetConnectionStateString;
    }

    g_nBattleNetConnectionState = 0;
    LeaveCriticalSection(&gBnMessQueueCritSect);
    return 1;
}

} // namespace Bnclient::_net_sid
