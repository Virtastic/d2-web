#include "Source/Storm/Source/SLog.h"
#include "Source/Storm/Source/SErr.h"
#include "Source/Storm/Source/SMem.h"
#include "Source/Storm/Source/SSTR.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Source/SFile.data.h"

static CRITICAL_SECTION gaSLogCritSect[4] = {};
static D2SLogStrc * gaSLogHead[4] = {};

namespace Storm::Source::SLog {

static void FlushLog(D2SLogStrc * pLog) {
    DWORD dwBytesWritten;
    if (!pLog->nUsed) {
      return;
    }

    WriteFile(pLog->hFile, (LPCVOID)pLog->acBuffer, pLog->nUsed, &dwBytesWritten, (LPOVERLAPPED)0x0);
    FlushFileBuffers(pLog->hFile);
    pLog->nUsed = 0;
    pLog->nLineStart = 0;
}

static D2SLogStrc * __stdcall LockLog(uint32_t * pnSlotOut, int32_t bAllocate, uint32_t nHandle) {
    if (!nHandle) {
      *pnSlotOut = -1;
      return nullptr;
    }

    uint32_t nSlot = nHandle & 3;
    EnterCriticalSection(gaSLogCritSect + nSlot);
    *pnSlotOut = nSlot;
    D2SLogStrc** ppNext = gaSLogHead + nSlot;
    D2SLogStrc* pLog = gaSLogHead[nSlot];
    while (pLog) {
      if (pLog->nHandle == nHandle) {
        return pLog;
      }

      ppNext = &pLog->pNext;
      pLog = *ppNext;
    }

    if (!bAllocate) {
      LeaveCriticalSection(gaSLogCritSect + nSlot);
      *pnSlotOut = -1;
      return nullptr;
    }

    D2SLogStrc* pContext;
    pContext = (D2SLogStrc*)VirtualAlloc((LPVOID)0x0, sizeof(D2SLogStrc), 0x1000, 4);
    *ppNext = pContext;
    if (!pContext) {
      LeaveCriticalSection(gaSLogCritSect + nSlot);
      *pnSlotOut = -1;
      return nullptr;
    }

    pContext->nHandle = nHandle;
    pContext->pNext = 0;
    pContext->hFile = (HANDLE)-1;
    pContext->nUsed = 0;
    pContext->nLineStart = 0;
    return pContext;
}

static void OutputIndent(D2SLogStrc * pLog) {
    uint32_t nLen = pLog->nIndent;
    if ((int)nLen <= 0) {
      return;
    }
    if ((int)nLen >= 0x80) {
      nLen = 0x80;
    }

    memset(pLog->acBuffer + pLog->nUsed, 0x20, nLen);
    pLog->acBuffer[pLog->nUsed + nLen] = '\0';
    pLog->nUsed += nLen;
}

static void OutputReturn(D2SLogStrc * pLog) {
    SMem::SMemCopy(pLog->acBuffer + pLog->nUsed, (void*)"\r\n", sizeof("\r\n"));
    pLog->nUsed += 2;
}

static void __stdcall OutputTime(int32_t bHasData, D2SLogStrc * pLog) {
    static uint32_t gnSLogTimeStrLen;
    static char gszSLogTimeStr[64] = {};
    static uint32_t gdwSLogLastTime;

    if (!pLog->bTimestamps) {
      return;
    }

    DWORD dwTickCount = GetTickCount();
    if (dwTickCount != gdwSLogLastTime) {
      _SYSTEMTIME localTime;
      gdwSLogLastTime = dwTickCount;
      GetLocalTime(&localTime);
      wsprintfA(gszSLogTimeStr, "%u/%u %02u:%02u:%02u.%03u  ", (uint32_t)localTime.wMonth, (uint32_t)localTime.wDay, (uint32_t)localTime.wHour, (uint32_t)localTime.wMinute, (uint32_t)localTime.wSecond, (uint32_t)localTime.wMilliseconds);
      gnSLogTimeStrLen = SSTR::SStrLen(gszSLogTimeStr);
    }
    if (bHasData) {
      SMem::SMemCopy(pLog->acBuffer + pLog->nUsed, gszSLogTimeStr, gnSLogTimeStrLen + 1);
    } else {
      SMem::SMemFill(pLog->acBuffer + pLog->nUsed, gnSLogTimeStrLen, 0x20);
      pLog->acBuffer[pLog->nUsed + gnSLogTimeStrLen] = 0;
    }

    pLog->nUsed += gnSLogTimeStrLen;

    OutputIndent(pLog);
}

static void UnlockDeleteLog(LPVOID pTarget, int32_t nSlot) {
    D2SLogStrc* pNode = gaSLogHead[nSlot];
    if (pNode) {
      D2SLogStrc** ppPrevNext = gaSLogHead + nSlot;
      while ((void*)pNode != pTarget) {
        ppPrevNext = &pNode->pNext;
        pNode = *ppPrevNext;
        if (pNode) {
          continue;
        }

        LeaveCriticalSection(gaSLogCritSect + nSlot);
        return;
      }

      *ppPrevNext = pNode->pNext;
      VirtualFree(pNode, 0, 0x8000);
    }

    LeaveCriticalSection(gaSLogCritSect + nSlot);
}

static void UnlockLog(int32_t nSlot) {
    LeaveCriticalSection(gaSLogCritSect + nSlot);
}

void __stdcall SLogClose(uint32_t nHandle) {
    D2SLogStrc* pContext = LockLog(&nHandle, 0, nHandle);
    if (!pContext) {
      return;
    }

    FlushLog(pContext);
    CloseHandle(pContext->hFile);
    UnlockDeleteLog(pContext, nHandle);
}

BOOL __stdcall SLogCreate(LPCSTR szFileName, uint32_t dwUnused, int * pnHandleOut) {
    static uint32_t gnSLogSequence;

    D2_CHECKS_BEGIN;
    D2_CHECK(szFileName);
    D2_CHECK(*szFileName != '\0');
    D2_CHECK_BLANK(pnHandleOut, *pnHandleOut = 0);
    D2_CHECKS_END(SErr::SErrSetLastError(0x57), 0);
    HANDLE hFile = CreateFileA(szFileName, 0x40000000, 3, (LPSECURITY_ATTRIBUTES)0x0, 2, 0x80, nullptr);
    if (hFile == (HANDLE)-1) {
      return 0;
    }

    uint32_t nNewHandle = ++gnSLogSequence;
    *pnHandleOut = nNewHandle;
    int32_t nLockToken;
    D2SLogStrc* pContext = LockLog((uint32_t*)&nLockToken, 1, nNewHandle);
    if (!pContext) {
      *pnHandleOut = 0;
      return 0;
    }

    pContext->hFile = hFile;
    pContext->bTimestamps = 1;
    pContext->nIndent = 0;
    UnlockLog(nLockToken);
    return 1;
}

void __stdcall SLogDump(uint32_t nHandle, uint8_t * pData, uint32_t nLength) {
    uint32_t nSlot;
    D2SLogStrc* pContext = LockLog(&nSlot, 0, nHandle);
    if (!pContext) {
      return;
    }

    for (uint32_t nRowStart = 0; nRowStart < nLength; nRowStart += 8) {
      OutputTime(0, pContext);
      wsprintfA(pContext->acBuffer + pContext->nUsed, "%04x: ", nRowStart);
      pContext->nUsed += SSTR::SStrLen(pContext->acBuffer + pContext->nUsed);
      for (uint32_t nCol = nRowStart; nCol < nRowStart + 8; nCol++) {
        if (nCol < nLength) {
          wsprintfA(pContext->acBuffer + pContext->nUsed, "%02x ", pData[nCol]);
          pContext->nUsed += SSTR::SStrLen(pContext->acBuffer + pContext->nUsed);
        } else {
          pContext->nUsed += SSTR::SStrCopy(pContext->acBuffer + pContext->nUsed, "   ", 0x7fffffff);
        }
        if ((nCol & 3) == 3) {
          pContext->nUsed += SSTR::SStrCopy(pContext->acBuffer + pContext->nUsed, "  ", 0x7fffffff);
        }
      }

      for (uint32_t nCol = nRowStart; nCol < nRowStart + 8; nCol++) {
        char cByte = nCol < nLength ? (char)pData[nCol] : '\0';
        if (cByte >= ' ' && cByte <= '~') {
          wsprintfA(pContext->acBuffer + pContext->nUsed, "%c", cByte);
          pContext->nUsed += SSTR::SStrLen(pContext->acBuffer + pContext->nUsed);
        } else {
          pContext->nUsed += SSTR::SStrCopy(pContext->acBuffer + pContext->nUsed, (char*)(cByte ? "." : " "), 0x7fffffff);
        }
        if ((nCol & 7) == 3) {
          pContext->nUsed += SSTR::SStrCopy(pContext->acBuffer + pContext->nUsed, " ", 0x7fffffff);
        }
      }

      OutputReturn(pContext);
    }

    if (gbCompressionDebugOutput) {
      OutputDebugStringA(pContext->acBuffer + pContext->nLineStart);
    }
    pContext->nLineStart = pContext->nUsed;
    if (pContext->nUsed >= 0xc000) {
      FlushLog(pContext);
    }
    UnlockLog(nSlot);
}

void __stdcall SLogFlush(uint32_t nHandle) {
    D2SLogStrc* pContext = LockLog(&nHandle, 0, nHandle);
    if (!pContext) {
      return;
    }

    FlushLog(pContext);
    UnlockLog(nHandle);
}

void __stdcall SLogFlushAll() {
    D2SLogStrc* pContext;
    uint32_t nByteOffset = 0;
    CRITICAL_SECTION* lpCriticalSection = gaSLogCritSect;
    do {
      EnterCriticalSection(lpCriticalSection);
      for (pContext = gaSLogHead[nByteOffset]; pContext; pContext = pContext->pNext) {
        FlushLog(pContext);
      }

      LeaveCriticalSection(lpCriticalSection);
      nByteOffset++;
      lpCriticalSection++;
    } while (nByteOffset < 4);
}

void __stdcall Init() {
    uint32_t nRemaining = 4;
    do {
      InitializeCriticalSection(&gaSLogCritSect[-nRemaining + 4]);
      nRemaining--;
    } while (nRemaining);
}

void SLogPend(uint32_t nHandle, char * szFormat, ...) {
    va_list __va;
    va_start(__va, szFormat);
    uint32_t nSlot;
    D2SLogStrc* pContext = LockLog(&nSlot, 0, nHandle);
    if (!pContext) {
      return;
    }

    pContext->nUsed = pContext->nLineStart;
    OutputTime(1, pContext);
    vsprintf(pContext->acBuffer + pContext->nUsed, szFormat, __va);
    uint32_t nWritten = SSTR::SStrLen(pContext->acBuffer + pContext->nUsed);
    pContext->nUsed += nWritten;
    OutputReturn(pContext);
    UnlockLog(nSlot);
}

// Sets the log's indent (D2SLogStrc.nIndent) to nIndent and returns the previous indent; 0 if nHandle has no
// log.
int32_t __stdcall SLogSetAbsIndent(uint32_t nHandle, int32_t nIndent) {
    D2SLogStrc* pContext = LockLog(&nHandle, 0, nHandle);
    if (!pContext) {
      return 0;
    }

    int32_t nOldIndent = pContext->nIndent;
    pContext->nIndent = nIndent;
    UnlockLog(nHandle);
    return nOldIndent;
}

// Adds nDelta to the log's indent (D2SLogStrc.nIndent) and returns the previous indent; 0 if nHandle has no
// log.
int32_t __stdcall SLogSetIndent(uint32_t nHandle, int32_t nDelta) {
    D2SLogStrc* pContext = LockLog(&nHandle, 0, nHandle);
    if (!pContext) {
      return 0;
    }

    int32_t nOldIndent = pContext->nIndent;
    pContext->nIndent = nOldIndent + nDelta;
    UnlockLog(nHandle);
    return nOldIndent;
}

// Sets D2SLogStrc.bTimestamps, which makes OutputTime prefix each entry with the local time.
void __stdcall SLogSetTimestamp(uint32_t nHandle, uint32_t bTimestamps) {
    D2SLogStrc* pContext = LockLog(&nHandle, 0, nHandle);
    if (!pContext) {
      return;
    }

    pContext->bTimestamps = bTimestamps;
    UnlockLog(nHandle);
}

void SLogWrite(uint32_t nHandle, char * szFormat, ...) {
    va_list __va;
    va_start(__va, szFormat);
    uint32_t nSlot;
    D2SLogStrc* pContext = LockLog(&nSlot, 0, nHandle);
    if (!pContext) {
      return;
    }

    OutputTime(1, pContext);
    vsprintf(pContext->acBuffer + pContext->nUsed, szFormat, __va);
    uint32_t nWritten = SSTR::SStrLen(pContext->acBuffer + pContext->nUsed);
    pContext->nUsed += nWritten;
    OutputReturn(pContext);
    if (gbCompressionDebugOutput) {
      OutputDebugStringA(pContext->acBuffer + pContext->nLineStart);
    }

    pContext->nLineStart = pContext->nUsed;
    if (pContext->nUsed >= 0xc000) {
      FlushLog(pContext);
    }

    UnlockLog(nSlot);
}

} // namespace Storm::Source::SLog