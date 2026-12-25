#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/D2SeedStrc.h"
#include "Source/D2Common/Dungeon/Dungeon.h"
#include "Source/D2Common/Drlg/D2DrlgCoordsStrc.h"
#include "Source/D2Common/Drlg/D2DrlgGridStrc.h"
#include "Source/D2Common/Drlg/D2DrlgLevelDataList.h"

// Forward declarations
struct D2DrlgActStrc;
struct D2DrlgActWarpsInfoStrc;
struct D2DrlgAnimTileGridStrc;
struct D2DrlgFileStrc;
struct D2DrlgLevelStrc;
struct D2DrlgLevelWarpCoordinatesStrc;
struct D2DrlgMapStrc;
struct D2DrlgOrthStrc;
struct D2DrlgStrc;
struct D2DrlgTileDataStrc;
struct D2DrlgTileGridStrc;
struct D2DrlgTileLinkStrc;
struct D2DrlgVertexStrc;
struct D2PoolManagerStrc;
struct D2RoomExStrc;
struct D2RoomStrc;
struct D2TileLibraryEntryStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2GridCellFlags;
typedef uint32_t eD2Skills;
typedef uint32_t eDrlgDirection;
typedef uint8_t eAct;
struct D2DrlgLevelPlacementStrc;
#ifndef D2_DEFINED_FN_fAutoMap
#define D2_DEFINED_FN_fAutoMap
typedef void (__stdcall *fAutoMap)(struct D2RoomStrc * pDrlgRoomEx);
#endif
#ifndef D2_DEFINED_FN_fTownAutoMap
#define D2_DEFINED_FN_fTownAutoMap
typedef void (__stdcall *fTownAutoMap)(eD2LevelId eD2LevelId, int FileIndex, int nCenterX, int nCenterY);
#endif
#ifndef D2_DEFINED_FN_fpLevelDataFn1
#define D2_DEFINED_FN_fpLevelDataFn1
typedef int (__fastcall *fpLevelDataFn1)(struct D2DrlgLevelPlacementStrc * pLevelPlacement, int nIndexMax);
#endif
#ifndef D2_DEFINED_FN_fpLevelDataFn2
#define D2_DEFINED_FN_fpLevelDataFn2
typedef uint8_t (__fastcall *fpLevelDataFn2)(struct D2DrlgLevelStrc * pDrlgLevel, int nNodeIndex, int * param_1_00);
#endif

#ifndef D2_DEFINED_D2DrlgActEnvironmentData
#define D2_DEFINED_D2DrlgActEnvironmentData
struct D2DrlgActEnvironmentData {
    int nLenght;
    int nEnvData;
    int nLightColorRGB; // Packed RGB: byte[0]=R, byte[1]=G, byte[2]=B for global ambient light
};

#endif // D2_DEFINED_D2DrlgActEnvironmentData
#ifndef D2_DEFINED_D2DrlgExitPointStrc
#define D2_DEFINED_D2DrlgExitPointStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgExitPointStrc {
    int nWorldX; // Exit point world X
    int nWorldY; // Exit point world Y
    uint8_t eType; // Exit type/direction code (e.g. 0..4); written byte-wide, 4=none
    uint8_t _pad9[3]; // padding
    int field_C; // unknown (unused in observed exit functions)
    int field_10; // unknown (unused in observed exit functions)
}; D2_PACKED_END

#endif // D2_DEFINED_D2DrlgExitPointStrc
struct D2DrlgFileCacheNodeStrc {
    char szName[260]; // cached DS1 filename (key)
    uint32_t nRefCount; // InterlockedIncrement refcount
    struct D2DrlgFileStrc * pDrlgFile; // the cached parsed file
    struct D2DrlgFileCacheNodeStrc * pNext; // next cache node (self-ptr, set below)
};

#ifndef D2_DEFINED_D2DrlgLevelDataList
#define D2_DEFINED_D2DrlgLevelDataList
struct D2DrlgLevelDataList {
    D2DrlgLevelDataEntry aEntry[15];
};

#endif // D2_DEFINED_D2DrlgLevelDataList
#ifndef D2_DEFINED_D2DrlgLevelDataPresetArea
#define D2_DEFINED_D2DrlgLevelDataPresetArea
struct D2DrlgLevelDataPresetArea {
    struct D2DrlgMapStrc * pDrlgMap; // Pointer to the main DrlgMap for this preset level. Set in InitializeRoomEx via AllocDrlgMap. Cleared to NULL on free.
    int nPickedFile; // Index of the randomly picked map file variant (0-based). Set from RandomRandomNumberSelector over LvlPrest.Files count. -1 if only one file variant.
};

#endif // D2_DEFINED_D2DrlgLevelDataPresetArea
#ifndef D2_DEFINED_D2DrlgLevelLinkNodeStrc
#define D2_DEFINED_D2DrlgLevelLinkNodeStrc
struct D2DrlgLevelLinkNodeStrc {
    int nLevelPrestId; // LvlPrest.txt id the files belong to
    int nFileCount; // Files the preset has
    int nFileIndex; // File used last; the next use takes the one after it
    struct D2DrlgLevelLinkNodeStrc * pNext; // Next node in linked list (confirmed from free loop)
};

#endif // D2_DEFINED_D2DrlgLevelLinkNodeStrc
#ifndef D2_DEFINED_D2DrlgLevelPlacementStrc
#define D2_DEFINED_D2DrlgLevelPlacementStrc
#pragma pack(push, 1)
struct D2DrlgLevelPlacementStrc {
    D2SeedStrc sSeed;
    D2DrlgCoordsStrc aCoordsAndSize[15];
    struct D2DrlgLevelDataList * pLevelData;
    int aCurrentDir[15];
    int aInitialDir[15];
    int aStepCounter[15];
    int aFlipState[15];
    int nCurrentNode;
    eD2LevelId neD2LevelId;
};
#pragma pack(pop)

#endif // D2_DEFINED_D2DrlgLevelPlacementStrc
struct D2DrlgOutRoomPathNodeStrc {
    int nFCost;
    int nHCost;
    int nGCost;
    int nX;
    int nY;
    int nDirStepCount;
    char * pDirDelta;
    uint8_t nDirection;
    uint8_t field_0x1d;
    uint8_t field_0x1e;
    uint8_t field_0x1f;
    struct D2DrlgOutRoomPathNodeStrc * pParent;
    struct D2DrlgOutRoomPathNodeStrc * pChild;
};

#ifndef D2_DEFINED_D2DrlgPresetTypeIndexStrc
#define D2_DEFINED_D2DrlgPresetTypeIndexStrc
struct D2DrlgPresetTypeIndexStrc {
    int nLevelId;
    int nFirstIndex;
    int nLastIndex;
};

#endif // D2_DEFINED_D2DrlgPresetTypeIndexStrc
#ifndef D2_DEFINED_D2DrlgPresetTypeStrc
#define D2_DEFINED_D2DrlgPresetTypeStrc
struct D2DrlgPresetTypeStrc {
    int nOrientation;
    int nType;
    int nSubIndex;
    int nUnitId;
    int eUnitType;
    int nOffsetX; // added to the room-to-world X before bounds check
    int nOffsetY; // added to the room-to-world Y before bounds check
};

#endif // D2_DEFINED_D2DrlgPresetTypeStrc
struct D2DrlgRoomExNearNodeStrc {
    struct D2RoomExStrc * pRoomEx;
    uint8_t field_0x4;
    uint8_t field_0x5;
    uint8_t field_0x6;
    uint8_t field_0x7;
    BOOL bIsDrlgTypePresetArea;
    int nNextCount;
    struct D2DrlgCoordsStrc * psCoordinatesAndSize;
    struct D2DrlgRoomExNearNodeStrc * pSub00Next;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgRoomExTileBucketStrc {
    struct D2DrlgTileLinkStrc * pMapLinks; // Mirrors D2DrlgTileGridStrc.pMapLinks (struct struct D2DrlgTileLinkStrc*)
    struct D2DrlgAnimTileGridStrc * pAnimTiles; // Mirrors D2DrlgTileGridStrc.pAnimTiles (struct struct D2DrlgAnimTileGridStrc*)
    struct D2DrlgRoomExTileBucketStrc * nNext;
    int nFloors; // Mirrors D2DrlgTileGridStrc.nFloors — current floor tile write index
    int nShadows; // Mirrors D2DrlgTileGridStrc.nShadows — current shadow/roof tile write index
    D2DrlgRoomTilesStrc Tiles;
}; D2_PACKED_END

struct D2DrlgRoomTilesListStrc {
    struct D2RoomExStrc * pRoomEx;
    struct D2DrlgTileGridStrc * pLvl;
    struct D2DrlgRoomTilesListStrc * nNext;
    uint32_t field3_0xc;
    int nTileNumber;
    struct D2DrlgRoomTilesStrc * pTitles;
};

#ifndef D2_DEFINED_D2DrlgWallLayerGridsStrc
#define D2_DEFINED_D2DrlgWallLayerGridsStrc
struct D2DrlgWallLayerGridsStrc {
    struct D2RoomExStrc * pRoomEx; // Target room being processed
    struct D2DrlgGridStrc * apTileTypeGrids[4]; // Per-wall-layer tile type grids (pDrlgGrid[0..3]); iterated in parallel with apWallGrids up to nWallLayerCount
    struct D2DrlgGridStrc * apWallGrids[4]; // Per-wall-layer wall flag grids; array of 4, only first nWallLayerCount slots used
    struct D2DrlgGridStrc * pFloorGrid; // Floor flags grid for the room
    int nUnk_0x28; // Set to 0 during init
    int nWallLayerCount; // Number of wall layers from DS1 file; bounds apWallGrids/apTileTypeGrids iteration loops
    int nSubTypeLookupId; // LvlDefs txt sub-type entry index (SubWaypoint or SubShrine) for this room
    int nSubTypeIndex; // Current iteration index within the sub-type set (0-based)
    int nSubTypeCount; // Number of sub-type entries to process (from room eRoomExFlags bits)
};

#endif // D2_DEFINED_D2DrlgWallLayerGridsStrc
#ifndef D2_DEFINED_D2LvlMazeTxt
#define D2_DEFINED_D2LvlMazeTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2LvlMazeTxt {
    eD2LevelId Level; // ID from D2LevelsTxt
    int Rooms[3]; // the minimum number of .ds1 map sections that will make up the maze in Normal, Nightmare and Hell difficulties.
    int SizeX; // The size in the X\Y direction of any component ds1 map section.
    int SizeY; // The size in the X\Y direction of any component ds1 map section.
    int Merge; // Possibly related to how adjacent .ds1s are connected with each other, but what the different values are for is unknown.
}; D2_PACKED_END

#endif // D2_DEFINED_D2LvlMazeTxt
#ifndef D2_DEFINED_D2LvlSubTxt
#define D2_DEFINED_D2LvlSubTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2LvlSubTxt {
    int Type;
    char File[60];
    int CheckAll;
    int BordType;
    int Dt1Mask;
    int GridSize;
    struct D2DrlgFileStrc * pDrlgFile;
    D2DrlgGridStrc pTileTypeGrid[4];
    D2DrlgGridStrc pWallGrid[4];
    D2DrlgGridStrc pFloorGrid;
    D2DrlgGridStrc pShadowGrid;
    int Prob[5];
    int Trials[5];
    int Max[5];
    int Expansion;
}; D2_PACKED_END

#endif // D2_DEFINED_D2LvlSubTxt
struct DrlgVertBorderVariantPair {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    int nLeftVariant; // 0x1a (left/alternate) preset file-index variant
    int nRightVariant; // 0x1b (right/primary) preset file-index variant
};

#ifndef D2_DEFINED_D2DrlgLevelDataWildernessLevel
#define D2_DEFINED_D2DrlgLevelDataWildernessLevel
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgLevelDataWildernessLevel {
    uint32_t dwFlags; // Flags: 0x04=right border, 0x08=left border, 0x10=mid split, 0x20=has corner fill, 0x40=has preset placed, 0x80=top-left town, 0x100=top-right town, 0x200=left town, 0x400=bottom-left town
    D2DrlgGridStrc sGridPreset; // Grid for preset level IDs / orientation
    D2DrlgGridStrc sGridLink; // Grid for vis/link flags between adjacent levels
    D2DrlgGridStrc sGridOutdoor; // Grid for outdoor placement flags (borders, presets, waypoints, shrines)
    D2DrlgGridStrc sGridMisc; // Grid for miscellaneous outdoor flags
    eD2GridCellFlags * pGridCoordsCellFlags; // Coords grid cell flags array (initialized to NULL)
    int * pGridCoordsRowOffsets; // Coords grid row offsets array (initialized to NULL)
    int nGridCoordsWidth; // Coords grid width = WorldSize.x / 8
    int nGridCoordsHeight; // Coords grid height = WorldSize.y / 8
    struct D2DrlgVertexStrc * pVertices; // Main vertex circular linked list defining level boundary
    struct D2DrlgVertexStrc * pAdjacentVertices[6]; // Per-exit adjacent-level vertex lists / path heads, indexed by exit index (0..5)
    D2DrlgExitPointStrc aExitPoints1[6]; // Per-exit point array (6 exits). Built by BuildExitPointArray; source side in FindPathBetweenExits
    D2DrlgExitPointStrc aExitPoints2[6]; // Per-exit point array (6 exits). START coords in FindPathBetweenExits
    D2DrlgExitPointStrc aExitPoints3[6]; // Per-exit point array (6 exits). TARGET coords in FindPathBetweenExits
    D2DrlgExitPointStrc aExitPoints4[6]; // Per-exit point array (6 exits). Computed target positions by CalcExitTargetPositions
    int nExitCount; // Number of exit points (0..6); zeroed then incremented as exits are built
    struct D2DrlgOrthStrc * pOrthData; // Linked list of orthogonal room connection data, freed by FreeRoomData
}; D2_PACKED_END

#endif // D2_DEFINED_D2DrlgLevelDataWildernessLevel
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgOutRoomPathPoolStrc {
    struct D2DrlgOutRoomPathNodeStrc * pHead;
    D2DrlgOutRoomPathNodeStrc aNodes[900];
    int nNodeCount;
}; D2_PACKED_END

#ifndef D2_DEFINED_D2DrlgPresetTypeTablesStrc
#define D2_DEFINED_D2DrlgPresetTypeTablesStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgPresetTypeTablesStrc {
    D2DrlgPresetTypeIndexStrc aIndex[37];
    int nAlignPad;
    D2DrlgPresetTypeStrc aTypes[34];
}; D2_PACKED_END

#endif // D2_DEFINED_D2DrlgPresetTypeTablesStrc
namespace D2Common::Drlg {

void __fastcall PlayerSetSkillHitFlagAndStoreTarget(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nUnitType, int32_t nUid);
int32_t __stdcall LevelDefsGetLevelType(eD2LevelId eLevel);
eAct __stdcall GetActNoFromLevelNumber(eD2LevelId eLevel);
int32_t __stdcall LevelDefsGetSaveMonsters(eD2LevelId eLevel);
int32_t __stdcall LevelDefsGetLOSDraw(eD2LevelId eLevel);
void __stdcall CheckAll(struct D2DrlgWallLayerGridsStrc * pWallLayerGrids, struct D2LvlSubTxt * pSubTxt);
BOOL __fastcall LevelDataEntry(struct D2DrlgLevelPlacementStrc * pLevelPlacement);
// Loads act-specific town tile project (.dt1) for Acts I–III by building a DATA\GLOBAL\Tiles path and loading into pDrlg->apTileProjects.
void __fastcall LoadTileProjects(struct D2DrlgStrc * pDrlg);
void __fastcall FreeDrlgActMisc(struct D2DrlgStrc * pDrlg);
eD2LevelId __fastcall GetHoradricStaffTombLevelId(struct D2DrlgStrc * pDrlg);
eDrlgDirection __fastcall GetDirectionFromCoordinates(struct D2DrlgCoordsStrc * pDrlgCoords, struct D2DrlgCoordsStrc * pDrlgCoords2);
// The run at -0x2c is ONE 32-byte D2DrlgRoomCoordsStrc.
void __fastcall RollSeed(struct D2DrlgStrc * pDrlg, struct D2RoomExStrc * pRoomEx);
struct D2DrlgLevelWarpCoordinatesStrc * __fastcall GetWarpCoordinatesFromRoomEx(struct D2RoomExStrc * pRoomEx);
void __stdcall InitLevel(struct D2DrlgLevelStrc * pLevel);
// Gets the bounding rectangle (min/max X/Y) of all rooms in a level by iterating pRoomExFirst linked list and comparing each room's sCoords.
void __fastcall GetMinAndMaxCoordinatesFromLevel(struct D2DrlgLevelStrc * pLevel, int * pOutMinX, int * pOutMinY, int * pOutMaxX, int * pOutMaxY);
void __fastcall AdjustRoomCoordinates(struct D2DrlgLevelStrc * pLevel);
struct D2RoomExStrc * __fastcall GetRoomOfCoord(struct D2DrlgLevelStrc * pLevel, int32_t nX, int32_t nY);
BOOL __fastcall LevelCheckIfLevelIsTown(eD2LevelId eLevel);
BOOL __fastcall ReturnFalseForLevel(eD2LevelId eLevelId);
int __fastcall GetDrlgTypeFromLevelId(eD2LevelId eLevel);
int __fastcall GetRoomByCoordsByLevel(struct D2DrlgStrc * pDrlg, int32_t nX, int32_t nY);
struct D2DrlgActWarpsInfoStrc * __fastcall AllocWarpsInfo(struct D2DrlgStrc * pDrlg, eD2LevelId eLevel);
struct D2DrlgActWarpsInfoStrc * __fastcall SetWarpConnection(struct D2DrlgActWarpsInfoStrc * pDrlgActWarpsInfo, eD2LevelId eLevel, int32_t nWarpId, int32_t nWarpInfoIndex);
eAct __stdcall LvlTypesGetActFromLvlTypeId(int32_t nLvlTypeId);
BOOL __fastcall CheckFlag0x1(struct D2DrlgStrc * pDrlg);
void __fastcall InitCache(struct D2DrlgStrc * pDrlg, struct D2DrlgTileDataStrc * pDrlgActSub18);
struct D2DrlgLevelStrc * __fastcall AllocDrlgLevel(struct D2DrlgStrc * pDrlg, eD2LevelId eLevel);
// Finds a D2DrlgLevelStrc by level ID in the pDrlg->pLevel linked list. If not found, allocates a new level via AllocDrlgLevel.
struct D2DrlgLevelStrc * __stdcall GetLevelAndAlloc(struct D2DrlgStrc * pDrlg, int eLevelId);
int32_t __fastcall ActMiscCountLevelRooms(struct D2DrlgStrc * pDrlg, eD2LevelId eLevel);
struct D2RoomExStrc * __fastcall GetRoomOfCoords(int32_t nX, int32_t nY, struct D2DrlgStrc * pDrlg, struct D2RoomExStrc * pRoom, struct D2DrlgLevelStrc * pLevel);
void __fastcall SetLevelSizeAndAlignVsDependentLevel(struct D2DrlgStrc * pDrlg, struct D2DrlgLevelStrc * pLevel);
struct D2DrlgStrc * __fastcall AllocDrlgActMisc(struct D2DrlgActStrc * pAct, eAct nActNo, struct D2PoolManagerStrc * pDS1MemPool, uint32_t dwInitSeed, eD2LevelId nTownLevelId, DWORD dwFlags, ::SGAMEDATA * pGame, BYTE nDifficulty, fAutoMap pfAutoMap, fTownAutoMap pfTownAutoMap);
void __fastcall AddActiveCountToDrlgLevel(struct D2DrlgLevelStrc * pLevel, int32_t nCount);
void __fastcall ChangeActiveRoomBetweenLevels(struct D2RoomExStrc * pRoomEx, struct D2RoomExStrc * pRoomEx2);
// Frees room tile data and near-room arrays for neighboring level rooms.
BOOL __stdcall FreeAdjacentLevelRoomData(struct D2DrlgLevelStrc * pLevel);
void __fastcall FreeInactiveLevelData(struct D2DrlgStrc * pDrlg);
BOOL __stdcall ReturnFalse();
void __fastcall PropagateAnimationData(struct D2RoomExStrc * pRoomExSrc, struct D2RoomExStrc * pRoomExDst);
// Looks up tile library entry by type/index/subindex, randomly selects variant.
struct D2TileLibraryEntryStrc * __fastcall FindHTile(struct D2RoomExStrc * pRoomEx, int nTileType, uint32_t nGridFlags);
void __fastcall FreeRoomEx(struct D2RoomExStrc * pRoomEx, BOOL bServerSide);
// Loads DT1 tile files from LvlTypes.txt based on nDT1Mask, plus Blank/InvisWal/Warp.dt1.
void __fastcall InitTileData(struct D2RoomExStrc * pRoomEx);
// Frees all grid and file data from a maze room's preset data.
void __fastcall FreeDrlgFile(struct D2LvlSubTxt * pLvlSubTxtRecord);
uint32_t __fastcall RollLevelSubstitutionMask(struct D2RoomExStrc * pRoomEx, int32_t nSubType, int32_t nSubTheme);
void __fastcall SubTypeWpShrine(struct D2DrlgWallLayerGridsStrc * pWallLayerGrids);
// Returns whether the room's selected preset is a single-file type.
BOOL __fastcall IsPresetSingleFile(struct D2DrlgLevelStrc * pDrlgMap);
BOOL __fastcall LDE1(struct D2DrlgLevelPlacementStrc * pLevelPlacement);
BOOL __fastcall LDE2(struct D2DrlgLevelPlacementStrc * pLevelPlacement);
BOOL __fastcall LDE4(struct D2DrlgLevelPlacementStrc * pLevelPlacement);
BOOL __fastcall LDE3(struct D2DrlgLevelPlacementStrc * pLevelPlacement);
BOOL __fastcall LDE5(struct D2DrlgLevelPlacementStrc * pLevelPlacement);
BOOL __fastcall Adjacent2DirRandom(struct D2DrlgLevelPlacementStrc * pLevelPlacement);
BOOL __fastcall Adjacent8DirAligned(struct D2DrlgLevelPlacementStrc * pLevelPlacement);
BOOL __fastcall Adjacent4DirMirrored(struct D2DrlgLevelPlacementStrc * pLevelPlacement);
int32_t __fastcall CheckPlacementList1(struct D2DrlgLevelPlacementStrc * pLevelPlacement, int32_t nIndexMax);
int __fastcall CheckPlacementList2WithGap(struct D2DrlgLevelPlacementStrc * pLevelPlacement, int32_t nIndexMax);
int32_t __fastcall CheckPlacementList1B(struct D2DrlgLevelPlacementStrc * pLevelPlacement, int32_t nIndexMax);
int __fastcall CheckPlacementList2(struct D2DrlgLevelPlacementStrc * pLevelPlacement, int32_t nIndexMax);
int32_t __fastcall CheckPlacementList3(struct D2DrlgLevelPlacementStrc * pLevelPlacement, int32_t nIndexMax);
int32_t __fastcall CheckPlacementList1C(struct D2DrlgLevelPlacementStrc * pLevelPlacement, int32_t nIndexMax);
int __fastcall CheckPlacementList2B(struct D2DrlgLevelPlacementStrc * pLevelPlacement, int32_t nIndexMax);
void __fastcall SetWildernessLevelFlags(struct D2DrlgLevelStrc * pLevel, int nNodeOffset, int * nDirTableBase);
void __fastcall OrFlagOnCellList(struct D2DrlgGridStrc * nGridPtr, struct D2DrlgVertexStrc * pnCellNode, int32_t nFlag);
void __fastcall AllocAndInitRoomGrids(struct D2RoomExStrc * pRoomEx);
void __fastcall InitOutdoorRoom(struct D2RoomExStrc * pRoomEx);
// Returns nonzero if outdoor border flag (0x80) is set in room data.
uint32_t __fastcall HasOutdoorBorderFlag(struct D2RoomExStrc * pRoomEx);
BOOL __fastcall OrientedFixedOffset(struct D2DrlgLevelPlacementStrc * pLevelPlacement);
BOOL __fastcall OrientedAbsolutePos(struct D2DrlgLevelPlacementStrc * pLevelPlacement);
// Positions the node relative to its predecessor using a 4-entry offset table indexed by (curDir*2 + prevDir), from gnDrlgLevelGenerationState/Flags globals.
BOOL __fastcall OrientedTableLookup(struct D2DrlgLevelPlacementStrc * pLevelPlacement);
void __fastcall BuildKurastDocktownBorders(struct D2DrlgLevelStrc * pLevel);
void __fastcall BuildKurastUpperBorders(struct D2DrlgLevelStrc * pLevel);
void __fastcall BuildKurastCausewayBorders(struct D2DrlgLevelStrc * pLevel);
void __fastcall FindLeftExitPosition(struct D2DrlgLevelStrc * pLevel, int * pOutX, int * pOutY);
// Autotiling: computes 8-bit neighbor mask, looks up wall orientation from 256-entry table.
void __stdcall CalcWallOrientations(struct D2RoomExStrc * pLevel);
// Orchestrator: initializes grid, clips vertices, computes wall orientations for Act1 outdoor rooms.
void __fastcall InitAct1RoomGridCells(struct D2DrlgLevelStrc * pLevel, struct D2RoomExStrc * pLevelRoom);
void __stdcall BuildExitPointArray(struct D2DrlgLevelStrc * pLevel);
void __stdcall CalcExitTargetPositions(struct D2DrlgLevelStrc * pLevel);
// Main exit linker: builds exits, computes targets, A* pathfinds, builds vertex paths.
void __fastcall LinkOutdoorRoomExits(struct D2DrlgLevelStrc * pLevel);
// Core A* loop: expands nodes, computes f=g+h, uses 900-node pool.
struct D2DrlgOutRoomPathNodeStrc * __stdcall PathSearchStep(struct D2DrlgOutRoomPathPoolStrc * ppNodeList, int32_t nMaxFCost, struct D2DrlgLevelStrc * pLevelCtx, int * pnTargetPos);
BOOL __fastcall FindPathBetweenExits(struct D2DrlgLevelStrc * pLevel, int32_t nExitIndex);
// 21 internal functions (defined in .cpp)

} // namespace D2Common::Drlg