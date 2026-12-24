#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Drlg/Path.h"
#include "Source/D2Common/Path/DynamicPath.h"

// Forward declarations
struct D2RoomStrc;
struct D2UnitStrc;
typedef uint32_t eD2CollisionShapeType;

#ifndef D2_DEFINED_D2DynamicPathCoordsUnion
#define D2_DEFINED_D2DynamicPathCoordsUnion
union D2DynamicPathCoordsUnion {
    D2DynamicPathCoordsStrc tSubtile;
    POINT tFixed;
};

#endif // D2_DEFINED_D2DynamicPathCoordsUnion
#ifndef D2_DEFINED_D2DynamicPathStrc
#define D2_DEFINED_D2DynamicPathStrc
#pragma pack(push, 1)
struct D2DynamicPathStrc {
    D2DynamicPathCoordsUnion Coords; // Fixed-point world pos (hi=tile, lo=subtile)
    POINT ScreenPos; // Screen X/Y derived from world coords
    D2PathPointStrc tTargetCoord; // Target subtile X/Y; read and copied as one dword
    D2PathPointStrc tPrevTargetCoord; // Previous target X/Y; copied as one dword
    D2PathPointStrc tSavedTargetCoord; // Saved/final target X/Y; copied as one dword
    struct D2RoomStrc * pRoom; // Current room the unit occupies
    struct D2RoomStrc * pRoomNext; // Previous/next room during transitions
    int nPathPointIndex; // Current index in PathPoints array
    int dwPathPoints; // Number of path points (max 77)
    struct D2DynamicPathStrc * pServerPath; // Server-authoritative path copy synced by SyncPathFromServer
    struct D2UnitStrc * pOwner; // Unit that owns this path
    int nFlags; // eD2DynamicPathFlags bitmask
    int nSavedPathPoints; // Saved path point count, cleared during recalc
    int ePathType; // eD2PathTypes - current path type
    int dwPrevPathType; // eD2PathTypes - previous path type
    int nUnitSize; // Unit collision size (from GetUnitSizeX)
    eD2CollisionShapeType nCollisionPattern; // Unit interaction width
    int nCollisionFlag; // Collision flag for this unit type (0x80=player, 0x100=monster)
    int nMoveTestCollisionMask; // Collision check pattern / AI flags
    short eCollisionFlag; // Result collision flags from movement
    short _pad56; // Alignment padding
    struct D2UnitStrc * pTargetUnit; // Unit being targeted
    int eTargetType; // eD2UnitType of target
    int nTargetGUID; // GUID of target unit
    uint8_t nDirection; // Current facing direction 0-63
    uint8_t nNewDirection; // New direction being turned toward
    uint8_t nDiffDirection; // Direction diff for smooth turning
    uint8_t nMissileSubOffset; // Secondary missile offset param (unused)
    uint8_t nMissileOffset; // Missile angular offset (used in ApplyMissileOffset)
    uint8_t _pad69; // Unused padding
    int nDirectionVectorX; // Direction unit vector X (fixed-point)
    int nDirectionVectorY; // Direction unit vector Y (fixed-point)
    int nVelocityX; // Velocity X component (velocity * dirVecX >> 8)
    int nVelocityY; // Velocity Y component (velocity * dirVecY >> 8)
    short _pad7A; // Alignment padding
    int dwVelocity; // Current movement speed (fixed-point, default 0x800)
    int nCurrentVelocity; // Saved velocity before acceleration
    int nMaxVelocity; // Max velocity for acceleration
    int nAcceleration; // Acceleration per tick
    int nAccelerationCounter; // Ticks since last accel step (triggers at >4)
    uint8_t nDist; // Dist value (settable)
    uint8_t nDistMax;
    uint8_t nIdaStarVariable;
    uint8_t nStepNum; // Step number counter
    uint8_t nDistance; // Distance traveled (0-255)
    uint8_t _pad95; // Alignment padding
    uint8_t _pad96; // Alignment padding
    uint8_t _pad97; // Alignment padding
    int nDirOffset; // Direction offset per path type (set by SetPathType)
    D2PathPointStrc PathPoints[78]; // Path waypoints array (78 entries, index 0=current pos, 1-77=waypoints)
    int nSaveCoordsSize; // Number of saved collision coords / init coords size
    D2PathPointStrc SaveCoords[10]; // Saved collision test coords / init coords
};
#pragma pack(pop)

#endif // D2_DEFINED_D2DynamicPathStrc