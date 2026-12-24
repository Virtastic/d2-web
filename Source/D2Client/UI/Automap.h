#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/D2AutomapCellStrc.h"

// Forward declarations
struct D2AutomapLayerStrc;
struct D2DrlgTileDataStrc;
struct D2RoomExStrc;
struct D2RoomStrc;
struct D2RosterStrc;
struct D2UIMouseMsgStrc;
struct D2UnitStrc;
struct DC6;
typedef uint16_t eCollisionFlags;
typedef uint32_t eD2LevelId;
typedef uint32_t eD2MonsterAnimMode;
typedef uint32_t eD2PlayerAnimMode;

struct AutomapSeedHeader {
    int nHeaderMagic;
    uint32_t nSlotCursor;
    uint32_t anSeedSlots[4];
};

struct D2AutomapDrawCtxStrc {
    struct DC6 * pDC6; // the layer's cel file; compared against pAutoMapDC6[0]
    int nClipLeft;
    int nClipRight;
    int nClipTop;
    int nClipBottom;
    int nOffsetX; // added to the cell's screen X in the fade-1 proximity test
    int nOffsetY; // added to the cell's screen Y in the same test
};

struct D2AutomapFileEntryStrc {
    int nLayer;
    int nTileCount;
    int nMapType;
    uint32_t dwFloorDataSize; // read from the .map file with a 4-byte ReadFile (LoadLayerFromFile)
    uint32_t dwWallDataSize; // read from the .map file with a 4-byte ReadFile (LoadLayerFromFile)
    uint32_t dwObjectDataSize; // read from the .map file with a 4-byte ReadFile (LoadLayerFromFile)
    uint32_t dwExtraDataSize; // read from the .map file with a 4-byte ReadFile (LoadLayerFromFile)
    void * pFloorData; // serialized floor cells (SaveCurrentLayer); written after the header by sSaveLayerToFile, not stored in the file
    void * pWallData; // serialized wall cells; save side only
    void * pObjectData; // serialized object cells; save side only
    void * pExtraData; // serialized extra cells; save side only
};

#ifndef D2_DEFINED_D2AutomapRelatedTxt
#define D2_DEFINED_D2AutomapRelatedTxt
struct D2AutomapRelatedTxt {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    int nIndex;
    int nCount;
};

#endif // D2_DEFINED_D2AutomapRelatedTxt
#ifndef D2_DEFINED_D2AutomapStrc
#define D2_DEFINED_D2AutomapStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2AutomapStrc {
    D2AutomapCellStrc pAutomapCellList[512];
    struct D2AutomapStrc * pNext;
}; D2_PACKED_END

#endif // D2_DEFINED_D2AutomapStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2AutomapUnknown {
    size_t nFloorsSize;
    size_t nWallsSize;
    size_t nObjectsSize;
    size_t nExtrasSize;
    void * pFloors;
    void * pWalls;
    void * pObjects;
    void * pExtras;
}; D2_PACKED_END

#ifndef D2_DEFINED_uD2UnitMode
#define D2_DEFINED_uD2UnitMode
union uD2UnitMode {
    eD2PlayerAnimMode ePlayerMode; // match with plrmode..txt
    eD2MonsterAnimMode eMonsterMode; // match with monmode.txt
    eD2ObjectAnimMode eObjectMode; // match with objmode.txt
    eD2ItemAnimMode eItemMode; // holds up information about container
    eCollisionFlags eMissileCollision; // hold up information about missile collision
    uint32_t field_1c;
    uint32_t field_3;
};

#endif // D2_DEFINED_uD2UnitMode
// =============================================================================
// Global data (co-located with struct definitions)
// =============================================================================

namespace D2Client::UI::Automap {

extern struct D2AutomapStrc * sgpAutomapCellList;

void __stdcall MoveY16Plus(struct D2UIMouseMsgStrc * pMsg);
void __stdcall MoveY16Minus(struct D2UIMouseMsgStrc * pMsg);
void __stdcall MoveX16Plus(struct D2UIMouseMsgStrc * pMsg);
void __stdcall MoveX16Minus(struct D2UIMouseMsgStrc * pMsg);
void __stdcall OnKeyDownEnd(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InitPosition();
void __fastcall CenterOnPlayer(int32_t bForceCenter);
int32_t __stdcall GetFade();
int32_t __fastcall SetFade(int32_t nAutomapFade);
int32_t __stdcall GetCenters();
int32_t __fastcall SetCenters(int32_t nAutoMapCenters);
int32_t __stdcall GetLeft();
int32_t __fastcall SetLeft(int32_t nAutoMapLeft);
BOOL __stdcall GetParty();
int32_t __fastcall SetParty(int32_t nAutoMapParty);
int32_t __stdcall GetPartyNames();
int32_t __fastcall SetPartyNames(int32_t nAutoMapPartyNames);
void __fastcall RotateCellRight(uint32_t dwUnused, struct D2AutomapCellStrc * * ppRootNode);
void __fastcall RotateCellLeft(uint32_t dwUnused, struct D2AutomapCellStrc * * ppRootNode);
void __stdcall RebalanceTreeRight(struct D2AutomapCellStrc * * ppRootNode);
void __stdcall RebalanceTreeLeft(struct D2AutomapCellStrc * * ppCell);
int32_t __fastcall InsertCellIntoTree(struct D2AutomapCellStrc * pAutomapCell1, struct D2AutomapCellStrc * * pAutomapCell2);
struct D2AutomapCellStrc * __stdcall AllocCell();
void __stdcall AddCellByCoords(int16_t nCellNo, int16_t nPixelX, int16_t nPixelY, struct D2AutomapCellStrc * * ppTree, BOOL fSaved);
HANDLE __stdcall GetMapFileHandle();
void __fastcall CalcCellTreeSize(struct D2AutomapCellStrc * pAutomapCell, uint32_t * nSize);
void __fastcall SerializeCellTree(struct D2AutomapCellStrc * pAutomapCell);
void __stdcall SaveCurrentLayer();
void __stdcall FreeCurrentLayerCells();
void __stdcall LoadLayerFromFile();
void __stdcall RevealUnitsInRoom(struct D2RoomStrc * pRoom, struct D2AutomapCellStrc * * pAutomapCell);
void __stdcall RevealRoom(struct D2RoomStrc * pRoom, int32_t bForceReveal, struct D2AutomapLayerStrc * pAutomapLayer);
void __stdcall AutoMapUpdate();
void __stdcall SetRefreshDelay();
void __stdcall RevealRoomCallback(struct D2RoomStrc * pRoom);
void __stdcall AutoMapAddTown(eD2LevelId eLevel, uint32_t nCellNo, int32_t nX, int32_t nY);
void __fastcall DrawCellTree(struct D2AutomapCellStrc * pCell, struct D2AutomapDrawCtxStrc * apDC6Layers);
void __stdcall DrawMap();
void __stdcall DrawGamePassword();
void __stdcall DrawExpansionTag();
void __stdcall DrawLevelName();
void __stdcall DrawVersion();
void __stdcall DrawServerIP();
void __stdcall DrawDifficulty();
void __stdcall LoadDC6Sprites();
void __stdcall Init();
void __stdcall Free();
void __stdcall InitPaletteColors();
int __stdcall GetMiniMapType();
void __fastcall SetMiniMapType(int32_t nMiniMapType);
void __stdcall DrawPlayersAndParty();
void __stdcall Draw();
BOOL __stdcall GetPartyForEscMenuItem();
// 10 internal functions (defined in .cpp)

} // namespace D2Client::UI::Automap