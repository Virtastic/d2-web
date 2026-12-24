#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Drlg/D2DrlgGridStrc.h"

// Forward declarations
struct D2DrlgCoordsStrc;
struct D2DrlgLevelStrc;
struct D2DrlgOrthStrc;
struct D2DrlgStrc;
struct D2DrlgTileDataStrc;
struct D2PoolManagerStrc;
struct D2PresetUnitStrc;
struct D2RoomExStrc;
struct D2RoomStrc;
struct D2UnitStrc;
typedef uint32_t eD2LevelId;
typedef uint32_t eD2UnitType;
typedef uint32_t eDrlgDirection;

struct D2LvlWarpTxt;

#ifndef D2_DEFINED_D2DrlgOutdoorRoomStrc
#define D2_DEFINED_D2DrlgOutdoorRoomStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgOutdoorRoomStrc {
    D2DrlgGridStrc pOrientationGrid; // Orientation/shadow grid for outdoor tiles
    D2DrlgGridStrc pWallGrid; // Wall grid for outdoor tiles
    D2DrlgGridStrc pFloorGrid; // Floor grid for outdoor tiles
    D2DrlgGridStrc pCellGrid; // Cell/shadow grid for outdoor tiles
    uint8_t * pVertex; // struct D2DrlgVertexStrc* - vertex linked list for path/border
    int dwFlags; // Outdoor room flags (bit 0x80 = border)
    int dwFlagsEx; // Extended outdoor room flags
    int field_5C; // Unknown
    int field_60; // Unknown
    int nSubType; // SubType from LevelDefs.txt
    int nSubTheme; // SubTheme from LevelDefs.txt
    int nSubThemePicked; // Random subtheme variant picked (0-31)
}; D2_PACKED_END

#endif // D2_DEFINED_D2DrlgOutdoorRoomStrc
#ifndef D2_DEFINED_D2DrlgRoomExRoomTileNodeStrc
#define D2_DEFINED_D2DrlgRoomExRoomTileNodeStrc
struct D2DrlgRoomExRoomTileNodeStrc {
    struct D2RoomExStrc * pRoomEx; // room on the other side of the warp; sAllocRoomTile stores the linked room, GetWarpDestinationRoom follows it
    struct D2DrlgRoomExRoomTileNodeStrc * pRoomTileNext;
    BOOL bEnabled; // AllocRoomTile sets 1; GetShadows returns no warp record while 0
    struct D2DrlgTileDataStrc * pTileListSetOnSelect; // tile list (linked via D2DrlgTileDataStrc.pNext) whose nFlags bit 8 UpdateWarpRoomExSelect sets
    struct D2LvlWarpTxt * pLvlWarpTxt; // struct D2LvlWarpTxt* for the currently-selected warp tile
    struct D2DrlgTileDataStrc * pTileListClearedOnSelect; // tile list whose nFlags bit 8 UpdateWarpRoomExSelect clears
};

#endif // D2_DEFINED_D2DrlgRoomExRoomTileNodeStrc
#ifndef D2_DEFINED_D2LvlWarpTxt
#define D2_DEFINED_D2LvlWarpTxt
struct D2LvlWarpTxt {
    int Id;
    int SelectX;
    int SelectY;
    int SelectDX;
    int SelectDY;
    int ExitWalkX;
    int ExitWalkY;
    int OffsetX;
    int OffsetY;
    int LitVersion;
    int Tiles;
    int Direction;
};

#endif // D2_DEFINED_D2LvlWarpTxt
namespace D2Common::Drlg::DrlgRoom {

// Find destination room via warp tile
// links: scan src room's tile grid for a tile whose shadow level id matches eLevel, then follow its room link
// and locate the reverse link tile to fetch orth pointer and destination RoomEx. Initializes destination room
// on demand.
struct D2RoomStrc * __fastcall GetWarpDestinationRoom(struct D2RoomExStrc * pRoomEx, eD2LevelId eLevel, int * ppOrth, struct D2LvlWarpTxt * * ppRoomEx);
void __fastcall SetAllWarpTilesSelectValue(struct D2RoomExStrc * pRoomEx, BOOL nSelectValue);
void __fastcall UpdateWarpRoomExSelect(struct D2RoomExStrc * pRoomEx, eD2LevelId eLevel);
void __fastcall UpdateWarpRoomExDeselect(struct D2RoomExStrc * pRoomEx, eD2LevelId eLevel);
struct D2RoomExStrc * __thiscall GetRandomPresetSpawnPoint(struct D2DrlgLevelStrc * pLevel, int32_t nSpawnType, int * pnOutX, int * pnOutY);
struct D2RoomExStrc * __thiscall GetRoomAtLevelCenterOffset(struct D2DrlgLevelStrc * pLevel, int32_t nOffsetX, int32_t nOffsetY);
// Returns warp-id array for a level. Prefer pDrlg->pWarpsInfo override list; otherwise use LevelDefs.txt Warp[]. Halts if warps list exists but lacks terminator.
int * __fastcall GetWarpsIdIfExists(struct D2DrlgStrc * pDrlg, eD2LevelId eLevel);
// Fetches warp-id array for level and calls LvlWarpInit(warpId, nDirection).
struct D2LvlWarpTxt * __fastcall GetWarpsIdIfExistsAndInit(struct D2DrlgLevelStrc * pLevel, uint8_t nIdIndex, uint8_t nDirection);
// Returns the D2LvlWarpTxt record of the warp node whose Id matches the warp unit's class id, or NULL if the node is disabled.
struct D2LvlWarpTxt * __fastcall GetLvlWarpTxtForWarpUnit(struct D2RoomExStrc * pRoomEx, struct D2UnitStrc * pUnit);
struct D2RoomStrc * __fastcall FindSpawnLocationInLevel(struct D2DrlgStrc * pDrlg, eD2LevelId eLevel, int32_t nSpawnTypeOrMode, int * pX, int * pY);
// Allocates and initializes a new D2RoomExStrc for the given level with the specified preset type.
struct D2RoomExStrc * __fastcall AllocRoomEx(struct D2DrlgLevelStrc * pLevel, int nPresetType);
void __fastcall FreeDrlgRoomEx(struct D2RoomExStrc * pRoomEx, int32_t nUnused, uint32_t eFlags);
void __fastcall FreeDrlgRoomTile(struct D2PoolManagerStrc * pMemory, struct D2RoomExStrc * pRoomEx);
void __fastcall FreeRoomData(struct D2PoolManagerStrc * pMemory, struct D2DrlgOrthStrc * pDrlgRoomData);
void __fastcall AllocNodesFromRoomExToRoomEx(struct D2RoomExStrc * pRoomEx, struct D2RoomExStrc * pDrlgRoomEx2, int32_t neDrlgDirection);
// Creates bidirectional D2DrlgOrthStrc links between two rooms. Allocates A->B with eDirection, then B->A with the opposite direction ((eDirection-2) & 3).
void __fastcall AllocNodesForBothRoomEx(struct D2RoomExStrc * pRoomExA, struct D2RoomExStrc * pRoomExB, int32_t eDirection);
// Finds and removes a D2DrlgOrthStrc node from pRoomEx->pOrth linked list that has nType==1 and points to pDrlgRoomExTarget. Frees the removed node.
void __fastcall FreeOrthToRoomEx(struct D2PoolManagerStrc * pMemory, struct D2RoomExStrc * pRoomEx, struct D2RoomExStrc * pDrlgRoomExTarget);
void __fastcall AllocDrlgOrth(struct D2DrlgOrthStrc * * pRoomEx, struct D2DrlgLevelStrc * pLevel, eDrlgDirection neDrlgDirection, BOOL bIsDrlgTypePresetArea);
BOOL __fastcall IsWithinDistance(struct D2DrlgCoordsStrc * pCoords, struct D2DrlgCoordsStrc * pCoords2, int32_t nSize, int * nX, int * nY);
int __fastcall CoordsWithinDistance(struct D2DrlgCoordsStrc * pCoords1, struct D2DrlgCoordsStrc * pCoords2, int32_t nDistance);
BOOL __fastcall IsAdjacentOrOverlapping(struct D2DrlgCoordsStrc * pDrlgCoords, struct D2DrlgCoordsStrc * pCoordinatesAndSizeB, int32_t nMaxDist);
BOOL __fastcall IsRoomClearOfOthers(struct D2DrlgLevelStrc * pLevel, struct D2RoomExStrc * pRoomEx, struct D2RoomExStrc * pDrlgRoomEx2, int32_t nDistance);
void __fastcall AddRoomExToLevel(struct D2DrlgLevelStrc * pLevelData, struct D2RoomExStrc * pRoomEx);
BOOL __fastcall AreXYInsideCoordinates(struct D2DrlgCoordsStrc * pDrlgCoords, int32_t nX, int32_t nY);
uint32_t __fastcall IsPointInside(struct D2DrlgCoordsStrc * pDrlgCoords, int32_t nX, int32_t nY);
uint32_t __fastcall CheckWorldCoordsInRoomBounds(struct D2DrlgCoordsStrc * pRoomCoords, int32_t nWorldX, int32_t nWorldY);
uint32_t __fastcall CheckLOSDraw(struct D2RoomExStrc * pRoomEx);
uint32_t __fastcall IsPresetWithOutdoorBorder(struct D2RoomExStrc * pRoomEx);
uint32_t __fastcall GetWaypointFlags(struct D2RoomExStrc * pRoomEx);
eD2LevelId __fastcall GetLevelId(struct D2RoomExStrc * pRoomEx);
eD2LevelId __fastcall GetWarpDestinationLevel(struct D2RoomExStrc * pRoomEx, eD2LevelId eLevel);
eD2LevelId __fastcall GetLevelIdFromPopulatedRoomEx(struct D2RoomExStrc * pRoomEx);
BOOL __fastcall HasWaypoint(struct D2RoomExStrc * pRoomEx);
char * __fastcall GetPickedLevelPrestFilePathFromRoomEx(struct D2RoomExStrc * pRoomEx);
int32_t __fastcall GetRoomsNearCount(struct D2RoomExStrc * pRoomEx);
int32_t __fastcall GetRealRoomsNearCount(struct D2RoomExStrc * pRoomEx, struct D2RoomStrc * * ppRoomList);
// Allocates a D2PresetUnitStrc, initializes fields, and optionally links it into pRoomEx->pPresetUnit list.
struct D2PresetUnitStrc * __fastcall AllocPresetUnit(struct D2RoomExStrc * pRoomEx, struct D2PoolManagerStrc * pMemory, eD2UnitType eUnitType, int32_t nMonStatsId, BOOL bUseMonStatsMaybe, int32_t nPosX, int32_t nPosY);
struct D2PresetUnitStrc * __fastcall GetPresetUnits(struct D2RoomExStrc * pRoomEx);
void __fastcall SetRoom(struct D2RoomExStrc * pRoomEx, struct D2RoomStrc * pRoom);
void __fastcall GetRGBIntensityFromRoomEx(struct D2RoomExStrc * pRoomEx, char * nIntensity, char * nRed, char * nGreen, char * nBlue);
int __fastcall GetDrlgTypeFromRoomEx(struct D2RoomExStrc * pRoomEx);
// Retrieves the Vis array from the level definitions for the given level ID. Returns pointer to 8-entry vis array.
int * __fastcall GetVisArrayFromLevelId(struct D2DrlgStrc * pDrlg, eD2LevelId eLevelId);
struct D2DrlgStrc * __fastcall GetDrlgFromRoomEx(struct D2RoomExStrc * pRoomEx);
void __fastcall FreeDrlgRoomEx2(struct D2RoomExStrc * pRoomEx);
void __fastcall InitNearRoomsAndVisTiles(struct D2PoolManagerStrc * pMemory, struct D2RoomExStrc * pRoomEx);
// 11 internal functions (defined in .cpp)

} // namespace D2Common::Drlg::DrlgRoom