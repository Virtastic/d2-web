#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ItemGenContextStrc;
struct D2MagicAffixTxt;
struct D2UnitStrc;
typedef uint32_t eD2Skills;

struct D2LowQualityItemsTxt;
struct D2RareAffixTxt;

#ifndef D2_DEFINED_D2LowQualityItemsTableStrc
#define D2_DEFINED_D2LowQualityItemsTableStrc
struct D2LowQualityItemsTableStrc {
    int nSize;
    struct D2LowQualityItemsTxt * pTable;
};

#endif // D2_DEFINED_D2LowQualityItemsTableStrc
#ifndef D2_DEFINED_D2LowQualityItemsTxt
#define D2_DEFINED_D2LowQualityItemsTxt
struct D2LowQualityItemsTxt {
    char Name[32]; // binfields FIELDTYPE_ASCII
    uint16_t wNameStringId;
};

#endif // D2_DEFINED_D2LowQualityItemsTxt
struct D2MagicAffixCandidateStrc {
    int32_t nAffixIndex;
    struct D2MagicAffixTxt * pAffixTxt;
};

struct D2RareAffixCandidateStrc {
    int32_t nAffixIndex;
    struct D2RareAffixTxt * pAffixTxt;
};

#ifndef D2_DEFINED_D2RareAffixTableStrc
#define D2_DEFINED_D2RareAffixTableStrc
struct D2RareAffixTableStrc {
    int nSize; // row count; RareAffixesGetLine bounds-checks against this
    struct D2RareAffixTxt * pTable; // base of the 0x48-byte row array
    struct D2RareAffixTxt * pSuffixStart; // first suffix row; GetMaxToRoll(0) iterates from here to pPrefixStart
    struct D2RareAffixTxt * pPrefixStart; // first prefix row; GetMaxToRoll(1) iterates from here to the end of the table
};

#endif // D2_DEFINED_D2RareAffixTableStrc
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
namespace D2Game::SKILLS::Items {

// Rolls 1-3 staff mod skills. Classic:
// tier-based (5 skills per tier). Expansion: type-restricted (skill.itypea1 must match item). Skill level:
// [1, 3]. Applies via AddStatValue(UNITSTAT_item_singleskill).
void __stdcall RollStaffModSkills(struct D2UnitStrc * pUnit, int32_t nItemLevel, int32_t nClassFirstSkill);
void __stdcall StaffModRollStaffModSkills(struct D2UnitStrc * pUnit, int32_t nItemLevel, int32_t nClassFirstSkill, int32_t nLevelBonus);
void __fastcall StaffMod(struct D2UnitStrc * pUnit, struct D2ItemGenContextStrc * pItemData);
uint16_t __stdcall RollMagicAffixLegacy(struct D2UnitStrc * pUnit, int32_t bSpawnableOnly, int bForceRoll, int32_t bApplyStats, int bIsPrefix, int nForcedAffix);
uint16_t __stdcall RollMagicAffix(struct D2UnitStrc * pItem, int32_t bSpawnableOnly, int32_t bForceRoll, int32_t bApplyAffixStats, int32_t bIsPrefix, int32_t nForcedAffix, int32_t nAutoMagicGroup);
// Version dispatcher: wItemVersion 0 -> RollMagicAffixLegacy (uniform pick), otherwise RollMagicAffix (weighted pick).
int16_t __fastcall RollMagicAffixVersioned(struct D2UnitStrc * pUnit, int32_t bSpawnableOnly, int bForceRoll, int32_t bApplyAffixStats, int bIsPrefix, int nForcedAffix);
uint16_t __fastcall RollMagicAffixVersionedEx(struct D2UnitStrc * pUnit, int32_t bSpawnableOnly, int bForceRoll, int32_t bApplyAffixStats, int bIsPrefix, int nForcedAffix, int nAutoMagicGroup);
uint16_t __thiscall GetMaxAffixGroupClassic(int32_t pThis, struct D2UnitStrc * pUnit);
uint16_t __thiscall GetMaxToRoll(int32_t pThis, struct D2UnitStrc * pUnit);
// Version dispatcher: calls GetMaxToRoll or GetMaxAffixGroupClassic, both uint32_t-returning ("chosen affix table index + 1, or 0"), as a bare statement.
uint16_t __fastcall SelectMagicAffixVersioned(struct D2UnitStrc * pUnit, int32_t bIsPrefix);
BOOL __fastcall RollingItem(struct D2UnitStrc * pUnit, struct D2ItemGenContextStrc * pItemGenContext);
BOOL __fastcall RollRareAffixes(struct D2UnitStrc * pUnit, struct D2ItemGenContextStrc * pItemGenContext);
int32_t __fastcall GetScrollBookIndex(struct D2UnitStrc * pUnit, int32_t bMatchScrollCode);
BOOL __stdcall GenerateLegacySetItem(struct D2UnitStrc * pItem);
BOOL __fastcall GenerateSetOrUniqueVersioned(struct D2UnitStrc * pUnit, struct D2ItemGenContextStrc * pItemGenContext);
BOOL __fastcall RollSuperiorQualityMods(struct D2UnitStrc * pUnit, struct D2ItemGenContextStrc * pItemGenContext);
BOOL __fastcall ApplyCrudeQuality(struct D2UnitStrc * pUnit, struct D2ItemGenContextStrc * pItemGenContext);
BOOL __fastcall ApplyCrudeQualityClassic(struct D2UnitStrc * pUnit, struct D2ItemGenContextStrc * pItemGenContext);
BOOL __fastcall ApplyCrudeQualityVersioned(struct D2UnitStrc * pUnit, struct D2ItemGenContextStrc * pItemGenContext);
// 8 internal functions (defined in .cpp)

} // namespace D2Game::SKILLS::Items