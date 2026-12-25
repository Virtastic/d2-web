#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2HirelingTxt;
struct D2MonPresetTxt;
struct D2MonSeqMonsterTbls;
struct D2MonSoundsTxt;
struct D2MonStats2Txt;
struct D2MonStatsInitStrc;
struct D2MonStatsTxt;
struct D2NpcTxt;
struct D2ParsedTreasureClassEntriesStrc;
struct D2ParsedTreasureClassStrc;
struct D2PoolManagerStrc;
struct D2SuperUniquesTxt;
struct D2UnitStrc;

#ifndef D2_DEFINED_D2ItemsTableStrc
#define D2_DEFINED_D2ItemsTableStrc
struct D2ItemsTableStrc {
    int nSize;
    struct D2ItemsTxt * pItems;
    struct D2ItemsTxt * pWeapons;
    int nWeaponsSize;
    struct D2ItemsTxt * pArmor;
    int nArmorSize;
    struct D2ItemsTxt * pMisc;
    int nMiscSize;
};

#endif // D2_DEFINED_D2ItemsTableStrc
#ifndef D2_DEFINED_D2MonItemPercentTxt
#define D2_DEFINED_D2MonItemPercentTxt
struct D2MonItemPercentTxt {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    char HeartPercent; // binfields FIELDTYPE_CHAR
    char BodyPartPercent; // binfields FIELDTYPE_CHAR
    char TreasureClassPercent; // binfields FIELDTYPE_CHAR
    char ComponentPercent; // binfields FIELDTYPE_CHAR
};

#endif // D2_DEFINED_D2MonItemPercentTxt
#ifndef D2_DEFINED_D2MonStats2Txt
#define D2_DEFINED_D2MonStats2Txt
D2_PACKED_BEGIN struct __attribute__((packed)) D2MonStats2Txt {
    short Id;
    uint8_t field_0x2;
    uint8_t field_0x3;
    union {
        struct {
            uint8_t noGfxHitTest : 1;
            uint8_t noMap : 1;
            uint8_t noOvly : 1;
            uint8_t isSel : 1;
            uint8_t alSel : 1;
            uint8_t noSel : 1;
            uint8_t shiftSel : 1;
            uint8_t corpseSel : 1;
            uint8_t revive : 1;
            uint8_t isAtt : 1;
            uint8_t isSmall : 1; // Do not name small, this wont compile
            uint8_t large : 1;
            uint8_t soft : 1;
            uint8_t critter : 1;
            uint8_t shadow : 1;
            uint8_t noUniqueShift : 1;
            uint8_t compositeDeath : 1;
            uint8_t inert : 1;
            uint8_t objCol : 1;
            uint8_t deadCol : 1;
            uint8_t unflatDead : 1;
            uint8_t : 3;  // unused
        };
        uint8_t aFlagBytes[3]; // the same flag bits as bytes, the width the code tests them at (bit n = aFlagBytes[n >> 3] & (1 << (n & 7)))
    };
    uint8_t field_0x7;
    char SizeX;
    char SizeY;
    char spawnCol;
    char Height;
    uint8_t overlayHeight;
    uint8_t pixHeight;
    uint8_t MeleeRng;
    uint8_t field_0xf;
    int BaseW;
    char HitClass;
    uint8_t aComponents[16]; // HDv,TRv,LGv,Rav,Lav,RHv,LHv,SHv,S1v,S2v,S3v,S4v,S5v,S6v,S7v,S8v
    uint8_t byTotalFrames; // total frame count across component groups (written by MONSTERTBLS_ParseMonSeqField on final seq slot, clamped <=0xfe)
    uint8_t aCompCodes[192]; // component code table: 16 seq slots x 12 bytes (3 dwords each); resolved class ids from comp code names, MONSTERTBLS_ParseMonSeqField
    uint8_t field_0xe6;
    uint8_t field_0xe7;
    uint8_t HD[2]; // flag bit: byte 0xe8 mask 0x1
    uint8_t field_0xea;
    uint8_t field_0xeb;
    uint8_t TotalPieces;
    uint8_t field_0xed;
    uint8_t field_0xee;
    uint8_t field_0xef;
    uint8_t mDT[2]; // flag bit: byte 0xf0 mask 0x1
    uint8_t field_0xf2;
    uint8_t field_0xf3;
    uint8_t byDirDT[16]; // dDT - NumDirections for Dead mode
    uint8_t A1mv[2]; // flag bit: byte 0x104 mask 0x10
    uint8_t field_0x106;
    uint8_t field_0x107;
    uint8_t byInfernoLen; // InfernoLen - number of inferno (channeled) sub-anims
    uint8_t byInfernoAnim; // InfernoAnim - inferno animation rate
    uint8_t byInfernoRollback; // InfernoRollback - inferno rollback frame
    char byResurrectMode; // ResurrectMode - mode code resurrected monster plays in (FIELDTYPE_CODE_CHAR via pTxtMonModeLink)
    uint16_t wResurrectSkill; // ResurrectSkill — skill used when resurrecting
    short nHtTop; // htTop — hit-test box top
    short nHtLeft; // htLeft — hit-test box left
    short nHtWidth; // htWidth — hit-test box width
    short nHtHeight; // htHeight — hit-test box height
    uint8_t field_0x116;
    uint8_t field_0x117;
    int nAutomapCel; // automapCel — cel to display on automap for this monster
    uint8_t byLocalBlood; // localBlood — local blood type (0=none, 1=small, 2=large)
    uint8_t byBleed; // bleed — blood count multiplier
    uint8_t byLight; // light — light radius
    uint8_t byLgtR; // light red component (AllocLightMap R param)
    uint8_t byLgtG; // light green component (AllocLightMap G param)
    uint8_t byLgtB; // light blue component (AllocLightMap B param)
    uint8_t byUtrans[3]; // Utrans — unique colour transform (normal difficulty)
    uint8_t field_0x125;
    uint8_t field_0x126;
    uint8_t field_0x127;
    int nHeart; // Heart — body part item code (4-char raw)
    int nBodyPart; // BodyPart — body part item code (4-char raw)
    uint8_t byRestore; // restore - whether monster respawns
    uint8_t field_0x131;
    uint8_t field_0x132;
    uint8_t field_0x133;
}; D2_PACKED_END

#endif // D2_DEFINED_D2MonStats2Txt
#ifndef D2_DEFINED_D2MonStatsInitStrc
#define D2_DEFINED_D2MonStatsInitStrc
struct D2MonStatsInitStrc {
    int nMinHP;
    int nMaxHP;
    int nAC;
    int nTH; // to-hit, rewritten by each attack group (flags 0x8/0x10/0x20)
    int nExp;
    int nA1MinD;
    int nA1MaxD;
    int nA2MinD;
    int nA2MaxD;
    int nS1MinD;
    int nS1MaxD;
    int nElMinD;
    int nElMaxD;
    int nElDur;
};

#endif // D2_DEFINED_D2MonStatsInitStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TreasureClassExSubSubTxt {
    short rare;
    short set;
    short unique;
    short field3_0x6;
    short field4_0x8;
    int nodrop;
    char item[10][64];
    int prob[10];
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2TreasureClassExTxt {
    char treasure_class[32];
    int picks;
    short group;
    short level;
    short magic;
    short rare;
    short set;
    short unique;
    short nEtherealChance;
    short field9_0x32;
    int nodrop;
    char item[10][64];
    int prob[10];
}; D2_PACKED_END

#ifndef D2_DEFINED_D2UniqueNameTablesStrc
#define D2_DEFINED_D2UniqueNameTablesStrc
struct D2UniqueNameTablesStrc {
    uint16_t * apTable[4];
    int anSize[4];
};

#endif // D2_DEFINED_D2UniqueNameTablesStrc
namespace D2Common::DATATBLS::MonsterTbls {

__attribute__((noinline)) inline struct D2MonStatsTxt * __fastcall MonStatsGetLine(int32_t nMonStatsId);
__attribute__((noinline)) inline struct D2MonStats2Txt * __fastcall MonStatsGetMonStats2(int32_t nClassId);
inline BOOL __fastcall MonStatsGetFlagsByBitOffset(int32_t nMonStatsId, TxtMonStatsField0x0c nBitOffset);
__attribute__((noinline)) inline int32_t __fastcall MonStatsGetBaseId(struct D2UnitStrc * pUnit);
__attribute__((noinline)) inline BOOL __fastcall MonStatsMonStats2GetFlagsByBitOffset(int32_t nMonStatsId, TXTMonStats2Field0x04DWORD nBitOffset);
__attribute__((noinline)) inline int32_t __fastcall CheckClassId(int32_t nClassId);
inline uint32_t __fastcall GetSomeMonsterStatFlag(int32_t nMonsterClassId, uint32_t nStatBitIndex);
inline int32_t __fastcall CheckMonStatId(int32_t nMonStatsId);
int32_t __stdcall GetUpgradeDataByMonStatsId(int32_t nMonStatsId, uint32_t * pnMaxChainId, int32_t * pnChainId);
BOOL __stdcall CalcLevelScaledStats(int32_t nMonStatsId, int32_t bIsChampion, uint32_t nDifficultyIdx, int32_t nMonLevel, uint32_t nStatFlags, struct D2MonStatsInitStrc * pOutStats);
uint16_t * __fastcall GetRandomUniquePrefix2(struct D2UnitStrc * pUnit);
uint16_t * __fastcall GetRandomUniqueSuffix(struct D2UnitStrc * pUnit);
uint16_t * __fastcall GetRandomUniqueAppelation(struct D2UnitStrc * pUnit);
struct D2ParsedTreasureClassStrc * __stdcall TcGetParsedTreasureClassByLevel(uint16_t nTreasureClassId, int32_t nLevel);
struct D2ParsedTreasureClassStrc * __stdcall GetChestTreasureClass(int32_t nDifficulty, int32_t nAct, int32_t nTier);
struct D2SuperUniquesTxt * __stdcall SuperUniquesGetLine(int32_t nSuperUnique);
int32_t __stdcall GetSuperUniquesTxtCount();
struct D2HirelingTxt * __stdcall GetHirelingText(int32_t bIsExpansion, int32_t nHirelingId, int32_t nLevel);
struct D2HirelingTxt * __stdcall GetHirelingEntry(int32_t bIsExpansion, int32_t nNpcClassId, int32_t nDifficulty, struct D2HirelingTxt * pPrevEntry);
struct D2HirelingTxt * __stdcall GetHirelingDataTable(int32_t nVersion, int32_t nAct, int32_t nDifficulty, struct D2HirelingTxt * pHirelingTxt);
struct D2MonSoundsTxt * __stdcall TxtGetMonSoundsLine(int32_t nSoundId);
struct D2MonSoundsTxt * __stdcall GetMonSoundsTxtRecord(int32_t nMonStatsId);
int32_t __stdcall MapSuperUniqueId(int32_t nType, int32_t nSuperUniqueId);
// Post-processes all MonStats entries after TXT load: for
// each monster resolves its base MonStats ID (fixing out-of-range back-references), then queries AnimData to
// compute and store the scaled walk-anim frame count and run-anim frame count,
// clamped to 0x7FFF, accounting for Velocity/Run speed overrides from the base monster.
void __stdcall AllocTransformArrays(int32_t nMonStatsSize);
void __stdcall FreeTransformArrays();
void __fastcall ParseMonStatsField(char * szText, char * pRecord, uint32_t nSkillIdx, int32_t nMonStatsOffset, int32_t nReserved1, int32_t nReserved2);
// Loads and compiles monstats.txt into the engine's runtime MonStats table.
void __fastcall AllocTxtMonstats(struct D2PoolManagerStrc * pMemory);
void UnloadMonStatsTxt();
void __stdcall SetVelocityByIndex(int32_t nMonStatsId, int16_t nVelocity);
void __fastcall CompileUniqueTitleTxt(struct D2PoolManagerStrc * pMemory, char * szText, uint32_t nTitleIdx);
void __stdcall UnloadUniqueMonsterNameTables();
uint16_t * __fastcall GetRandomUniqueName(struct D2UnitStrc * pUnit, int nTableIndex);
uint16_t * __fastcall GetRandomUniquePrefix(struct D2UnitStrc * pUnit);
struct D2ParsedTreasureClassStrc * __fastcall TcExtendTreasureClassSize(char * szText);
void __fastcall ResizeParsedTCEntries(struct D2ParsedTreasureClassStrc * pParsedTC, int32_t nCount);
struct D2ParsedTreasureClassEntriesStrc * __fastcall AddOneParsedTCEntry(struct D2ParsedTreasureClassStrc * pParsedTC);
void __fastcall AdjustRarities(struct D2ParsedTreasureClassStrc * pParsedTC, struct D2ParsedTreasureClassEntriesStrc * pParsedTCEntry, int32_t nRarity, BOOL bIsNotVersion100);
void __stdcall TcGenerateAutoItemTypeTreasureClasses();
void __stdcall AllocTxtTreasureClassEx(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeParsedTC();
struct D2ParsedTreasureClassStrc * __stdcall TcFindTreasureClassByName(char * szText);
void __stdcall HaltAlways();
// Compile body locations txt - monster hit location armor percentages
void __fastcall LoadMonItemPercentTxt(struct D2PoolManagerStrc * pMemory);
void __stdcall UnloadMonItemPercentTxt();
struct D2MonItemPercentTxt * __stdcall GetMonItemPercentTxtRecord(int32_t nRecordId);
void __fastcall AllocTxtMonumod(struct D2PoolManagerStrc * pMemory);
void UnloadMonUModTxt();
void __fastcall AllocTxtSuperuniques(struct D2PoolManagerStrc * pMemory);
void UnloadSuperUniquesTxt();
void __fastcall AllocTxtHireling(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeHirelingTxt();
struct D2HirelingTxt * __stdcall GetHirelingEntryByNameId(BOOL bIsExpansion, uint16_t nMercNameId, struct D2HirelingTxt * pPrevEntry);
struct D2HirelingTxt * __stdcall GetHirelingEntryByClassId(BOOL bIsExpansion, int32_t nClassId, struct D2HirelingTxt * pPrevEntry);
void __fastcall AllocTxtNpc(struct D2PoolManagerStrc * pMemory);
void __stdcall UnloadNpcTxt();
struct D2NpcTxt * __stdcall NpcGetLine(int32_t nNpc);
void __fastcall AllocTxtMonsounds(struct D2PoolManagerStrc * pMemory);
void __stdcall UnloadMonSoundsTxt();
void __fastcall ParseMonStats2ComponentVariants(char * szText, char * pRecord, uint32_t nComponent, int32_t nLinkerCtx1, int32_t nLinkerCtx2, int32_t nLinkerCtx3);
void __fastcall AllocTxtMonstats2(struct D2PoolManagerStrc * pMemory);
void UnloadMonStats2Txt();
BOOL __fastcall CheckNestedMonsterTypes(int32_t nMonTypeId, int32_t nCheckTypeId);
void __fastcall AllocTxtMontype(struct D2PoolManagerStrc * pMemory);
void __stdcall UnloadMonTypeTxt();
void __fastcall AllocTxtMonprop(struct D2PoolManagerStrc * pMemory);
void UnloadMonPropTxt();
void __fastcall AllocTxtMonlvl(struct D2PoolManagerStrc * pMemory);
void UnloadMonLvlTxt();
void __fastcall LinkerMonsterPreset(char * pName, char * pRecord, int32_t nOffset, int32_t nSize, int32_t nTxtRow, int32_t nTxtColumn);
void __fastcall AllocTxtMonpreset(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeMonPresetTxt();
struct D2MonPresetTxt * __stdcall GetMonPresetRecord(uint32_t nAct, int * pnRecordCount);
void __fastcall AllocTxtSounds(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeTxtSounds();
// Loads and compiles the MonSeq.txt data table into sgtDataTable. Called once at startup during data-table initialization.
void __fastcall AllocTxtMonseq(struct D2PoolManagerStrc * pMemory);
void __stdcall UnloadMonSeqTxt();
struct D2MonSeqMonsterTbls * __stdcall GetMonsterSequenceTableByIndex(int32_t nIndex);
void __fastcall AllocTxtMonEquip(struct D2PoolManagerStrc * pMemory);
void UnloadMonEquipTxt();
void __stdcall UnloadMonsterTxts();
void __stdcall AllocParsedTreasureClassDiffActChestABC();
void __stdcall AllocItemDropData(struct D2PoolManagerStrc * pMemory);
void __fastcall AllocMonsterTables(struct D2PoolManagerStrc * pMemory);
// 4 internal functions (defined in .cpp)

} // namespace D2Common::DATATBLS::MonsterTbls