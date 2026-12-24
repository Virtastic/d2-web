#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2PoolManagerStrc;
struct D2WaypointStrc;
typedef uint32_t eD2LevelId;

namespace D2Common::Waypoints {

BOOL __stdcall FindLevelIdByWaypointId(uint16_t nWaypointId, eD2LevelId * pLevelId);
BOOL __stdcall FindWaypointIdByLevelId(eD2LevelId eLevel, int16_t * pWaypointId);
uint32_t __stdcall CheckWaypoint(struct D2WaypointStrc * pWaypoint, uint16_t nWaypointId);
void __stdcall EnableWaypoint(struct D2WaypointStrc * pWaypoint, uint16_t nWaypointId);
struct D2WaypointStrc * __stdcall Alloc(struct D2PoolManagerStrc * pMemory);
void __stdcall Free(struct D2PoolManagerStrc * pMemory, struct D2WaypointStrc * pWaypoint);
void __stdcall CopyWaypointBits(struct D2WaypointStrc * pWaypoint, uint8_t * nWaypointBits);
void __stdcall CopyWaypoint(struct D2WaypointStrc * pWaypoint, struct D2WaypointStrc * pEntry);

} // namespace D2Common::Waypoints