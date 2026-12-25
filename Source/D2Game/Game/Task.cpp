#include "Source/D2Game/Game/Task.h"
#include "Source/D2Client/D2ClientStrc.h"
#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2Game/Game/Clients.h"
#include "Source/D2Game/Game/Server.h"
#include "Source/D2Game/Game/Server/ServerCmd.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Game/Game/Task.data.h"

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_FREE_POOL_AT
#define D2_FREE_POOL_AT(pPool, p, szFile, nLine) Fog::Memory::FreeServerMemory((pPool), (p), (szFile), (nLine), 0)
#endif

#ifndef D2_ALLOC_POOL_AT
#define D2_ALLOC_POOL_AT(pPool, size, szFile, nLine) Fog::Memory::AllocServerMemory((pPool), (size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_POOL_AT
#define D2_NEW_POOL_AT(pPool, T, szFile, nLine) ((T*)D2_ALLOC_POOL_AT((pPool), sizeof(T), (szFile), (nLine)))
#endif

static D2LinkNodeStrc gsTaskQueueListHead = {};
LARGE_INTEGER gnPerformanceFrequency = {};
static uint32_t gnTaskQueueSlotCounter = 0;
static uint32_t gnTaskQueueTailIndex = 0;
uint32_t gbPerformanceCounterAvailable = 0;
CRITICAL_SECTION aTaskQueueCriticalSections[32] = {};
static _RTL_CRITICAL_SECTION gTaskQueueListCritSect = {};

namespace D2Game::GAME::Task {

// Whether the list at pHead is empty (its last node is the head itself).
BOOL __fastcall TaskIsListEmpty(D2LinkNodeStrc * pHead) {
    return pHead->pPrev == pHead;
}

// Returns the node after pHead (the list's first node), or NULL when the list is empty.
D2LinkNodeStrc * __fastcall LinkListGetFirst(D2LinkNodeStrc * pHead) {
    if (pHead->pPrev == pHead) {
      return nullptr;
    }

    return pHead->pNext;
}

// Links pNode into a circular {next, prev} list in front of pPrev: node.next = pPrev, node.prev = pPrev.prev, then both neighbours point at it. Halts on NULL.
void __fastcall LinkListInsertBefore(D2LinkNodeStrc * pPrev, D2LinkNodeStrc * pNode) {
    if (!pPrev) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x6c);
      exit(-1);
    } else {
      D2LinkNodeStrc* pPrevNode;
      if (!pNode) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x6d);
        exit(-1);
      }

      pNode->pNext = pPrev;
      pPrevNode = pPrev->pPrev;
      pNode->pPrev = pPrevNode;
      pPrevNode->pNext = pNode;
      pPrev->pPrev = pNode;
      return;
    }
}

// Appends pLink to the circular {next, prev} list pList (inserted in front of the head): link.next = pList,
// link.prev = pList.prev, then both neighbours point at it. Halts on NULL.
void __fastcall LinkTaskToList(D2LinkNodeStrc * pList, D2LinkNodeStrc * pLink) {
    if (!pList) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x77);
      exit(-1);
    } else {
      D2LinkNodeStrc* pPrevNode;
      if (!pLink) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x78);
        exit(-1);
      }

      pLink->pNext = pList;
      pPrevNode = pList->pPrev;
      pLink->pPrev = pPrevNode;
      pPrevNode->pNext = pLink;
      pList->pPrev = pLink;
      return;
    }
}

// Inserts pNode in front of the head *ppList, which makes it the tail of the circular list (inline LinkListInsertBefore). Halts on NULL and on an empty list.
void __fastcall LinkListAppendToList(D2LinkNodeStrc * * ppList, D2LinkNodeStrc * pNode) {
    D2LinkNodeStrc* pHead;
    D2LinkNodeStrc* pTail;
    if (!ppList) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x7f);
      exit(-1);
    } else if (!pNode) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x80);
      exit(-1);
    } else {
      pHead = *ppList;
      if (!pHead) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x6c);
        exit(-1);
      }

      pNode->pNext = pHead;
      pTail = pHead->pPrev;
      pNode->pPrev = pTail;
      pTail->pNext = pNode;
      pHead->pPrev = pNode;
      return;
    }
}

D2LinkNodeStrc * __fastcall UnlinkTaskFromList(D2LinkNodeStrc * pLink) {
    if (!pLink) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x87);
      exit(-1);
    }

    pLink->pNext->pPrev = pLink->pPrev;
    pLink->pPrev->pNext = pLink->pNext;
    return pLink;
}

// Returns the current millisecond tick used to timestamp tasks.
uint32_t __stdcall GetTimestamp() {
    LARGE_INTEGER perfCount;
    if (gbPerformanceCounterAvailable) {
      QueryPerformanceCounter(&perfCount);
      return (uint32_t)(perfCount.QuadPart * 1000 / gnPerformanceFrequency.QuadPart);
    }

    return GetTickCount();
}

static D2TaskQueueSlotStrc * __stdcall EnterQueueCriticalSection(uint32_t nSlotToken) {
    const int nSlot = nSlotToken & 0x1f;
    EnterCriticalSection(&aTaskQueueCriticalSections[nSlot]);
    D2TaskQueueSlotStrc* pSlot = gaTaskQueueHeadArray[nSlot];
    if (!pSlot) {
      LeaveCriticalSection(&aTaskQueueCriticalSections[nSlot]);
    }

    return pSlot;
}

// Counterpart of EnterQueueCriticalSection.
static void __stdcall LeaveQueueCriticalSection(D2TaskQueueSlotStrc * pSlot) {
    if (!pSlot) {
      return;
    }
    if (pSlot->nSlotIndex >= 0x20) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x97);
      exit(-1);
    }

    LeaveCriticalSection(&aTaskQueueCriticalSections[pSlot->nSlotIndex]);
}

// Inserts pTaskNode into pSlot->sTaskList in timestamp order.
static void sInsertTaskAtTimestamp(D2TaskQueueSlotStrc * pSlot, D2TaskNodeStrc * pTaskNode, int32_t nDelay) {
    D2LinkNodeStrc* pLink;
    D2LinkNodeStrc* pInsertPos;
    pTaskNode->dwTimestamp += nDelay;
    pInsertPos = pSlot->sTaskList.pNext;
    while (pInsertPos != &pSlot->sTaskList && (int32_t)(((D2TaskNodeStrc*)((char*)pInsertPos - offsetof(D2TaskNodeStrc, sLink)))->dwTimestamp - pTaskNode->dwTimestamp) > 0) {
      pInsertPos = pInsertPos->pNext;
    }

    pLink = &pTaskNode->sLink;
    if (!pInsertPos) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x6c);
      exit(-1);
    } else {
      D2LinkNodeStrc* pPrevNode;
      if (!pLink) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x6d);
        exit(-1);
      }

      pLink->pNext = pInsertPos;
      pPrevNode = pInsertPos->pPrev;
      pLink->pPrev = pPrevNode;
      pPrevNode->pNext = pLink;
      pInsertPos->pPrev = pLink;
      return;
    }
}

// Moves queued tasks from the existing slots into pSlot, then appends pSlot to the slot ring. avg =
// gnTaskQueueTailIndex / gnTaskQueueSlotCounter. For each slot on the gsTaskQueueListHead ring (walked along
// sSlotLink+4), under aTaskQueueCriticalSections[nSlotIndex] it steps along sTaskList a count derived from
// the slot's nTaskCount, avg and the remainder gnTaskQueueTailIndex % gnTaskQueueSlotCounter, and cuts the
// list there; outside the lock the cut-off nodes are merged into pSlot->sTaskList by timestamp. Finally links
// pSlot->sSlotLink into the ring at gsTaskQueueListHead+4; halts if that link is NULL. Called by
// AllocTaskQueue.
void __stdcall MoveTasksToSlotAndLinkSlot(D2TaskQueueSlotStrc * pSlot) {
    uint32_t nTailCycleCount = gnTaskQueueTailIndex / gnTaskQueueSlotCounter;
    uint32_t nSlotMask = gnTaskQueueSlotCounter - 1;
    if (nSlotMask >= 0x20) {
      nSlotMask = 0x20;
    }

    int nRemainingSlots = nSlotMask - gnTaskQueueTailIndex % gnTaskQueueSlotCounter;
    for (D2LinkNodeStrc* pSlotNode = gsTaskQueueListHead.pPrev; pSlotNode != &gsTaskQueueListHead; pSlotNode = pSlotNode->pPrev) {
      D2TaskQueueSlotStrc* pCurSlot = (D2TaskQueueSlotStrc*)((char*)pSlotNode - offsetof(D2TaskQueueSlotStrc, sSlotLink));
      nRemainingSlots--;
      int nStepsRemaining = pCurSlot->nTaskCount - (uint32_t)!((nRemainingSlots >= 0) + nTailCycleCount);
      EnterCriticalSection(aTaskQueueCriticalSections + pCurSlot->nSlotIndex);
      D2LinkNodeStrc* pListHead = &pCurSlot->sTaskList;
      D2LinkNodeStrc* pSortCur = pCurSlot->sTaskList.pNext;
      D2LinkNodeStrc* pCurTask = pSortCur;
      for (; nStepsRemaining && (nStepsRemaining--, pCurTask != pListHead); pCurTask = pCurTask->pPrev) {}

      D2LinkNodeStrc* pReadyTask = pCurTask->pPrev;
      pCurTask->pPrev = pListHead;
      pListHead->pNext = pCurTask;
      LeaveCriticalSection(aTaskQueueCriticalSections + pCurSlot->nSlotIndex);
      if (pReadyTask != pListHead) {
        D2LinkNodeStrc* pDstHead = &pSlot->sTaskList;
        pSortCur->pPrev = nullptr;
        D2LinkNodeStrc* pInsertBefore = pDstHead->pNext;
        while (pInsertBefore != pDstHead &&
               (int32_t)(((D2TaskNodeStrc*)((char*)pReadyTask - offsetof(D2TaskNodeStrc, sLink)))->dwTimestamp -
                         ((D2TaskNodeStrc*)((char*)pInsertBefore - offsetof(D2TaskNodeStrc, sLink)))->dwTimestamp) < 0) {
          pInsertBefore = pInsertBefore->pNext;
        }

        while (true) {
          if (pInsertBefore->pPrev == pDstHead) {
            pReadyTask->pNext = pInsertBefore;
            pSortCur->pPrev = pDstHead;
            pInsertBefore->pPrev = pReadyTask;
            pDstHead->pNext = pSortCur;
            break;
          }

          D2LinkNodeStrc* pSortNext = pReadyTask->pPrev;
          pReadyTask->pNext = pInsertBefore;
          D2LinkNodeStrc* pPrev = pInsertBefore->pPrev;
          pReadyTask->pPrev = pPrev;
          pPrev->pNext = pReadyTask;
          pInsertBefore->pPrev = pReadyTask;
          if (!pSortNext) {
            break;
          }

          pInsertBefore = pReadyTask;
          pReadyTask = pSortNext;
          while (pInsertBefore->pPrev != pDstHead &&
                 (int32_t)(((D2TaskNodeStrc*)((char*)pReadyTask - offsetof(D2TaskNodeStrc, sLink)))->dwTimestamp -
                           ((D2TaskNodeStrc*)((char*)pInsertBefore->pPrev - offsetof(D2TaskNodeStrc, sLink)))->dwTimestamp) > 0) {
            pInsertBefore = pInsertBefore->pPrev;
          }
        }
      }
    }

    D2LinkNodeStrc* pSlotLink = &pSlot->sSlotLink;
    if (!pSlotLink) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x78);
      exit(-1);
    }

    pSlotLink->pNext = &gsTaskQueueListHead;
    pSlotLink->pPrev = gsTaskQueueListHead.pPrev;
    gsTaskQueueListHead.pPrev->pNext = pSlotLink;
    gsTaskQueueListHead.pPrev = pSlotLink;
}

static D2_FORCEINLINE BOOL TASK_IsEmptyGameExpired(::SGAMEDATA * pGame) {
    BOOL bExpired = FALSE;
    const DWORD dwTick = GetTickCount();
    if (!pGame->nClientsCount) {
      if (!pGame->dwLastUpdateTick) {
        pGame->dwLastUpdateTick = dwTick;
      }
      if (dwTick - pGame->dwLastUpdateTick > 300000 || pGame->dwGameFrame > 0x5dc && pGame->dwGameFrame < 0x1d4c) {
        bExpired = TRUE;
      }
    } else {
      pGame->dwLastUpdateTick = 0;
    }

    return bExpired;
}

// Scheduled-task callback that drives one game's server tick. Looks up+locks the game by token
// (pTaskNode->dwUserData), runs ServerGameLoop and FlushAllClientPackets, then either reschedules itself in
// the per-bucket task queue (nQueueSlot&0x1f) for the next tick, or — if the game is empty/expired (idle
// >300s or frame in the shutdown window) — disconnects all clients (0xB0 ConnectionTerminated + cleanup),
// destroys the game by token, and unlinks/frees its task node. Uses the task-queue critical sections; halts
// via Fog ErrorManager on queue-invariant violations.
void __stdcall GameTickCallback(uint32_t nQueueSlot, D2TaskNodeStrc * pTaskNode) {
    D2TaskQueueSlotStrc* pSlot;
    D2TaskQueueSlotStrc* pFirstSlot;
    PD2TaskNodeLink pFreeNode;
    D2ClientStrc* pNextClient;
    uint32_t nToken;
    nToken = pTaskNode->dwUserData;
    ::SGAMEDATA* pGame;
    pGame = Server::QServerFindAndLockGame(nToken);
    if (!pGame) {
      return;
    }

    Server::ServerGameLoop(pGame);
    Server::FlushAllClientPackets(pGame, 0);
    uint32_t nHighResTime;
    nHighResTime = Fog::Src::LogManager::GetHighResolutionTime();
    const uint32_t nLastActivity = pGame->dwLastActivityTime;
    if (nLastActivity == 1) {
      goto io_timeout;
    }
    if (nHighResTime - nLastActivity > 0x708) {
io_timeout:
      for (D2ClientStrc* pClient = pGame->pClient; pClient; pClient = pNextClient) {
        pNextClient = pClient->pNext;
        Server::ServerCmd::SendConnectionTerminated(pClient->nClientNo);
        Server::ServerCmd::SendSingleBytePacket(pClient->nClientNo);
        Clients::CleanUpClient(pGame, pClient->nClientNo, 0);
      }
    } else if (!TASK_IsEmptyGameExpired(pGame)) {
      Server::Unlock(pGame);
      EnterCriticalSection(aTaskQueueCriticalSections + (nQueueSlot & 0x1f));
      pSlot = gaTaskQueueHeadArray[nQueueSlot & 0x1f];
      if (!pSlot) {
        LeaveCriticalSection(aTaskQueueCriticalSections + (nQueueSlot & 0x1f));
        return;
      }

      sInsertTaskAtTimestamp(pSlot, pTaskNode, 0x28);
      if (!(pSlot->nSlotIndex < 0x20)) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x97);
        exit(-1);
      }

      LeaveCriticalSection(aTaskQueueCriticalSections + pSlot->nSlotIndex);
      return;
    }

    Server::Unlock(pGame);
    Server::QServerDestroyGameByToken(nToken);
    EnterCriticalSection(&gTaskQueueListCritSect);
    pSlot = gaTaskQueueHeadArray[nQueueSlot & 0x1f];
    if (pSlot) {
      PD2TaskQueueSlotLink pTailLink = LinkListGetFirst(&gsTaskQueueListHead);
      if (!pTailLink) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x2ec);
        exit(-1);
      }

      const int32_t nSlotCount = pSlot->nTaskCount;
      pFirstSlot = ((D2TaskQueueSlotStrc*)((char*)gsTaskQueueListHead.pNext - offsetof(D2TaskQueueSlotStrc, sSlotLink)));
      PD2TaskQueueSlotLink pRelink = nullptr;
      if (pFirstSlot->nTaskCount == nSlotCount + 1) {
        EnterCriticalSection(aTaskQueueCriticalSections + pFirstSlot->nSlotIndex);
        pFreeNode = LinkListGetFirst(&pFirstSlot->sTaskList);
        if (!pFreeNode) {
          Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x2f5);
          exit(-1);
        }

        UnlinkTaskFromList(pFreeNode);
        LeaveCriticalSection(aTaskQueueCriticalSections + pFirstSlot->nSlotIndex);
        EnterCriticalSection(aTaskQueueCriticalSections + pSlot->nSlotIndex);
        sInsertTaskAtTimestamp(pSlot, (D2TaskNodeStrc*)((char*)pFreeNode - offsetof(D2TaskNodeStrc, sLink)), 0);
        LeaveCriticalSection(aTaskQueueCriticalSections + pSlot->nSlotIndex);
        --pFirstSlot->nTaskCount;
        UnlinkTaskFromList(pTailLink);
        pRelink = pTailLink;
      } else {
        pSlot->nTaskCount = nSlotCount - 1;
        pRelink = &pSlot->sSlotLink;
        UnlinkTaskFromList(pRelink);
      }

      LinkTaskToList(&gsTaskQueueListHead, pRelink);
      D2_FREE_AT(pTaskNode, ".\\GAME\\Task.cpp", 0x309);
    }

    gnTaskQueueTailIndex--;
    LeaveCriticalSection(&gTaskQueueListCritSect);
}

void __stdcall FreeAllSlots() {
    D2LinkNodeStrc* pSlotLink;
    EnterCriticalSection(&gTaskQueueListCritSect);
    CRITICAL_SECTION* lpCriticalSection = aTaskQueueCriticalSections;
    uint32_t nSlotOffset = 0;
    do {
      D2TaskQueueSlotStrc* pSlot;
      EnterCriticalSection(lpCriticalSection);
      pSlot = gaTaskQueueHeadArray[nSlotOffset];
      if (pSlot) {
        pSlotLink = &pSlot->sSlotLink;
        if (!pSlotLink) {
          Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x87);
          exit(-1);
        }

        pSlotLink->pNext->pPrev = pSlotLink->pPrev;
        pSlotLink->pPrev->pNext = pSlotLink->pNext;
        D2_FREE_POOL_AT(nullptr, (void*)gaTaskQueueHeadArray[nSlotOffset], ".\\GAME\\Task.cpp", 0x330);
        gaTaskQueueHeadArray[nSlotOffset] = nullptr;
      }

      LeaveCriticalSection(lpCriticalSection);
      nSlotOffset++;
      lpCriticalSection++;
    } while (nSlotOffset < 32);

    gnTaskQueueSlotCounter = 0;
    gnTaskQueueTailIndex = 0;
    LeaveCriticalSection(&gTaskQueueListCritSect);
}

void __fastcall NoOpItem(D2UnitStrc * pItem) {

}

// Clears the dword at pValue; the first argument is not read.
void __fastcall ClearDword(void * pUnused, uint32_t * pValue) {
    *pValue = 0;
}

uint32_t __stdcall AllocTaskQueue() {
    D2TaskQueueSlotStrc* pNewSlot;
    EnterCriticalSection(&gTaskQueueListCritSect);
    if (!gsTaskQueueListHead.pNext) {
      gsTaskQueueListHead.pNext = &gsTaskQueueListHead;
      gsTaskQueueListHead.pPrev = &gsTaskQueueListHead;
    }

    uint32_t nSlotIndex = gnTaskQueueSlotCounter & 0x1f;
    gnTaskQueueSlotCounter++;
    EnterCriticalSection(aTaskQueueCriticalSections + nSlotIndex);
    if (!gaTaskQueueHeadArray[nSlotIndex]) {
      D2LinkNodeStrc* pListHead;
      pNewSlot = D2_NEW_POOL_AT(nullptr, D2TaskQueueSlotStrc, ".\\GAME\\Task.cpp", 0x3fb);
      pNewSlot->nSlotIndex = nSlotIndex;
      pNewSlot->nTaskCount = 0;
      pListHead = &pNewSlot->sTaskList;
      pListHead->pNext = pListHead;
      pListHead->pPrev = pListHead;
      gaTaskQueueHeadArray[nSlotIndex] = pNewSlot;
      MoveTasksToSlotAndLinkSlot(pNewSlot);
    }

    LeaveCriticalSection(aTaskQueueCriticalSections + nSlotIndex);
    LeaveCriticalSection(&gTaskQueueListCritSect);
    return nSlotIndex;
}

// Enqueues a game task: stamps pTaskNode->dwTimestamp with GetTimestamp, stores dwCallbackId and dwUserData,
// then, under gTaskQueueListCritSect, links pTaskNode->sLink at the tail of the last slot in the
// gsTaskQueueListHead ring, under that slot's critical section, bumps the slot's nTaskCount and
// gnTaskQueueTailIndex, and moves the slot link to the ring tail. Returns 1 when queued, 0 when the ring was
// uninitialised (it only self-links the head) or empty. Halts on NULL links.
BOOL __fastcall EnqueueGameTask(D2TaskNodeStrc * pTaskNode, uint32_t dwCallbackId, uint32_t dwUserData) {
    BOOL bSuccess = 0;
    pTaskNode->dwTimestamp = GetTimestamp();
    pTaskNode->dwCallbackId = dwCallbackId;
    pTaskNode->dwUserData = dwUserData;
    EnterCriticalSection(&gTaskQueueListCritSect);
    if (!gsTaskQueueListHead.pNext) {
      gsTaskQueueListHead.pNext = &gsTaskQueueListHead;
      gsTaskQueueListHead.pPrev = &gsTaskQueueListHead;
    } else if (gsTaskQueueListHead.pPrev != &gsTaskQueueListHead && gsTaskQueueListHead.pPrev) {
      D2LinkNodeStrc* pSlotLink = gsTaskQueueListHead.pPrev;
      D2TaskQueueSlotStrc* pSlot = ((D2TaskQueueSlotStrc*)((char*)pSlotLink - offsetof(D2TaskQueueSlotStrc, sSlotLink)));
      EnterCriticalSection(&aTaskQueueCriticalSections[pSlot->nSlotIndex]);
      D2LinkNodeStrc* pNewLink = &pTaskNode->sLink;
      D2LinkNodeStrc* pTaskList = &pSlot->sTaskList;
      if (!pTaskList) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x77);
        exit(-1);
      }
      if (!pNewLink) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x78);
        exit(-1);
      }

      pNewLink->pNext = pTaskList;
      D2LinkNodeStrc* pTail = pTaskList->pPrev;
      pNewLink->pPrev = pTail;
      pTail->pNext = pNewLink;
      pTaskList->pPrev = pNewLink;
      LeaveCriticalSection(&aTaskQueueCriticalSections[pSlot->nSlotIndex]);
      pSlot->nTaskCount++;
      gnTaskQueueTailIndex++;
      pSlotLink->pNext->pPrev = pSlotLink->pPrev;
      pSlotLink->pPrev->pNext = pSlotLink->pNext;
      D2LinkNodeStrc* pHead = gsTaskQueueListHead.pNext;
      if (!pHead) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x6c);
        exit(-1);
      }

      pSlotLink->pNext = pHead;
      pTail = pHead->pPrev;
      pSlotLink->pPrev = pTail;
      pTail->pNext = pSlotLink;
      pHead->pPrev = pSlotLink;
      bSuccess = 1;
    }

    LeaveCriticalSection(&gTaskQueueListCritSect);
    return bSuccess;
}

int32_t __fastcall DequeueReadyTask(uint32_t nSlotToken, D2TaskNodeStrc * * ppTaskOut) {
    int32_t nResult = 100;
    *ppTaskOut = 0;
    D2TaskQueueSlotStrc* pQueueSlot = EnterQueueCriticalSection(nSlotToken);
    if (!pQueueSlot) {
      return nResult;
    }

    PD2TaskNodeLink const pListHead = &pQueueSlot->sTaskList;
    PD2TaskNodeLink pReadyTask = pListHead->pPrev;
    if (pReadyTask != pListHead && pReadyTask) {
      D2TaskNodeStrc* pTask = (D2TaskNodeStrc*)((char*)pReadyTask - offsetof(D2TaskNodeStrc, sLink));
      uint32_t nNow = GetTimestamp();
      nResult = pTask->dwTimestamp - nNow;
      if (nResult <= 0) {
        UnlinkTaskFromList(pReadyTask);
        *ppTaskOut = pTask;
      }
    }

    LeaveQueueCriticalSection(pQueueSlot);
    return nResult;
}

// Task queue: calculates time until next scheduled task. Enters critical section for task slot (nQueueSlot &
// 0x1F), reads first task timestamp from priority queue, and returns delta from current timestamp.
int __fastcall GetTimeUntilNextTask(uint32_t nQueueSlot) {
    int nTimeDelta = 100;
    D2TaskQueueSlotStrc* pTaskSlot = EnterQueueCriticalSection(nQueueSlot);
    if (!pTaskSlot) {
      return nTimeDelta;
    }

    PD2TaskNodeLink const pListHead = &pTaskSlot->sTaskList;
    PD2TaskNodeLink pFirstTask = pListHead->pPrev;
    if (pFirstTask != pListHead && pFirstTask) {
      uint32_t nNow = GetTimestamp();
      nTimeDelta = ((D2TaskNodeStrc*)((char*)pFirstTask - offsetof(D2TaskNodeStrc, sLink)))->dwTimestamp - nNow;
    }

    LeaveQueueCriticalSection(pTaskSlot);
    return nTimeDelta;
}

void __fastcall Dispatch(uint32_t nQueueSlot, D2TaskNodeStrc * pTaskNode) {
    if (pTaskNode->dwCallbackId) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x463);
      exit(-1);
    }

    GameTickCallback(nQueueSlot, pTaskNode);
}

BOOL __fastcall CanSaveItem(D2UnitStrc * pItem) {
    return 1;
}

void __fastcall NoOpLoadedItem(D2UnitStrc * pItem) {

}

void StaticInitGameTaskCriticalSection() {
    InitializeCriticalSection(&gTaskQueueListCritSect);
    atexit(StaticFiniGameTaskCriticalSection);
}

void StaticInitTaskQueueCriticalSections() {
    _eh_vector_constructor_iterator_(aTaskQueueCriticalSections, sizeof(CRITICAL_SECTION), 0x20, (void (__fastcall *)(void*))Fog::Src::LogManager::InitCriticalSection, Fog::ThreadingDeleteCriticalSectionThunk);
    atexit(StaticFiniTaskQueueCriticalSections);
}

void StaticFiniGameTaskCriticalSection() {
    DeleteCriticalSection(&gTaskQueueListCritSect);
}

void StaticFiniTaskQueueCriticalSections() {
    _eh_vector_destructor_iterator_(aTaskQueueCriticalSections, sizeof(CRITICAL_SECTION), 0x20, Fog::ThreadingDeleteCriticalSectionThunk);
}

} // namespace D2Game::GAME::Task

// =============================================================================
// Co-located global data definitions
// =============================================================================

namespace D2Game::GAME::Task {

// Initialized data

D2TaskQueueSlotStrc * gaTaskQueueHeadArray[32] = {};

} // namespace D2Game::GAME::Task
