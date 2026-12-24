#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Source/SFile.h"

// Forward declarations
struct StormLinkedListStrc;
#ifndef D2_DEFINED_FN_pfnBlizzardError
#define D2_DEFINED_FN_pfnBlizzardError
typedef void (__fastcall *pfnBlizzardError)(char * szMessage, char * szTitle, char * * ppszButtonText, uint32_t dwFlags, uint32_t dwErrorCode, bool bIsFatal);
#endif
#ifndef D2_DEFINED_FN_pfnSErrDisplayCallback
#define D2_DEFINED_FN_pfnSErrDisplayCallback
typedef BOOL (__stdcall *pfnSErrDisplayCallback)(uint32_t dwErrorCode, char * szErrorText, void * pStackTrace, int32_t nTraceFlags, char * szCustomMsg);
#endif

#ifndef D2_DEFINED_D2SErrMessageSourceStrc
#define D2_DEFINED_D2SErrMessageSourceStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SErrMessageSourceStrc {
    uint16_t wModuleId;
    uint8_t field_0x2;
    uint8_t field_0x3;
    HMODULE hModule;
    struct D2SErrMessageSourceStrc * pNext;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SErrMessageSourceStrc
#ifndef D2_DEFINED_HANDLER
#define D2_DEFINED_HANDLER
D2_PACKED_BEGIN struct __attribute__((packed)) HANDLER {
    StormLinkStrc m_link;
    BOOL (__stdcall *pfnHandler)(uint32_t, char *, void *, int32_t, char *);
}; D2_PACKED_END

#endif // D2_DEFINED_HANDLER
#ifndef D2_DEFINED_SErrAppFatalContextStrc
#define D2_DEFINED_SErrAppFatalContextStrc
struct SErrAppFatalContextStrc {
    char * pszContext; // SErrPrepareAppFatal arg 1
    int32_t nTraceFlags; // SErrPrepareAppFatal arg 2
    DWORD dwThreadId; // GetCurrentThreadId of the preparer
};

#endif // D2_DEFINED_SErrAppFatalContextStrc
struct StormSErrHandlerNode {
    void * pPrevLink; // TSLink prev (Storm list: may hold ~&link)
    struct StormSErrHandlerNode * pNext; // TSLink next; <=0 ends the walk next handler; the walk stops at a non-positive link (Storm list tag)
    BOOL (__stdcall *pfnHandler)(uint32_t, char *, void *, int32_t, char *);
};

namespace Storm::Source::SErr {

void __fastcall SErrSetBlizzardErrorFunction(pfnBlizzardError pfnFunc);
int __stdcall SErrRegisterMessageSource(uint16_t wModuleId, HMODULE dwModuleBase, uint32_t dwUnused);
// Stores dwErrCode into Storm's own dwLastErrorCode global and then forwards it to the Win32 SetLastError.
void __stdcall SErrSetLastError(DWORD dwErrCode);
uint32_t __stdcall SErrGetErrorStr(DWORD dwMessageId, LPSTR szText, DWORD nBufferSize);
// Walks gpErrorModuleList to its tail and appends a 12-byte
// node {wModuleId, GetModuleHandleA(NULL), NULL}. Self-registration of the running module as a message
// source.
void __stdcall AddStormFacility(uint16_t wModuleId);
void __stdcall AddStormMessages();
// Lazily initialises the SErr critical section (InterlockedIncrement guard around InitializeCriticalSection) and enters it.
void __stdcall InternalEnterCriticalSection();
// Leaves the SErr critical section.
void __stdcall InternalLeaveCriticalSection();
// Under the error critical section, records a callback and its parameter plus the calling thread id, so a later app-fatal can call back into the caller's context.
void __stdcall SErrPrepareAppFatal(char * pszContext, int32_t nTraceFlags);
uintptr_t __thiscall SSystemListOffsetToPointer(struct StormLinkStrc * pNode, intptr_t pBase);
void __fastcall TSListInitTerminator(struct StormLinkedListStrc * pList);
int32_t __thiscall SSystemListGetPointer(int32_t pList, int32_t pNode);
void __thiscall SSystemListUnlinkAndInsert(int * * pList, int * * pNode, int32_t nInsertMode, int * * ppTarget);
uintptr_t __thiscall SSystemListGetNext(struct StormLinkedListStrc * pList, struct StormLinkStrc * pNode);
void __fastcall LinkedListUnlinkSelf(struct StormLinkStrc * pNode);
void __thiscall SSystemListUnlink(struct StormLinkedListStrc * pThis, struct StormLinkStrc * pNode);
struct StormLinkedListStrc * __fastcall TSListConstruct(struct StormLinkedListStrc * pList);
intptr_t __thiscall SSystemListGetData(struct StormLinkedListStrc * pList, struct StormLinkStrc * pNode);
void __fastcall LinkedListUnlinkSelf2(struct StormLinkStrc * pNode);
void __fastcall TSListHandlerDestructor(struct StormLinkedListStrc * pList);
struct StormLinkStrc * __fastcall TSLinkConstruct2(struct StormLinkStrc * pLink);
void __fastcall LinkedListUnlinkSelf3(struct StormLinkStrc * pNode);
int * * __thiscall SSystemListAllocNode(int * * pList, int32_t nInsertMode, int32_t nDataSize, uint32_t nAllocFlags);
int * __thiscall SSystemListFreeNode(struct StormLinkStrc * pNode, uint8_t bFreeMemory);
// Under the error critical section, SMemAllocs a 12-byte list node, links it into gpStormErrorCallbackListHead and stores the caller's handler pointer at +8.
void __stdcall SErrRegisterHandler(pfnSErrDisplayCallback pfnCallback);
void __fastcall TSListHandlerClear(struct StormLinkedListStrc * pList);
::HANDLER * __thiscall SSystemListRemoveAndFree(struct StormLinkedListStrc * pList, struct StormLinkStrc * pNode);
int __stdcall SErrDisplayError(uint32_t nErrorCode, char * pStackTrace, int32_t nTraceFlags, char * pCustomMsg, int32_t nMessageFlags, UINT nExitCode);
void SErrDisplayErrorFmt(uint32_t nErrorCode, char * pStackTrace, int32_t nTraceFlags, int32_t nMessageFlags, UINT nExitCode, char * szFormat, ...);
void __stdcall SErrReportNamedResourceLeak(char * szMessage, char * szText);
// Under the error critical section, walks gpStormErrorCallbackListHead and removes every node whose handler slot (+8) equals the argument.
void __stdcall SErrUnregisterHandler(pfnSErrDisplayCallback nCallbackId);
// The unnamed form: forwards to SErrReportNamedResourceLeak with a NULL name.
void __stdcall SErrReportResourceLeak(char * szMessage);
void StaticInitGStormErrorCallbackList();
// Runs at exit: removes every element from the Storm error callback list, then unlinks the list head itself.
void StaticFiniGStormErrorCallbackList();
// 2 internal functions (defined in .cpp)

} // namespace Storm::Source::SErr