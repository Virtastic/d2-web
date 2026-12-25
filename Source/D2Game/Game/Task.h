#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;

#ifndef D2_DEFINED_D2LinkNodeStrc
#define D2_DEFINED_D2LinkNodeStrc
struct D2LinkNodeStrc {
    struct D2LinkNodeStrc * pNext;
    struct D2LinkNodeStrc * pPrev;
};

#endif // D2_DEFINED_D2LinkNodeStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TaskNodeStrc {
    uint32_t dwTimestamp; // Due time (GetTimestamp + delay); lists are ordered by signed difference
    uint32_t dwCallbackId; // Dispatch halts unless 0 (GameTickCallback)
    uint32_t dwUserData; // Game token at both enqueue sites; GameTickCallback passes it to QServerFindAndLockGame
    D2LinkNodeStrc sLink; // Link in a slot's sTaskList
}; D2_PACKED_END

#ifndef D2_DEFINED_D2TaskQueueSlotStrc
#define D2_DEFINED_D2TaskQueueSlotStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TaskQueueSlotStrc {
    uint32_t nSlotIndex; // index into gaTaskQueueHeadArray / aTaskQueueCriticalSections (0..31); stored
    int32_t nTaskCount; // tasks enqueued into this slot; 0, +1 per task
    D2LinkNodeStrc sTaskList; // self-linked head of this slot's task list
    D2LinkNodeStrc sSlotLink; // link in the gsTaskQueueListHead ring of slots
}; D2_PACKED_END

#endif // D2_DEFINED_D2TaskQueueSlotStrc
typedef struct D2LinkNodeStrc * PD2TaskNodeLink;

typedef struct D2LinkNodeStrc * PD2TaskQueueSlotLink;

// =============================================================================
// Global data (co-located with struct definitions)
// =============================================================================

namespace D2Game::GAME::Task {

extern struct D2TaskQueueSlotStrc * gaTaskQueueHeadArray[32];

// Links pNode into a circular {next,
// prev} list in front of pPrev: node.next = pPrev, node.prev = pPrev.prev, then both neighbours point at it.
// Halts on NULL.
void __fastcall LinkListInsertBefore(struct D2LinkNodeStrc * pPrev, struct D2LinkNodeStrc * pNode);
void __fastcall LinkTaskToList(struct D2LinkNodeStrc * pList, struct D2LinkNodeStrc * pLink);
// Inserts pNode in front of the head *ppList, which makes it the tail of the circular list (inline LinkListInsertBefore). Halts on NULL and on an empty list.
void __fastcall LinkListAppendToList(struct D2LinkNodeStrc * * ppList, struct D2LinkNodeStrc * pNode);
struct D2LinkNodeStrc * __fastcall UnlinkTaskFromList(struct D2LinkNodeStrc * pLink);
// Returns the current millisecond tick used to timestamp tasks.
uint32_t __stdcall GetTimestamp();
void __stdcall MoveTasksToSlotAndLinkSlot(struct D2TaskQueueSlotStrc * pSlot);
void __stdcall GameTickCallback(uint32_t nQueueSlot, struct D2TaskNodeStrc * pTaskNode);
void __stdcall FreeAllSlots();
void __fastcall NoOpItem(struct D2UnitStrc * pItem);
uint32_t __stdcall AllocTaskQueue();
BOOL __fastcall EnqueueGameTask(struct D2TaskNodeStrc * pTaskNode, uint32_t dwCallbackId, uint32_t dwUserData);
int32_t __fastcall DequeueReadyTask(uint32_t nSlotToken, struct D2TaskNodeStrc * * ppTaskOut);
int __fastcall GetTimeUntilNextTask(uint32_t nQueueSlot);
void __fastcall Dispatch(uint32_t nQueueSlot, struct D2TaskNodeStrc * pTaskNode);
BOOL __fastcall CanSaveItem(struct D2UnitStrc * pItem);
void __fastcall NoOpLoadedItem(struct D2UnitStrc * pItem);
void StaticInitGameTaskCriticalSection();
void StaticInitTaskQueueCriticalSections();
void StaticFiniGameTaskCriticalSection();
void StaticFiniTaskQueueCriticalSections();
// 3 internal functions (defined in .cpp)

} // namespace D2Game::GAME::Task