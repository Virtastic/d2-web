#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgRoomCoordsStrc;
struct D2DynamicPathStrc;
struct D2PathTypeArg;
struct D2SeedStrc;

#ifndef D2_DEFINED_D2PathPointStrc
#define D2_DEFINED_D2PathPointStrc
struct D2PathPointStrc {
    D2PathPointStrc() = default;
    D2PathPointStrc(uint32_t v) { *reinterpret_cast<uint32_t*>(this) = v; }
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }
    D2PathPointStrc(uint16_t nPosX, uint16_t nPosY) : nX(nPosX), nY(nPosY) {}

    uint16_t nX;
    uint16_t nY;
};

#endif // D2_DEFINED_D2PathPointStrc
struct D2CoordsShort {
    D2CoordsShort() = default;
    D2CoordsShort(uint32_t v) { *reinterpret_cast<uint32_t*>(this) = v; }
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }
    D2CoordsShort(short nPosX, short nPosY) : nX(nPosX), nY(nPosY) {}

    short nX;
    short nY;
};

struct D2DrlgPathNodeStrc {
    D2PathPointStrc tPoint; // node coord, the node key
    short nFCost; // A* f = g + h (sort key)
    short nHCost; // A* heuristic cost to goal
    short nGCost; // A* cost from start
    short nUnused0x0a;
    struct D2DrlgPathNodeStrc * pParent; // parent node on best path
    struct D2DrlgPathNodeStrc * pChildren[8]; // 8 directional neighbor nodes
    struct D2DrlgPathNodeStrc * pHashNext; // next in open-list hash bucket
    struct D2DrlgPathNodeStrc * pSortedNext; // next in f-cost sorted priority list
};

// One straight path segment: UpdatePathVelocityAndDirection fills the direction and velocity
// from the two points, StepPathWithCollisionCheck walks it in 16.16 steps.
struct D2PathSegmentStrc {
    D2PathPointStrc tStart;
    D2PathPointStrc tTarget;
    POINT tDirection; // unit direction vector (DrlgPathCalcPathDirection)
    int nVelocityX; // tDirection.x * nSpeed >> 8
    int nVelocityY; // tDirection.y * nSpeed >> 8
    int nSpeed; // 0: the segment is not walked
    uint8_t nDirection; // 6-bit direction
    uint8_t _pad1D[3];
    uint32_t dwFlags; // 0x200: direction rotated by 0x20
};

struct D2DrlgRoomAStarNodeStrc {
    short nFCost; // A* f = g + h
    short nHCost; // heuristic to goal
    short nGCost; // cost from start
    short nFlags; // reset/visited flag
    D2PathPointStrc tCoord; // node coord
    int * pSeedPtr; // ptr into gnDrlgLevelSeed (direction RNG)
    int nDirection; // incoming direction index (0-7)
    struct D2DrlgRoomAStarNodeStrc * pParent; // parent node on best path
    struct D2DrlgRoomAStarNodeStrc * pNext; // expansion child / open-chain link
};

struct D2PathExtractFrameStrc {
    uint32_t aWaypoints[78]; // packed x|y<<16 of each kept node; filled from element 77 downwards, copied out from &aWaypoints[78 - n]
    void * pWaypointDst;
    void * * pParentNode; // A* node: parent pointer at +0xc
    int nPrevDeltaY;
    uint32_t * pWritePtr;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgPathSearchCtxStrc {
    struct D2DrlgPathNodeStrc * apOpenBuckets[128]; // open-list hash buckets
    struct D2DrlgPathNodeStrc * apClosedBuckets[128]; // closed-list hash buckets
    void * pSortedHead; // f-cost sorted list head
    D2DrlgPathNodeStrc aNodePool[200]; // base + 0x404 + n*0x38, per GetPathNode
    int32_t nPoolCount; // the node-pool count
    void * apPropagateQueue[200]; // used by PropagateDown
    int32_t nPropagateCount;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgAStarContextStrc {
    struct D2DrlgRoomAStarNodeStrc * pOpenListHead; // lowest-cost node, starts at aNodes[0]
    D2DrlgRoomAStarNodeStrc aNodes[900]; // node pool; nNodeCount stops at 900 (0x384)
    int32_t nNodeCount;
    uint16_t nMinX;
    uint16_t nMinY;
    uint16_t nMaxX;
    uint16_t nMaxY;
    uint16_t nWidth;
    uint16_t nHeight;
    int32_t nGridStride; // nWidth + 6
    int32_t nGridOffsetX; // 3 - nMinX
    int32_t nGridOffsetY; // 3 - nMinY
    int32_t aGridCells[50000]; // best cost per cell, (nWidth+6)*(nHeight+6) used, nWidth*nHeight <= 50000 asserted
    BOOL bRandomizeDirection;
    struct D2SeedStrc * pSeed;
}; D2_PACKED_END

#pragma pack(push, 1)
struct D2DrlgPathScannerStrc {
    int32_t nDir; // index into the direction tables
    int32_t nWaypointCount;
    D2PathPointStrc sPos; // position the next step is taken from
    D2PathPointStrc sCurPos; // candidate position of the step being tried
    int32_t nLoopPos;
    int * pDirTableX;
    int * pDirTableY;
    int32_t nFlags;
    uint32_t nDone;
    D2PathPointStrc anWaypoints[201]; // steps taken so far, nWaypointCount used
};
#pragma pack(pop)

namespace D2Common::Drlg::Path {

// Computes an approximate isometric
// distance between two points (x1,y1) and (x2,y2). Uses a fast heuristic: min(|dx|,|dy|) + max(|dx|,|dy|) *
// 2.
int32_t __fastcall GetApproxDistance(int32_t nY1, int32_t nY2, int32_t nX2, int32_t nX1);
int32_t __stdcall GetApproxDistancePacked(uint32_t nPackedCoord1, uint32_t nPackedCoord2);
int32_t __stdcall GetDirectionIndexPacked(uint32_t nPackedFrom, uint32_t nPackedTo);
uint32_t __fastcall GetDirection(int32_t nX1, int32_t nY1, int32_t nX2, int32_t nY2);
uint32_t __stdcall GetDirectionPacked(uint32_t nPackedFrom, uint32_t nPackedTo);
int __fastcall GetPathDirection(int32_t nX1, int32_t nY1, int32_t nX2, int32_t nY2);
int __stdcall GetPathDirectionPacked(uint32_t nPackedFrom, uint32_t nPackedTo);
void __fastcall GetPathDirectionTriplet(int32_t nX1, int32_t nY1, int32_t nX2, int32_t nY2, int * paDirOut);
void __thiscall GetPathDirectionTripletPacked(int * paDirOut, uint32_t nPackedSrc, uint32_t nPackedDst);
void __fastcall GetDirectionTriplet(int32_t nX1, int32_t nY1, int32_t nX2, int32_t nY2, uint32_t * pnDirOut);
void __thiscall GetDirectionTripletPacked(uint32_t * pnDirOut, uint32_t nPackedSrc, uint32_t nPackedDst);
uint32_t __fastcall UpdatePathVelocityAndDirection(struct D2PathSegmentStrc * pPath);
void __fastcall NormalizeFixedPointPair(int * pnStepX, int * pnStepY);
// Steps a path forward with per-tile collision checking.
// Computes velocity from UpdatePathVelocityAndDirection, normalizes it,
// then iterates in fixed-point (16.16) increments from current position toward target.
// At each subtile boundary crossing, calls CheckCollisionBlockAllWidth to test
// for obstacles. Returns 0 if a collision is detected (path blocked), 1 if the
// path can proceed or has reached the target. Halts with an error if target
// position is at the sentinel value -0x7FFF8000.
uint32_t __fastcall StepPathWithCollisionCheck(struct D2PathTypeArg * pPathTypeArg, struct D2PathSegmentStrc * pPath);
void __fastcall ApplyMissileOffset(struct D2DynamicPathStrc * pDynamicPath);
void __fastcall GetMissileTargetPosition(struct D2PathPointStrc * pOutPos, struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetWeightedDistancePacked(uint32_t nPackedPos1, uint32_t nPackedPos2);
int32_t __fastcall SmoothPathPoints(struct D2PathTypeArg * pPathTypeArg);
int32_t __fastcall FindPathToward(struct D2PathTypeArg * pPathTypeArg);
int32_t __fastcall FindPathTowardFromStart(struct D2PathTypeArg * pPathTypeArg);
int32_t __fastcall FindPathSmoothed(struct D2PathTypeArg * pPathTypeArg);
int32_t __fastcall FindPathTowardWithAStarFallback(struct D2PathTypeArg * pPathTypeArg);
int32_t __fastcall FindPathSingleStep(struct D2PathTypeArg * pPathTypeArg);
int32_t __fastcall FindPathForceMove(struct D2PathTypeArg * pPathTypeArg);
int32_t __fastcall FindPathKnockback(struct D2PathTypeArg * pPathTypeArg);
int32_t __fastcall BuildCircularPathPoints(struct D2DynamicPathStrc * pStaticPath, struct D2SeedStrc * pSeed);
int __fastcall BuildRandomizedPathPoints(struct D2DynamicPathStrc * pPathStrc, struct D2SeedStrc * pSeed);
void __fastcall ScaleVelocityVector(int32_t nVelocityScale, POINT * pPoint, uint32_t nPackedSrc, uint32_t nPackedDst);
uint32_t __fastcall CheckFullPath(struct D2PathTypeArg * pPathTypeArgs);
int32_t __thiscall FindPathAStar(struct D2DrlgRoomCoordsStrc * pRoomCoords, struct D2PathTypeArg * pPathTypeArg);
// Returns the path length from the inner call.
int32_t __fastcall FindPathAStar2(struct D2PathTypeArg * pPathTypeArg);
uint16_t __stdcall GetSimpleDistancePacked2(uint32_t nPackedPos, uint32_t nPackedTarget);
// Searches the open list hash table for a node matching the given packed position. Returns the node if found, NULL otherwise.
struct D2DrlgPathNodeStrc * __stdcall CheckOPEN(struct D2DrlgPathSearchCtxStrc * nOpenListBase, D2PathPointStrc nPackedPos);
// Searches the closed list hash table for a node matching the given packed position. Returns the node if found, NULL otherwise.
struct D2DrlgPathNodeStrc * __stdcall CheckCLOSED(struct D2DrlgPathSearchCtxStrc * nOpenListBase, D2PathPointStrc nPackedPos);
struct D2DrlgPathNodeStrc * __fastcall GetPathNode(struct D2DrlgPathSearchCtxStrc * nPathCtx);
int32_t __fastcall FindPathAStarLocalPool(struct D2PathTypeArg * pPathTypeArg);
int32_t __stdcall GetSquaredDistancePacked(uint32_t nPackedA, uint32_t nPackedB);
uint32_t __stdcall GetDirectionLookupFromPacked(uint32_t nSrcPacked, uint32_t nDstPacked);
int32_t __fastcall FindPathDualScan(struct D2PathTypeArg * pPathTypeArg, struct D2PathPointStrc tStartPos, struct D2PathPointStrc * pPoints, int * pnCurIndex, int * pnPointCount, int32_t nMaxSteps, uint32_t nInitDir);
int32_t __fastcall SimplifyCollinearWaypoints(struct D2PathPointStrc tStart, struct D2PathPointStrc * pDstPoints, struct D2PathPointStrc * pSrcPoints, int32_t nPointCount);
int32_t __fastcall FindPathTowardFallback(struct D2PathTypeArg * pPathTypeArg);
// 21 internal functions (defined in .cpp)

} // namespace D2Common::Drlg::Path