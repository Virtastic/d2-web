#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ControlMsg;
struct D2WinList;
#ifndef D2_DEFINED_FN_fpListEntryCallback
#define D2_DEFINED_FN_fpListEntryCallback
typedef BOOL (__stdcall *fpListEntryCallback)(struct D2ControlMsg * pControlMsg);
#endif

#ifndef D2_DEFINED_D2WinListEntry
#define D2_DEFINED_D2WinListEntry
D2_PACKED_BEGIN struct __attribute__((packed)) D2WinListEntry {
    uint16_t wszText[256]; // copied by AddListItem, max 255 chars
    int32_t nTextWidth; // text width + 8 (AddListItem)
    BOOL (__stdcall *pfnOnActivate)(struct D2ControlMsg *); // called by Push (double click, with the D2ControlMsg), ListCheck and Key (hotkey match)
    int32_t nLeft;
    int32_t nRight;
    int32_t nTop;
    int32_t nBottom; // hit rect: Push tests nLeft<x<nRight, nTop<y<nBottom
    BYTE bItemFlags;
    BYTE _pad219[3];
    int32_t nUserData; // Key compares the low word with the key code
    struct D2WinListEntry * pNext;
}; D2_PACKED_END

#endif // D2_DEFINED_D2WinListEntry
namespace D2Win::Src::D2WinList {

BOOL __fastcall Draw(::D2WinList * pList);
BOOL __stdcall Push(struct D2ControlMsg * pControlMsg);
BOOL __stdcall ListCheck(struct D2ControlMsg * pList);
BOOL __stdcall Key(struct D2ControlMsg * pControlMsg);
::D2WinList * __fastcall D2WinList(int32_t nPosX, int32_t nPosY, int32_t nSizeX, int32_t nSizeY, int * pnItemArray, int * pnFontType);
BOOL __fastcall FormsFreeD2WinList(::D2WinList * pList);
// Returns the position of pSelectedEntry in the entry chain (pNext), or -1 when nothing is selected; halts on a non-list control.
int __fastcall GetSelectedIndex(::D2WinList * pList);
int __fastcall GetItemCount(::D2WinList * pList);
void __stdcall LoadPentSpinCursor();
// Frees pentagram spinner cursor. Releases DC6 at gpPentSpinCursorDC6 and sets to NULL.
void __stdcall FreePentSpinCursor();

} // namespace D2Win::Src::D2WinList