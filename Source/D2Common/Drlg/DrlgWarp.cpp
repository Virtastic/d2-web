#include "Source/D2Common/Drlg/DrlgWarp.h"
#include "Source/D2Common/Drlg/D2DrlgLevelStrc.h"
#include "Source/D2Common/Drlg/DrlgRoom.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Common/DataTbls/LvlTbls.h"
#include "Source/D2Common/Drlg/D2DrlgActWarpsInfoStrc.h"
#include "Source/D2Common/Drlg/D2DrlgCoordsStrc.h"
#include "Source/D2Common/Drlg/D2DrlgOrthStrc.h"
#include "Source/D2Common/Drlg/D2DrlgStrc.h"
#include "Source/D2Common/Drlg/D2DrlgTileDataStrc.h"
#include "Source/D2Common/Drlg/Drlg.h"
#include "Source/D2Common/Drlg/DrlgLogic.h"
#include "Source/D2Common/Drlg/OutPlace.h"
#include "Source/D2Common/Drlg/OutRoom.h"
#include "Source/D2Common/Drlg/Preset.h"
#include "Source/D2Common/Drlg/RoomTile.h"
#include "Source/D2Common/Skills/Skills.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Headers/D2UnitAccess.h"

#ifndef D2_ALLOC_POOL_AT
#define D2_ALLOC_POOL_AT(pPool, size, szFile, nLine) Fog::Memory::AllocServerMemory((pPool), (size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_POOL_AT
#define D2_NEW_POOL_AT(pPool, T, szFile, nLine) ((T*)D2_ALLOC_POOL_AT((pPool), sizeof(T), (szFile), (nLine)))
#endif

#ifndef D2_FREE_POOL_AT
#define D2_FREE_POOL_AT(pPool, p, szFile, nLine) Fog::Memory::FreeServerMemory((pPool), (p), (szFile), (nLine), 0)
#endif

#ifndef D2_REALLOC_POOL_AT
#define D2_REALLOC_POOL_AT(pPool, p, size, szFile, nLine) Fog::Memory::ReAllocServerMemory((pPool), (p), (size), (szFile), (nLine), 0)
#endif

namespace D2Common::Drlg::DrlgRoom {

// Returns warp-id array for a level. Prefer pDrlg->pWarpsInfo override list; otherwise use LevelDefs.txt Warp[]. Halts if warps list exists but lacks terminator.
int * __fastcall GetWarpsIdIfExists(D2DrlgStrc * pDrlg, eD2LevelId eLevel) {
    D2LevelDefsTxt* pLevelDefs;
    D2DrlgActWarpsInfoStrc* pWarpsInfo = pDrlg->pWarpsInfo;
    while (true) {
      if (!pWarpsInfo) {
        pLevelDefs = DATATBLS::LvlTbls::LevelDefsGetLine(eLevel);
        return pLevelDefs->Warp;
      }
      if (pWarpsInfo->nLevelId == LEVEL_None) {
        break;
      }
      if (eLevel == pWarpsInfo->nLevelId) {
        return pWarpsInfo->nWarpId;
      }

      pWarpsInfo = pWarpsInfo->pNext;
    }

    Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x1a2);
    exit(-1);
}

// The warp-id array of the level.
inline int * __fastcall GetWarpsIdInline(D2DrlgLevelStrc * pLevel) {
    return GetWarpsIdIfExists(pLevel->pDrlg, pLevel->eD2LevelId);
}

} // namespace D2Common::Drlg::DrlgRoom

namespace D2Common::Drlg::DrlgWarp {

// Gets the warp destination level ID from the vis/warp array at the given warp index for a level.
int __fastcall GetWarpDestinationFromArray(D2DrlgLevelStrc * pLevel, uint8_t nWarpIndex) {
    int* pWarpIdArray = DrlgRoom::GetWarpsIdInline(pLevel);
    return pWarpIdArray[nWarpIndex];
}

} // namespace D2Common::Drlg::DrlgWarp

namespace D2Common::Drlg::DrlgRoom {

// Fetches warp-id array for level and calls LvlWarpInit(warpId, nDirection).
D2LvlWarpTxt * __fastcall GetWarpsIdIfExistsAndInit(D2DrlgLevelStrc * pLevel, uint8_t nIdIndex, uint8_t nDirection)
{
    int* pWarpIdArray = GetWarpsIdInline(pLevel);
    int nWarpId = pWarpIdArray[nIdIndex];
    return DATATBLS::LvlTbls::LvlWarpInit(nWarpId, nDirection);
}

// Returns the D2LvlWarpTxt record of the warp node whose Id matches the warp unit's class id, or NULL if the node is disabled.
D2LvlWarpTxt * __fastcall GetLvlWarpTxtForWarpUnit(D2RoomExStrc * pRoomEx, D2UnitStrc * pUnit) {
    uint32_t nClassId;
    D2DrlgRoomExRoomTileNodeStrc* pTileGrid = pRoomEx->pRoomTileNodes;
    if (!pUnit) {
      nClassId = -1;
    } else {
      nClassId = UnitGetClass(pUnit);
    }

    while (pTileGrid) {
      if (pTileGrid->pLvlWarpTxt->Id == (uint8_t)nClassId) {
        if (!pTileGrid->bEnabled) {
          return nullptr;
        }

        return pTileGrid->pLvlWarpTxt;
      }

      pTileGrid = pTileGrid->pRoomTileNext;
    }

    return nullptr;
}

} // namespace D2Common::Drlg::DrlgRoom

