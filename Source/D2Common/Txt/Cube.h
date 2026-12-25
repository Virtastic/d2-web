#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2PoolManagerStrc;
struct D2UnitStrc;

#ifndef D2_DEFINED_D2CubeInputStrc
#define D2_DEFINED_D2CubeInputStrc
struct D2CubeInputStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    uint16_t wFlagsAndUpgrade; // Packed word: low byte flags (useitem=1,usetype=2,nos=4,sock=8,eth=0x10,upg=0x80,bas=0x100,exc=0x200,eli=0x400,nru=0x800). Bit 0x40=unique/set. High byte is nUpgradeBase (class ID for upgrade type).
    uint16_t nItemClassId;
    uint16_t nUniqueItemId;
    uint8_t nQuality;
    uint8_t nQuantity;
};

#endif // D2_DEFINED_D2CubeInputStrc
struct D2CubeModStrc {
    int nNameId;
    short nModParam;
    short nMin;
    short nMax;
    short nChance;
};

#ifndef D2_DEFINED_D2CubeOutputModStrc
#define D2_DEFINED_D2CubeOutputModStrc
struct D2CubeOutputModStrc {
    int nMod;
    short nModParam;
    short nModMin;
    short nModMax;
    uint8_t nModChance;
    uint8_t pad0x0B;
};
#endif // D2_DEFINED_D2CubeOutputModStrc
#ifndef D2_DEFINED_D2CubeOutputStrc
#define D2_DEFINED_D2CubeOutputStrc
struct D2CubeOutputStrc {
    uint16_t wFlagsAndUpgrade; // Packed word: bits 0-10 are output flags (mod=1,sock=2,eth=4,uns=0x10,rem=0x20,reg=0x40,exc=0x80,eli=0x100,rep=0x200,rch=0x400,set=8). High byte is nUpgradeBase (upgrade tier 0=normal,1=exceptional,2=elite).
    uint16_t nItemClassId;
    uint16_t nUniqueItemId;
    uint8_t nQuality;
    uint8_t nQuantity;
    uint8_t nType;
    uint8_t nLvl;
    uint8_t nPLvl;
    uint8_t nILvl;
    uint16_t wPrefixId[3];
    uint16_t wSuffixId[3];
    D2CubeOutputModStrc aMods[5];
};

#endif // D2_DEFINED_D2CubeOutputStrc
#ifndef D2_DEFINED_D2CubeMainTxt
#define D2_DEFINED_D2CubeMainTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2CubeMainTxt {
    uint8_t nEnabled;
    uint8_t nLadder;
    uint8_t nMinDiff;
    uint8_t nClass;
    uint8_t nOp;
    uint8_t pad0x05[3];
    int nOpParam;
    int nValue;
    uint8_t nNumInputs;
    uint8_t pad0x11;
    uint16_t wVersion;
    D2CubeInputStrc pInputItem[7];
    D2CubeOutputStrc pOutputItem[3];
}; D2_PACKED_END

#endif // D2_DEFINED_D2CubeMainTxt
// =============================================================================
// Global data (co-located with struct definitions)
// =============================================================================

namespace D2Common::Txt::Cube {

extern struct D2CubeMainTxt * pTxtCubeMain;

// Returns a pointer to a cube recipe by index. Validates index against nTxtCubeMainSize and returns pTxtCubeMain[index]. Returns NULL if index is out of bounds.
struct D2CubeMainTxt * __stdcall GetRecipeByIndex(int32_t nIndex);
// Returns the total number of cube recipes loaded from CubMain.txt. Returns nTxtCubeMainSize global.
int32_t __stdcall GetRecipeCount();
void __stdcall DebugTraceHitRoll(struct D2UnitStrc * pUnit, uint32_t dwUnused);
void __fastcall ParseInputItemField(char * pszField, struct D2CubeMainTxt * pLine, int32_t index, uint32_t dwUnused1, uint32_t dwUnused2, uint32_t dwUnused3);
void __fastcall ParseOutputItemField(char * pszField, struct D2CubeMainTxt * pLine, int32_t index, uint32_t dwUnused1, uint32_t dwUnused2, uint32_t dwUnused3);
void __fastcall DataTblsLinkerItemStatCost(char * pszStatName, int32_t * pnStatId, int32_t nUnused, int32_t nUnused2, int32_t nUnused3, int32_t nUnused4);
void __fastcall LoadCubeMainTable(struct D2PoolManagerStrc * pMemory);
// Frees the CubMain.txt table from memory. Called during game shutdown to clean up cube recipe data.
void __stdcall FreeCubeMainTable();
void __stdcall NoOpUnitDword(struct D2UnitStrc * pUnit, uint32_t dwUnused);
void __stdcall FieldTblsAllocPlayerData2(struct D2UnitStrc * dwUnused);
void __fastcall FieldTblsFreePlayerData8(struct D2UnitStrc * pUnit);
void __fastcall FieldTblsInitTxtFiles(struct D2PoolManagerStrc * pMemory);
void __stdcall FieldTblsFreeTables();
void __stdcall HaltAlways();
// 5 internal functions (defined in .cpp)

} // namespace D2Common::Txt::Cube