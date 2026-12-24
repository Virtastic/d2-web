#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/D2Common.h"

// Forward declarations
struct D2DynamicPathStrc;
struct D2RoomStrc;
typedef uint32_t eD2CollisionShapeType;

#ifndef D2_DEFINED_D2PathTypeArg
#define D2_DEFINED_D2PathTypeArg
#pragma pack(push, 1)
struct D2PathTypeArg {
    D2PathPointStrc tStartCoord; // Search start point (X, Y); CalcPath stores the unit's subtile X | Y << 16 here
    D2PathPointStrc tTargetCoord; // Search target point (X, Y); CalcPath copies nTargetX/nTargetY here as one dword
    struct D2RoomStrc * pRoom; // Source room
    struct D2RoomStrc * pRoomNext; // Destination room
    int field_0x10; // Padding.
    uint8_t nIdaStarVariable;
    uint8_t _pad15; // Padding.
    uint8_t _pad16; // Alignment padding (see _pad15).
    uint8_t _pad17; // Alignment padding (see _pad15).
    int nDistMax; // Max search distance
    uint8_t nIdaStarInitCopy; // Byte copy of D2DynamicPathStrc::nIdaStarVariable; used as A* minimum heuristic cost lower-bound in FindPathAStar (read as a byte)
    uint8_t _pad1D; // Never read or written: CalcPath stores only the byte.
    uint8_t _pad1E; // Never read or written.
    uint8_t _pad1F; // Never read or written.
    int ePathType; // eD2PathTypes for this search
    int nUnitSize; // Unit collision size
    eD2CollisionShapeType nCollisionPattern; // Unit interaction width
    int nCollisionMask; // Collision check pattern
    struct D2DynamicPathStrc * pDynamicPath; // Owner dynamic path
};
#pragma pack(pop)

#endif // D2_DEFINED_D2PathTypeArg