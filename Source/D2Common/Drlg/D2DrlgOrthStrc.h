#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgCoordsStrc;
struct D2DrlgLevelStrc;
struct D2RoomExStrc;

#ifndef D2_DEFINED_D2DrlgOrthLinkUnion
#define D2_DEFINED_D2DrlgOrthLinkUnion
union D2DrlgOrthLinkUnion {
    operator uintptr_t() const { return *reinterpret_cast<const uintptr_t*>(this); }

    struct D2RoomExStrc * pRoomEx; // nType==1: linked room
    struct D2DrlgLevelStrc * pLevel; // nType==0: linked level
};

#endif // D2_DEFINED_D2DrlgOrthLinkUnion
#ifndef D2_DEFINED_D2DrlgOrthStrc
#define D2_DEFINED_D2DrlgOrthStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgOrthStrc {
    D2DrlgOrthLinkUnion pLink; // Linked level (nType==0) or room (nType==1)
    eDrlgDirection neDrlgDirection;
    int bIsDrlgTypePresetArea; // BOOL: whether linked level/room is a preset area
    int nType; // 0=level link (pRoomEx is struct D2DrlgLevelStrc*), 1=room link (pRoomEx is struct D2RoomExStrc*)
    struct D2DrlgCoordsStrc * psCoordinatesAndSize; // Points to sCoordinatesAndSize of linked level or sCoords of linked room
    struct D2DrlgOrthStrc * pNext; // Next node in linked list
}; D2_PACKED_END

#endif // D2_DEFINED_D2DrlgOrthStrc