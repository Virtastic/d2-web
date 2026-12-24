#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgCoordStrc;
struct D2DrlgLevelStrc;
struct D2DrlgVertexStrc;
struct D2DrlgWallLayerGridsStrc;
struct D2LvlSubTxt;
struct D2PoolManagerStrc;
struct D2UnkOutdoorStrc;

namespace D2Common::Drlg::Outdoors {

void __stdcall ApplySubTileToGrid(int nBaseX, int nBaseY, struct D2UnkOutdoorStrc * pOutdoorCtx, struct D2DrlgCoordStrc * pCoords, struct D2LvlSubTxt * pLvlSub, int nOffset);
BOOL __stdcall PlaceRandomBorderSubTiles(struct D2UnkOutdoorStrc * pOutdoorCtx, struct D2LvlSubTxt * pLevelPtr, int * pRect);
BOOL __stdcall CheckSubTileOverlap(int32_t nRoomX, int32_t nRoomY, struct D2DrlgWallLayerGridsStrc * pDrlgUnkn, int * pnGroupEntry, struct D2LvlSubTxt * pLvlSubTxt);
// Finds adjacent level in vis array, returns bitmask (1 shifted by index+4).
int32_t __fastcall GetAdjacentLevelVisMask(struct D2DrlgLevelStrc * pLevel, struct D2DrlgLevelStrc * pAdjacentLevel);
int32_t __fastcall GetOutLinkVisFlag(struct D2DrlgLevelStrc * pLevel, struct D2DrlgVertexStrc * pDrlgVertex);
// Checks grid flags for 0x200 and returns D2DrlgCoordStrc from secondary layer.
int32_t __fastcall GetPresetCoordFromGrid(struct D2DrlgLevelStrc * pLevel, int32_t nX, int32_t nY);
void __fastcall AlterAdjacentPresetGridCells(struct D2DrlgLevelStrc * pLevel, int32_t nX, int32_t nY);
void __fastcall SetBlankGridCell(struct D2DrlgLevelStrc * pLevel, int32_t nX, int32_t nY);
BOOL __fastcall IsGridCellPresetFree(struct D2DrlgLevelStrc * pLevel, int32_t nX, int32_t nY);
// Tests grid flags against 0x1b81, returns 1 if cell is available.
BOOL __fastcall IsGridCellEmpty(struct D2DrlgLevelStrc * pLevel, int32_t nX, int32_t nY);
BOOL __fastcall TestOutdoorLevelPreset(struct D2DrlgLevelStrc * pLevel, int32_t nX, int32_t nY, int32_t nLevelPrestId, int32_t nOffset, int32_t nFlags);
// Spawns an outdoor level preset at the given grid coordinates with specified preset ID and file index.
void __fastcall SpawnOutdoorLevelPresetEx(struct D2DrlgLevelStrc * pLevel, int nX, int nY, int nPresetId, int nFileIndex, int bFlag);
BOOL __fastcall SpawnPresetFarAway(struct D2DrlgLevelStrc * pLevel, struct D2DrlgCoordStrc * pDrlgCoord, int32_t nLvlPrestId, int32_t nRand, int32_t nOffset, int32_t nFlags);
BOOL __fastcall SpawnOutdoorLevelPreset(struct D2DrlgLevelStrc * pLevel, int32_t nLevelPrestId, int32_t nRand, int32_t nOffset, int32_t nFlags);
BOOL __fastcall SpawnRandomOutdoorDS1(struct D2DrlgLevelStrc * pLevel, int32_t nLvlPrestId, int32_t nRand);
void __fastcall SpawnAct12Waypoint(struct D2DrlgLevelStrc * pLevel);
void __fastcall SpawnAct12Shrines(struct D2DrlgLevelStrc * pLevel, int32_t nShrines);
void __fastcall AddAct124SecondaryBorder(struct D2DrlgLevelStrc * pLevel, int32_t nLvlSubId, int32_t nLevelPrestId);
void __fastcall InitWithWildernessLevel(struct D2DrlgLevelStrc * pLevel);
void __fastcall GenerateLevel(struct D2DrlgLevelStrc * pLevel);
void __fastcall FreeOutdoorLevelData(struct D2DrlgLevelStrc * pLevel, BOOL bKeepRoomData);
void __fastcall InitAct4OutdoorLevel(struct D2DrlgLevelStrc * pLevel);
// 8 internal functions (defined in .cpp)

} // namespace D2Common::Drlg::Outdoors