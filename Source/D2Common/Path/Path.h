#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DynamicPathStrc;
struct D2PathTypeArg;
struct D2RoomStrc;
struct D2UnitStrc;

namespace D2Common::PATH::Path {

void __stdcall GetScreenVelocity(struct D2UnitStrc * pUnit, int * pnVelocityX, int * pnVelocityY);
uint32_t __stdcall DrlgPathGetDirectionFromCoords(uint32_t nX, int32_t nY, int32_t nNewX, int32_t nNewY);
void __stdcall SnapPositionToTile(struct D2DynamicPathStrc * pDynamicPath);
uint32_t __stdcall Get8FlagsFromDynamicPath(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall MoveUnitToUnitPosition(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit);
BOOL __stdcall AdvanceUnitAlongPath(struct D2UnitStrc * pUnit, int pExternalPath);
BOOL __stdcall GetCollisionMaskAt(struct D2DynamicPathStrc * pDynamicPath, struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom, uint16_t wPosX, uint16_t wPosY);
int32_t __stdcall GetCollisionTypeAt(struct D2DynamicPathStrc * pDynamicPath, struct D2UnitStrc * dwUnused, struct D2RoomStrc * pRoom, int wPosX, int wPosY);
BOOL __stdcall MoveUnitToRoomPosition(struct D2DynamicPathStrc * pDynamicPath, struct D2UnitStrc * dwUnused, struct D2RoomStrc * pRoom, uint16_t wPosX, uint16_t wPosY);
BOOL __stdcall IsAllyOf(struct D2UnitStrc * pUnit, struct D2UnitStrc * pRosterUnit);
void __fastcall CheckPathPointsInRoom(struct D2DynamicPathStrc * pPath);
void __stdcall DrlgPathClearPathPosition(struct D2DynamicPathStrc * pDynamicPath);
int __fastcall DrlgPathCalcDirectionVector(POINT * pPoint, uint32_t * pnDirection, POINT tFrom, POINT tTo);
void __fastcall DrlgPathCalcPathDirection(POINT * pPoint, uint32_t * pnDirection, uint32_t nFromX, uint32_t nFromY);
uint32_t __stdcall CalcDirectionFromPreciseCoords(POINT tFrom, POINT tTo);
int32_t __fastcall DrlgPathAdvanceAlongPathPoints(struct D2DynamicPathStrc * pDynamicPath, int32_t bSetDirOnWaypoint, int32_t bForceDirection);
uint32_t __stdcall RecalculatePath(struct D2UnitStrc * pUnit, int32_t bHasTargetUnit);
BOOL __fastcall CheckPathCollision(struct D2UnitStrc * pUnit, struct D2DynamicPathStrc * pDynamicPath);
BOOL __stdcall HasReachedTarget(struct D2UnitStrc * pUnit);
struct D2DynamicPathStrc * __fastcall GetMovingDynamicPath(struct D2UnitStrc * pUnit);
BOOL __stdcall TestLineOfSight(struct D2DynamicPathStrc * pDynamicPath, struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom, int32_t nTargetX, int32_t nTargetY);
// 12 internal functions (defined in .cpp)

} // namespace D2Common::PATH::Path