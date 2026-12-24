#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Drlg/D2DrlgGridStrc.h"

// Forward declarations
struct D2AiGeneralStrc;
struct D2CoordStrc;
struct D2DrlgCoordsStrc;
struct D2DrlgFileStrc;
struct D2DrlgLevelStrc;
struct D2DrlgMapStrc;
struct D2DrlgStrc;
struct D2DrlgVertexStrc;
struct D2MapAIStrc;
struct D2PoolManagerStrc;
struct D2RoomExStrc;
struct D2SeedStrc;
struct SGAMEDATA;
typedef uint32_t eD2LevelId;
typedef uint32_t eD2UnitType;

struct D2DrlgRoomExDataPresetWorldCoordinatesBurialGrounds;

#ifndef D2_DEFINED_D2DrlgCoordStrc
#define D2_DEFINED_D2DrlgCoordStrc
struct D2DrlgCoordStrc {
    int nPosX;
    int nPosY;
    int nWidth;
    int nHeight;
};

#endif // D2_DEFINED_D2DrlgCoordStrc
#ifndef D2_DEFINED_D2DrlgPresetRoomStrc
#define D2_DEFINED_D2DrlgPresetRoomStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgPresetRoomStrc {
    int nLevelPrest;
    int nPickedFile;
    struct D2DrlgMapStrc * pMap;
    uint32_t nFlags;
    D2DrlgGridStrc pWallGrid[4];
    D2DrlgGridStrc pOrientationGrid[4];
    D2DrlgGridStrc pFloorGrid[2];
    D2DrlgGridStrc pCellGrid;
    struct D2DrlgGridStrc * pMazeGrid;
    POINT * pNavigationPoints; // world points of the room's tomb/grave tiles (Burial Grounds etc.); the duplicate type D2DrlgRoomExDataPreset names this slot sWorldPointsBurialGrounds
    int nNavigationPointsCount; // count for pNavigationPoints (nWorldPointsBurialGroundsSize in D2DrlgRoomExDataPreset)
}; D2_PACKED_END

#endif // D2_DEFINED_D2DrlgPresetRoomStrc
struct D2DrlgRoomExDataPreset {
    int Def;
    uint8_t field_0x4;
    uint8_t field_0x5;
    uint8_t field_0x6;
    uint8_t field_0x7;
    uint8_t field_0x8;
    uint8_t field_0x9;
    uint8_t field_0xa;
    uint8_t field_0xb;
    uint8_t field_0xc;
    uint8_t field_0xd;
    uint8_t field_0xe;
    uint8_t field_0xf;
    uint8_t field_0x10;
    uint8_t field_0x11;
    uint8_t field_0x12;
    uint8_t field_0x13;
    uint8_t field_0x14;
    uint8_t field_0x15;
    uint8_t field_0x16;
    uint8_t field_0x17;
    uint8_t field_0x18;
    uint8_t field_0x19;
    uint8_t field_0x1a;
    uint8_t field_0x1b;
    uint8_t field_0x1c;
    uint8_t field_0x1d;
    uint8_t field_0x1e;
    uint8_t field_0x1f;
    uint8_t field_0x20;
    uint8_t field_0x21;
    uint8_t field_0x22;
    uint8_t field_0x23;
    uint8_t field_0x24;
    uint8_t field_0x25;
    uint8_t field_0x26;
    uint8_t field_0x27;
    uint8_t field_0x28;
    uint8_t field_0x29;
    uint8_t field_0x2a;
    uint8_t field_0x2b;
    uint8_t field_0x2c;
    uint8_t field_0x2d;
    uint8_t field_0x2e;
    uint8_t field_0x2f;
    uint8_t field_0x30;
    uint8_t field_0x31;
    uint8_t field_0x32;
    uint8_t field_0x33;
    uint8_t field_0x34;
    uint8_t field_0x35;
    uint8_t field_0x36;
    uint8_t field_0x37;
    uint8_t field_0x38;
    uint8_t field_0x39;
    uint8_t field_0x3a;
    uint8_t field_0x3b;
    uint8_t field_0x3c;
    uint8_t field_0x3d;
    uint8_t field_0x3e;
    uint8_t field_0x3f;
    uint8_t field_0x40;
    uint8_t field_0x41;
    uint8_t field_0x42;
    uint8_t field_0x43;
    uint8_t field_0x44;
    uint8_t field_0x45;
    uint8_t field_0x46;
    uint8_t field_0x47;
    uint8_t field_0x48;
    uint8_t field_0x49;
    uint8_t field_0x4a;
    uint8_t field_0x4b;
    uint8_t field_0x4c;
    uint8_t field_0x4d;
    uint8_t field_0x4e;
    uint8_t field_0x4f;
    uint8_t field_0x50;
    uint8_t field_0x51;
    uint8_t field_0x52;
    uint8_t field_0x53;
    uint8_t field_0x54;
    uint8_t field_0x55;
    uint8_t field_0x56;
    uint8_t field_0x57;
    uint8_t field_0x58;
    uint8_t field_0x59;
    uint8_t field_0x5a;
    uint8_t field_0x5b;
    uint8_t field_0x5c;
    uint8_t field_0x5d;
    uint8_t field_0x5e;
    uint8_t field_0x5f;
    uint8_t field_0x60;
    uint8_t field_0x61;
    uint8_t field_0x62;
    uint8_t field_0x63;
    uint8_t field_0x64;
    uint8_t field_0x65;
    uint8_t field_0x66;
    uint8_t field_0x67;
    uint8_t field_0x68;
    uint8_t field_0x69;
    uint8_t field_0x6a;
    uint8_t field_0x6b;
    uint8_t field_0x6c;
    uint8_t field_0x6d;
    uint8_t field_0x6e;
    uint8_t field_0x6f;
    uint8_t field_0x70;
    uint8_t field_0x71;
    uint8_t field_0x72;
    uint8_t field_0x73;
    uint8_t field_0x74;
    uint8_t field_0x75;
    uint8_t field_0x76;
    uint8_t field_0x77;
    uint8_t field_0x78;
    uint8_t field_0x79;
    uint8_t field_0x7a;
    uint8_t field_0x7b;
    uint8_t field_0x7c;
    uint8_t field_0x7d;
    uint8_t field_0x7e;
    uint8_t field_0x7f;
    uint8_t field_0x80;
    uint8_t field_0x81;
    uint8_t field_0x82;
    uint8_t field_0x83;
    uint8_t field_0x84;
    uint8_t field_0x85;
    uint8_t field_0x86;
    uint8_t field_0x87;
    uint8_t field_0x88;
    uint8_t field_0x89;
    uint8_t field_0x8a;
    uint8_t field_0x8b;
    uint8_t field_0x8c;
    uint8_t field_0x8d;
    uint8_t field_0x8e;
    uint8_t field_0x8f;
    uint8_t field_0x90;
    uint8_t field_0x91;
    uint8_t field_0x92;
    uint8_t field_0x93;
    uint8_t field_0x94;
    uint8_t field_0x95;
    uint8_t field_0x96;
    uint8_t field_0x97;
    uint8_t field_0x98;
    uint8_t _pad0x99[0x41];
    uint8_t field_0xda;
    uint8_t field_0xdb;
    uint8_t field_0xdc;
    uint8_t field_0xdd;
    uint8_t field_0xde;
    uint8_t field_0xdf;
    uint8_t field_0xe0;
    uint8_t field_0xe1;
    uint8_t field_0xe2;
    uint8_t field_0xe3;
    uint8_t field_0xe4;
    uint8_t field_0xe5;
    uint8_t field_0xe6;
    uint8_t field_0xe7;
    uint8_t field_0xe8;
    uint8_t field_0xe9;
    uint8_t field_0xea;
    uint8_t field_0xeb;
    uint8_t field_0xec;
    uint8_t field_0xed;
    uint8_t field_0xee;
    uint8_t field_0xef;
    struct D2DrlgRoomExDataPresetWorldCoordinatesBurialGrounds * sWorldPointsBurialGrounds;
    int nWorldPointsBurialGroundsSize;
};

#ifndef D2_DEFINED_D2DrlgRoomExDataPresetWorldCoordinatesBurialGrounds
#define D2_DEFINED_D2DrlgRoomExDataPresetWorldCoordinatesBurialGrounds
struct D2DrlgRoomExDataPresetWorldCoordinatesBurialGrounds {
    POINT PointsList[6]; // A list of points where BloodRaven is moving to
};

#endif // D2_DEFINED_D2DrlgRoomExDataPresetWorldCoordinatesBurialGrounds
#ifndef D2_DEFINED_D2LvlPrestTxt
#define D2_DEFINED_D2LvlPrestTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2LvlPrestTxt {
    int Def;
    eD2LevelId LevelId;
    int Populate;
    int Logicals;
    int Outdoors;
    int Animate;
    int KillEdge;
    int FillBlanks;
    int Expansion;
    int nFrameStep; // animated-tile frame step (8.8) passed to AllocAnimTiles, 0x50 when zero; AllocTxtLvlprest parses no column into it
    int SizeX;
    int SizeY;
    int AutoMap;
    int Scan;
    int Pops;
    int PopPad;
    int Files;
    char File[6][60];
    int Dt1Mask;
}; D2_PACKED_END

#endif // D2_DEFINED_D2LvlPrestTxt
#ifndef D2_DEFINED_D2PathPosStrc
#define D2_DEFINED_D2PathPosStrc
struct D2PathPosStrc {
    int nDirection;
    int nXpos;
    int nYpos;
};

#endif // D2_DEFINED_D2PathPosStrc
#ifndef D2_DEFINED_D2MapAIStrc
#define D2_DEFINED_D2MapAIStrc
struct D2MapAIStrc {
    int nSize;
    struct D2PathPosStrc * pPosition;
};

#endif // D2_DEFINED_D2MapAIStrc
#ifndef D2_DEFINED_D2AiGeneralStrc
#define D2_DEFINED_D2AiGeneralStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2AiGeneralStrc {
    int nFunctionId;
    void (__fastcall *fpFunction)(::SGAMEDATA *, struct D2UnitStrc *, struct D2AiParamStrc *);
    int nAiFlags;
    int nOwnerGUID;
    eD2UnitType eOwnerType;
    int nArgs[3];
    struct D2MonsterAiCmdStrc * pCmdCurrent;
    struct D2MonsterAiCmdStrc * pCmdLast;
    struct SGAMEDATA * pGame;
    int nOwnerGUIDEx;
    eD2UnitType eOwnerTypeEx;
    struct D2MonsterDataMinionList * pMinionList;
    struct D2MapAIStrc * pMapAi;
    int nMinionSpawnClassId;
}; D2_PACKED_END

#endif // D2_DEFINED_D2AiGeneralStrc
#ifndef D2_DEFINED_D2PresetUnitStrc
#define D2_DEFINED_D2PresetUnitStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2PresetUnitStrc {
    int nMode; // Mode flag - 1 for monsters from monpreset.txt, 3 for items (item code encoded)
    int nClassId; // Unit class ID - MonStats ID for monsters, Object ID for objects
    int nPosX; // X position in world coordinates (sub-tile units)
    struct D2PresetUnitStrc * pPresetUnitNext; // Next preset unit in linked list
    struct D2MapAIStrc * pMapAI; // path points: {nSize, D2PathPosStrc[nSize]}; ParsePresetsOfDrlgFile fills it, CopyMapAI deep-copies it
    eD2UnitType eType; // Unit type (UNIT_MONSTER=1, UNIT_OBJECT=2, UNIT_ITEM=4, UNIT_WARP=5)
    int nPosY; // Y position in world coordinates (sub-tile units)
    int nFlags; // Flags bitmask (bit 0 = auto-generated object)
}; D2_PACKED_END

#endif // D2_DEFINED_D2PresetUnitStrc
union DRLGPRESET_BuildPresetArea_Slotm10 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct D2DrlgStrc * pDrlg;
    int nWallLayerIndex;
};

union DRLGROOMEX_InitializePresetRoom_Slotm10 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct D2DrlgGridStrc * pCurrentGrid;
    int nWallLayersLeft;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgGridTileDataStrc {
    D2DrlgCoordStrc tCoord;
    struct D2RoomExStrc * pRoom;
    struct D2PoolManagerStrc * pMemory;
    struct D2DrlgGridStrc * pGrid;
    struct D2DrlgPresetRoomStrc * pRoomExDataPreset;
}; D2_PACKED_END

namespace D2Common::Drlg::Preset {

// Deep-copies a preset unit's D2MapAIStrc path (8-byte header + nSize*12-byte D2PathPosStrc).
struct D2MapAIStrc * __fastcall CopyMapAI(struct D2PoolManagerStrc * pMemory, struct D2MapAIStrc * pSrcMapAI);
struct D2MapAIStrc * __fastcall TransferMapAI(struct D2MapAIStrc * * ppSrcMapAI, struct D2MapAIStrc * * ppDstMapAI);
void __fastcall FreeSpawnPointList(struct D2PoolManagerStrc * pMemory, struct D2MapAIStrc * pMapAI);
void PresetEnterCriticalSection();
void PresetLeaveCriticalSection();
void __fastcall ParsePresetsOfDrlgFile(struct D2DrlgFileStrc * pFile, struct D2PoolManagerStrc * pMemory, char * pBuffer);
void __fastcall AllocDrlgFile(struct D2DrlgFileStrc * * ppDrlgFile, struct D2PoolManagerStrc * pMemory, char * szFile);
void __fastcall FreeRoomExDataPresetArea(struct D2RoomExStrc * pRoomEx);
void __fastcall FreePresetRoomGridsFromRoomEx(struct D2RoomExStrc * pRoomEx);
void __fastcall AllocRoomExDataPresetArea(struct D2RoomExStrc * pRoomEx);
struct D2RoomExStrc * __fastcall AllocRoomExTypePreset(struct D2DrlgLevelStrc * pLevel, struct D2DrlgMapStrc * pDrlgMap, struct D2DrlgCoordStrc * pCoord, int32_t nDT1Mask, int32_t dwRoomExFlags, int32_t nPickedFile, struct D2DrlgMapStrc * pParentDrlgMap);
void __fastcall InitGridsFromDS1File(struct D2RoomExStrc * pRoom);
void __fastcall GetTombStoneTileCoords(struct D2RoomExStrc * pRoomEx, struct D2CoordStrc * * ppTombStoneTiles, int * pnTombStoneTiles);
void __fastcall InitPresetRoom(struct D2RoomExStrc * pRoomEx);
int32_t __fastcall SetPickedFileInDrlgMap(struct D2DrlgMapStrc * pDrlgMap, int32_t nPickedFile);
struct D2DrlgMapStrc * __fastcall AllocDrlgMap(struct D2DrlgLevelStrc * pLevel, int32_t nLvlPrestId, struct D2DrlgCoordStrc * pDrlgCoord, struct D2SeedStrc * pSeed);
int32_t __fastcall GetSizeX(int32_t nLvlPrestId);
int32_t __fastcall GetSizeY(int32_t nLvlPrestId);
struct D2DrlgGridStrc * __fastcall GetPresetMazeGrid(struct D2RoomExStrc * pRoomEx);
eD2GridCellFlags * __fastcall GetOrientationGridCellFlags(struct D2RoomExStrc * pRoomEx);
char * __fastcall GetPickedFilePathFromRoomEx(struct D2RoomExStrc * pRoomEx);
void __fastcall GetDrlgFileSize(struct D2RoomExStrc * pDrlgMap, int32_t * pnWidth, int32_t * pnHeight);
void __fastcall UpdatePops(struct D2RoomExStrc * pRoomEx, int32_t nX, int32_t nY, BOOL bOtherRoom);
struct D2DrlgVertexStrc * __fastcall GetPresetMapVertices(struct D2DrlgLevelStrc * pLevel);
void __fastcall InitWithPresetArea(struct D2DrlgLevelStrc * pLevel);
void __fastcall FreePresetLevelData(struct D2DrlgLevelStrc * pLevel, BOOL bKeepData);
// Allocates and copies a preset unit, applying (nX,nY) offset. If the preset has a path/object list, deep-copies it and offsets each point by (nX,nY).
struct D2PresetUnitStrc * __fastcall CopyPresetUnit(struct D2PoolManagerStrc * pMemory, struct D2PresetUnitStrc * pPresetUnit, int32_t nX, int32_t nY);
void __fastcall FreeDrlgPresetUnit(struct D2PoolManagerStrc * pMemory, struct D2PresetUnitStrc * pPresetUnit);
void __fastcall AddPresetUnitToDrlgMap(struct D2PoolManagerStrc * pMemory, struct D2DrlgMapStrc * pDrlgMap, struct D2SeedStrc * pSeed);
void __fastcall CreateMonsterPresets(struct D2RoomExStrc * pRoomEx);
struct D2RoomExStrc * __fastcall BuildArea(struct D2DrlgLevelStrc * pLevel, struct D2DrlgMapStrc * pDrlgMap, int32_t nFlags, BOOL bSingleRoom);
void __fastcall InitRoomEx(struct D2DrlgLevelStrc * pLevel);
void __fastcall FreeDrlgFile(struct D2DrlgFileStrc * pDrlgFile);
void __fastcall ReleaseDrlgFile(struct D2DrlgFileStrc * * ppDrlgFile);
void __fastcall FreeDrlgMapList(struct D2PoolManagerStrc * pMemory, struct D2DrlgMapStrc * pDrlgMap);
int32_t __stdcall FindPresetTypeIndex(int32_t nLevelType, uint32_t nOrientationFlags, uint32_t nSubIndex);
void StaticInitDrlgFileCriticalSection();
void StaticFiniDrlgFileCriticalSection();
// 11 internal functions (defined in .cpp)

} // namespace D2Common::Drlg::Preset