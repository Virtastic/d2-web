#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Items/ItemMods.h"

// Forward declarations
struct D2GambleTxt;
struct D2GemsTxt;
struct D2ItemRatioTxt;
struct D2ItemsTableStrc;
struct D2ItemsTxt;
struct D2LowQualityItemsTableStrc;
struct D2LowQualityItemsTxt;
struct D2MagicAffixTableStrc;
struct D2MagicAffixTxt;
struct D2PoolManagerStrc;
struct D2RareAffixTableStrc;
struct D2RareAffixTxt;
struct D2RunesTxt;
struct D2RunesTxtTableStrc;
struct D2SetItemsTxt;
struct D2SetsTxt;
struct D2UniqueItemsTxt;

struct D2BooksTxt;
struct D2QualityItemsTxt;

#ifndef D2_DEFINED_D2BooksTableStrc
#define D2_DEFINED_D2BooksTableStrc
struct D2BooksTableStrc {
    int nSize;
    struct D2BooksTxt * pTable;
};

#endif // D2_DEFINED_D2BooksTableStrc
#ifndef D2_DEFINED_D2BooksTxt
#define D2_DEFINED_D2BooksTxt
struct D2BooksTxt {
    uint16_t name; // binfields FIELDTYPE_KEY_WORD
    char spellicon; // binfields FIELDTYPE_CHAR
    uint8_t field_0x3;
    int pSpell; // binfields FIELDTYPE_INT
    int scrollskill; // binfields FIELDTYPE_NAME_INT
    int bookskill; // binfields FIELDTYPE_NAME_INT
    int basecost; // binfields FIELDTYPE_INT
    int costpercharge; // binfields FIELDTYPE_INT
    char scrollspellcode[4]; // binfields FIELDTYPE_RAW4
    char bookspellcode[4]; // binfields FIELDTYPE_RAW4
};

#endif // D2_DEFINED_D2BooksTxt
#ifndef D2_DEFINED_D2GambleTableStrc
#define D2_DEFINED_D2GambleTableStrc
struct D2GambleTableStrc {
    int nSize;
    int * pTable; // rows of the gamble item list (item code per row)
    int anLevelLimit[100]; // per item level, the number of gamble rows whose level is at most that
};

#endif // D2_DEFINED_D2GambleTableStrc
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
#ifndef D2_DEFINED_D2ItemRatioTxt
#define D2_DEFINED_D2ItemRatioTxt
struct D2ItemRatioTxt {
    int Unique; // binfields FIELDTYPE_INT
    int UniqueDivisor; // binfields FIELDTYPE_INT
    int UniqueMin; // binfields FIELDTYPE_INT
    int Rare; // binfields FIELDTYPE_INT
    int RareDivisor; // binfields FIELDTYPE_INT
    int RareMin; // binfields FIELDTYPE_INT
    int Set; // binfields FIELDTYPE_INT
    int SetDivisor; // binfields FIELDTYPE_INT
    int SetMin; // binfields FIELDTYPE_INT
    int Magic; // binfields FIELDTYPE_INT
    int MagicDivisor; // binfields FIELDTYPE_INT
    int MagicMin; // binfields FIELDTYPE_INT
    int HiQuality; // binfields FIELDTYPE_INT
    int HiQualityDivisor; // binfields FIELDTYPE_INT
    int Normal; // binfields FIELDTYPE_INT
    int NormalDivisor; // binfields FIELDTYPE_INT
    short Version; // binfields FIELDTYPE_SHORT
    char Uber; // binfields FIELDTYPE_CHAR
    char Class_Specific; // binfields FIELDTYPE_CHAR
};

#endif // D2_DEFINED_D2ItemRatioTxt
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
struct D2ItemStatCostDescPriorityStrc {
    short nStatId; // ItemStatCost row index
    short nDescPriority; // descpriority column; qsort key (SortItemDescPriority)
};

#ifndef D2_DEFINED_D2LowQualityItemsTxt
#define D2_DEFINED_D2LowQualityItemsTxt
struct D2LowQualityItemsTxt {
    char Name[32]; // binfields FIELDTYPE_ASCII
    uint16_t wNameStringId;
};

#endif // D2_DEFINED_D2LowQualityItemsTxt
#ifndef D2_DEFINED_D2LowQualityItemsTableStrc
#define D2_DEFINED_D2LowQualityItemsTableStrc
struct D2LowQualityItemsTableStrc {
    int nSize;
    struct D2LowQualityItemsTxt * pTable;
};

#endif // D2_DEFINED_D2LowQualityItemsTableStrc
#ifndef D2_DEFINED_D2QualityItemsTableStrc
#define D2_DEFINED_D2QualityItemsTableStrc
struct D2QualityItemsTableStrc {
    int nSize;
    struct D2QualityItemsTxt * pTable;
};

#endif // D2_DEFINED_D2QualityItemsTableStrc
#ifndef D2_DEFINED_D2QualityItemsTxt
#define D2_DEFINED_D2QualityItemsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2QualityItemsTxt {
    bool armor;
    bool weapon;
    bool shield;
    bool scepter;
    bool wand;
    bool staff;
    bool bow;
    bool boots;
    bool gloves;
    bool belt;
    uint8_t nummods;
    uint8_t field_0xb;
    D2MagixAffixModStrc mod[2];
    char effect1[32];
    char effect2[32];
    uint8_t field_0x6c;
    uint8_t field_0x6d;
    uint8_t field_0x6e;
    uint8_t field_0x6f;
}; D2_PACKED_END

#endif // D2_DEFINED_D2QualityItemsTxt
#ifndef D2_DEFINED_D2RareAffixTableStrc
#define D2_DEFINED_D2RareAffixTableStrc
struct D2RareAffixTableStrc {
    int nSize; // row count; RareAffixesGetLine bounds-checks against this
    struct D2RareAffixTxt * pTable; // base of the 0x48-byte row array
    struct D2RareAffixTxt * pSuffixStart; // first suffix row; GetMaxToRoll(0) iterates from here to pPrefixStart
    struct D2RareAffixTxt * pPrefixStart; // first prefix row; GetMaxToRoll(1) iterates from here to the end of the table
};

#endif // D2_DEFINED_D2RareAffixTableStrc
union TXT_AllocTxt_itemstatcost_Slotm8 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    int pDepSlot;
    uint16_t * pOpStatCur;
};

namespace D2Common::DATATBLS::ItemTbls {

__attribute__((noinline)) inline struct D2SetsTxt * __fastcall GetSetsLine(int32_t nSetId);
__attribute__((noinline)) inline struct D2SetItemsTxt * __fastcall GetSetItemsLine(int32_t nSetItemId);
inline struct D2UniqueItemsTxt * __fastcall InvGetUniqueItemsTxtLine(int32_t nFileIndex);
struct D2ItemsTableStrc * __stdcall ItemsGetSize();
uint32_t __stdcall MapOldItemIndexToCurrent(int32_t nOldItemIndex);
struct D2ItemsTxt * __stdcall ItemsGetLine(uint32_t nItemClassId);
struct D2ItemsTxt * __stdcall ConvertItemCodeToClassIdAndGetItemsTxtLine(uint32_t dwItemCode, int * pClassId);
int32_t __stdcall ItemsConvertItemCodeToItemClassId(uint32_t szTag);
struct D2MagicAffixTableStrc * __stdcall MagicAffixesGetTableInfo();
struct D2MagicAffixTxt * __stdcall MagicaffixesGetLine(int32_t nAffixIndex);
struct D2RareAffixTableStrc * __stdcall RareAffixesGetTableInfo();
// Returns rare affix group line for given 1-based index (72 bytes/entry). Used for rare item name generation (GetItemName).
struct D2RareAffixTxt * __stdcall RareAffixesGetLine(int32_t nIndex);
// Returns pointer to nTxtQualityItemsSize global. Used for unique/set item lookup.
struct D2QualityItemsTableStrc * __stdcall QualityItemsGetTableInfo();
// Returns D2QualityItemsTxt* for given index. Used for unique/set item table lookup.
struct D2QualityItemsTxt * __stdcall QualityItemsGetLine(int32_t nIndex);
// Returns gem/rune table line for given index (192 bytes/entry). Used for socketed item property application.
struct D2GemsTxt * __stdcall GemsGetLine(int32_t nIndex);
// Returns the books.txt table record - the 8 bytes holding {nSize, pTable}, not a lone int.
struct D2BooksTableStrc * __stdcall BooksGetTableInfo();
// Returns book table line for given index (32 bytes/entry). Used for scroll/book skill ID lookup.
struct D2BooksTxt * __stdcall BooksGetLine(int32_t nIndex);
// Returns pointer to nTxtLowQualityItemsSize global. Used for crude/damaged quality item lookup.
struct D2LowQualityItemsTableStrc * __stdcall LowQualityItemsGetTableInfo();
// Returns low quality item table line for given index (34 bytes/entry). Used for crude/damaged quality application.
struct D2LowQualityItemsTxt * __stdcall LowQualityItemsGetLine(int32_t nIndex);
struct D2ItemRatioTxt * __stdcall QualityRatioGetLine(uint32_t nItemClassId, uint32_t dwUnused, uint16_t nQualityTier);
struct D2GambleTableStrc * __stdcall GetGambleTableSize();
void __stdcall CopyRunewordRecord(int32_t nRunewordId, char * pSourceRecord);
int32_t __fastcall ParseItemStatCostOrBase(char * szFieldValue, int32_t * pResultType, int32_t nFieldType, int32_t nTableId);
void __fastcall CompileItemCodeExpression(char * szExpression, char * pRecord, int32_t nOffset, int32_t nSize, int32_t nTxtRow, int32_t nTxtColumn);
void __fastcall AllocTxtItems(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeTxtItems();
void __fastcall ParseSkillMonTypeOrStateId(char * szValue, char * pRecord, int32_t nOffset, int32_t nSize, int32_t nTxtRow, int32_t nTxtColumn);
void __fastcall AllocTxtMagicAffixes(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeMagicAffixes();
void __fastcall AllocTxtRareAffixes(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeRareAffixes();
void __fastcall AllocTxtUniqueitems(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeUniqueItems();
void __fastcall AllocTxtSetitems(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeSetsAndSetItems();
void __fastcall AllocTxtQualityitems(struct D2PoolManagerStrc * pMemory);
void __stdcall UnloadQualityItemsTxt();
void __fastcall AllocTxtGems(struct D2PoolManagerStrc * pMemory);
void __stdcall UnloadGemsTxt();
void * __stdcall GetGemDataTables();
// In: pMemory pool.
void __fastcall AllocTxtBooks(struct D2PoolManagerStrc * pMemory);
void __stdcall UnloadBooksTxt();
void __fastcall AllocTxtLowqualityitems(struct D2PoolManagerStrc * pMemory);
void __stdcall UnloadLowQualityItemsTxt();
void __fastcall AllocTxtItemratio(struct D2PoolManagerStrc * pMemory);
void __stdcall UnloadItemRatioTxt();
void * __stdcall GetItemRatioDataTables();
int SortItemDescPriority(const struct D2ItemStatCostDescPriorityStrc * pEntry1, const struct D2ItemStatCostDescPriorityStrc * pEntry2);
void __fastcall AllocTxtItemstatcost(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeItemStatCost();
void __fastcall AllocTxtProperties(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeProperties();
int GambleSortFunc(const struct D2GambleTxt * pEntry1, const struct D2GambleTxt * pEntry2);
// One-time loader for gamble.txt.
void __fastcall AllocTxtGamble(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeGambleTable();
BOOL __fastcall CheckItemTypeRecursive(int32_t nItemTypeId, int32_t nTargetTypeId);
void __fastcall AllocTxtItemtypes(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeItemTypes();
void __fastcall AllocTxtRunes(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeRunes();
struct D2RunesTxtTableStrc * __stdcall GetRuneTableSize();
struct D2RunesTxt * __stdcall GetRunewordTxtRecord(int32_t nRunewordId);
void * __stdcall GetMonItemPercentDataTables();
void * __stdcall GetPlrTypeModeDataTables();
void * __stdcall GetMonModeDataTables();
void * __stdcall GetObjTypeModeDataTables();
// 1 internal function (defined in .cpp)

} // namespace D2Common::DATATBLS::ItemTbls