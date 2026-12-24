#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2RoomCoordListStrc;
struct D2RoomStrc;
struct SGAMEDATA;
typedef uint32_t eD2MonsterAnimMode;

#ifndef D2_DEFINED_D2UnknownCreateMonsterStrc
#define D2_DEFINED_D2UnknownCreateMonsterStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2UnknownCreateMonsterStrc {
    struct SGAMEDATA * pGame;
    struct D2RoomStrc * pRoom;
    struct D2RoomCoordListStrc * pCoordList;
    int32_t nClassId;
    eD2MonsterAnimMode eMode;
    int nGUID;
    int nX;
    int nY;
    int32_t nSpawnRadius;
    int16_t nFlags;
}; D2_PACKED_END

#endif // D2_DEFINED_D2UnknownCreateMonsterStrc