#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Source/SFile.h"

// Forward declarations
struct StormLinkedListStrc;
#ifndef D2_DEFINED_FN_pfnSEvtHandler
#define D2_DEFINED_FN_pfnSEvtHandler
typedef void (__stdcall *pfnSEvtHandler)(void * pData);
#endif

#ifndef D2_DEFINED_BREAKCMD
#define D2_DEFINED_BREAKCMD
D2_PACKED_BEGIN struct __attribute__((packed)) BREAKCMD {
    StormLinkStrc m_link;
    void * pData;
}; D2_PACKED_END

#endif // D2_DEFINED_BREAKCMD
#ifndef D2_DEFINED_D2SevtHandlerNodeStrc
#define D2_DEFINED_D2SevtHandlerNodeStrc
struct D2SevtHandlerNodeStrc {
    uint32_t dwKey; // handler key matched against SEvtDispatch dwKey
    uint32_t nPriority; // registration counter; chain is walked in descending order
    void (__stdcall *pfnHandler)(void *); // callback invoked with SEvtDispatch pData
    struct D2SevtHandlerNodeStrc * pNext; // next node in the hash bucket chain
};

#endif // D2_DEFINED_D2SevtHandlerNodeStrc
#ifndef D2_DEFINED_D2SevtHandlerTableStrc
#define D2_DEFINED_D2SevtHandlerTableStrc
struct D2SevtHandlerTableStrc {
    struct D2SevtHandlerNodeStrc * * pBuckets; // bucket heads, nBucketCount entries
    uint32_t nBucketCount; // power of two; bucket = key & (nBucketCount - 1)
    uint32_t nHandlerCount; // decremented by SEvtUnregisterHandler
    struct D2SevtHandlerTableStrc * pPrevState; // table saved by SEvtPushState, restored by SEvtPopState
};

#endif // D2_DEFINED_D2SevtHandlerTableStrc
#ifndef D2_DEFINED_D2SevtTypeEntryStrc
#define D2_DEFINED_D2SevtTypeEntryStrc
struct D2SevtTypeEntryStrc {
    uint32_t dwType;
    uintptr_t dwSubType;
    uint32_t dwSequence;
    struct D2SevtHandlerTableStrc * pHandlerTable;
    struct D2SevtTypeEntryStrc * pNext;
};

#endif // D2_DEFINED_D2SevtTypeEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) StormBreakCmdStrc {
    StormLinkStrc link;
    void * pData;
}; D2_PACKED_END

namespace Storm::Source::SEVT {

uint32_t __fastcall LinkedListGetCount(int * pList);
void __fastcall LinkedListUnlinkSelf(struct StormLinkStrc * pNode);
uint32_t __fastcall LinkedListGetCount2(int * pList);
uint32_t __fastcall TSListHead(int * pList);
uint32_t __fastcall TSListHead2(int * pList);
uint32_t __fastcall TSListHead3(int * pList);
uint32_t __fastcall TSListHead4(int * pList);
void __fastcall LinkedListUnlinkSelf2(struct StormLinkStrc * pNode);
uint32_t __fastcall LinkedListGetCount3(int * pList);
uint32_t * __fastcall TSLinkConstruct(uint32_t * pData);
void __fastcall LinkedListUnlinkSelf3(struct StormLinkStrc * pNode);
uint32_t __fastcall LinkedListGetCount4(int * pList);
intptr_t __fastcall TSLinkNextOfHandleAt4(void * pHandle);
uint32_t __fastcall LinkedListGetCount5(int * pList);
uint32_t * __fastcall TSLinkConstruct2(uint32_t * pData);
void __fastcall LinkedListUnlinkSelf4(struct StormLinkStrc * pNode);
// Returns the smallest power of 2 that can contain the input value times 2 plus 2.
uint32_t __fastcall NextPowerOf2(uint32_t nValue);
void __stdcall CopyIdHashTable(struct D2SevtHandlerTableStrc * pDstTable, struct D2SevtHandlerTableStrc * pSrcTable);
BOOL SEvtDestroy();
BOOL __stdcall SEvtPushState(uint32_t nEventId, uintptr_t nSubId);
int __stdcall SEvtRegisterHandler(uint32_t dwEventId, uintptr_t dwSubId, uint32_t dwKey, int dwReserved, pfnSEvtHandler pfnHandler);
// Removes one registered handler from an event type.
BOOL __stdcall SEvtUnregisterHandler(uint32_t nEventId, uintptr_t nSubId, uint32_t dwKey, pfnSEvtHandler pfnHandler);
// Removes an entire event type and all of its handlers.
BOOL __stdcall SEvtUnregisterType(uint32_t nEventId, uintptr_t nSubId);
void * __fastcall LinkGetNext(struct StormLinkStrc * pLink);
uint32_t __fastcall LinkedListGetNextOffset(int * pList);
uintptr_t __thiscall LinkedListGetNodeOffset(struct StormLinkStrc * pListInfo, intptr_t pNode);
void __fastcall LinkedListUnlinkSelf5(struct StormLinkStrc * pNode);
void __fastcall InitTerminator(struct StormLinkedListStrc * pList);
BOOL __stdcall SEvtPopState(uint32_t nEventId, uintptr_t nSubId);
uint32_t __fastcall LinkedListGetCount6(int * pList);
uint32_t * __fastcall TSLinkConstructor2(uint32_t * pData);
void __fastcall LinkedListUnlinkSelf6(struct StormLinkStrc * pNode);
int32_t __thiscall LinkedListGetNextOrHead(int32_t pThis, int32_t nNode);
void __thiscall LinkedListLinkNode(int * * pList, int * * ppNodeSlot, int32_t nInsertMode, int * * ppTargetList);
uintptr_t __thiscall LinkedListGetCountMasked(struct StormLinkedListStrc * pThis, struct StormLinkStrc * nNode);
void __fastcall LinkedListUnlinkSelf7(struct StormLinkStrc * pNode);
void __thiscall LinkedListGetHead(struct StormLinkedListStrc * pThis, struct StormLinkStrc * pListHead);
struct StormLinkedListStrc * __fastcall TSListConstructor(struct StormLinkedListStrc * pList);
intptr_t __thiscall LinkedListGetValueAtIndex(struct StormLinkedListStrc * pListHead, struct StormLinkStrc * nNode);
void __fastcall LinkedListUnlinkSelf8(struct StormLinkStrc * pNode);
void __fastcall LinkedListInsertHead(struct StormLinkedListStrc * pList);
struct StormLinkStrc * __fastcall TSLinkConstructor3(struct StormLinkStrc * pLink);
void __fastcall LinkedListUnlinkSelf9(struct StormLinkStrc * pNode);
int * * __thiscall LinkedListAllocNode(int * * pListHead, int32_t pList, int32_t nDataSize, uint32_t dwAllocFlags);
int * __thiscall LinkedListUnlinkAndFree(struct StormLinkStrc * pNode, uint8_t bFreeMemory);
int __stdcall SEvtBreakHandlerChain(void * pUnderMouse);
struct BREAKCMD * __thiscall LinkedListUnlinkFreeAndGetCount(struct StormLinkedListStrc * pListHead, struct StormLinkStrc * pNode);
BOOL __stdcall SEvtDispatch(uint32_t dwEventId, uintptr_t dwSubId, uint32_t dwKey, void * pData);
void __fastcall LinkedListUnlinkSelf10(struct StormLinkStrc * pNode);
void __fastcall LinkedListUnlinkSelf11(struct StormLinkStrc * pNode);
uint32_t __fastcall LinkedListGetCount7(int * pList);
uint32_t __fastcall GetHead(int * pList);
void __fastcall LinkedListUnlinkSelf12(struct StormLinkStrc * pNode);
void __fastcall LinkedListUnlinkSelf13(struct StormLinkStrc * pNode);
void __fastcall LinkedListUnlinkSelf14(struct StormLinkStrc * pNode);
void __fastcall LinkedListUnlinkSelf15(struct StormLinkStrc * pNode);
uint32_t __fastcall LinkedListGetCount8(int * pList);
uint32_t * __fastcall InitLink(uint32_t * pData);
void __fastcall LinkedListUnlinkSelf16(struct StormLinkStrc * pNode);
void __fastcall LinkedListUnlinkSelf17(struct StormLinkStrc * pNode);
uint32_t __fastcall LinkedListGetCount9(int * pList);
uint32_t __fastcall GetHead2(int * pList);
void __fastcall LinkedListUnlinkSelf18(struct StormLinkStrc * pNode);
void __fastcall LinkedListUnlinkSelf19(struct StormLinkStrc * pNode);
void __fastcall LinkedListUnlinkSelf20(struct StormLinkStrc * pNode);
void __fastcall LinkedListUnlinkSelf21(struct StormLinkStrc * pNode);
uint32_t __fastcall LinkedListGetCount10(int * pList);
uint32_t __fastcall LinkedListGetCount11(int * pList);
uint32_t * __fastcall Constructor(uint32_t * pData);
void __fastcall InitTerminator2(struct StormLinkedListStrc * pListHead);
void __fastcall LinkedListUnlinkSelf22(struct StormLinkStrc * pNode);
void __fastcall LinkedListUnlinkSelf23(struct StormLinkStrc * pNode);
void __fastcall LinkedListUnlinkSelf24(struct StormLinkStrc * pNode);
void StaticInitGSevtBreakCmdList();
void StaticInitSEvtCriticalSection();
void StaticFiniSEvtCriticalSection();
// Runs at exit: removes every element from the SEvt break command list, then unlinks the list head itself.
void StaticFiniGSevtBreakCmdList();
// 2 internal functions (defined in .cpp)

} // namespace Storm::Source::SEVT