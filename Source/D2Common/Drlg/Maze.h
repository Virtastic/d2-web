#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgLevelStrc;
struct D2DrlgMapStrc;
struct D2DrlgReplaceRoomStrc;
struct D2RoomExStrc;
typedef uint32_t eDrlgDirection;

namespace D2Common::Drlg::Maze {

// Iterates every room in pRoomEx's
// level and, for eligible non-preset neighbor pairs that are adjacent but not already linked, rolls the
// neighbor's seed against LvlMazeTxt.Merge to decide whether to merge them. On a hit, allocates orthogonal
// link nodes between the two rooms and calls sPickRoomPreset on the neighbor.
void __stdcall PickRoomPresets(struct D2RoomExStrc * pRoomEx);
struct D2RoomExStrc * __fastcall GetRandomRoomExFromLevel(struct D2DrlgLevelStrc * pLevel);
void __stdcall ActualLevelGeneration(struct D2DrlgLevelStrc * pLevel);
void __thiscall ExpandCatacombsLevel(struct D2DrlgLevelStrc * pLevel, int32_t bIsCatacombsLevel1);
void __stdcall GenerateWolrdstoneAndTombs(struct D2DrlgLevelStrc * pLevel);
void __fastcall RollArcaneTypePath(struct D2DrlgLevelStrc * pLevel);
// Finds room with smallest X position that can expand NE.
struct D2RoomExStrc * __fastcall FindLeftMostRoom(struct D2DrlgLevelStrc * pLevel);
// Finds room with largest X position that can expand SW.
struct D2RoomExStrc * __fastcall FindRightMostRoom(struct D2DrlgLevelStrc * pLevel);
// Finds the bottom-most room in the level by iterating RoomEx list and comparing Y coordinates.
struct D2RoomExStrc * __fastcall FindBottomMostRoom(struct D2DrlgLevelStrc * pLevel);
void __fastcall PickSummonerLocation(struct D2DrlgLevelStrc * pLevel);
void __fastcall ForAllButDenOfEvil(struct D2DrlgLevelStrc * pLevel);
void __fastcall InitLevel(struct D2DrlgLevelStrc * pLevel);
void __fastcall GenerateLevel(struct D2DrlgLevelStrc * pLevel);
void __fastcall ResetMazeRecord(struct D2DrlgLevelStrc * pLevel, BOOL bKeepRecord);
// 31 internal functions (defined in .cpp)

} // namespace D2Common::Drlg::Maze