#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DynamicPathStrc;
struct D2PathPointStrc;
struct D2PathTypeArg;
struct D2PoolManagerStrc;
struct D2RoomStrc;
struct D2UnitStrc;
typedef uint16_t eCollisionFlags;
typedef uint32_t eD2UnitType;

#ifndef D2_DEFINED_D2DynamicPathCoordsStrc
#define D2_DEFINED_D2DynamicPathCoordsStrc
struct D2DynamicPathCoordsStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    short nOffsetX;
    uint16_t nPosX;
    short nOffsetY;
    uint16_t nPosY;
};

#endif // D2_DEFINED_D2DynamicPathCoordsStrc
namespace D2Common::PATH::DynamicPath {

void __stdcall FreePath(struct D2PoolManagerStrc * pMemory, void * pPath);
void __stdcall InterpolateDirection(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetVelocities(struct D2DynamicPathStrc * pDynamicPath, int32_t nValue, char * szFile, int32_t nLine);
int32_t __stdcall GetVelocity(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetMaxVelocity(struct D2DynamicPathStrc * pDynamicPath, int32_t nMaxVelocity);
void __stdcall SetAcceleration(struct D2DynamicPathStrc * pDynamicPath, int32_t nAcceleration);
void __stdcall ZeroPathPointsSize(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetUnsetFlags0x20(struct D2DynamicPathStrc * pDynamicPath, int32_t bSet);
uint32_t __stdcall GetFlags0x20(struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetPathPointsSize(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetPathPointsSize(struct D2DynamicPathStrc * pDynamicPath, int32_t nSize);
int32_t __stdcall GetPathPoint(struct D2DynamicPathStrc * pDynamicPath, struct D2PathPointStrc * * pPathPoint);
uint8_t __stdcall GetDirection(struct D2DynamicPathStrc * pDynamicPath);
uint8_t __stdcall UpdateDirection(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetNewDirection(struct D2DynamicPathStrc * pDynamicPath, uint8_t bRawDirection);
void __stdcall SetDirectionAndNewDirection(struct D2DynamicPathStrc * pDynamicPath, uint8_t nDirection);
int32_t __stdcall GetXPos(struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetYPos(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetPrecisionX(struct D2DynamicPathStrc * pDynamicPath, int32_t nX);
void __stdcall SetPrecisionY(struct D2DynamicPathStrc * pDynamicPath, int32_t nY);
uint32_t __stdcall GetXSP1(struct D2DynamicPathStrc * pDynamicPath);
uint32_t __stdcall GetYSP1(struct D2DynamicPathStrc * pDynamicPath);
uint32_t __stdcall GetXSP3(struct D2DynamicPathStrc * pDynamicPath);
uint32_t __stdcall GetYSP3(struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetLastPathPointX(struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetLastPathPointY(struct D2DynamicPathStrc * pDynamicPath);
struct D2RoomStrc * __stdcall GetNextRoom(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall ResetNextRoom(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetSP1(struct D2DynamicPathStrc * pDynamicPath, int nX, int nY);
void __stdcall SetUnset0x02Flag(struct D2DynamicPathStrc * pDynamicPath, BOOL bSetUnset);
void __stdcall SetTarget(struct D2DynamicPathStrc * pDynamicPath, struct D2UnitStrc * pUnit);
void __stdcall GetTargetTypeAndGUID(struct D2DynamicPathStrc * pDynamicPath, eD2UnitType * pUnitType, int * pTargetGUID);
struct D2UnitStrc * __stdcall GetTargetUnit(struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetCollisionType(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall ChangeCollisionType(struct D2DynamicPathStrc * pDynamicPath, int32_t eCollisionFlag);
int32_t __stdcall GetMoveTestCollisionMask(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetMoveTestCollisionMask(struct D2DynamicPathStrc * pDynamicPath, int32_t nCollisionMask);
void __stdcall SetPathType(struct D2DynamicPathStrc * pDynamicPath, int ePathType);
void __stdcall RestoreVelocityAndPathType(struct D2DynamicPathStrc * pDynamicPath);
int __stdcall GetPathType(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetDistance(struct D2DynamicPathStrc * pDynamicPath, uint8_t nDistance);
uint8_t __stdcall GetDistance(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall OverwriteDistanceAndMaxDistance(struct D2DynamicPathStrc * pDynamicPath, uint8_t nDistance);
uint8_t __stdcall GetMaxDistance(struct D2DynamicPathStrc * pDynamicPath);
eCollisionFlags __stdcall CheckAndGetCollisionFlag(struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetInitCoords(struct D2DynamicPathStrc * pDynamicPath, struct D2PathPointStrc * * ppPathPoints);
void __stdcall SetUnsetFlags0x40(struct D2DynamicPathStrc * pDynamicPath, int32_t bSet);
void __stdcall ResetSP2(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetStepNum(struct D2DynamicPathStrc * pDynamicPath, uint8_t nStepNum);
int32_t __stdcall GetStepNum(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetDistanceWithChecks(struct D2DynamicPathStrc * pDynamicPath, uint32_t nDistance);
int32_t __stdcall GetUnitCollisionPattern(struct D2UnitStrc * pUnit);
void __stdcall SetUnitCollisionPattern(struct D2UnitStrc * pUnit, int32_t nCollisionPattern);
void __stdcall SetOrClearFlag0x2000(struct D2UnitStrc * pUnit, int32_t bSet);
void __stdcall PeriodicPathRecalc(struct D2UnitStrc * pUnit);
int32_t __stdcall GetDistanceSquaredXY(int32_t x1, int32_t y1, int32_t x2, int32_t y2);
void __stdcall AddUnitCollision(struct D2UnitStrc * pUnit);
BOOL __stdcall RemoveUnitCollision(struct D2UnitStrc * pUnit, int32_t bForce);
uint32_t __stdcall CalcPath(struct D2DynamicPathStrc * pDynamicPath, struct D2UnitStrc * pUnit, int32_t bIgnoreAreaCheck);
void __stdcall UpdateCollisionWidth(struct D2UnitStrc * pUnit);
void __stdcall AllocDynamicPath(struct D2PoolManagerStrc * pMemory, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, struct D2UnitStrc * pUnit, int32_t bClient);
void __stdcall SetDirectionToTarget(struct D2DynamicPathStrc * pDynamicPath, int32_t nTargetX, int32_t nTargetY, int32_t bImmediate);
void __stdcall RemoveCollision(struct D2UnitStrc * pUnit);
void __stdcall SetCorpseCollision(struct D2UnitStrc * pUnit, int32_t bServer);
void __stdcall RestoreMonsterCollision(struct D2UnitStrc * pUnit, int32_t bSkip);
void __stdcall AddUnitCollisionThunk(struct D2UnitStrc * pUnit);
int32_t __stdcall GetDynamicPathField(int32_t nMonStatsIdx);
int32_t __stdcall GetInteractSize(struct D2UnitStrc * pUnit, int32_t nSizeX);
void __fastcall SetDirection(struct D2DynamicPathStrc * pDynamicPath, uint8_t bRawDirection);
int32_t __stdcall GetMaxVelocity(struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetAcceleration(struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetPathPointIndex(struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetPrecisionX(struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetPrecisionY(struct D2DynamicPathStrc * pDynamicPath);
LONG __stdcall GetScreenX(struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetScreenY(struct D2DynamicPathStrc * pDynamicPath);
void __fastcall SetScreenX(struct D2DynamicPathStrc * pDynamicPath, LONG nScreenX);
void __fastcall SetScreenY(struct D2DynamicPathStrc * pDynamicPath, LONG nScreenY);
struct D2RoomStrc * __stdcall GetRoom(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetRoom(struct D2DynamicPathStrc * pDynamicPath, struct D2RoomStrc * pRoom);
void __stdcall SetSP1Shifted(struct D2DynamicPathStrc * pDynamicPath, int32_t nX, int32_t nY);
uint32_t __stdcall Get0x02Flag(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetUnset0x04Flag(struct D2DynamicPathStrc * pDynamicPath, BOOL bSetUnset);
uint32_t __stdcall Get0x04Flag(struct D2DynamicPathStrc * pDynamicPath);
eCollisionFlags __stdcall GetCollisionFlag(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetIdaStarVariable(struct D2DynamicPathStrc * pDynamicPath, uint8_t bIdaStarVal);
int32_t __stdcall GetLastInitCoordX(struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetLastInitCoordY(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetMissileOffsets(struct D2DynamicPathStrc * pDynamicPath, uint8_t bSubOffset, uint8_t bOffset);
uint32_t __stdcall GetDistanceCastedToInt(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall AddToDistance(struct D2DynamicPathStrc * pDynamicPath, int32_t nValue);
uint32_t __stdcall HasRemainingDistance(struct D2DynamicPathStrc * pDynamicPath);
// 6 internal functions (defined in .cpp)

} // namespace D2Common::PATH::DynamicPath