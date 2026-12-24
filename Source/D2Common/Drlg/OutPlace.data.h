#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgLevelDataList;
struct D2DrlgLevelPlacementStrc;
typedef BOOL (__fastcall *fpLevelDataEntry)(D2DrlgLevelPlacementStrc * pLevelPlacement);

extern D2DrlgLevelDataList ACT1_D2DrlgLevelData1;
extern D2DrlgLevelDataList ACT1_D2DrlgLevelData2;
extern D2DrlgLevelDataList ACT2_D2DrlgLevelData1;
extern D2DrlgLevelDataList ACT2_D2DrlgLevelData2;
extern D2DrlgLevelDataList ACT5_D2DrlgLevelData3;
extern D2DrlgLevelDataList ACT4_D2DrlgLevelData1;
extern D2DrlgLevelDataList ACT4_D2DrlgLevelData2;
extern int gaRoadPresetDirectionLookup[9];
extern int gaOutPlaceAdjacentRoadIndex[81];
