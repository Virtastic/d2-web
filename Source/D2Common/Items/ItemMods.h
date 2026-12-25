#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2GemsTxt;
struct D2ItemsTxt;
struct D2MagicAffixTxt;
struct D2RareAffixTxt;
struct D2StatListExStrc;
struct D2UnitStrc;

#ifndef D2_DEFINED_D2MagixAffixModStrc
#define D2_DEFINED_D2MagixAffixModStrc
struct D2MagixAffixModStrc {
    int code;
    int param;
    int min;
    int max;
};

#endif // D2_DEFINED_D2MagixAffixModStrc
#ifndef D2_DEFINED_D2GemsTxt
#define D2_DEFINED_D2GemsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2GemsTxt {
    char name[32]; // binfields FIELDTYPE_ASCII
    char letter[6]; // binfields FIELDTYPE_ASCII
    uint8_t field_0x26;
    uint8_t field_0x27;
    int code; // binfields FIELDTYPE_CODE_INT
    uint8_t field_0x2c;
    uint8_t field_0x2d;
    char nummods; // binfields FIELDTYPE_CHAR
    char transform; // binfields FIELDTYPE_CHAR
    D2MagixAffixModStrc aWeaponMods[3]; // binfields FIELDTYPE_NAME_INT
    D2MagixAffixModStrc aHelmMods[3]; // binfields FIELDTYPE_NAME_INT
    D2MagixAffixModStrc aShieldMods[3]; // binfields FIELDTYPE_NAME_INT
}; D2_PACKED_END

#endif // D2_DEFINED_D2GemsTxt
#ifndef D2_DEFINED_D2RareAffixTxt
#define D2_DEFINED_D2RareAffixTxt
struct D2RareAffixTxt {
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
    uint16_t wNameStrId;
    short version; // binfields FIELDTYPE_SHORT
    short itype1; // binfields FIELDTYPE_CODE_SHORT
    short itype2; // binfields FIELDTYPE_CODE_SHORT
    short itype3; // binfields FIELDTYPE_CODE_SHORT
    short itype4; // binfields FIELDTYPE_CODE_SHORT
    short itype5; // binfields FIELDTYPE_CODE_SHORT
    short itype6; // binfields FIELDTYPE_CODE_SHORT
    short itype7; // binfields FIELDTYPE_CODE_SHORT
    short etype1; // binfields FIELDTYPE_CODE_SHORT
    short etype2; // binfields FIELDTYPE_CODE_SHORT
    short etype3; // binfields FIELDTYPE_CODE_SHORT
    short etype4; // binfields FIELDTYPE_CODE_SHORT
    char name[32]; // binfields FIELDTYPE_ASCII
    uint8_t field_0x46;
    uint8_t field_0x47;
};

#endif // D2_DEFINED_D2RareAffixTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2RepairTypeEntryStrc {
    char byMode;
    char aPad[3];
    eD2ItemTypes eType;
}; D2_PACKED_END

#ifndef D2_DEFINED_D2SetsTxtFStrc
#define D2_DEFINED_D2SetsTxtFStrc
struct D2SetsTxtFStrc {
    int fcode;
    int fparam;
    int fmin;
    int fmax;
};

#endif // D2_DEFINED_D2SetsTxtFStrc
namespace D2Common::ITEMS::ItemMods {

// Searches an item unit's stat lists (flag 0x40) for a charged-skill stat matching
// nSkillId (skill ID) and nSkillLevel (charge slot). Recurses into socketed/carried items via inventory. On
// match, writes current charge count (low byte) to *pnCharges and the stat list pointer to *ppStatList.
// Returns 1 if found, 0 otherwise.
int __stdcall FindChargedSkill(struct D2UnitStrc * pUnit, int32_t nSkillId, int32_t nSkillLevel, int32_t * pnCharges, struct D2StatListExStrc * * ppStatList);
BOOL __stdcall SetChargedSkillCharges(struct D2UnitStrc * pUnit, int32_t nSkillId, uint32_t nChargeSlot, uint32_t nNewChargeCount);
int32_t __stdcall GetByTimeAdjustment(int nPackedByTime, uint32_t nPeriodOfDay, int32_t nTimeOfDay, uint32_t * pnTimePeriod, int * pnMinValue, int * pnMaxValue);
void __stdcall ApplyEtherealBonus(struct D2UnitStrc * pUnit);
BOOL __stdcall CanApplyAutomod(struct D2UnitStrc * pUnit, struct D2MagicAffixTxt * pMagicAffixTxt);
BOOL __stdcall CanApplyAffix(struct D2UnitStrc * pUnit, struct D2RareAffixTxt * pRareAffixTxt);
uint32_t __stdcall MatchesRepairType(struct D2UnitStrc * pUnit, char * szRepairModes);
void __stdcall RollGemRuneType(struct D2UnitStrc * pUnit);
// Already-documented (existing description is accurate and detailed — expansion property pipeline iterating up to 7 func slots from D2PropertiesTxt).
void __stdcall ApplyPropertyToUnitStatsExpansion(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, void * pUnused, uint32_t dwUnused, uint32_t dwUnused2, struct D2SetsTxtFStrc * pSetsTxtF, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
void __stdcall ApplyRuneAndGemStats(uint32_t nType, struct D2UnitStrc * pUnit2, struct D2UnitStrc * pUnit, struct D2MagicAffixTxt * pMagicAffixLine, uint32_t nGemModType, uint32_t bClearStat);
int __stdcall RollRunewordMostlikely(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, uint32_t dwUnused);
void __stdcall ApplyRunewordProperties(struct D2UnitStrc * pUnit, struct D2SetsTxtFStrc * pProperty, int32_t bExpansion);
void __stdcall UnpackSkillAndLevel(uint32_t nPackedValue, uint32_t * pnSkillId, uint32_t * pnSkillLevel);
void __stdcall UnpackChargedSkill(uint32_t nPackedValue, uint32_t * pnSkillId, uint32_t * pnSkillLevel, uint32_t * pnCharges, uint32_t * pnMaxCharges);
int32_t __stdcall PackSkillAndLevel(int32_t nSkillId, int32_t nSkillLevel);
void __stdcall UnpackSkillLevelChance(uint32_t nPackedValue, uint32_t * pnSkillId, uint32_t * pnSkillLevel, uint32_t * pnChance);
int32_t __stdcall PackSkillLevelChance(int32_t nSkillId, int32_t nSkillLevel, int32_t nChance);
void __stdcall UnpackSkillTab(int32_t nPackedValue, uint32_t * pnPlayerClass, uint32_t * pnSkillTab, uint32_t * pnSkillLevels);
int32_t __stdcall GetQualityField3(int32_t nPlayerClass, int32_t nSkillTab, int32_t nSkillLevels);
int32_t __fastcall PropertyFuncSimpleStatWithContext(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall PropFuncApplyRolledStat(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall ApplySocketCount(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall ApplyIndestructible(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall PropFuncApplyRolledStatAndMaximize(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall PropertyFuncAllResistances(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall PropertyFuncAllMaxResistances(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall PropertyFuncMinDamage(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall PropertyFuncMaxDamage(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall PropertyFuncEnhancedDamage(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall PropertyFuncAllSkills(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall PropertyFuncCharges(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall PropertyFuncPackedStat(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall PropertyFuncMinMaxDamagePair(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall ApplyTripleStat(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall PropertyFuncSingleSkillBonus(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall PropertyFuncElemSkillBonus(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall PropertyFuncClassSkillsBonus(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall PropertyFuncNoStat(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
int32_t __fastcall PropertyFuncSimpleStatWithRoll(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, struct D2SetsTxtFStrc * pProperty, eD2UnitStat eStatCode, int32_t bClearStat, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
void __stdcall NoOpThreeArgs(int32_t nUnused1, int32_t nUnused2, int32_t nUnused3);
struct D2ItemsTxt * __fastcall GetItemsTxtLineWithFallback(struct D2UnitStrc * pUnit, struct D2UnitStrc * pFallback);
int32_t __fastcall RollRandomValue(struct D2UnitStrc * pUnit, int32_t nMin, int32_t nMax);
int32_t __fastcall AddStatToItem(struct D2UnitStrc * pUnit2, uint32_t dwFlags, struct D2UnitStrc * pUnit, struct D2SetsTxtFStrc * pProperty, int32_t bSet, int16_t nStatId, int16_t nSubIndex, int32_t nValue, int32_t nState);
uint32_t __fastcall AddStatEnhancedIfItem(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, int32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddStatEnhancedAlways(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, int32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddStatPreserveRolledValueEnhancedIfItem(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, int32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddStatPreserveRolledValue(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, int32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddMinDamage(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, uint32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddMaxDamage(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, uint32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddEnhancedDamage(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, uint32_t nPercent, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddStatSimple(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, int32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddSkillBonus(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, int32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddStatWithLayerFromParam4(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, int32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddSkillTabBonus(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, int32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddSkillOnEvent(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, uint32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall SetSockets(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, uint32_t nSet, int32_t nStatId, uint32_t nVal, int nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddSkillCharges(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, uint32_t nSet, int32_t nStatId, uint32_t nVal, uint32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddTimedStat(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, uint32_t nSet, int32_t nStatCode, uint32_t nVal, uint32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall SetFixedMinDamage(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, uint32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall SetFixedMaxDamage(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, uint32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddStatFixedOrRolledMaxDamageAware(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, uint32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall SetIndestructible(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, int32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddStatWithLayerFromParam7(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, int32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddStatLayerFromRollValueFromParam7(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, int32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddStatLayerFromParam4Lo(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, int32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddStatRandLevelAsLayer(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, int32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall AddStatWithMaxDurabilityReset(int32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * nPropPtr, int32_t nSet, int32_t nStatId, uint32_t nVal, int32_t nRolledValue, int32_t nState, uint32_t nStatLayer, struct D2UnitStrc * pContextUnit);
uint32_t __fastcall ApplyEthereal(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2SetsTxtFStrc * pProperty, int32_t nSet, int32_t nStatId, uint32_t nVal, int32_t nRolledValue, int32_t nState, uint32_t dwFlags, struct D2UnitStrc * pContextUnit);
void __fastcall ApplySetBonuses(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, int32_t nApplyFlags);
// 13 internal functions (defined in .cpp)

} // namespace D2Common::ITEMS::ItemMods