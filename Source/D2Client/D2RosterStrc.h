#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2PlayerListSubStrc;
struct D2RosterLinkListStrc;
typedef uint32_t eD2LevelId;

#ifndef D2_DEFINED_D2PlayerListStrc
#define D2_DEFINED_D2PlayerListStrc
struct D2PlayerListStrc {
    struct D2PlayerListSubStrc * pEntry;
};

#endif // D2_DEFINED_D2PlayerListStrc
#ifndef D2_DEFINED_D2RosterStrc
#define D2_DEFINED_D2RosterStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2RosterStrc {
    char szRosterName[16];
    int nRosterGUID;
    int nHpPercent;
    int nArenaScore; // Arena PvP score, set via packet 0x65, displayed by DrawArenaKillCount at (600,25)
    int nCharType;
    uint16_t nUnitLevel;
    uint16_t nPartyId;
    eD2LevelId eLevelId;
    int nX;
    int nY;
    uint32_t nPartyState;
    struct D2PlayerListStrc * pPlayerList;
    struct D2RosterLinkListStrc * pRosterLinkList;
    int nPortalGUID1;
    eD2LevelId nPortalGUID2;
    short nGuildFlags;
    char szGuildTag[4]; // Guild tag (4 chars max)
    char szGuildName[28]; // Guild name (28 chars max)
    char pRosterName[26]; // Formatted display name with guild tag
    struct D2RosterStrc * pNext;
}; D2_PACKED_END

#endif // D2_DEFINED_D2RosterStrc