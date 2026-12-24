#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2QSQueueStrc;

#ifndef D2_DEFINED_D2QSQueueEntryStrc
#define D2_DEFINED_D2QSQueueEntryStrc
struct D2QSQueueEntryStrc {
    uint16_t wMsgSize; // payload byte count; payload follows the 8-byte header
    uint16_t wPad;
    struct D2QSQueueEntryStrc * pNext;
};

#endif // D2_DEFINED_D2QSQueueEntryStrc
namespace Fog::Src::D2QSQueue {

void __fastcall Init(struct D2QSQueueStrc * pQueue);
void __fastcall Free(struct D2QSQueueStrc * pPoolManager);
uint32_t __fastcall GetAddress(uint32_t * pQueue);
void __fastcall EnqueueMessage(struct D2QSQueueStrc * pClientSideData, void * pMessage, uint16_t wMsgSize);
uint32_t __fastcall D2QSQueueDequeue(struct D2QSQueueStrc * pQueue, void * pOutBuffer, int nMaxSize);

} // namespace Fog::Src::D2QSQueue