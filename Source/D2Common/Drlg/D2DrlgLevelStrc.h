#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/D2SeedStrc.h"
#include "Source/D2Common/Drlg/D2DrlgCoordsStrc.h"

// Forward declarations
struct D2DrlgLevelDataPresetArea;
struct D2DrlgLevelDataWildernessLevel;
struct D2DrlgLevelLinkNodeStrc;
struct D2DrlgMapStrc;
struct D2DrlgStrc;
struct D2LvlMazeTxt;
struct D2RoomExStrc;

#ifndef D2_DEFINED_D2DrlgLevelDataUnion
#define D2_DEFINED_D2DrlgLevelDataUnion
union D2DrlgLevelDataUnion {
    operator uintptr_t() const { return *reinterpret_cast<const uintptr_t*>(this); }

    struct D2LvlMazeTxt * pTxtLvlMaze; // when DRLG Type is DRLGTYPE_RandomMaze
    struct D2DrlgLevelDataPresetArea * pDrlgLevelPresetData; // when DRLG Type is DRLGTYPE_PresetArea
    struct D2DrlgLevelDataWildernessLevel * pDrlgLevelOutdoorsData; // when DRLG Type is DRLGTYPE_WildernessLevel
};

#endif // D2_DEFINED_D2DrlgLevelDataUnion
#ifndef D2_DEFINED_D2DrlgLevelWarpCoordinatesStrc
#define D2_DEFINED_D2DrlgLevelWarpCoordinatesStrc
struct D2DrlgLevelWarpCoordinatesStrc {
    int32_t anX[9];
    int32_t anY[9];
    int32_t nEntriesCount;
};

#endif // D2_DEFINED_D2DrlgLevelWarpCoordinatesStrc
#ifndef D2_DEFINED_D2DrlgSpawnPointStrc
#define D2_DEFINED_D2DrlgSpawnPointStrc
struct D2DrlgSpawnPointStrc {
    int nX;
    int nY;
    int nSpawnType;
};

#endif // D2_DEFINED_D2DrlgSpawnPointStrc
#ifndef D2_DEFINED_D2DrlgLevelStrc
#define D2_DEFINED_D2DrlgLevelStrc
#pragma pack(push, 1)
struct D2DrlgLevelStrc {
    int eDrlgType;
    uint32_t dwFlags;
    int nRoomExCount;
    uint32_t nActiveCount;
    struct D2RoomExStrc * pRoomExFirst;
    D2DrlgLevelDataUnion pDrlgLevelData; // Union: struct D2LvlMazeTxt* (maze), struct D2DrlgLevelDataPresetArea* (preset), struct D2DrlgLevelDataWildernessLevel* (wilderness)
    uint32_t nUnknown_018;
    D2DrlgCoordsStrc sCoordinatesAndSize;
    D2DrlgSpawnPointStrc aSpawnPoints[32]; // D2DrlgSpawnPointStrc[32] - 32 spawn points, 12 bytes each = 384 total
    struct D2DrlgLevelStrc * pLevelNext;
    struct D2DrlgMapStrc * pDrlgMapFirst; // Head of linked list of DrlgMap entries for this level
    struct D2DrlgStrc * pDrlg;
    uint32_t nSpecialPresetCellCount;
    void * pAutomapEx;
    int nLevelType;
    D2SeedStrc sSeed;
    struct D2DrlgLevelLinkNodeStrc * pLevelLinkNodeFirst; // Head of linked list of level link nodes. Freed in sFreeLevelSubStructs (Drlg.cpp line 0xC5). Node has pNext.
    int eD2LevelId;
    int dwInactiveFrames;
    int nSpawnPointCount;
    int nLastRoomExCoordsIndex;
    D2DrlgLevelWarpCoordinatesStrc sWarpCoordinates; // Warp coordinate data: 9 X coords, 9 Y coords, and entry count. Accessed via GetWarpCoordinatesFromRoomEx returning pLevel
    int * pRoomExStateFlags;
};
#pragma pack(pop)

#endif // D2_DEFINED_D2DrlgLevelStrc