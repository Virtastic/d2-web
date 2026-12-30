#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2AllStatesDataTbl;
struct D2AnimDataStrc;
struct D2ArchiveStrc;
struct D2BinFieldInputStrc;
struct D2CharStatsTxt;
struct D2DifficultyLevelsTxt;
struct D2PoolManagerStrc;
struct D2StatesDataTbls;
struct D2StatesTxt;
struct D2UnitStrc;
typedef uint32_t eD2Skills;
typedef uint32_t eD2States;
typedef uint32_t eD2UnitType;

#ifndef D2_DEFINED_D2DifficultyLevelsTxt
#define D2_DEFINED_D2DifficultyLevelsTxt
struct D2DifficultyLevelsTxt {
    int ResistPenalty;
    int DeathExpPenalty;
    int UberCodeOddsNormal;
    int UberCodeOddsGood;
    int MonsterSkillBonus;
    int MonsterFreezeDivisor;
    int MonsterColdDivisor;
    int AiCurseDivisor;
    int UltraCodeOddsNormal;
    int UltraCodeOddsGood;
    int LifeStealDivisor;
    int ManaStealDivisor;
    int UniqueDamageBonus;
    int ChampionDamageBonus;
    int HireableBossDamagePercent;
    int MonsterCEDamagePercent;
    int StaticFieldMin;
    int GambleRare;
    int GambleSet;
    int GambleUnique;
    int GambleUber;
    int GambleUltra;
};

#endif // D2_DEFINED_D2DifficultyLevelsTxt

namespace D2Common::DATATBLS::DataTbls {

__attribute__((noinline)) inline struct D2StatesTxt * __fastcall StatesGetLine(eD2States eState);
__attribute__((noinline)) inline int32_t __fastcall D2ApplyPercent(int32_t nValue, int32_t nPercent, int32_t n100Percent);
inline struct D2CharStatsTxt * __fastcall InvGetCharStatsTxtLine(int32_t nClassId);
inline int32_t __fastcall GetSkillParam4(eD2Skills eSkill);
DWORD __stdcall ExperienceGetLineLevel(int32_t ePlayerClass, int32_t nLevel);
// Returns experience.txt row 0 (the MaxLvl row) Class[ePlayerClass], falling back to Class[0] outside 0..6.
int32_t __stdcall ExperienceGetMaxLevel(int32_t ePlayerClass);
int __stdcall GetLevelFromExperience(int32_t ePlayerClass, uint32_t nExperience);
struct D2DifficultyLevelsTxt * __stdcall GetDifficultyLevels(int32_t nDifficulty);
void __stdcall SgtDataTableSetupIfUseTxt(int32_t nMode);
DWORD __stdcall ExperienceGetExpRatio(int32_t nLevel);
void __stdcall FreeTables();
void __stdcall InitTxtFiles(struct D2PoolManagerStrc * pMemory, int32_t nZero2, int32_t bGametypeIsOBNetHost);
int32_t __fastcall FindStringId(char * szKey);
uint32_t __stdcall GetCompCodeByIndex(int32_t nIndex);
int32_t __fastcall AppendDataToBuffer(void * * ppBuffer, int * pnSize, int * pnCapacity, void * pSrc, uint32_t nSize);
int __fastcall CalcExprParseTokenType(char * szKey);
int __fastcall CalcExprGetArgCount(int nFunctionIndex);
int __fastcall FindCalcCode(char * szText, int * pOutHasResolvedToConstant, int nAST, int nKeywordNumber);
void __fastcall CompileSkillCode(char * szText, char * pRecord, int32_t nOffset, int32_t nSize, int32_t nTxtRow, int32_t nTxtColumn);
void __fastcall CompileSkillDescCode(char * szText, char * pRecord, int32_t nOffset, int32_t nSize, int32_t nTxtRow, int32_t nTxtColumn);
struct D2AnimDataStrc * __stdcall GetCharStatsTable();
struct D2AnimDataStrc * __stdcall AnimTblsGet();
void __fastcall BuildStatesDataBitMask(struct D2StatesDataTbls * pStatesData, uint32_t nFlagBit);
void __fastcall BuildStatesDataList(struct D2AllStatesDataTbl * * ppAllStatesData, short * pCounter, uint32_t nFlag);
void __fastcall StatesAllocItemTypesStateDataTable(struct D2AllStatesDataTbl * * ppAllStatesData, short * pCounter, int32_t nOffset);
char * __stdcall GetUnitClassIdToName(struct D2UnitStrc * pUnit, char * szResult, uint32_t nSize);
char * __stdcall GetNameByClassIdAndType(eD2UnitType eUnitType, int16_t nClassId, char * szResult, uint32_t nSize);
void __stdcall StoreDataTables(char * szFileName, void * pWriteBuffer, size_t nSize, uint32_t nRecordCount);
void * __fastcall ArchiveLoadDataTables(struct D2PoolManagerStrc * pMemory, char * szTableName, char * szExtension, uint32_t * pSize, char * szFile, int32_t nLine);
void * __stdcall CompileTxt(struct D2PoolManagerStrc * pMemory, char * szTableName, struct D2BinFieldInputStrc * pBinFieldInput, int * nTxtTableSize, int32_t nEndOffset);
void __stdcall UnloadBin(void * pTxtTable);
// A compiled .bin table keeps the 32-bit record layout on disk. A record type that holds
// runtime pointers is wider on a 64-bit build, so WidenBinTable copies each 32-bit record's
// data spans into a native record and leaves the pointer fields zero. The result follows the
// same allocation convention as CompileTxt, so UnloadBin frees it.
struct D2BinRecordSpanStrc {
    int32_t nSrcOffset; // byte offset in the 32-bit (on-disk) record
    int32_t nDstOffset; // byte offset in the native record
    int32_t nSize;      // bytes copied
};
void * WidenBinTable(void * pTxtTable, int32_t nRecords, int32_t nSrcStride, size_t nDstStride, const D2BinRecordSpanStrc * pSpans, int32_t nSpans);
// A copy of a compiled table with room for more records after its own, zero for now; frees the table.
void * GrowBinTable(void * pTxtTable, int32_t nRecords, int32_t nNewRecords, size_t nStride);
void __fastcall CharStatsDefineWideStringClass(struct D2CharStatsTxt * pTxtCharStats, int32_t nTxtCharStatsSize, int32_t nStructStride, int32_t nSrcFieldOffset, int32_t nDstFieldOffset, uint32_t nWstringSize);
void __stdcall FreeMiscTxtTables();
void __stdcall AllocTxtCharstats(struct D2PoolManagerStrc * pMemory);
void __stdcall AllocTxtExperience(struct D2PoolManagerStrc * pMemory);
void __fastcall SaveTableToBinFile(struct D2PoolManagerStrc * pMemory, char * szTableName, struct D2ArchiveStrc * * ppInput, int * pSize2, int * pSize1);
void __stdcall AllocTxtSkillSkilldesc(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeSkillsTxtTables();
void __stdcall AllocTxtDifficultylevels(struct D2PoolManagerStrc * pMemory);
void __fastcall AllocTxtStates(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeStatesTxtTables();
void __fastcall AllocTxtPettype(struct D2PoolManagerStrc * pMemory);
void __stdcall FreePetTypeTxtTables();
struct D2AnimDataStrc * __stdcall LoggingGetLogFile();
// 7 internal functions (defined in .cpp)

} // namespace D2Common::DATATBLS::DataTbls