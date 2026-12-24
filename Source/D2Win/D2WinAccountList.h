#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/D2ControlStrc.h"

// Forward declarations
struct D2WinAccountListEntry;

D2_PACKED_BEGIN struct __attribute__((packed)) D2WinAccountList {
    D2ControlStrc sControl;
    struct D2WinAccountListEntry * pFirstEntry; // entry chain head (AddAccount pushes at the head)
    struct D2WinAccountListEntry * pSelectedEntry; // entry under the last click (Push), highlighted by Draw
    int nTopIndex; // first drawn entry; Draw shows 24 entries from it in 6 columns of 0x78 px
    int32_t nUserData; // ctor argument nUserData; not read by the D2WinAccountList code
    int32_t nFontId; // SetAndReturnLastFont(nFontId) in Draw; pdwFontData[0] or 1
    int32_t nFontData1; // pdwFontData[1] or 0; not read by the D2WinAccountList code
}; D2_PACKED_END
