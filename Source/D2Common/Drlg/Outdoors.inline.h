#pragma once

#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Drlg/D2DrlgLevelStrc.h"
#include "Source/D2Common/Drlg/Drlg.h"
#include "Source/D2Common/Drlg/DrlgGrid.h"
#include "Source/D2Common/Drlg/D2DrlgFileStrc.h"

namespace D2Common::Drlg {

static inline int DRLGOUTDOOR_GetSecondaryFloorGridFlagsInline(int32_t nGridX, int32_t nGridY, D2LvlSubTxt * pLvlSub) {
    if (pLvlSub->pDrlgFile->nFloorLayers) {
      return DrlgGrid::GetGridFlags(&pLvlSub->pFloorGrid, nGridX, nGridY);
    }

    return 0;
}

} // namespace D2Common::Drlg

namespace D2Common::Drlg::Outdoors {

static inline int DRLGOUTDOOR_GetPrimaryWallGridFlagsInline(int32_t nGridX, int32_t nGridY, D2LvlSubTxt * pLvlSub) {
    if (pLvlSub->pDrlgFile->nWallLayers) {
      return DrlgGrid::GetGridFlags(&pLvlSub->pWallGrid[0], nGridX, nGridY);
    }

    return 0;
}

} // namespace D2Common::Drlg::Outdoors
