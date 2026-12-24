#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2LevelDefsTxt;
struct D2LevelsTxt;
struct D2LvlMazeTxt;
struct D2LvlPrestTxt;
struct D2LvlSubTxt;
struct D2LvlWarpTxt;
struct D2PoolManagerStrc;
typedef uint32_t eD2LevelId;
typedef uint8_t eD2Difficulty;

#ifndef D2_DEFINED_D2AutoMapLvlTbls
#define D2_DEFINED_D2AutoMapLvlTbls
struct D2AutoMapLvlTbls {
    int nLevelType;
    int nOrientation;
    uint8_t nStyle; // 0xff = any style
    uint8_t nStartSequence; // 0xff = any sequence
    uint8_t nEndSequence;
    uint8_t pad0x0B;
    int nCellNo[4];
    int nSize;
};

#endif // D2_DEFINED_D2AutoMapLvlTbls
#ifndef D2_DEFINED_D2AutomapRelatedTxt
#define D2_DEFINED_D2AutomapRelatedTxt
struct D2AutomapRelatedTxt {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    int nIndex;
    int nCount;
};

#endif // D2_DEFINED_D2AutomapRelatedTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2AutomapTxt {
    char LevelName[16];
    char TileName[8];
    uint8_t Style;
    uint8_t StartSequence;
    uint8_t EndSequence;
    uint8_t field_0x1b;
    int Cell[4];
}; D2_PACKED_END

struct D2LvlTblsTxt {
    uint8_t field_0x0;
    uint8_t field_0x1;
    uint8_t field_0x2;
    uint8_t field_0x3;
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
};

#ifndef D2_DEFINED_D2LvlTypesTxt
#define D2_DEFINED_D2LvlTypesTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2LvlTypesTxt {
    char File[32][60];
    uint8_t Act;
    uint8_t field_0x781;
    uint8_t field_0x782;
    uint8_t field_0x783;
    int Expansion;
}; D2_PACKED_END

#endif // D2_DEFINED_D2LvlTypesTxt
#ifndef D2_DEFINED_D2LvlTypeTileLibrariesStrc
#define D2_DEFINED_D2LvlTypeTileLibrariesStrc
struct D2LvlTypeTileLibrariesStrc {
    void * pTileProject[32]; // Somehing with TileProjects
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
    uint8_t field_0xf0;
    uint8_t field_0xf1;
    uint8_t field_0xf2;
    uint8_t field_0xf3;
    uint8_t field_0xf4;
    uint8_t field_0xf5;
    uint8_t field_0xf6;
    uint8_t field_0xf7;
    uint8_t field_0xf8;
    uint8_t field_0xf9;
    uint8_t field_0xfa;
    uint8_t field_0xfb;
    uint8_t field_0xfc;
    uint8_t field_0xfd;
    uint8_t field_0xfe;
    uint8_t field_0xff;
    uint8_t field_0x100;
    uint8_t field_0x101;
    uint8_t field_0x102;
    uint8_t field_0x103;
    uint8_t field_0x104;
    uint8_t field_0x105;
    uint8_t field_0x106;
    uint8_t field_0x107;
    uint8_t field_0x108;
    uint8_t field_0x109;
    uint8_t field_0x10a;
    uint8_t field_0x10b;
    uint8_t field_0x10c;
    uint8_t field_0x10d;
    uint8_t field_0x10e;
    uint8_t field_0x10f;
    uint8_t field_0x110;
    uint8_t field_0x111;
    uint8_t field_0x112;
    uint8_t field_0x113;
    uint8_t field_0x114;
    uint8_t field_0x115;
    uint8_t field_0x116;
    uint8_t field_0x117;
    uint8_t field_0x118;
    uint8_t field_0x119;
    uint8_t field_0x11a;
    uint8_t field_0x11b;
    uint8_t field_0x11c;
    uint8_t _pad0x11D[0x341];
    uint8_t field_0x45e;
    uint8_t field_0x45f;
    uint8_t field_0x460;
    uint8_t field_0x461;
    uint8_t field_0x462;
    uint8_t field_0x463;
    uint8_t field_0x464;
    uint8_t field_0x465;
    uint8_t field_0x466;
    uint8_t field_0x467;
    uint8_t field_0x468;
    uint8_t _pad0x469[0xB81];
    uint8_t field_0xfea;
    uint8_t field_0xfeb;
    uint8_t field_0xfec;
    uint8_t field_0xfed;
    uint8_t field_0xfee;
    uint8_t field_0xfef;
    uint8_t field_0xff0;
    uint8_t field_0xff1;
    uint8_t field_0xff2;
    uint8_t field_0xff3;
    uint8_t field_0xff4;
    uint8_t field_0xff5;
    uint8_t field_0xff6;
    uint8_t field_0xff7;
    uint8_t field_0xff8;
    uint8_t field_0xff9;
    uint8_t field_0xffa;
    uint8_t field_0xffb;
    uint8_t field_0xffc;
    uint8_t field_0xffd;
    uint8_t field_0xffe;
    uint8_t field_0xfff;
};

#endif // D2_DEFINED_D2LvlTypeTileLibrariesStrc
// =============================================================================
// Global data (co-located with struct definitions)
// =============================================================================

namespace D2Common::DATATBLS::LvlTbls {

extern struct D2LvlTypesTxt * pTxtLvlTypes;

struct D2LevelsTxt * __stdcall LevelsGetLine(eD2LevelId eLevel);
uint8_t __stdcall LevelCanHaveRain(eD2LevelId eLevel);
uint8_t __stdcall GetNoPer(uint32_t nLevelId);
uint8_t __stdcall LevelCanHaveMud(eD2LevelId eLevel);
int32_t __stdcall LevelsGetMonLvlForDifficulty(eD2LevelId eLevel, eD2Difficulty nDifficulty, BOOL bIsExpansion);
struct D2LevelDefsTxt * __fastcall LevelDefsGetLine(eD2LevelId eLevel);
BOOL __stdcall LvlTypesCheckIfTypeIsAssignedToAct(int32_t nLvlTypeId, char nAct);
void __stdcall GetLvlTypeFilename(int32_t nLvlType, int32_t nFileIndex, uint8_t * szFilename);
int32_t __fastcall GetRandomCellNo(int32_t nLevelType, int32_t nOrientation, int32_t nIndex, int32_t nSubIndex);
// Builds the 142-column field-descriptor table for
// Levels.txt (palette/act/teleport flags, monster levels and densities per difficulty, object
// groups/probabilities, the mon/nmon/umon/cmon spawn lists and their counts, themes, sound env, waypoint, and
// the LevelName/LevelWarp/EntryFile strings) and compiles it into sgtDataTable.pTxtLevels via CompileTxt (row
// stride 0x220). Halts via Fog ErrorManager if more than 0x3ff levels. Post-compile per level row: converts
// LevelName/LevelWarp keys to wide strings via the string table, and counts the populated entries in the
// mon/nmon/umon lists (terminated by a negative id, max 0x19), storing the three counts in bytes preceding
// the mon array. Called once at data-table load.
void __fastcall AllocTxtLevels(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeLevelsTxt();
eD2LevelId * __fastcall GetPortalLevelArrayFromPortalFlags(uint32_t * pnPortalLevelCount);
void __fastcall AllocTxtLeveldefs(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeLevelDefsTxt();
void __fastcall AllocTxtLvltypes(struct D2PoolManagerStrc * pMemory);
void __stdcall UnloadLevelTypesTxt();
struct D2LvlTypesTxt * __stdcall LvlTypesGetLine(int32_t nLvlTypeId);
void __fastcall AllocTxtLvlprest(struct D2PoolManagerStrc * pMemory, int32_t bLoadDrlgFiles);
void __stdcall Free();
struct D2LvlPrestTxt * __stdcall LvlPrestGetLine(int32_t nLvlPrestId);
struct D2LvlPrestTxt * __fastcall LvlPrestFindLineByLevelId(eD2LevelId eLevel);
// Parses and compiles the lvlwarp.txt data table into the global pTxtLvlWarp array.
void __fastcall AllocTxtLvlwarp(struct D2PoolManagerStrc * pMemory);
void __stdcall LvlWarpFree();
struct D2LvlWarpTxt * __fastcall LvlWarpInit(int32_t nWarpId, uint8_t nDirection);
void __fastcall AllocTxtLvlmaze(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeTxtLvlMaze();
struct D2LvlMazeTxt * __fastcall LvlMazeFindLineByLevelId(int32_t nLevelId);
void __fastcall AllocTxtLvlsub(struct D2PoolManagerStrc * pMemory, int32_t bLoadDrlgFiles, BOOL bGametypeIsOBNetHost);
void __stdcall FreeTxtLvlSub();
struct D2LvlSubTxt * __fastcall LvlSubGetLineFromSubType(int32_t nSubType);
void __fastcall LoadLvlTypeTileLibraries(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeLvlTypeTileLibraries();
void __fastcall AllocTxtAutomap(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeAutoMapLvlTbls();
// 4 internal functions (defined in .cpp)

} // namespace D2Common::DATATBLS::LvlTbls