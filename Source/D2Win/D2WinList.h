#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/D2ControlStrc.h"

// Forward declarations
struct D2WinListEntry;

#ifndef D2_DEFINED_D2WinListEntries
#define D2_DEFINED_D2WinListEntries
struct D2WinListEntries {
    int32_t nFontId; // font for the entries: SetAndReturnLastFont(nFontId) in Draw/AddListItem; set from *pnFontType in the ctor; was neD2FormType
    int nFontHeight; // anFontHeights[nFontId] (8/16/30/42); row pitch is nFontHeight + 2 * nRowPadding (Draw, ctor); was pDC6
    int nRowPadding; // nFontHeight >> 2 (ctor); was dwState
    int nTopIndex; // index of the first visible entry: Draw skips this many, Key scrolls it to keep nSelectedIndex in view; was dwPosX
    int nItemCount; // entry count, incremented per added entry (ctor, AddListItem); GetItemCount returns it; was dwPosY
    int nSelectedIndex; // index of pSelectedEntry; -1 after the ctor, recomputed by Key, count - 1 when AddListItem selects the new entry; was dwSizeX
    int nMaxVisibleIndex; // visible rows - 1: nSizeY / row pitch - 1 (ctor); Key keeps nSelectedIndex - nTopIndex <= this; was dwSizeY
    int nCursorFrame; // frame of the pentagram spin cursor drawn beside the selection, cycles 0..7 (Draw); was fpDraw
    int32_t nMaxTextWidth; // widest entry, updated by AddListItem
    struct D2WinListEntry * pFirstEntry; // head of the D2WinListEntry chain
    struct D2WinListEntry * pSelectedEntry;
};

#endif // D2_DEFINED_D2WinListEntries
D2_PACKED_BEGIN struct __attribute__((packed)) D2WinList {
    D2ControlStrc sControl;
    D2WinListEntries sEntriesControl; // D2WinList's own state: font type, font table value, item count, visible rows, widest text, entry chain, selected entry
}; D2_PACKED_END
