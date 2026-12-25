#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2CoordStrc;
struct D2DrlgActStrc;
struct D2DrlgCoordsStrc;
struct D2DrlgDeleteStrc;
struct D2DrlgEnvironmentStrc;
struct D2DrlgLevelWarpCoordinatesStrc;
struct D2DrlgRoomCoordsStrc;
struct D2DrlgStrc;
struct D2DrlgTileDataStrc;
struct D2LvlWarpTxt;
struct D2PoolManagerStrc;
struct D2PresetUnitStrc;
struct D2RoomCollisionGridStrc;
struct D2RoomCoordListStrc;
struct D2RoomExStrc;
struct D2RoomStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2UnitType;
#ifndef D2_DEFINED_FN_ACTCALLBACKFN
#define D2_DEFINED_FN_ACTCALLBACKFN
typedef void (__fastcall *ACTCALLBACKFN)(struct D2RoomStrc * pRoom);
#endif
#ifndef D2_DEFINED_FN_ROOMCALLBACKFN
#define D2_DEFINED_FN_ROOMCALLBACKFN
typedef BOOL (__stdcall *ROOMCALLBACKFN)(struct D2RoomStrc * pRoom, void * pArgs);
#endif
#ifndef D2_DEFINED_FN_fAutoMap
#define D2_DEFINED_FN_fAutoMap
typedef void (__stdcall *fAutoMap)(struct D2RoomStrc * pDrlgRoomEx);
#endif
#ifndef D2_DEFINED_FN_fTownAutoMap
#define D2_DEFINED_FN_fTownAutoMap
typedef void (__stdcall *fTownAutoMap)(eD2LevelId eD2LevelId, int FileIndex, int nCenterX, int nCenterY);
#endif

#ifndef D2_DEFINED_D2DrlgRoomTilesStrc
#define D2_DEFINED_D2DrlgRoomTilesStrc
struct D2DrlgRoomTilesStrc {
    struct D2DrlgTileDataStrc * pWallTiles; // Wall tile data array (each element 0x30 bytes)
    int nWallTilesCount; // Number of wall tiles allocated
    struct D2DrlgTileDataStrc * pFloorTiles; // Floor tile data array (each element 0x30 bytes)
    int nFloorTilesCount; // Number of floor tiles allocated
    struct D2DrlgTileDataStrc * pRoofTiles; // Roof/shadow tile data array (each element 0x30 bytes)
    int nRoofTilesCount; // Number of roof tiles allocated
};

#endif // D2_DEFINED_D2DrlgRoomTilesStrc
namespace D2Common::DUNGEON::Dungeon {

// Allocates D2DrlgActStrc, fills core fields, allocates DRLG act misc (server/client path), allocates environment, and initializes tile cache.
struct D2DrlgActStrc * __stdcall AllocAct(BYTE nActNo, int32_t dwInitSeed, BOOL bClientSide, ::SGAMEDATA * pGame, BYTE nDifficulty, struct D2PoolManagerStrc * pMemory, eD2LevelId eLevel, fAutoMap pfAutoMap, fTownAutoMap pfTownAutoMap);
struct D2UnitStrc * __stdcall TakeStairsInternal(struct D2RoomStrc * pRoom, eD2LevelId eLevelId, struct D2LvlWarpTxt * * ppRoomEx);
// Returns the D2LvlWarpTxt record of the warp node whose Id matches the warp unit's class id, or NULL if the node is disabled.
struct D2LvlWarpTxt * __stdcall GetLvlWarpTxtForWarpUnit(struct D2RoomStrc * pRoom, struct D2UnitStrc * pUnit);
struct D2DrlgTileDataStrc * __stdcall DrlgRoomGetFloorTilesFromRoom(struct D2RoomStrc * pRoom, int * pFloorCount);
struct D2DrlgTileDataStrc * __stdcall DrlgRoomGetWallTilesFromRoom(struct D2RoomStrc * pRoom, int * pWallCount);
struct D2DrlgTileDataStrc * __stdcall DrlgRoomGetRoofTilesFromRoom(struct D2RoomStrc * pRoom, int * pRoofCount);
struct D2DrlgTileDataStrc * __stdcall GetTileDataFromAct(struct D2DrlgActStrc * pDrlgAct);
void __stdcall DrlgRoomGetRoomCoordinates(struct D2RoomStrc * pRoom, struct D2DrlgRoomCoordsStrc * pCoords);
void __stdcall DrlgRoomGetAdjacentRoomsList(struct D2RoomStrc * pRoom, struct D2RoomStrc * * * pppRoomList, int * pNumRooms);
void __stdcall CallRoomCallback(struct D2RoomStrc * pRoom, ROOMCALLBACKFN pfnRoomCallback, void * pArgs);
int32_t * __stdcall DrlgRoomGetMinimapRect(struct D2RoomStrc * pRoom, int32_t * pRect);
void __stdcall GetRGBIntensityFromRoom(struct D2RoomStrc * pRoom, char * nIntensity, char * nRed, char * nGreen, char * nBlue);
struct D2RoomStrc * __stdcall FindRoomBySubtileCoordinates(struct D2DrlgActStrc * pDrlgAct, int32_t nX, int32_t nY);
struct D2RoomStrc * __stdcall FindActSpawnLocation(struct D2DrlgActStrc * pDrlgAct, eD2LevelId eLevel, int32_t nSpawnTypeOrMode, int * pX, int * pY);
struct D2UnitStrc * __stdcall DrlgRoomGetFirstUnitInRoom(struct D2RoomStrc * pRoom);
void __stdcall DrlgRoomIncreaseAlliedCount(struct D2RoomStrc * pRoom);
void __stdcall DrlgRoomDecreaseAlliedCount(struct D2RoomStrc * pRoom);
struct D2PresetUnitStrc * __stdcall GetPresetUnitsFromRoom(struct D2RoomStrc * pRoom);
void __stdcall AddRoomData(struct D2DrlgActStrc * pDrlgAct, eD2LevelId eLevel, int32_t nX, int32_t nY, struct D2RoomStrc * pRoomCache);
void __stdcall RemoveRoomData(struct D2DrlgActStrc * pDrlgAct, eD2LevelId eLevel, int32_t nX, int32_t nY, struct D2RoomStrc * pRoom);
// Extracts RoomEx pointers from two D2RoomStrc and calls DrlgRoomExSwapActiveRoomEx. Used when a client transitions between rooms to swap active room data.
void __stdcall DrlgRoomSwapRoomDataForRoomEx(struct D2RoomStrc * pRoom, struct D2RoomStrc * pRoom2);
// Tail-calls DrlgRoomExGetRoomByCoords (D2RoomStrc*) as its final statement, dropping the result.
struct D2RoomStrc * __stdcall DrlgRoomGetRoomFromActAndCoord(struct D2DrlgActStrc * pDrlgAct, int32_t nX, int32_t nY);
struct D2RoomStrc * __stdcall DrlgRoomGetRoomFromAct(struct D2DrlgActStrc * pDrlgAct);
eD2LevelId __stdcall DrlgRoomGetLevelIdFromRoom(struct D2RoomStrc * pRoom);
eD2LevelId __stdcall GetWarpDestinationLevel(struct D2RoomStrc * pRoom, eD2LevelId eLevel);
eD2LevelId __stdcall GetLevelIdFromPopulatedRoom(struct D2RoomStrc * pRoom);
BOOL __stdcall HasWaypoint(struct D2RoomStrc * pRoom);
void __stdcall AllocDrlgDelete(struct D2RoomStrc * pRoom, eD2UnitType eUnitType, int32_t nUnitGUID);
void __stdcall DrlgRoomFreeDrlgDelete(struct D2RoomStrc * pRoom);
struct D2DrlgDeleteStrc * __stdcall GetDrlgDeleteFromRoom(struct D2RoomStrc * pRoom);
BOOL __stdcall DrlgRoomTestRoomCanUntile(struct D2DrlgActStrc * pDrlgAct, struct D2RoomStrc * pRoom);
BOOL __stdcall DrlgRoomAreAllNearRoomsActive(struct D2RoomStrc * pRoom);
int32_t __stdcall DrlgRoomIsUnitInactiveProcessed(struct D2RoomStrc * pRoom);
void __stdcall DrlgRoomSetUnitInactiveProcessed(struct D2RoomStrc * pRoom, BOOL bSet);
void __stdcall DrlgRoomAddClientToRoom(struct D2RoomStrc * pRoom, struct D2ClientStrc * nClientId);
void __stdcall DrlgRoomRemoveClientFromRoom(struct D2RoomStrc * pRoom, struct D2ClientStrc * nClientId);
int32_t __stdcall DrlgRoomGetIdleTicks(struct D2RoomStrc * pRoom);
void __stdcall DrlgRoomRemoveRoomFromAct(struct D2DrlgActStrc * pDrlgAct, struct D2RoomStrc * pRoom);
void __stdcall DrlgRoomSwapActiveRoomExBetweenLevels(struct D2RoomStrc * pRoom, struct D2RoomStrc * pRoom2);
void __stdcall FreeDungeons(struct D2DrlgActStrc * pDrlgAct);
// Tail-calls CheckLOSDraw (uint32_t) as its final statement, dropping the result. The null-pRoom early-out has no computed value (don't-care on that path only).
uint32_t __stdcall DrlgRoomCheckLOSDraw(struct D2RoomStrc * pRoom);
struct D2DrlgStrc * __stdcall GetDrlgFromAct(struct D2DrlgActStrc * pDrlgAct);
int32_t __stdcall GetInitSeedFromAct(struct D2DrlgActStrc * pDrlgAct);
struct D2RoomExStrc * __fastcall GetRoomExFromRoom(struct D2RoomStrc * pRoom);
BOOL __stdcall IsTownLevelId(int32_t nLevelId);
BOOL __stdcall DrlgRoomIsRoomInTown(struct D2RoomStrc * pRoom);
int32_t __stdcall ReturnFalseForRoom(struct D2RoomStrc * pRoom);
eD2LevelId __stdcall GetTownLevelIdFromActNo(uint8_t nAct);
BOOL __stdcall DrlgRoomHasOutdoorBorder(struct D2RoomStrc * pRoom);
int32_t __stdcall GetNumberOfPopulatedRoomsInLevel(struct D2DrlgActStrc * pDrlgAct, eD2LevelId eLevel);
struct D2DrlgLevelWarpCoordinatesStrc * __stdcall GetWarpCoordinatesFromRoom(struct D2RoomStrc * pRoom);
void __stdcall UpdateWarpRoomSelect(struct D2RoomStrc * pRoom, eD2LevelId eLevel);
void __stdcall UpdateWarpRoomDeselect(struct D2RoomStrc * pRoom, eD2LevelId eLevel);
void __stdcall UpdatePops(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, BOOL bOtherRoom);
struct D2RoomCoordListStrc * __stdcall DrlgRoomGetCoordListFromSubtilePos(struct D2RoomStrc * pRoom, int32_t nSubtileX, int32_t nSubtileY);
struct D2RoomCoordListStrc * __stdcall GetCoordList(struct D2RoomStrc * pRoom);
int32_t __stdcall GetPortalFlagFromLevelId(eD2LevelId eLevel);
eD2LevelId __stdcall GetTownLevelIdFromAct(struct D2DrlgActStrc * pDrlgAct);
eD2LevelId __stdcall GetHoradricStaffTombLevelId(struct D2DrlgActStrc * pDrlgAct);
void __stdcall ToggleHasPortalFlagRoom(struct D2RoomStrc * pRoom, BOOL bReset);
void __stdcall AnimateTiles(struct D2RoomStrc * pRoom);
void __stdcall InitRoomTileAnimation(struct D2DrlgActStrc * pDrlgAct, struct D2RoomStrc * pRoom, struct D2RoomStrc * pRoom2);
void __stdcall SetActCallbackFunc(struct D2DrlgActStrc * pDrlgAct, ::ACTCALLBACKFN pFunc);
void __stdcall SaveKilledUnitGUID(struct D2RoomStrc * pRoom, int32_t nUnitGUID);
void __stdcall FreeAct(struct D2DrlgActStrc * pDrlgAct);
struct D2RoomStrc * __stdcall SpawnUnit(struct D2DrlgActStrc * pDrlgAct, eD2LevelId eLevel, int32_t nSpawnTypeOrMode, int * pnSpawnX, int * pnSpawnY, uint32_t nUnitSize);
int32_t __stdcall GetGridIndex(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY);
void __stdcall DrlgRoomExUpdateClientRoomExActivation(struct D2DrlgStrc * pDrlg);
struct D2RoomExStrc * __fastcall GetRoomExFromRoom2(struct D2RoomStrc * pRoom);
struct D2PoolManagerStrc * __fastcall GetMemPoolFromAct(struct D2DrlgActStrc * pDrlgAct);
// Sets warp tile selection state on a room's RoomEx warp tile list. Wraps SetAllWarpTilesSelectValue after null check.
void __stdcall DrlgRoomSetWarpTileSelect(struct D2RoomStrc * pRoom, BOOL bSelect);
// Allocates and zero-initializes a D2RoomStrc from the server memory pool.
struct D2RoomStrc * __fastcall DrlgRoomAllocRoomStrc(struct D2PoolManagerStrc * pMemory);
struct D2RoomStrc * __fastcall AllocRoom(struct D2DrlgActStrc * pDrlgAct, struct D2RoomExStrc * pRoomEx, struct D2DrlgRoomCoordsStrc * pDrlgCoords, struct D2DrlgRoomTilesStrc * pRoomTiles, int32_t nInitSeed, int32_t eFlags);
uint32_t __stdcall DoRoomsTouchOrOverlap(struct D2RoomStrc * pRoom, struct D2RoomStrc * pRoom2);
BOOL __stdcall AreTileCoordinatesInsideRoom(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY);
int32_t __stdcall DrlgRoomGetRoomShape(struct D2RoomStrc * pRoom, int32_t nMode);
struct D2RoomStrc * __stdcall FindRoomByTileCoordinates(struct D2DrlgActStrc * pDrlgAct, int32_t nX, int32_t nY);
struct D2RoomStrc * __stdcall GetAdjacentRoomByCoordinates(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY);
void __stdcall GetSubtileRect(struct D2RoomStrc * pRoom, RECT * pRect);
BOOL __fastcall AreSubtileCoordinatesInsideRoom(struct D2DrlgCoordsStrc * pDrlgCoords, int32_t nX, int32_t nY);
int32_t __stdcall GetAlliedCountFromRoom(struct D2RoomStrc * pRoom);
struct D2UnitStrc * * __fastcall DrlgRoomGetUnitListFromRoom(struct D2RoomStrc * pRoom);
struct D2UnitStrc * * __fastcall DrlgRoomGetUnitUpdateListFromRoom(struct D2RoomStrc * pRoom, BOOL bUpdate);
struct D2RoomCollisionGridStrc * __fastcall DrlgRoomGetCollisionGridFromRoom(struct D2RoomStrc * pRoom);
void __fastcall DrlgRoomSetCollisionGridInRoom(struct D2RoomStrc * pRoom, struct D2RoomCollisionGridStrc * pCollisionMap);
char * __stdcall GetPickedLevelPrestFilePathFromRoom(struct D2RoomStrc * pRoom);
// Gets the current ActMiscSubA0 data from a DrlgAct's Drlg pointer. Wrapper around DrlgRoomExGetCurrentSubA0 with null check.
struct D2RoomStrc * __stdcall DrlgRoomGetActMiscSubA0FromAct(struct D2DrlgActStrc * pDrlgAct);
// Gets ActMiscSubA0 data for a specific room by extracting pRoomEx from pRoom and calling DrlgRoomExGetSubA0ForRoom.
struct D2RoomStrc * __stdcall DrlgRoomGetActMiscSubA0FromRoom(struct D2DrlgActStrc * pDrlgAct, struct D2RoomStrc * pRoom);
uint32_t __stdcall Is0x44Above2(struct D2RoomStrc * pRoom);
// Checks whether room2's client list contains any client ID not present in room1's list. Returns 1 if a unique client is found, 0 otherwise.
BOOL __fastcall DrlgRoomHasUniqueClient(struct D2RoomStrc * pRoom1, struct D2RoomStrc * pRoom2);
void __fastcall FreeRoom(struct D2PoolManagerStrc * pMemory, struct D2RoomStrc * pRoom);
// Sets pRoom->pRoomTiles to NULL; halts on NULL.
void __fastcall ClearRoomTiles(struct D2RoomStrc * pRoom);
struct D2DrlgEnvironmentStrc * __fastcall DrlgEnvGetEnvironmentFromAct(struct D2DrlgActStrc * pDrlgAct);
BOOL __stdcall DrlgRoomIsUpdateLocked(struct D2RoomStrc * pRoom);
void __stdcall GetTombStoneTileCoords(struct D2RoomStrc * pRoom, struct D2CoordStrc * * ppTombStoneTiles, int * pnTombStoneTiles);
void __stdcall GetPortalLevelArrayFromPortalFlags(struct D2PoolManagerStrc * pMemory, int32_t nFlags, int * * ppLevels, int * pnLevels);
// Alternate entry point to set RoomEx activation priority to 0 (highest). Wrapper for sDrlgRoomExMoveToActivationList(pRoomEx, 0).
void __fastcall ActivationHandler0SetRoomExPriority0(struct D2RoomExStrc * pRoomEx);
void __fastcall DrlgRoomExActivateRoomEx(struct D2RoomExStrc * pRoomEx);
// Ensure tile data and monster presets are initialized for RoomEx.
void __fastcall DrlgRoomExInitTileDataAndPresets(struct D2RoomExStrc * pRoomEx);
void __fastcall InitNearRooms(struct D2PoolManagerStrc * pMemory, struct D2RoomExStrc * pRoomEx, uint8_t nRecursion);
void __fastcall DrlgRoomExRecalcPriority(struct D2RoomExStrc * pRoomEx);
void __fastcall DrlgRoomExRecalcPriority2(struct D2RoomExStrc * pRoomEx);
void __fastcall DrlgRoomExRecalcPriority3(struct D2RoomExStrc * pRoomEx);
void __fastcall ClearRoomExIfFlag0x01(struct D2RoomExStrc * pRoomEx);
// Recursively decrements reference counts on all near RoomEx nodes for a given priority level. Propagates to
// higher priority levels (nPriority+1) up to priority 3. Used during room deactivation.
void __fastcall DrlgRoomExPropagateDecRefCount(struct D2RoomExStrc * pRoomEx, uint8_t nPriority);
void __fastcall AddRoomDataPrepare(struct D2DrlgStrc * pDrlg, int32_t eLevelId, int32_t nX, int32_t nY, struct D2RoomExStrc * pRoomExCache);
void __fastcall DrlgRoomExRemoveRoomDataPrepare(struct D2DrlgStrc * pDrlg, eD2LevelId eLevelId, int32_t nX, int32_t nY, struct D2RoomExStrc * pRoomEx);
// Swaps the active room status between two room extensions. Updates the status-linked list pointers.
void __fastcall DrlgRoomExSwapActiveRoomEx(struct D2RoomExStrc * pRoomExNew, struct D2RoomExStrc * pRoomExOld);
struct D2RoomStrc * __fastcall InitRoomEx(struct D2RoomExStrc * pRoomEx);
struct D2RoomStrc * __fastcall DrlgRoomExGetRoomByCoords(struct D2DrlgStrc * pDrlg, int32_t nX, int32_t nY);
// Initialize the 4-entry RoomEx activation priority queues (aSubA0). Each queue is a self-linked empty list with its priority set to its index.
void __fastcall DrlgActMiscInitSubA0(struct D2DrlgStrc * pDrlg);
struct D2RoomStrc * __fastcall DrlgRoomExGetCurrentSubA0(struct D2DrlgStrc * pDrlg);
struct D2RoomStrc * __fastcall DrlgRoomExGetSubA0ForRoom(struct D2DrlgStrc * pDrlg, struct D2RoomExStrc * pRoomEx);
void __fastcall DrlgRoomGetActMiscCacheInfo(int32_t * pnCacheA, int32_t * pnCacheB, int32_t * pnCacheC, int32_t * pnCacheD);
BOOL __fastcall DrlgRoomExTestCanUntile(struct D2RoomExStrc * pRoomEx);
void __fastcall ToggleHasPortalFlag(struct D2RoomExStrc * pRoomEx, BOOL bReset);
char __fastcall Get0x44FromRoomEx(struct D2RoomExStrc * pRoomEx);
void __fastcall DrlgRoomExDemoteIfReady(struct D2RoomExStrc * pRoomEx);
// 13 internal functions (defined in .cpp)

} // namespace D2Common::DUNGEON::Dungeon