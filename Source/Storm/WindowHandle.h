#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Source/SFile.h"
#include "Source/Storm/Source/SEVT.h"

// Forward declarations
struct BigBuffer;
struct BigStack;
struct StormLinkedListStrc;

D2_PACKED_BEGIN struct __attribute__((packed)) StormWndRecStrc {
    StormLinkStrc link;
    HWND hWnd;
}; D2_PACKED_END

namespace Storm::WindowHandle {

int __stdcall SMsgPopRegisterState(HWND hWnd);
uint32_t __stdcall SMsgPushRegisterState(HWND nSubId);
BOOL __stdcall SMsgDispatchMessage(HWND handle, UINT uMsg, WPARAM nWParam, LPARAM dwLParam, BOOL * pbHandled, LRESULT * plResult);
void __stdcall SMsgRegisterCommand(HWND hWnd, uint32_t dwContext, pfnSEvtHandler pCallback);
void __stdcall SMsgRegisterKeyDown(HWND hWnd, uint32_t dwContext, pfnSEvtHandler pCallback);
void __stdcall SMsgRegisterKeyUp(HWND hWnd, uint32_t dwContext, pfnSEvtHandler pCallback);
void __stdcall SMsgRegisterMessage(HWND hWnd, uint32_t dwContext, pfnSEvtHandler pCallback);
void __stdcall SMsgUnregisterCommand(HWND hWnd, uint32_t dwKey, pfnSEvtHandler pfnHandler);
void __stdcall SMsgUnregisterKeyDown(HWND hWnd, uint32_t dwKey, pfnSEvtHandler pfnHandler);
void __stdcall SMsgUnregisterKeyUp(HWND hWnd, uint32_t dwKey, pfnSEvtHandler pfnHandler);
void __stdcall SMsgUnregisterMessage(HWND hWnd, uint32_t dwKey, pfnSEvtHandler pfnHandler);
DWORD __stdcall SErrGetLastError();
uint32_t __stdcall SErrIsErrorDialogActive();
HWND __stdcall WndGetActiveWindow();
BOOL __stdcall WndSetActiveWindow(HWND pWindow);
intptr_t __fastcall TSLinkNext(struct StormLinkStrc * pLink);
uintptr_t __fastcall TSLinkRawNext(struct StormLinkStrc * pLink);
struct StormLinkStrc * __thiscall WndResolveListOffset(struct StormLinkStrc * pNode, intptr_t pBase);
void __fastcall TSListInitTerminator(struct StormLinkedListStrc * pList);
intptr_t __fastcall TSLinkNext2(struct StormLinkStrc * pLink);
void __fastcall TSListConstruct(struct StormLinkedListStrc * pListHead);
int32_t __thiscall WndGetNodeOrDefault(int32_t pThis, int32_t pNode);
void __thiscall WndInsertListNode(int * * ppList, int * * pNode, int32_t nMode, int * * ppAnchor);
uintptr_t __thiscall WndGetNodeMaskedOffset(struct StormLinkedListStrc * pThis, struct StormLinkStrc * pNode);
void __fastcall LinkedListUnlinkSelf(struct StormLinkStrc * pNode);
void __thiscall WndUnlinkListNode(struct StormLinkedListStrc * pThis, struct StormLinkStrc * pNode);
struct StormLinkedListStrc * __fastcall TSListConstruct2(struct StormLinkedListStrc * pList);
int __fastcall TSListIsEmpty(struct StormLinkedListStrc * pList);
intptr_t __thiscall WndGetNodeData(struct StormLinkedListStrc * pThis, struct StormLinkStrc * pNode);
void __fastcall LinkedListUnlinkSelf2(struct StormLinkStrc * pNode);
void __fastcall WndDetachAndClearChildren(struct StormLinkedListStrc * pWindow);
struct StormLinkStrc * __fastcall TSLinkConstruct2(struct StormLinkStrc * pLink);
void __fastcall LinkedListUnlinkSelf3(struct StormLinkStrc * pNode);
int * * __thiscall WndAllocRecord(int * * ppList, int32_t nMode, int32_t nSize, uint32_t dwFlags);
StormWndRecStrc * __thiscall WndUnlinkAndFreeRecord(StormWndRecStrc * pRecord, uint8_t byFreeFlags);
void __stdcall AddWindow(HWND hWnd);
uintptr_t __thiscall WndRemoveAndFreeRecord(struct StormLinkedListStrc * pListHead, struct StormWndRecStrc * pRecord);
// windows.h maps FindWindow to FindWindowA; the name here is Storm's own function
#ifdef FindWindow
#undef FindWindow
#endif
struct StormWndRecStrc * __fastcall FindWindow(HWND nHandle);
// Storm's registered window procedure; dispatches through SMsgDispatchMessage.
LRESULT __stdcall GenericWndProc(HWND hWnd, uint32_t nMsg, WPARAM nWParam, LPARAM lParam);
uint8_t * __stdcall WndGetWndProc(int32_t nResourceId);
int __fastcall ClearThreeDwords(uint32_t * pData);
void StaticInitGWndTrackingList();
// Runs at exit: removes every element from the tracked window list, then unlinks the list head itself.
void StaticFiniGWndTrackingList();
// 3 internal functions (defined in .cpp)

} // namespace Storm::WindowHandle