#include "Source/Fog/Src/AsyncData.h"
#include "Source/Fog/Memory.h"
#include "Source/Fog/Source/SFile.h"
#include "Source/Fog/Src/ErrorManager.h"
#include "Source/Storm/Storm.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/Win32Posix/Win32PosixLockstep.h"

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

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

static int gnAsyncDataPriorityDeferDepth = 0;
static D2AsyncData_Line0x128 * gpAsyncDataDeferredList = 0;
static uint32_t gbAsyncDataInitialized = 0;
static uint32_t gnAsyncDataHandleBufferSize = 0;
static D2AsyncDataSlotStrc * pD2AsyncDataStrc = 0;

namespace Fog::Src::AsyncData {

void __fastcall AllocAsyncData(int32_t nEnable, int32_t nReserved) {
    if (gbAsyncDataInitialized) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x7b);
      exit(-1);
    }

    Storm::Source::SFile::SFileSetAsyncBudget(0x40000);
    Storm::Source::SFile::SFileSetDataChunkSize(0x4000);
    if (!nEnable) {
      return;
    }

    pD2AsyncDataStrc = (D2AsyncDataSlotStrc*)D2_ALLOC_AT(0x400 * sizeof(D2AsyncDataSlotStrc), ".\\Src\\AsyncData.cpp", 0x88);
    if (!pD2AsyncDataStrc) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x89);
      exit(-1);
    }

    for (int i = 0; i < 256; i++) {
      pD2AsyncDataStrc[i].hEvent = CreateEventA(nullptr, TRUE, FALSE, nullptr);
      pD2AsyncDataStrc[i].bFree = TRUE;
    }

    gnAsyncDataHandleBufferSize = 0x100;
    gbAsyncDataInitialized = 1;
}

void __stdcall FreeAsyncData() {
    uint32_t nIndex;
    void* pSlot;
    if (pD2AsyncDataStrc) {
      D2AsyncDataSlotStrc* pMemoryToFree;
      nIndex = 0;
      pMemoryToFree = pD2AsyncDataStrc;
      if (gnAsyncDataHandleBufferSize > 0) {
        do {
          pSlot = (void*)&pMemoryToFree[nIndex].hEvent;
          if (pSlot && *(HANDLE*)pSlot) {
            CloseHandle(*(HANDLE*)pSlot);
            pMemoryToFree = pD2AsyncDataStrc;
            *(HANDLE*)pSlot = 0;
          }

          nIndex++;
        } while (nIndex < gnAsyncDataHandleBufferSize);
      }

      D2_FREE_AT(pMemoryToFree, ".\\Src\\AsyncData.cpp", 0xae);
      pD2AsyncDataStrc = 0;
      gnAsyncDataHandleBufferSize = 0;
    }

    gbAsyncDataInitialized = 0;
}

void __fastcall CancelAndCleanup(D2AsyncData_Line0x128 * pAsyncData) {
    size_t nResultSize;
    if (pAsyncData->nFlags & 1) {
      return;
    }

    D2AsyncDataSlotStrc* pSlot = pAsyncData->pSlot;
    if (pSlot) {
      ResetEvent(pSlot->hEvent);
      pSlot->bFree = 1;
      pSlot->pRequest = 0;
      pAsyncData->pSlot = 0;
    }
    if (pAsyncData->pFile) {
      Source::SFile::ErrorManagerFCloseFile(pAsyncData->pFile);
      pAsyncData->pFile = 0;
    }

    pAsyncData->nFlags |= 1;
    if (!pAsyncData->tCallback.pResultBuffer) {
      return;
    }

    D2_FREE_POOL_AT(pAsyncData->pMemory, pAsyncData->pReadBuffer, ".\\Src\\AsyncData.cpp", 0xd7);
    nResultSize = pAsyncData->tCallback.nResultSize;
    pAsyncData->pReadBuffer = pAsyncData->tCallback.pResultBuffer;
    pAsyncData->nReadSize = (uint32_t)nResultSize;
    memset(&pAsyncData->tCallback, 0, sizeof(pAsyncData->tCallback));
}

D2AsyncDataSlotStrc * __stdcall AllocSlot() {
    DWORD dwWaitResult;
    HANDLE hEvent;
    D2AsyncDataSlotStrc* pCandidateSlot;
    if (gbAsyncDataInitialized) {

    uint32_t nSlotIndex = 0;
    D2AsyncDataSlotStrc* pSlot;
    if (gnAsyncDataHandleBufferSize > 0) {
      pSlot = pD2AsyncDataStrc;
      do {
        if (pSlot->bFree) {
          pSlot->bFree = 0;
          return pSlot;
        }

        nSlotIndex++;
        pSlot++;
      } while (nSlotIndex < gnAsyncDataHandleBufferSize);
    }

    nSlotIndex = 0;
    if (gnAsyncDataHandleBufferSize > 0) {
      do {
        pCandidateSlot = &pD2AsyncDataStrc[nSlotIndex];
        dwWaitResult = WaitForSingleObject(pD2AsyncDataStrc[nSlotIndex].hEvent, 0);
        if (!dwWaitResult) {
          CancelAndCleanup(pCandidateSlot->pRequest);
          pCandidateSlot->bFree = 0;
          return pCandidateSlot;
        }

        nSlotIndex++;
      } while (nSlotIndex < gnAsyncDataHandleBufferSize);
    }
    if (gnAsyncDataHandleBufferSize < 0x400) {
      D2AsyncDataSlotStrc* pNewSlot;
      pNewSlot = pD2AsyncDataStrc + gnAsyncDataHandleBufferSize;
      gnAsyncDataHandleBufferSize++;
      hEvent = CreateEventA((LPSECURITY_ATTRIBUTES)0x0, 1, 0, (LPCSTR)0x0);
      pNewSlot->hEvent = hEvent;
      pNewSlot->bFree = 0;
      return pNewSlot;
    }
    }

    return nullptr;
}

D2AsyncData_Line0x128 * __fastcall AllocAsyncDataLine0x128(D2PoolManagerStrc * pMemory, char * szText1, int32_t bAsync, uint32_t nFileOffset, uint32_t nReadSize, void * pReadBuffer, D2AsyncDataCallbackStrc * pCallback, int nPriority, char * szText2, int32_t nLine) {
    DWORD nSeekResult;
    D2AsyncDataSlotStrc* pSlot;
    D2AsyncData_Line0x128* pAsyncData = D2_NEW_POOL_AT(pMemory, D2AsyncData_Line0x128, ".\\Src\\AsyncData.cpp", 0x128);
    memset(pAsyncData, 0, sizeof(*pAsyncData));
    pAsyncData->nFlags = 0x41737960;
    if (!Source::SFile::SFileOpenFileThunk(szText1, &pAsyncData->pFile)) {
      D2_FREE_POOL_AT(pMemory, pAsyncData, ".\\Src\\AsyncData.cpp", 0x135);
      return nullptr;
    }

    {
      D2MPQFileStrc* pFileHandle;
      pAsyncData->pMemory = pMemory;
      pAsyncData->nPriority = nPriority;
      if (nFileOffset) {
        nSeekResult = Source::SFile::SetFilePointerThunk(pAsyncData->pFile, nFileOffset, nullptr, 0);
        if (nSeekResult == -1) {
          ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x142);
          exit(-1);
        }
      }
      if ((int)nReadSize <= 0) {
        pAsyncData->nReadSize = Source::SFile::ErrorManagerFGetFileSize(pAsyncData->pFile, (LPDWORD)0x0);
      } else {
        pAsyncData->nReadSize = nReadSize;
      }

      if (pReadBuffer) {
        pAsyncData->nFlags &= -3;
        pAsyncData->pReadBuffer = pReadBuffer;
      } else {
        pAsyncData->pReadBuffer = Memory::Alloc(pMemory, pAsyncData->nReadSize, szText2, nLine);
        pAsyncData->nFlags |= 2;
      }
      if (pCallback) {
        pAsyncData->tCallback = *pCallback;
        pCallback = &pAsyncData->tCallback;
      }
      if (!bAsync || !gbAsyncDataInitialized) {
        Source::SFile::ErrorManagerFReadFile(pAsyncData->pFile, pAsyncData->pReadBuffer, pAsyncData->nReadSize, nullptr, (LPOVERLAPPED)0x0, nullptr, nPriority);
        if (pCallback && pCallback->pfnCallback) {
          pCallback->pfnCallback(pAsyncData->pReadBuffer, pAsyncData->nReadSize, pCallback);
        }

        CancelAndCleanup(pAsyncData);
        return pAsyncData;
      }

      pSlot = AllocSlot();
      pAsyncData->pSlot = pSlot;
      if (!pSlot) {
        if (pAsyncData->pFile) {
          Source::SFile::ErrorManagerFCloseFile(pAsyncData->pFile);
          pAsyncData->pFile = 0;
        }
        if (pAsyncData->nFlags & 2) {
          D2_FREE_POOL_AT(pMemory, pAsyncData->pReadBuffer, ".\\Src\\AsyncData.cpp", 0x184);
        }

        D2_FREE_POOL_AT(pMemory, pAsyncData, ".\\Src\\AsyncData.cpp", 0x186);
        return nullptr;
      }

      pSlot->pRequest = pAsyncData;
      pAsyncData->tOverlapped.hEvent = pAsyncData->pSlot->hEvent;
      pFileHandle = pAsyncData->pFile;
      pAsyncData->tOverlapped.Offset = nFileOffset;
      Source::SFile::ErrorManagerFReadFile(pFileHandle, pAsyncData->pReadBuffer, pAsyncData->nReadSize, nullptr, &pAsyncData->tOverlapped, (D2StormAsyncCompletionStrc*)pCallback, nPriority);
      // A lockstep run must not depend on the disk: without this a sprite that has not
      // arrived is stood in for by another direction for a frame or two (GetOrLoadSprite), as
      // the original game does. The run that compares frames waits for each load where it is asked for.
      if (Win32Posix::Lockstep::On()) {
        WaitForCompletion(pAsyncData);
      }
      return pAsyncData;
    }
}

uint32_t __fastcall IsComplete(D2AsyncData_Line0x128 * pAsyncData) {
    DWORD dwWaitResult;
    if (!pAsyncData) {
      return 0;
    }
    if ((pAsyncData->nFlags & 0xfffffff0U) != 0x41737960) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x1c4);
      exit(-1);
    }
    if (!(pAsyncData->nFlags & 1U)) {
      dwWaitResult = WaitForSingleObject(pAsyncData->pSlot->hEvent, 0);
      if (!dwWaitResult) {
        CancelAndCleanup(pAsyncData);
      }
    }

    return pAsyncData->nFlags & 1;
}

// Sets pAsyncData->nPriority. Halts on NULL, a bad 0x41737960 tag in nFlags, or nPriority > 0. While
// gnAsyncDataPriorityDeferDepth > 0 the change is queued: the first time it saves the old value in
// nPriorityBeforeDefer, sets nFlags |= 8 and pushes the entry on gpAsyncDataDeferredList (later calls only
// raise nPriority). Otherwise, if the value changes, it calls SetRequestPriorityByBuffer(pReadBuffer,
// nPriority).
void __fastcall SetPriority(D2AsyncData_Line0x128 * pAsyncData, int nPriority) {
    if (!pAsyncData) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x1da);
      exit(-1);
    }

    uint32_t nFlags = pAsyncData->nFlags;
    if ((nFlags & -16) != 0x41737960) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x1db);
      exit(-1);
    }
    if (nPriority > 0) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x1dc);
      exit(-1);
    }
    if (gnAsyncDataPriorityDeferDepth > 0) {
      if (nFlags & 8) {
        if (nPriority > pAsyncData->nPriority) {
          pAsyncData->nPriority = nPriority;
        }
      } else {
        pAsyncData->nPriorityBeforeDefer = pAsyncData->nPriority;
        pAsyncData->nPriority = nPriority;
        pAsyncData->nFlags = nFlags | 8;
        pAsyncData->pNextDeferred = gpAsyncDataDeferredList;
        gpAsyncDataDeferredList = pAsyncData;
      }
    } else {
      if (nPriority != pAsyncData->nPriority) {
        pAsyncData->nPriority = nPriority;
        Storm::Source::SFile::SetRequestPriorityByBuffer(pAsyncData->pReadBuffer, nPriority);
      }
    }
}

// bDefer != 0: increments gnAsyncDataPriorityDeferDepth. bDefer == 0: halts if the depth is not > 0,
// decrements it, and at 0 walks gpAsyncDataDeferredList: re-applies nPriority through
// SetRequestPriorityByBuffer when it differs from nPriorityBeforeDefer, clears nFlags bit 8,
// nPriorityBeforeDefer and pNextDeferred, then empties the list.
void __fastcall DeferPriorityUpdates(BOOL bDefer) {
    D2AsyncData_Line0x128* pNext;
    if (bDefer) {
      gnAsyncDataPriorityDeferDepth++;
      return;
    }
    if (!(gnAsyncDataPriorityDeferDepth > 0)) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x211);
      exit(-1);
    }

    {
      D2AsyncData_Line0x128* pEntry;
      gnAsyncDataPriorityDeferDepth--;
      if (gnAsyncDataPriorityDeferDepth) {
        return;
      }

      pEntry = gpAsyncDataDeferredList;

      while (pEntry) {
        pNext = pEntry->pNextDeferred;
        if (pEntry->nPriority != pEntry->nPriorityBeforeDefer) {
          Storm::Source::SFile::SetRequestPriorityByBuffer(pEntry->pReadBuffer, pEntry->nPriority);
        }

        pEntry->nFlags &= -9;
        pEntry->nPriorityBeforeDefer = 0;
        pEntry->pNextDeferred = 0;
        pEntry = pNext;
      }

      gpAsyncDataDeferredList = 0;
      return;
    }
}

void __fastcall WaitForCompletion(D2AsyncData_Line0x128 * pAsyncData) {
    uint32_t bIsComplete;
    DWORD dwWaitResult;
    if (!pAsyncData) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x232);
      exit(-1);
    } else if ((pAsyncData->nFlags & 0xfffffff0U) != 0x41737960) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x233);
      exit(-1);
    } else {
      bIsComplete = IsComplete(pAsyncData);
      if (bIsComplete) {
        return;
      }

      Storm::Source::SFile::SetRequestPriorityByBuffer(pAsyncData->pReadBuffer, 1);
      dwWaitResult = WaitForSingleObject(pAsyncData->pSlot->hEvent, -1);
      if (dwWaitResult) {
        ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x248);
        exit(-1);
      }

      CancelAndCleanup(pAsyncData);
      return;
    }
}

void * __fastcall GetResult(D2AsyncData_Line0x128 * pAsyncData) {
    if (!pAsyncData) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x25f);
      exit(-1);
    } else if ((pAsyncData->nFlags & 0xfffffff0U) != 0x41737960) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x260);
      exit(-1);
    } else {
      if (!(pAsyncData->nFlags & 1U)) {
        WaitForCompletion(pAsyncData);
      }
      if (!(pAsyncData->nFlags & 1)) {
        ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x266);
        exit(-1);
      }

      return pAsyncData->pReadBuffer;
    }
}

// Returns pAsyncData->nReadSize (set by AllocAsyncDataLine0x128 and by the completion copy); halts on
// a bad tag. The SOUNDHDR callers add the result to their loaded-byte counters.
uint32_t __fastcall GetReadSize(D2AsyncData_Line0x128 * pAsyncData) {
    if (!pAsyncData) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x271);
      exit(-1);
    } else {
      if ((pAsyncData->nFlags & 0xfffffff0U) != 0x41737960) {
        ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x272);
        exit(-1);
      }

      return pAsyncData->nReadSize;
    }
}

void __thiscall SetResult(D2AsyncData_Line0x128 * pAsyncData, void * pNewBuffer, uint32_t nNewSize) {
    if (!pAsyncData) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x27e);
      exit(-1);
    } else if ((pAsyncData->nFlags & 0xfffffff0U) != 0x41737960) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x27f);
      exit(-1);
    } else {
      if (!(pAsyncData->nFlags & 1U)) {
        ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x281);
        exit(-1);
      }

      D2_FREE_POOL_AT(pAsyncData->pMemory, pAsyncData->pReadBuffer, ".\\Src\\AsyncData.cpp", 0x284);
      pAsyncData->pReadBuffer = pNewBuffer;
      pAsyncData->nReadSize = nNewSize;
      return;
    }
}

void __fastcall Free(D2AsyncData_Line0x128 * pAsyncData) {
    uint32_t bIsComplete;
    if (!pAsyncData) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x290);
      exit(-1);
    } else {
      D2AsyncData_Line0x128** ppListEntry;
      if ((pAsyncData->nFlags & 0xfffffff0U) != 0x41737960) {
        ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x291);
        exit(-1);
      }
      if (pAsyncData->nFlags & 8U) {
        ppListEntry = &gpAsyncDataDeferredList;
        do {
          if (*ppListEntry == pAsyncData) {
            *ppListEntry = pAsyncData->pNextDeferred;
            break;
          }

          ppListEntry = &(*ppListEntry)->pNextDeferred;
        } while (ppListEntry);
      }

      bIsComplete = IsComplete(pAsyncData);
      if (!bIsComplete) {
        Storm::Source::SFile::CancelAsyncRequestNoReturn(pAsyncData->pReadBuffer);
        WaitForSingleObject(pAsyncData->pSlot->hEvent, -1);
        CancelAndCleanup(pAsyncData);
      }
      if (pAsyncData->nFlags & 2) {
        if (!pAsyncData->pReadBuffer) {
          ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x2c3);
          exit(-1);
        }

        D2_FREE_POOL_AT(pAsyncData->pMemory, pAsyncData->pReadBuffer, ".\\Src\\AsyncData.cpp", 0x2c6);
        pAsyncData->nFlags &= 0xf;
        pAsyncData->pReadBuffer = 0;
      }

      D2_FREE_POOL_AT(pAsyncData->pMemory, pAsyncData, ".\\Src\\AsyncData.cpp", 0x2cd);
      return;
    }
}

} // namespace Fog::Src::AsyncData