#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgTileDataStrc;
struct D2PoolManagerStrc;
struct D2RoomCollisionGridStrc;
struct D2RoomStrc;
struct D2TileLibraryEntryStrc;
struct D2UnitStrc;
typedef uint32_t eD2CollisionShapeType;
#ifndef D2_DEFINED_FN_fpMissileSrvDoFuncData
#define D2_DEFINED_FN_fpMissileSrvDoFuncData
typedef int (__fastcall *fpMissileSrvDoFuncData)(struct D2UnitStrc * pUnit, void * pContext);
#endif
#ifndef D2_DEFINED_FN_pfnUnitProximityTest
#define D2_DEFINED_FN_pfnUnitProximityTest
typedef int32_t (__fastcall *pfnUnitProximityTest)(struct D2UnitStrc * pUnit, void * pCallbackParam);
#endif

struct D2BoundingBoxStrc {
    int nLeft;
    int nBottom;
    int nRight;
    int nTop;
};

namespace D2Common::Collision {

struct D2RoomStrc * __fastcall DungeonFindRoomGame(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY);
int32_t __stdcall GetDistanceBetweenUnits(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
int32_t __stdcall GetCollisionDistance(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __stdcall GetDistanceToXY(struct D2UnitStrc * pUnit, int32_t nX, int32_t nY);
uint32_t __stdcall IsUnitInRange(struct D2UnitStrc * pUnit, int * pnPosition, int32_t nRange);
struct D2UnitStrc * __stdcall CallCollisionFunc(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, fpMissileSrvDoFuncData pfnFilter, void * pContext, int32_t nWidth);
eCollisionFlags __stdcall CheckCollisionBlockPlayerMissile(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eCollisionFlags eCollisionFlag);
void __stdcall AddCollision(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eCollisionFlags eCollisionFlag);
void __stdcall RemoveCollision(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, int32_t eCollisionFlag);
eCollisionFlags __stdcall CheckCollisionVector(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, uint32_t nVectorX, uint32_t nVectorY, int32_t eCollisionFlag);
eCollisionFlags __stdcall CheckCollisionBlockAllType(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eD2CollisionShapeType nType, int32_t eCollisionFlag);
int32_t __stdcall CheckCollisionBlockPlayerType(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eD2CollisionShapeType nType, int32_t eCollisionFlag);
eCollisionFlags __stdcall CheckCollisionBlockAllWidth(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eD2CollisionUnitSize nWidth, int32_t eCollisionFlag);
BOOL __stdcall TestCollision(struct D2RoomStrc * pRoom, POINT * nIterY, POINT * pPoint2, int32_t eCollisionFlag);
struct D2RoomStrc * __stdcall GetFreeCoordinatesWithMaxDistance(struct D2RoomStrc * pRoom, POINT * pPoint, int32_t nUnitSize, int32_t eCollisionFlag, BOOL bAllowNeighboorRooms, int32_t nMaxDistance);
struct D2RoomStrc * __stdcall GetFreeCoordinatesWithNeighboorRooms(struct D2RoomStrc * pRoom, POINT * pPoint, int32_t nUnitSize, int32_t eCollisionFlag, BOOL bAllowNeighboorRooms);
struct D2RoomStrc * __stdcall GetFreeCoordinatesWithIncrementValue(struct D2RoomStrc * pRoom, POINT * pPoint, int32_t nUnitSize, int32_t eCollisionFlag, int32_t nPosIncrementValue);
struct D2RoomStrc * __stdcall GetFreeCoordinatesWithFieldCoords(struct D2RoomStrc * pRoom, POINT * pPoint, POINT * pFieldCoords, int32_t nUnitSize, int32_t eCollisionFlag, int32_t eCollisionFlagField, BOOL bAllowNeighboorRooms);
void __fastcall FindFreeCoordSpiral(struct D2RoomStrc * pRoom, POINT * pPoint, int32_t nUnitSize, int32_t eCollisionFlag, struct D2RoomStrc * * ppRoom);
void __stdcall AddCollisionWidth(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eD2CollisionUnitSize nWidth, int32_t eCollisionFlag);
void __stdcall AddCollisionType(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eD2CollisionShapeType nType, int32_t eCollisionFlag);
void __stdcall RemoveCollisionWidth(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eD2CollisionUnitSize nWidth, int32_t eCollisionFlag);
void __stdcall RemoveCollisionType(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eD2CollisionShapeType nType, int32_t eCollisionFlag);
// Collision/proximity scan: finds the first unit adjacent to
// pUnit that satisfies a caller-supplied predicate. Bails unless pUnit's X-size is 1..3. Gets pUnit's room
// and dynamic-path X/Y, enumerates the adjacent-room list (DrlgRoomGetAdjacentRoomsList), and for each
// candidate player/monster/missile (skipping dead/special anim modes) computes a size-pair-indexed range test
// (switch on candidateSizeX + unitSizeX*3 - 4) between the two units' positions. On a position match it
// invokes pfCallback (a code pointer, dwCallbackParam appears unused in the call) and returns the candidate
// unit if the callback returns nonzero. Returns NULL if none match.
struct D2UnitStrc * __stdcall FindNearbyUnitByCallback(struct D2UnitStrc * pUnit, pfnUnitProximityTest pfnCallback, void * pCallbackParam);
void __fastcall TileLibraryUpdateCollision(struct D2RoomStrc * pRoom, struct D2DrlgTileDataStrc * pTileData, struct D2TileLibraryEntryStrc * pTileLibraryEntry);
uint32_t ReturnZero();
void __fastcall AllocRoomCollisionGrid(struct D2PoolManagerStrc * pMemPool, struct D2RoomStrc * pRoom);
void __fastcall FreeRoomCollisionGrid(struct D2PoolManagerStrc * pMemory, struct D2RoomStrc * pRoom);
int16_t __fastcall CheckCollisionBoundingBox(struct D2RoomStrc * pRoom, struct D2BoundingBoxStrc * pBoundingBox, int32_t eCollisionFlag);
int32_t __fastcall CheckCollisionBlockPlayerBoundingBox(struct D2RoomStrc * pRoom, struct D2BoundingBoxStrc * pBoundingBox, int32_t eCollisionFlag);
void __fastcall RemoveCollisionBoundingBox(struct D2RoomStrc * pRoom, struct D2BoundingBoxStrc * pBoundingBox, int32_t eCollisionFlag);
void __fastcall AddCollisionBoundingBox(struct D2RoomStrc * pRoom, struct D2BoundingBoxStrc * pBoundingBox, int32_t eCollisionFlag);
void __stdcall RemoveCollisionVector(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, uint32_t nVectorX, uint32_t nVectorY, int32_t eCollisionFlag);
void __stdcall AddCollisionVector(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, uint32_t nVectorX, uint32_t nVectorY, int32_t eCollisionFlag);
struct D2RoomStrc * __stdcall GetFreeCoordinates(struct D2RoomStrc * pRoom, POINT * pPoint, POINT * pFieldCoords, int32_t nUnitSize, int32_t eCollisionFlag, int32_t eCollisionFlagField, BOOL bAllowNeighboorRooms, int32_t nMaxDistance, int32_t nPosIncrementValue);
eCollisionFlags __fastcall RemoveGetCollisionWidth(struct D2RoomStrc * pRoom, int32_t nOldX, int32_t nOldY, int32_t nNewX, int32_t nNewY, eD2CollisionUnitSize nWidth, int32_t eCollisionFlag, int32_t eCollFlags);
eCollisionFlags __fastcall RemoveGetCollisionType(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, int32_t nCheckX, int32_t nCheckY, int32_t nType, int32_t eCollisionFlag, int32_t eCheckCollisionFlag);
int32_t __fastcall UpdateGetCollision(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, int32_t nCheckX, int32_t nCheckY, int32_t nType, int32_t eCollisionFlag, int32_t eCheckCollisionFlags);
eCollisionFlags __fastcall UpdateGetCollisionWidth(struct D2RoomStrc * pOldRoom, int32_t nOldX, int32_t nOldY, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eD2CollisionUnitSize nWidth, int32_t eCollisionFlag, int32_t eCollisionFlagCheck);
uint16_t __fastcall UpdateCollisionWidth(struct D2RoomStrc * pOldRoom, int32_t nOldX, int32_t nOldY, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eD2CollisionUnitSize nWidth, int32_t eCollisionFlag);
int32_t __fastcall UpdateGetCollisionType(struct D2RoomStrc * pOldRoom, int32_t nOldX, int32_t nOldY, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, int32_t nType, int32_t eCollisionFlag, int32_t eCollFlags);
void __fastcall UpdateCollisionType(struct D2RoomStrc * pOldRoom, int32_t nOldX, int32_t nOldY, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, int32_t nType, int32_t eCollisionFlag);
// 24 internal functions (defined in .cpp)

} // namespace D2Common::Collision