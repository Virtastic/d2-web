#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Drlg/Preset.h"

#ifndef D2_DEFINED_D2RoomCoordListStrc
#define D2_DEFINED_D2RoomCoordListStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2RoomCoordListStrc {
    RECT pBox;
    RECT pRect;
    BOOL bNode;
    BOOL nRoomActive;
    int nIndex;
    struct D2RoomCoordListStrc * pNext;
}; D2_PACKED_END

#endif // D2_DEFINED_D2RoomCoordListStrc