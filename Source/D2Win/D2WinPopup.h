#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/D2ControlStrc.h"

// Forward declarations
#ifndef D2_DEFINED_FN_pfnVoidNoArgCallback
#define D2_DEFINED_FN_pfnVoidNoArgCallback
typedef void (__stdcall *pfnVoidNoArgCallback)();
#endif

#ifndef D2_DEFINED_D2WinPopupEntry
#define D2_DEFINED_D2WinPopupEntry
D2_PACKED_BEGIN struct __attribute__((packed)) D2WinPopupEntry {
    uint16_t wszText[64];
    void (__stdcall *pfnOnClick)(); // called with no arguments by HandleClick
}; D2_PACKED_END

#endif // D2_DEFINED_D2WinPopupEntry
D2_PACKED_BEGIN struct __attribute__((packed)) D2WinPopup {
    D2ControlStrc sControl;
    int nMessageCount;
    D2WinPopupEntry wszMessages[8]; // 8 entries of 0x84 bytes (AddMessage copies 0x21 dwords, at most 8)
    BOOL bCentered;
}; D2_PACKED_END
