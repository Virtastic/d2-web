#include "Source/Storm/Source/SErr.h"
#include "Source/Storm/H/stpl.h"
#include "Source/Storm/Source/SMem.h"
#include "Source/Storm/Source/SReg.h"
#include "Source/Storm/Source/SSTR.h"
#include "Source/Storm/Source/SSystem.h"
#include "Source/Storm/StormRoot.h"
#include "Source/Storm/WindowHandle.h"
#include "Source/Storm/Storm.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Source/SErr.data.h"
#include "Source/Storm/Source/SFile.data.h"

#ifndef D2_DEFINED_FN_pfnBlizzardError
#define D2_DEFINED_FN_pfnBlizzardError
typedef void (__fastcall *pfnBlizzardError)(char * szMessage, char * szTitle, char * * ppszButtonText, uint32_t dwFlags, uint32_t dwErrorCode, bool bIsFatal);
#endif
#ifndef D2_DEFINED_FN_pfnSErrDisplayCallback
#define D2_DEFINED_FN_pfnSErrDisplayCallback
typedef BOOL (__stdcall *pfnSErrDisplayCallback)(uint32_t dwErrorCode, char * szErrorText, void * pStackTrace, int32_t nTraceFlags, char * szCustomMsg);
#endif

static SErrAppFatalContextStrc gpSSystemThreadContextCallback = {};
// Users of the SErr critical section; -1 while it is not initialised. SErrDestroy deletes it and resets this.
static int gnSErrCriticalSectionInitGuard = -1;
static _RTL_CRITICAL_SECTION gSErrCritSect = {};
BOOL gbSSystemErrorDialogActive = 0;
static D2SErrMessageSourceStrc * gpErrorModuleList = 0;
static uint32_t gbFormatErrorModulesInitialized = 0;
BOOL gbSSystemShutdownInProgress = 0;
DWORD dwLastErrorCode = 0;
static pfnBlizzardError pfnBlizzardErrorCallback = (pfnBlizzardError)0;

namespace Storm::Source::SErr {

//   SErrSuppressErrors 10015510, 48 B, 1 arg, no callees - stores a bool read by SErrDisplayError. Refuted here; look for a WRITE-only global that SErrDisplayError branches on.
//   SErrGetLastError 10015c20, 48 B, 0 args, no callees - reads Storm's dwLastErrorCode global, the one SErrSetLastError writes. Search writers/readers of that global.
//   SErrIsDisplayingError 10015bf0, 48 B, 0 args, no callees.
//   SErrCatchUnhandledExceptions 10015bb0, 64 B, no callees.
//   SErrCheckDebugSymbolLibrary 10016b90, 64 B, 0 args, no callees.
//   SErrSetLogCallback 10015540, 160 B, 1 arg, callees {EnterCriticalSection, LeaveCriticalSection}.
//   SErrSetLogTitleString 100155e0, 160 B, 1 arg, callees {EnterCriticalSection, SStrCopy, LeaveCriticalSection} - the SStrCopy is a usable discriminator.

// Five of the eight have no callees at all, so callee-set fingerprinting cannot place them; they will need global-usage analysis instead.
void __fastcall SErrSetBlizzardErrorFunction(pfnBlizzardError pfnFunc) {
    /* 0x1c0e0  17  ?SErrSetBlizzardErrorFunction@@YIXP6IXPBD0QAPBDII_N@Z@Z */ pfnBlizzardErrorCallback = pfnFunc;
}

// Walks gpErrorModuleList to its tail and appends a 12-byte node {wModuleId, GetModuleHandleA(NULL), NULL}.
// Self-registration of the running module as a message source.
void __stdcall AddStormFacility(uint16_t wModuleId) {
    D2SErrMessageSourceStrc** ppTailLink = &gpErrorModuleList;
    D2SErrMessageSourceStrc* pNewNode;
    while (*ppTailLink) {
      ppTailLink = &(*ppTailLink)->pNext;
    }

    SIZE_T dwBytes = sizeof(D2SErrMessageSourceStrc);
    DWORD dwFlags = 4;
    pNewNode = (D2SErrMessageSourceStrc*)HeapAlloc(GetProcessHeap(), dwFlags, dwBytes);
    *ppTailLink = pNewNode;
    pNewNode->wModuleId = wModuleId;
    HMODULE hModule = SSystem::GetInstance();
    (*ppTailLink)->hModule = hModule;
    (*ppTailLink)->pNext = 0;
}

// Registers Storm's built-in message-source modules via SERR_RegisterErrorModule. Run once, behind the
// gbFormatErrorModulesInitialized latch in SErrGetErrorStr, which is its only caller.
void __stdcall AddStormMessages() {
    AddStormFacility(0x510);
    AddStormFacility(0x876);
    AddStormFacility(0x878);
}

// LoadStringA(GetModuleHandleA(NULL), nErrorIndex + 0x5100, gszErrorStringBuffer, 256), falling back to a
// static table entry when the resource is missing.
static LPSTR * GetString(int32_t nErrorIndex) {
    static char * gaSErrMessageStrings[12] = {
    (char*)"ERROR #%u (0x%08x)",
    (char*)"This application has encountered a critical error:\012\012%s\012",
    (char*)"Program:\011%s\012",
    (char*)"File:\011%s\012Line:\011%d\012",
    (char*)"Function:\011%s\012",
    (char*)"Object:\011%s\012",
    (char*)"Handle:\011%s\012",
    (char*)"Expr:\011%s\012\012",
    (char*)"\012%s\012\012",
    (char*)"Press OK to terminate the application.",
    (char*)"Do you wish to terminate the application\?",
    (char*)"File:\011%s\012"
};
    static char gszErrorStringBuffer[256] = {};

    int nLen = 0x100;
    char* szErrorString = gszErrorStringBuffer;
    UINT uID = nErrorIndex + 0x5100;
    nLen = LoadStringA(SSystem::GetInstance(), uID, szErrorString, nLen);
    szErrorString = gszErrorStringBuffer;
    if (nLen) {
      return (LPSTR*)szErrorString;
    }

    szErrorString = gaSErrMessageStrings[nErrorIndex];
    return (LPSTR*)szErrorString;
}

// Lazily initialises the SErr critical section (InterlockedIncrement guard around InitializeCriticalSection) and enters it.
void __stdcall InternalEnterCriticalSection() {
    LONG nRefCount = InterlockedIncrement((LONG*)&gnSErrCriticalSectionInitGuard);
    if (!nRefCount) {
      InitializeCriticalSection(&gSErrCritSect);
    } else {
      InterlockedDecrement((LONG*)&gnSErrCriticalSectionInitGuard);
    }

    EnterCriticalSection(&gSErrCritSect);
}

// Leaves the SErr critical section.
void __stdcall InternalLeaveCriticalSection() {
    LeaveCriticalSection(&gSErrCritSect);
}

// Takes 3 arguments and calls SStrLen, strpbrk, SStrCopy, SStrPack. Used by SErrDisplayError while building the stack-trace text.
static BOOL __stdcall UndecorateObjectName(LPSTR szSource, LPSTR szDest, DWORD nDestChars) {
    uint32_t pcMarker = SSTR::SStrLen(szSource);
    if (!(pcMarker >= 6 && *szSource == '.' && szSource[3] == 'U')) {
      return 0;
    }

    char* pSeparator = strpbrk(szSource + 4, "\?@");
    if (!pSeparator) {
      return 0;
    }

    SSTR::SStrCopy(szDest, szSource + 4, nDestChars);
    pSeparator = strpbrk(szDest, "\?@");
    if (pSeparator) {
      *pSeparator = '\0';
      while (true) {
        pSeparator--;
        if (!(pSeparator >= szDest && *pSeparator == '_')) {
          break;
        }

        *pSeparator = '\0';
      }

      SSTR::SStrPack(szDest, " (", nDestChars);
      SSTR::SStrPack(szDest, szSource, nDestChars);
      SSTR::SStrPack(szDest, ")", nDestChars);
      return 1;
    }

    return 0;
}

// Under the error critical section, records a callback and its parameter plus the calling thread id, so a later app-fatal can call back into the caller's context.
void __stdcall SErrPrepareAppFatal(char * pszContext, int32_t nTraceFlags) {
    InternalEnterCriticalSection();
    gpSSystemThreadContextCallback.pszContext = pszContext;
    gpSSystemThreadContextCallback.nTraceFlags = nTraceFlags;
    gpSSystemThreadContextCallback.dwThreadId = GetCurrentThreadId();
    InternalLeaveCriticalSection();
}

// Heap-allocates a 12-byte node {wModuleId, hModule, pNext} and pushes it on gpErrorModuleList, the list
// SErrGetErrorStr searches to pick FormatMessage's lpSource. Returns 1.
int __stdcall SErrRegisterMessageSource(uint16_t wModuleId, HMODULE dwModuleBase, uint32_t dwUnused) {
    InternalEnterCriticalSection();
    SIZE_T dwBytes = sizeof(D2SErrMessageSourceStrc);
    DWORD dwFlags = 4;
    D2SErrMessageSourceStrc* pNewModule = (D2SErrMessageSourceStrc*)HeapAlloc(GetProcessHeap(), dwFlags, dwBytes);
    pNewModule->wModuleId = wModuleId;
    pNewModule->hModule = dwModuleBase;
    pNewModule->pNext = gpErrorModuleList;
    gpErrorModuleList = pNewModule;
    InternalLeaveCriticalSection();
    return 1;
}

// Stores dwErrCode into Storm's own dwLastErrorCode global and then forwards it to the Win32 SetLastError.
void __stdcall SErrSetLastError(DWORD dwErrCode) {
    dwLastErrorCode = dwErrCode;
    SetLastError(dwErrCode);
}

uintptr_t __thiscall SSystemListOffsetToPointer(StormLinkStrc * pNode, intptr_t pBase) {
    uintptr_t nOffset = pNode->pNext;
    if ((intptr_t)nOffset < 0) {
      return ~nOffset;
    }
    if (pBase < 0) {
      pBase = (intptr_t)pNode - pNode->pPrevLink->pNext;
    }

    return nOffset + pBase;
}

void __fastcall TSListInitTerminator(StormLinkedListStrc * pList) {
    StormLinkStrc* pHeadLink = &pList->head;
    pHeadLink->pPrevLink = pHeadLink;
    pList->head.pNext = ~(uintptr_t)pHeadLink;
}

// Looks the message-source module for (dwMessageId >> 16) & 0xfff out of gpErrorModuleList, then calls
// FormatMessageA with that module as lpSource. Returns nonzero on success.
uint32_t __stdcall SErrGetErrorStr(DWORD dwMessageId, LPSTR szText, DWORD nBufferSize) {
    D2_CHECKS_BEGIN;
    D2_CHECK(szText);
    D2_CHECK(nBufferSize);
    D2_CHECKS_END(SErrSetLastError(0x57), 0);
    InternalEnterCriticalSection();
    if (!gbFormatErrorModulesInitialized) {
      gbFormatErrorModulesInitialized = 1;
      AddStormMessages();
    }

    uint16_t wFacility = (uint16_t)((dwMessageId >> 0x10) & 0xfff);
    HMODULE hModule = (HMODULE)0x0;
    {
      D2SErrMessageSourceStrc* pCur = gpErrorModuleList;
      while (pCur && pCur->wModuleId != wFacility) {
        pCur = pCur->pNext;
      }
      if (pCur) {
        hModule = pCur->hModule;
      }
    }

    InternalLeaveCriticalSection();
    *szText = '\0';
    return FormatMessageA(hModule ? 0x800 : 0x1000, (LPCVOID)hModule, dwMessageId, 0x400, szText, nBufferSize, nullptr) != 0;
}

int32_t __thiscall SSystemListGetPointer(int32_t pList, int32_t pNode) {
    if (pNode) {
      return pNode;
    }

    pNode = pList + 4;
    return pNode;
}

void __thiscall SSystemListUnlinkAndInsert(int * * pList, int * * pNode, int32_t nInsertMode, int * * ppTarget) {
    StormLinkStrc* pEffectiveNode = (StormLinkStrc*)pNode;
    if (!pNode) {
      pEffectiveNode = (StormLinkStrc*)(pList + 1);
    }

    StormLinkStrc* pLink = pEffectiveNode->pPrevLink;
    if (pLink) {
      StormLinkStrc** ppPrevLink;
      ppPrevLink = (StormLinkStrc**)D2_StormNextLink(pEffectiveNode, -1);
      *ppPrevLink = pLink;
      pEffectiveNode->pPrevLink->pNext = pEffectiveNode->pNext;
      pEffectiveNode->pPrevLink = 0;
      pEffectiveNode->pNext = 0;
    }
    if (!ppTarget) {
      ppTarget = pList + 1;
    }

    switch (nInsertMode) {
      case 1:
        {
          pEffectiveNode->pPrevLink = (StormLinkStrc*)ppTarget;
          pEffectiveNode->pNext = ((StormLinkStrc*)ppTarget)->pNext;
          *(StormLinkStrc**)D2_StormNextLink((StormLinkStrc*)ppTarget, (intptr_t)*pList) = (StormLinkStrc*)pEffectiveNode;
          ((StormLinkStrc*)ppTarget)->pNext = (intptr_t)pNode;
          return;
        }
      default:
        {
          pLink = ((StormLinkStrc*)ppTarget)->pPrevLink;
          pEffectiveNode->pPrevLink = pLink;
          pEffectiveNode->pNext = pLink->pNext;
          pLink->pNext = (intptr_t)pNode;
          ((StormLinkStrc*)ppTarget)->pPrevLink = pEffectiveNode;
          return;
        }
    }
}

uintptr_t __thiscall SSystemListGetNext(StormLinkedListStrc * pList, StormLinkStrc * pNode) {
    if (!pNode) {
      pNode = &pList->head;
    }

    return pNode->pNext <= 0 ? 0 : pNode->pNext;
}

void __fastcall LinkedListUnlinkSelf(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

void __thiscall SSystemListUnlink(StormLinkedListStrc * pThis, StormLinkStrc * pNode) {
    StormLinkStrc** pPrevLink;
    if (!pNode) {
      pNode = &pThis->head;
    }

    StormLinkStrc* pNext = pNode->pPrevLink;
    if (!pNext) {
      return;
    }

    pPrevLink = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *pPrevLink = pNext;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

StormLinkedListStrc * __fastcall TSListConstruct(StormLinkedListStrc * pList) {
    TSLink_Construct(&pList->head);
    pList->head.pPrevLink = &pList->head;
    pList->nLinkOffset = 0;
    pList->head.pNext = ~(uintptr_t)&pList->head;
    return pList;
}

intptr_t __thiscall SSystemListGetData(StormLinkedListStrc * pList, StormLinkStrc * pNode) {
    if (pNode) {
      return pNode->pNext;
    }

    return pList->head.pNext;
}

StormLinkStrc * __fastcall TSLinkConstruct(StormLinkStrc * pLink) {
    TSLink_Construct(pLink);
    return pLink;
}

void __fastcall LinkedListUnlinkSelf2(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

} // namespace Storm::Source::SErr

// TSList<HANDLER>::UnlinkAll on SErr's handler list: unlinks every node without freeing it. The T of its name
// is from the list's delete tag .?AUHANDLER@@.
template<> __attribute__((noinline)) inline void TSList<HANDLER, TSGetLink<HANDLER>>::UnlinkAll() {
    TSLink<::HANDLER>** pPrevLink;
    TSLink<::HANDLER>* nPrevLink;
    while (true) {
      TSLink<::HANDLER>* pNode;
      pNode = (intptr_t)(TSLink<::HANDLER>*)this->m_terminator.m_next > 0 ? (TSLink<::HANDLER>*)this->m_terminator.m_next : 0;
      if (!pNode) {
        break;
      }

      nPrevLink = pNode->m_prevlink;
      if (nPrevLink) {
        pPrevLink = (TSLink<::HANDLER>**)D2_StormNextLink(pNode, -1);
        *pPrevLink = nPrevLink;
        pNode->m_prevlink->m_next = pNode->m_next;
        pNode->m_prevlink = 0;
        pNode->m_next = 0;
      }
    }
}

namespace Storm::Source::SErr {

// TSList<HANDLER>::~TSList: UnlinkAll, then unlinks the list's terminator link.
// The T of its name is from the UnlinkAll it calls (SErr's .?AUHANDLER@@ list).
void __fastcall TSListHandlerDestructor(StormLinkedListStrc * pList) {
    StormLinkStrc** pPrevLink;
    ((TSList<::HANDLER, TSGetLink<::HANDLER>>*)pList)->UnlinkAll();
    StormLinkStrc* pHeadLink = &pList->head;
    StormLinkStrc* pNext = pHeadLink->pPrevLink;
    if (!pNext) {
      return;
    }

    pPrevLink = (StormLinkStrc**)D2_StormNextLink(pHeadLink, -1);
    *pPrevLink = pNext;
    pHeadLink->pPrevLink->pNext = pHeadLink->pNext;
    pHeadLink->pPrevLink = 0;
    pHeadLink->pNext = 0;
}

StormLinkStrc * __fastcall TSLinkConstruct2(StormLinkStrc * pLink) {
    pLink->pPrevLink = 0;
    pLink->pNext = 0;
    return pLink;
}

void __fastcall LinkedListUnlinkSelf3(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrevLink = pNode->pPrevLink;
    if (!pPrevLink) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrevLink;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

int * * __thiscall SSystemListAllocNode(int * * pList, int32_t nInsertMode, int32_t nDataSize, uint32_t nAllocFlags) {
    int** pNodeNew = (int**)SMem::SMemAlloc(nDataSize + (uint32_t)sizeof(::HANDLER), gszSSystemListAllocTag, -2, nAllocFlags | 8);
    int** pNode;
    if (pNodeNew) {
      *pNodeNew = 0;
      pNodeNew[1] = 0;
      pNode = pNodeNew;
    } else {
      pNode = 0;
    }
    if (nInsertMode) {
      SSystemListUnlinkAndInsert(pList, pNode, nInsertMode, nullptr);
    }

    return pNode;
}

int * __thiscall SSystemListFreeNode(StormLinkStrc * pNode, uint8_t bFreeMemory) {
    StormLinkStrc** pPrevLink;
    StormLinkStrc* pNext = pNode->pPrevLink;
    if (pNext) {
      pPrevLink = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
      *pPrevLink = pNext;
      pNode->pPrevLink->pNext = pNode->pNext;
      pNode->pPrevLink = 0;
      pNode->pNext = 0;
    }
    if (bFreeMemory & 1) {
      SMem::SMemFree(pNode, "delete", -1, 0);
    }

    return (int*)pNode;
}

// Under the error critical section, SMemAllocs a 12-byte list node, links it into gpStormErrorCallbackListHead and stores the caller's handler pointer at +8.
void __stdcall SErrRegisterHandler(pfnSErrDisplayCallback pfnCallback) {
    StormLinkStrc** pPrevLink;
    StormLinkStrc** pPrevSlot;
    StormLinkStrc* pNewCallback;
    InternalEnterCriticalSection();
    StormLinkStrc* pNode = (StormLinkStrc*)SMem::SMemAlloc(sizeof(::HANDLER), gszSSystemListAllocTag, -2, 0x8000008);
    if (pNode) {
      pNode->pPrevLink = 0;
      pNode->pNext = 0;
      pNewCallback = pNode;
    } else {
      pNewCallback = 0;
      pNode = &gnStormErrorCallbackCount.head;
    }

    StormLinkStrc* pNextNode = pNode->pPrevLink;
    if (pNextNode) {
      pPrevLink = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
      *pPrevLink = pNextNode;
      pNode->pPrevLink->pNext = pNode->pNext;
      pNode->pPrevLink = 0;
      pNode->pNext = 0;
    }

    pNode->pPrevLink = &gnStormErrorCallbackCount.head;
    pNode->pNext = gnStormErrorCallbackCount.head.pNext;
    int32_t t2_c0 = gnStormErrorCallbackCount.nLinkOffset;
    if (gnStormErrorCallbackCount.head.pNext < 0) {
      pPrevSlot = (StormLinkStrc**)~gnStormErrorCallbackCount.head.pNext;
    } else {
      intptr_t nListOffset;
      nListOffset = t2_c0;
      if (t2_c0 < 0) {
        nListOffset = (intptr_t)&gnStormErrorCallbackCount.head - gnStormErrorCallbackCount.head.pPrevLink->pNext;
      }

      pPrevSlot = (StormLinkStrc**)(gnStormErrorCallbackCount.head.pNext + nListOffset);
    }

    *pPrevSlot = pNode;
    gnStormErrorCallbackCount.head.pNext = (intptr_t)pNewCallback;
    *(pfnSErrDisplayCallback*)(pNewCallback + 1) = (pfnSErrDisplayCallback)pfnCallback;
    InternalLeaveCriticalSection();
}

// TSList<HANDLER>::Clear: unlinks and SMemFrees every node. The T of its name is from the delete tag
// .?AUHANDLER@@.
void __fastcall TSListHandlerClear(StormLinkedListStrc * pList) {
    StormLinkStrc** pPrevLink;
    StormLinkStrc* pNext;
    while (true) {
      ::HANDLER* pNode;
      pNode = (intptr_t)(::HANDLER*)pList->head.pNext > 0 ? (::HANDLER*)pList->head.pNext : 0;
      if (!pNode) {
        break;
      }

      pNext = pNode->m_link.pPrevLink;
      if (pNext) {
        pPrevLink = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
        *pPrevLink = pNext;
        pNode->m_link.pPrevLink->pNext = pNode->m_link.pNext;
        pNode->m_link.pPrevLink = 0;
        pNode->m_link.pNext = 0;
      }

      SMem::SMemFree(pNode, gszSSystemListAllocTag, -2, 0);
    }
}

::HANDLER * __thiscall SSystemListRemoveAndFree(StormLinkedListStrc * pList, StormLinkStrc * pNode) {
    StormLinkStrc** pPrevLink;
    StormLinkStrc* pLink = pNode ? pNode : &pList->head;

    ::HANDLER* pNextHandler = (::HANDLER*)(pLink->pNext <= 0 ? 0 : pLink->pNext);
    StormLinkStrc* pPrev = pNode->pPrevLink;
    if (pPrev) {
      pPrevLink = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
      *pPrevLink = pPrev;
      pNode->pPrevLink->pNext = pNode->pNext;
      pNode->pPrevLink = 0;
      pNode->pNext = 0;
    }

    SMem::SMemFree(pNode, gszSSystemListAllocTag, -2, 0);
    return pNextHandler;
}

// Tears SErr down: frees the registered handlers and the message-source list and deletes the critical section. Returns 1.
BOOL __stdcall SErrDestroy() {
    TSListHandlerClear(&gnStormErrorCallbackCount);
    gbFormatErrorModulesInitialized = 0;
    while (gpErrorModuleList) {
      D2SErrMessageSourceStrc* pNext = gpErrorModuleList->pNext;
      HeapFree(GetProcessHeap(), 0, gpErrorModuleList);
      gpErrorModuleList = pNext;
    }

    if (gnSErrCriticalSectionInitGuard != -1) {
      DeleteCriticalSection(&gSErrCritSect);
      gnSErrCriticalSectionInitGuard = -1;
    }

    return 1;
}

// Displays an error dialog with optional stack trace and custom message. Formats error information, logs to
// debugger, and either shows MessageBox or calls registered error handler callback.
int __stdcall SErrDisplayError(uint32_t nErrorCode, char * pStackTrace, int32_t nTraceFlags, char * pCustomMsg, int32_t nMessageFlags, UINT nExitCode) {
    if (gbSSystemShutdownInProgress) {
      return 0;
    }

    if (gbSSystemErrorDialogActive) {
      return 0;
    }

    gbSSystemErrorDialogActive = 1;
    InternalEnterCriticalSection();
    char szModuleFile[MAX_PATH];
    char szModuleName[MAX_PATH];
    szModuleFile[0] = '\0';
    szModuleName[0] = '\0';
    GetModuleFileNameA(nullptr, szModuleFile, sizeof(szModuleFile));
    {
      _WIN32_FIND_DATAA findData;
      SMem::SMemZero(&findData, sizeof(findData));
      HANDLE hFind = FindFirstFileA(szModuleFile, &findData);
      if (hFind) {
        FindClose(hFind);
      }

      SSTR::SStrCopy(szModuleName, findData.cFileName, sizeof(szModuleName));
    }

    if (SSTR::SStrChrR(szModuleName, '.')) {
      *SSTR::SStrChrR(szModuleName, '.') = '\0';
    }

    char szErrorText[256];
    szErrorText[0] = '\0';
    SErrGetErrorStr(nErrorCode, szErrorText, sizeof(szErrorText));
    if (!szErrorText[0]) {
      wsprintfA(szErrorText, (LPCSTR)GetString(0), (uint16_t)nErrorCode, nErrorCode);
    }

    char* szObjectName = pStackTrace;
    char szDemangled[256];
    if (szObjectName && *szObjectName && (nTraceFlags == -2 || nTraceFlags == -3) && UndecorateObjectName(szObjectName, szDemangled, sizeof(szDemangled))) {
      szObjectName = szDemangled;
    }

    char szFullMessage[1024];
    char* pWrite = szFullMessage;
    if (szObjectName) {
      pWrite += SSTR::SStrCopy(pWrite, szObjectName, 0x7fffffff);
    }

    if (nTraceFlags > 0) {
      wsprintfA(pWrite, "(%u)", nTraceFlags);
      pWrite += SSTR::SStrLen(pWrite);
    }

    wsprintfA(pWrite, " : error %u: ", (uint16_t)nErrorCode);
    pWrite += SSTR::SStrLen(pWrite);
    SSTR::SStrCopy(pWrite, szErrorText, 0x7fffffff);
    OutputDebugStringA(szFullMessage);
    wsprintfA(szFullMessage, (LPCSTR)GetString(1), szErrorText);
    pWrite = szFullMessage + SSTR::SStrLen(szFullMessage);
    wsprintfA(pWrite, (LPCSTR)GetString(2), szModuleFile);
    pWrite += SSTR::SStrLen(pWrite);
    if (szObjectName && *szObjectName) {
      switch (nTraceFlags) {
        case -1:
          wsprintfA(pWrite, (LPCSTR)GetString(4), szObjectName);
          break;
        case -2:
          wsprintfA(pWrite, (LPCSTR)GetString(5), szObjectName);
          break;
        case -3:
          wsprintfA(pWrite, (LPCSTR)GetString(6), szObjectName);
          break;
        case -4:
          wsprintfA(pWrite, (LPCSTR)GetString(11), szObjectName);
          break;
        default:
          wsprintfA(pWrite, (LPCSTR)GetString(3), szObjectName, nTraceFlags);
          break;
      }

      pWrite += SSTR::SStrLen(pWrite);
    }

    if (nErrorCode == 0x85100000) {
      wsprintfA(pWrite, (LPCSTR)GetString(7), pCustomMsg ? pCustomMsg : "");
    } else {
      wsprintfA(pWrite, (LPCSTR)GetString(8), pCustomMsg ? pCustomMsg : "");
    }

    pWrite += SSTR::SStrLen(pWrite);
    if (nMessageFlags) {
      SSTR::SStrCopy(pWrite, (char*)GetString(10), 0x7fffffff);
    } else {
      SSTR::SStrCopy(pWrite, (char*)GetString(9), 0x7fffffff);
    }

    if (pfnBlizzardErrorCallback) {
      char szSummary[MAX_PATH];
      SSTR::SStrPrintf(szSummary, sizeof(szSummary), "%s %s:%i", szErrorText, szObjectName ? szObjectName : "", nTraceFlags);
      (*pfnBlizzardErrorCallback)(szSummary, szFullMessage, nullptr, 0, nTraceFlags, false);
    }

    UINT uMsgBoxFlags = (nMessageFlags ? MB_YESNOCANCEL : MB_OKCANCEL) | 0x52010;
    int nResult = IDNO;
    StormSErrHandlerNode* pHandler = (StormSErrHandlerNode*)(gnStormErrorCallbackCount.head.pNext <= 0 ? 0 : gnStormErrorCallbackCount.head.pNext);
    for (;;) {
      if ((intptr_t)pHandler <= 0) {
        if (!pfnBlizzardErrorCallback) {
          HWND hWnd = WindowHandle::WndGetActiveWindow();
          if (!IsWindow(hWnd) || !IsWindowVisible(hWnd)) {
            hWnd = nullptr;
          }

          nResult = MessageBoxA(hWnd, szFullMessage, szModuleName, uMsgBoxFlags);
        }

        break;
      }

      if (!pHandler->pfnHandler(nErrorCode, szErrorText, szObjectName, nTraceFlags, pCustomMsg ? pCustomMsg : (char*)"")) {
        break;
      }

      pHandler = pHandler->pNext;
    }

    InternalLeaveCriticalSection();
    if (nMessageFlags && nResult == IDNO) {
      gbSSystemErrorDialogActive = 0;
      return 1;
    }

    if (nResult == IDCANCEL) {
      SSystem::__break();
    }

    SSystem::SetShutdownFlag(1);
    {
      DWORD dwExitCode;
      if (!(GetVersion() & 0x80000000) || !GetExitCodeProcess(GetCurrentProcess(), &dwExitCode) || dwExitCode == STILL_ACTIVE) {
        TerminateProcess(GetCurrentProcess(), nExitCode);
      }
    }

    gbSSystemErrorDialogActive = 0;
    return 0;
}

void SErrDisplayErrorFmt(uint32_t nErrorCode, char * pStackTrace, int32_t nTraceFlags, int32_t nMessageFlags, UINT nExitCode, char * szFormat, ...) {
    va_list __va;
    va_start(__va, szFormat);
    char szFormatted[1024];
    vsprintf(szFormatted, szFormat, __va);
    SErrDisplayError(nErrorCode, pStackTrace, nTraceFlags, szFormatted, nMessageFlags, nExitCode);
}

// Reports a leaked resource. Formats "%s (%s)" from the description and the optional name, then either raises
// it through SErrDisplayError or, when the registry option is set, writes "Storm Error: handle never released
// -- %s" to the debugger.
void __stdcall SErrReportNamedResourceLeak(char * szMessage, char * szText) {
    static int gnDebugMemoryInitFlag;
    static uint32_t gbDebugMemoryInitialized;

    char szFormatted[256];
    if (!gbDebugMemoryInitialized) {
      gbDebugMemoryInitialized = 1;
      SReg::SRegLoadValue("Internal", "Debug Memory", 0, &gnDebugMemoryInitFlag);
    }
    if (gnDebugMemoryInitFlag) {
      char szDebugOutput[200];
      if (!szText || *szText == '\0') {
        SSTR::SStrPrintf(szFormatted, sizeof(szFormatted), "%s", szMessage);
      } else {
        SSTR::SStrPrintf(szFormatted, sizeof(szFormatted), "%s (%s)", szMessage, szText);
      }
      if (!gnSSystemOption1) {
        SErrDisplayError(0x8510007f, szFormatted, -3, nullptr, 1, 1);
        return;
      }

      wsprintfA(szDebugOutput, "Storm Error : handle never released -- %s\n", szFormatted);
      OutputDebugStringA(szDebugOutput);
    }
}

// TSList<T>::Head(): the first node, or NULL when the next link is the terminator.
static inline void* STORMLIST_Head(const StormLinkedListStrc* pList) {
    return pList->head.pNext > 0 ? (void*)pList->head.pNext : nullptr;
}

// Under the error critical section, walks gpStormErrorCallbackListHead and removes every node whose handler slot (+8) equals the argument.
void __stdcall SErrUnregisterHandler(pfnSErrDisplayCallback nCallbackId) {
    InternalEnterCriticalSection();
    // ITERATELIST: the macro's second loop variable iterate_delete marks the node to delete before the step.
    for (::HANDLER *piEntry = (::HANDLER*)STORMLIST_Head(&gnStormErrorCallbackCount), *iterate_delete = nullptr;
         (intptr_t)piEntry > 0;
         iterate_delete ? (piEntry = SSystemListRemoveAndFree(&gnStormErrorCallbackCount, &piEntry->m_link), iterate_delete = nullptr, piEntry) : piEntry = (::HANDLER*)piEntry->m_link.pNext) {
      if (piEntry->pfnHandler == nCallbackId) {
        iterate_delete = piEntry;
      }
    }

    InternalLeaveCriticalSection();
}

// The unnamed form: forwards to SErrReportNamedResourceLeak with a NULL name.
void __stdcall SErrReportResourceLeak(char * szMessage) {
    SErrReportNamedResourceLeak(szMessage, nullptr);
}

void StaticInitGStormErrorCallbackList() {
    gnStormErrorCallbackCount.head.pNext = ~(uintptr_t)&gnStormErrorCallbackCount.head;
    atexit(StaticFiniGStormErrorCallbackList);
}

// Runs at exit: removes every element from the Storm error callback list, then unlinks the list head itself.
void StaticFiniGStormErrorCallbackList() {
    StormLinkStrc** pBackLink;
    ((TSList<::HANDLER, TSGetLink<::HANDLER>>*)&gnStormErrorCallbackCount)->UnlinkAll();
    if (!gnStormErrorCallbackCount.head.pPrevLink) {
      return;
    }

    pBackLink = (StormLinkStrc**)D2_StormNextLink(&gnStormErrorCallbackCount.head, -1);
    *pBackLink = gnStormErrorCallbackCount.head.pPrevLink;
    gnStormErrorCallbackCount.head.pPrevLink->pNext = gnStormErrorCallbackCount.head.pNext;
    gnStormErrorCallbackCount.head.pPrevLink = 0;
    gnStormErrorCallbackCount.head.pNext = 0;
}

} // namespace Storm::Source::SErr