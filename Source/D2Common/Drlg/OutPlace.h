#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Drlg/D2DrlgCoordsStrc.h"

// Forward declarations
struct D2DrlgLevelStrc;
struct D2DrlgStrc;
struct D2RoomExStrc;
typedef uint32_t eD2LevelId;
typedef uint8_t eAct;

D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgSubLevelPlaceStrc {
    D2DrlgCoordsStrc sCoords;
    int32_t nDirection;
    int32_t nLinkCount;
    struct D2DrlgSubLevelPlaceStrc * pParent;
    struct D2DrlgSubLevelPlaceStrc * apLinks[3];
    int32_t nGridX;
    int32_t nGridY;
    int32_t * pCellMap;
    uint32_t nSpecialPresetCellCount;
}; D2_PACKED_END

namespace D2Common::Drlg::OutPlace {

// Looks up road preset ID from direction data tables.
int32_t __fastcall GetRoadPresetId(int32_t nDirX, int32_t nDirY, int32_t nRoadType);
// Extended road preset lookup with directional offsets.
int32_t __fastcall GetAdjacentRoadPresetId(int32_t nDirX, int32_t nDirY, int32_t nPrevDirX, int32_t nPrevDirY, int32_t nRoadType);
void __fastcall SetBlankBorderGridCells(struct D2DrlgLevelStrc * pLevel);
void __fastcall SetOutGridLinkFlags(struct D2DrlgLevelStrc * pLevel);
void __fastcall PlaceAct1245OutdoorBorders(struct D2DrlgLevelStrc * pLevel);
struct D2DrlgLevelStrc * __stdcall FixDrlgLevelForLowerKurast(struct D2DrlgLevelStrc * pLevel);
void __fastcall AllocDrlgLevelForAct(struct D2DrlgStrc * pDrlg, eAct nActNo);
struct D2RoomExStrc * __fastcall CreateOutdoorRoomEx(struct D2DrlgLevelStrc * pLevel, int32_t nX, int32_t nY, int32_t nWidth, int32_t nHeight, int32_t dwRoomFlags, int32_t dwOutdoorFlags, int32_t dwOutdoorFlagsEx, int32_t dwDT1Mask);
void __fastcall BuildKurast(struct D2DrlgLevelStrc * pLevel);
void __fastcall BuildTravincal(struct D2DrlgLevelStrc * pLevel);
void __fastcall InitAct3OutdoorLevel(struct D2DrlgLevelStrc * pLevel);
// 11 internal functions (defined in .cpp)

} // namespace D2Common::Drlg::OutPlace