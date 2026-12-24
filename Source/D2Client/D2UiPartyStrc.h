#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct DC6;
typedef uint32_t eD2LevelId;

#ifndef D2_DEFINED_D2UiPartyBoxStrc
#define D2_DEFINED_D2UiPartyBoxStrc
struct D2UiPartyBoxStrc {
    int bIsPartyButton; // 1=party join button (wide, 0x35px), 0=checkbox button (0x14px)
    int nX;
    int nY;
    struct DC6 * pDC6;
    int nIndexDC6;
    int nButtonType; // 0=party, 1=hostile, 2=loot, 3=listen, 4=mute
    int bIsActive; // Current toggle state (party joined / flag active)
    int bIsPressed; // Set to 1 on click, cleared after processing
};

#endif // D2_DEFINED_D2UiPartyBoxStrc
#ifndef D2_DEFINED_D2UiPartyStrc
#define D2_DEFINED_D2UiPartyStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2UiPartyStrc {
    D2UiPartyBoxStrc pPartyButtons[5];
    char szPlayerName[25]; // UTF-8 player name from GetRosterName, max 15 chars + null + padding to 0xB9
    int nCharType; // Character class index (0=Amazon...6=Druid)
    int nCharLevel;
    eD2LevelId eLevelId;
    int nRosterGUID; // From GetRosterGUID(pRoster), written by SetupPartyButtons
    int nScreenY; // Panel Y position = nPositionY + 0xd, written by SetupPartyButtons
    struct D2UiPartyStrc * pNext;
}; D2_PACKED_END

#endif // D2_DEFINED_D2UiPartyStrc