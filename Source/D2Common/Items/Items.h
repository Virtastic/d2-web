#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Items/ItemMods.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2InventoryStrc;
struct D2ItemStatCostTxt;
struct D2ItemTypesTxt;
struct D2MagicAffixTxt;
struct D2PoolManagerStrc;
struct D2SeedStrc;
struct D2SetItemsTxt;
struct D2StatListExStrc;
struct D2UnitDataItemDetailsStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef int eD2ItemFlag;
typedef uint32_t eD2ItemCmd;
typedef uint32_t eD2PlayerClassIDDWORD;
typedef uint8_t eD2BodyLoc;
typedef uint8_t eInventoryPage;
#ifndef D2_DEFINED_FN_pfnItemTransactionCb
#define D2_DEFINED_FN_pfnItemTransactionCb
typedef void (__fastcall *pfnItemTransactionCb)(::SGAMEDATA * pGame, struct D2UnitStrc * pItem, struct D2UnitStrc * pPlayer);
#endif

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
#ifndef D2_DEFINED_D2ItemCalcContextStrc
#define D2_DEFINED_D2ItemCalcContextStrc
struct D2ItemCalcContextStrc {
    struct D2UnitStrc * pUnit;
    struct D2UnitStrc * nContext;
};

#endif // D2_DEFINED_D2ItemCalcContextStrc
#ifndef D2_DEFINED_D2ItemsEventMethodStrc
#define D2_DEFINED_D2ItemsEventMethodStrc
struct D2ItemsEventMethodStrc {
    int (__fastcall *pfnMethod)(int32_t, int32_t, uint32_t, void *);
    int nArgCount; // Number of stack args to pop before call (0=none, 1=one, 2=two, 3=three+return)
};

#endif // D2_DEFINED_D2ItemsEventMethodStrc
#ifndef D2_DEFINED_D2ItemsTxt
#define D2_DEFINED_D2ItemsTxt
struct D2ItemsTxt {
    char szFlippyFile[32];
    char szInvFile[32];
    char szUniqueInvFile[32];
    char szSetInvFile[32];
    int dwCode; // item code fourcc (e.g. 'box '), compared as a dword like dwNormCode/dwUberCode/dwUltraCode
    int dwNormCode;
    int dwUberCode;
    int dwUltraCode;
    int dwAlternateGfx;
    int dwPSpell;
    short wState;
    short wCState1;
    short wCState2;
    short wStat[3];
    int dwCalc[3];
    int dwLen;
    uint8_t nSpellDesc; // spelldesc column; sFormatItemSpellDescText switches on it
    uint8_t pad_0xB5; // not written by the items.txt parser
    short wSpellDescStr;
    int dwSpellDescCalc;
    int dwBetterGem;
    int dwWClass;
    int dw2HandedWClass;
    int dwTMogType;
    int dwMinAc;
    int dwMaxAc;
    int dwGambleCost;
    int dwSpeed;
    int dwBitfield1;
    int dwCost;
    int dwMinStack;
    int dwMaxStack;
    int dwSpawnStack;
    int dwGemOffset;
    short wNameStr;
    short wVersion;
    short wAutoPrefix;
    uint16_t wMissileType;
    char nRarity;
    uint8_t nLevel;
    uint8_t nMinDam;
    uint8_t nMaxDam;
    uint8_t nMinMisDam;
    uint8_t nMaxMisDam;
    uint8_t n2HandMinDam;
    uint8_t n2HandMaxDam;
    short nRangeAdder;
    short nStrBonus;
    short nDexBonus;
    uint16_t nReqStr;
    uint16_t wReqDex;
    char bAbsorbs;
    char bInvWidth;
    char bInvHeight;
    uint8_t bBlock;
    uint8_t bDurability;
    char bNoDurability;
    char bMissile;
    char bComponent;
    uint8_t bRArm;
    uint8_t bLArm;
    uint8_t bTorso;
    uint8_t bLegs;
    uint8_t bRSPad;
    uint8_t bLSPad;
    bool b2Handed;
    uint8_t bUseable;
    short wType;
    short wType2;
    short bSubType;
    short wDropSound;
    short wUseSound;
    char bDropSfxFrame;
    uint8_t bUnique;
    uint8_t bQuest;
    char bQuestDiffCheck;
    char bTransparent;
    uint8_t bTransTbl;
    char pad0x12E;
    char bLightRadius;
    uint8_t bBelt;
    char bAutoBelt;
    bool bStackable;
    char bSpawnable;
    char bSpellIcon;
    uint8_t bDurWarning;
    uint8_t bQntWarning;
    bool bHasInv;
    uint8_t bGemSockets;
    uint8_t bTransmogrify;
    uint8_t bTMogMin;
    uint8_t bTMogMax;
    uint8_t bHitClass;
    bool b1or2Handed;
    uint8_t bGemApplyType;
    char bLevelReq;
    uint8_t bMagicLvl;
    uint8_t bTransform;
    uint8_t bInvTrans;
    uint8_t bCompactSave;
    char bSkipName;
    bool bNameable;
    char bAkaraMin;
    char bGheedMin;
    char bCharsiMin;
    char bFaraMin;
    char bLysanderMin;
    char bDrognanMin;
    char bHraltiMin;
    char bAlkorMin;
    char bOrmusMin;
    char bElzixMin;
    char bAshearaMin;
    char bCainMin;
    char bHalbuMin;
    char bJamellaMin;
    char bMalahMin;
    char bLarzukMin;
    char bDrehyaMin;
    char bAkaraMax;
    char bGheedMax;
    char bCharsiMax;
    char bFaraMax;
    char bLysanderMax;
    char bDrognanMax;
    char bHraltiMax;
    char bAlkorMax;
    char bOrmusMax;
    char bElzixMax;
    char bAshearaMax;
    char bCainMax;
    char bHalbuMax;
    char bJamellaMax;
    char bMalahMax;
    char bLarzukMax;
    char bDrehyaMax;
    char bAkaraMagicMin;
    char bGheedMagicMin;
    char bCharsiMagicMin;
    char bFaraMagicMin;
    char bLysanderMagicMin;
    char bDrognanMagicMin;
    char bHraltiMagicMin;
    char bAlkorMagicMin;
    char bOrmusMagicMin;
    char bElzixMagicMin;
    char bAshearaMagicMin;
    char bCainMagicMin;
    char bHalbuMagicMin;
    char bJamellaMagicMin;
    char bMalahMagicMin;
    char bLarzukMagicMin;
    char bDrehyaMagicMin;
    char bAkaraMagicMax;
    char bGheedMagicMax;
    char bCharsiMagicMax;
    char bFaraMagicMax;
    char bLysanderMagicMax;
    char bDrognanMagicMax;
    char bHraltiMagicMax;
    char bAlkorMagicMax;
    char bOrmusMagicMax;
    char bElzixMagicMax;
    char bAshearaMagicMax;
    char bCainMagicMax;
    char bHalbuMagicMax;
    char bJamellaMagicMax;
    char bMalahMagicMax;
    char bLarzukMagicMax;
    char bDrehyaMagicMax;
    char bAkaraMagicLvl;
    char bGheedMagicLvl;
    char bCharsiMagicLvl;
    char bFaraMagicLvl;
    char bLysanderMagicLvl;
    char bDrognanMagicLvl;
    char bHraltiMagicLvl;
    char bAlkorMagicLvl;
    char bOrmusMagicLvl;
    char bElzixMagicLvl;
    char bAshearaMagicLvl;
    char bCainMagicLvl;
    char bHalbuMagicLvl;
    char bJamellaMagicLvl;
    char bMalahMagicLvl;
    char bLarzukMagicLvl;
    char bDrehyaMagicLvl;
    char pad0x19B;
    int dwNightmareUpgrade;
    int dwHellUpgrade;
    char bPermStoreItem;
    char bMultibuy;
    int16_t pad422; // padding
};

#endif // D2_DEFINED_D2ItemsTxt
#ifndef D2_DEFINED_D2ItemWeaponClassCodeStrc
#define D2_DEFINED_D2ItemWeaponClassCodeStrc
struct D2ItemWeaponClassCodeStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    uint32_t dwCode; // ItemsTxt wclass code, e.g. 'bow ', '1hs '
    uint32_t nWeaponClass; // value GetWeaponAnimClass returns for that code
};

#endif // D2_DEFINED_D2ItemWeaponClassCodeStrc
#ifndef D2_DEFINED_D2MagicAffixTableStrc
#define D2_DEFINED_D2MagicAffixTableStrc
struct D2MagicAffixTableStrc {
    int nSize; // total row count across all three sub-tables
    struct D2MagicAffixTxt * pTable; // base of the 0x90-byte row array
    struct D2MagicAffixTxt * pSuffixStart; // magicsuffix rows; the suffix range runs from here to pPrefixStart
    struct D2MagicAffixTxt * pPrefixStart; // magicprefix rows; the prefix range runs from here to pAutoMagicStart
    struct D2MagicAffixTxt * pAutoMagicStart; // automagic rows; that range runs from here to pTable + nSize*0x90
};

#endif // D2_DEFINED_D2MagicAffixTableStrc
#ifndef D2_DEFINED_D2RunesTxt
#define D2_DEFINED_D2RunesTxt
struct D2RunesTxt {
    char name[64]; // binfields FIELDTYPE_ASCII
    char rune_name[64]; // binfields FIELDTYPE_ASCII
    char complete; // binfields FIELDTYPE_CHAR
    char server; // binfields FIELDTYPE_CHAR
    uint16_t wStringId;
    uint8_t field_0x84;
    uint8_t field_0x85;
    short itype1; // binfields FIELDTYPE_CODE_SHORT
    short itype2; // binfields FIELDTYPE_CODE_SHORT
    short itype3; // binfields FIELDTYPE_CODE_SHORT
    short itype4; // binfields FIELDTYPE_CODE_SHORT
    short itype5; // binfields FIELDTYPE_CODE_SHORT
    short itype6; // binfields FIELDTYPE_CODE_SHORT
    short etype1; // binfields FIELDTYPE_CODE_SHORT
    short etype2; // binfields FIELDTYPE_CODE_SHORT
    short etype3; // binfields FIELDTYPE_CODE_SHORT
    int rune1; // binfields FIELDTYPE_CODE_INT
    int rune2; // binfields FIELDTYPE_CODE_INT
    int rune3; // binfields FIELDTYPE_CODE_INT
    int rune4; // binfields FIELDTYPE_CODE_INT
    int rune5; // binfields FIELDTYPE_CODE_INT
    int rune6; // binfields FIELDTYPE_CODE_INT
    int t1code1; // binfields FIELDTYPE_NAME_INT
    int t1param1; // binfields FIELDTYPE_LINKER_INT
    int t1min1; // binfields FIELDTYPE_SIGNEDINT
    int t1max1; // binfields FIELDTYPE_SIGNEDINT
    int t1code2; // binfields FIELDTYPE_NAME_INT
    int t1param2; // binfields FIELDTYPE_LINKER_INT
    int t1min2; // binfields FIELDTYPE_SIGNEDINT
    int t1max2; // binfields FIELDTYPE_SIGNEDINT
    int t1code3; // binfields FIELDTYPE_NAME_INT
    int t1param3; // binfields FIELDTYPE_LINKER_INT
    int t1min3; // binfields FIELDTYPE_SIGNEDINT
    int t1max3; // binfields FIELDTYPE_SIGNEDINT
    int t1code4; // binfields FIELDTYPE_NAME_INT
    int t1param4; // binfields FIELDTYPE_LINKER_INT
    int t1min4; // binfields FIELDTYPE_SIGNEDINT
    int t1max4; // binfields FIELDTYPE_SIGNEDINT
    int t1code5; // binfields FIELDTYPE_NAME_INT
    int t1param5; // binfields FIELDTYPE_LINKER_INT
    int t1min5; // binfields FIELDTYPE_SIGNEDINT
    int t1max5; // binfields FIELDTYPE_SIGNEDINT
    int t1code6; // binfields FIELDTYPE_NAME_INT
    int t1param6; // binfields FIELDTYPE_LINKER_INT
    int t1min6; // binfields FIELDTYPE_SIGNEDINT
    int t1max6; // binfields FIELDTYPE_SIGNEDINT
    int t1code7; // binfields FIELDTYPE_NAME_INT
    int t1param7; // binfields FIELDTYPE_LINKER_INT
    int t1min7; // binfields FIELDTYPE_SIGNEDINT
    int t1max7; // binfields FIELDTYPE_SIGNEDINT
};

#endif // D2_DEFINED_D2RunesTxt
#ifndef D2_DEFINED_D2RunesTxtTableStrc
#define D2_DEFINED_D2RunesTxtTableStrc
struct D2RunesTxtTableStrc {
    int nSize;
    struct D2RunesTxt * pTable;
};

#endif // D2_DEFINED_D2RunesTxtTableStrc
#ifndef D2_DEFINED_D2UnitDataItemDetailsStrc
#define D2_DEFINED_D2UnitDataItemDetailsStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2UnitDataItemDetailsStrc {
    uint32_t classId;
    uint16_t x;
    uint16_t y;
    uint8_t nAnimMode;
    uint8_t reserved_09;
    uint8_t reserved_0A;
    uint8_t reserved_0B;
    eD2ItemFlag flags;
    uint8_t nInvPage;
    uint8_t nBodyLoc;
    uint16_t reserved_12_13;
    uint32_t usedSockets;
}; D2_PACKED_END

#endif // D2_DEFINED_D2UnitDataItemDetailsStrc
#ifndef D2_DEFINED_D2RuneTableStrc
#define D2_DEFINED_D2RuneTableStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2RuneTableStrc {
    char szName[64]; // runeword name (ASCII, starts here, 64 bytes)
    char szRuneName[64]; // rune name column (ASCII, starts here, 64 bytes)
    char completed;
    uint8_t server;
    uint16_t wNameStr; // string table ID for runeword name (FindString of name field, written post-load)
    uint8_t _pad_0x84;
    uint8_t _pad_0x85;
    short itype1;
    short itype2; // included item type 2
    short itype3; // included item type 3
    short itype4; // included item type 4
    short itype5; // included item type 5
    short itype6; // included item type 6
    short etype1;
    short etype2; // excluded item type 2
    short etype3; // excluded item type 3
    int rune1;
    int rune2;
    int rune3;
    int rune4;
    int rune5;
    int rune6;
    D2SetsTxtFStrc sEntry[7]; // t1code1..t1code7 property entries (t1code/t1param/t1min/t1max x7)
}; D2_PACKED_END

#endif // D2_DEFINED_D2RuneTableStrc
namespace D2Common::ITEMS::Items {

uint32_t __stdcall EvaluateItemFormula(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, uint32_t nOffset);
void __stdcall CreateDataItem(struct D2PoolManagerStrc * pMemory, struct D2UnitStrc * pUnit);
void __stdcall Free(struct D2PoolManagerStrc * pMemory, struct D2UnitStrc * pUnit);
eD2BodyLoc __stdcall GetBodyLocation(struct D2UnitStrc * pUnit);
void __stdcall SetBodyLoc(struct D2UnitStrc * pUnit, eD2BodyLoc eBodyLoc);
struct D2SeedStrc * __stdcall GetItemSeed(struct D2UnitStrc * pUnit);
void __stdcall ResetItemSeed(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetModSeed(struct D2UnitStrc * pUnit);
void __stdcall SetModSeed(struct D2UnitStrc * pUnit, int32_t nModSeed);
// Returns nQuality from D2UnitDataItemStrc. Returns 2 (NORMAL) if unit is null, not an item, or has no item
// data.
int __stdcall GetItemQuality(struct D2UnitStrc * pUnit);
void __stdcall SetItemQuality(struct D2UnitStrc * pUnit, eD2ItemQuality eItemQuality);
uint16_t __stdcall GetMagicPrefix(struct D2UnitStrc * pUnit, int32_t nIndex);
void __stdcall SetMagixPrefix(struct D2UnitStrc * pUnit, int16_t wMagicPrefix, int32_t nIndex);
// Returns nAutoMagic from D2UnitDataItemStrc. Returns 0 if unit is null, not an item, or has no item data.
uint16_t __stdcall GetAutoMagic(struct D2UnitStrc * pUnit);
void __stdcall SetAutoMagic(struct D2UnitStrc * pUnit, int16_t wAutoMagic);
// Returns magic suffix ID at nIndex from D2UnitDataItemStrc. Returns 0 if unit is null, not an item, or has no item data.
uint16_t __stdcall GetMagicSuffix(struct D2UnitStrc * pUnit, int nIndex);
void __stdcall SetMagicSuffix(struct D2UnitStrc * pUnit, int16_t wMagicSuffix, int32_t nIndex);
uint16_t __stdcall GetRarePrefix(struct D2UnitStrc * pUnit);
void __stdcall SetRarePrefix(struct D2UnitStrc * pUnit, int16_t wRarePrefix);
uint16_t __stdcall GetRareSuffix(struct D2UnitStrc * pUnit);
void __stdcall SetRareSuffix(struct D2UnitStrc * pUnit, int16_t wRareSuffix);
BOOL __stdcall CheckItemFlag(struct D2UnitStrc * pUnit, eD2ItemFlag neD2ItemFlag, int32_t nLine, char * szText);
void __stdcall EditItemDataItemFlag(struct D2UnitStrc * pUnit, eD2ItemFlag eItemFlag, BOOL bSet);
eD2ItemFlag __stdcall GetItemDataD2ItemFlag(struct D2UnitStrc * pUnit);
uint32_t __stdcall CheckItemDataD2ItemCmd(struct D2UnitStrc * pUnit, eD2ItemCmd eItemCmd);
void __stdcall EditItemDataD2ItemCmd(struct D2UnitStrc * pUnit, eD2ItemCmd eItemCmd, BOOL bRemove);
int32_t __stdcall GetItemDataItemLevel(struct D2UnitStrc * pUnit);
void __stdcall SetItemDataItemLevel(struct D2UnitStrc * pUnit, int32_t nLevel);
eInventoryPage __stdcall GetContainingInventoryPage(struct D2UnitStrc * pUnit);
void __stdcall SetItemDataPage(struct D2UnitStrc * pUnit, eInventoryPage ePage);
void __stdcall SetItemDataExchangePage(struct D2UnitStrc * pUnit, uint8_t eExchangePage);
uint8_t __stdcall GetItemDataPreviousPage(struct D2UnitStrc * pUnit);
void __stdcall SetItemDataPreviousPage(struct D2UnitStrc * pUnit, uint8_t ePreviousPage);
char * __stdcall GetItemDataPlayerName(struct D2UnitStrc * pUnit);
void __stdcall SetPlayerName(struct D2UnitStrc * pItem, char * szName);
uint8_t __stdcall GetItemDataEarLevel(struct D2UnitStrc * pUnit);
void __stdcall SetItemDataEarLevel(struct D2UnitStrc * pUnit, uint8_t nEarLevel);
uint8_t __stdcall GetItemDataVariant(struct D2UnitStrc * pUnit);
void __stdcall SetItemDataVariant(struct D2UnitStrc * pUnit, BYTE bVariant);
int32_t __stdcall IsQuiver(int32_t nItemType);
uint32_t __stdcall GetItemsTxtCode(struct D2UnitStrc * pUnit);
int32_t __stdcall GetItemsTxtAlternateGfxIfExists(struct D2UnitStrc * pUnit);
uint8_t __stdcall GetItemsTxtComponent(struct D2UnitStrc * pUnit);
void __stdcall GetItemsTxtWidthAndHeight(struct D2UnitStrc * pUnit, char * pWidth, char * pHeight, char * szSourceFile, int32_t dwUnused2);
eD2ItemTypes __stdcall GetType(uint32_t nItemClassId);
uint8_t __stdcall GetItemsTxtLevel(struct D2UnitStrc * pUnit);
uint32_t __stdcall CheckFlag(eD2ItemFlag neD2ItemFlag, eD2ItemFlag eD2ItemFlag2);
void __stdcall SetServerSideFlag(uint32_t * bFlagsByte, uint32_t nFlagMask, int32_t bSet);
BOOL __stdcall ItemTypesCheckIfTypeIsThrowable(int32_t nItemType);
uint32_t __stdcall GetItemsTxtMissileType(struct D2UnitStrc * pUnit);
BOOL __stdcall IsTwoHanded(struct D2UnitStrc * pUnit);
// Returns bStackable from D2ItemsTxt for the given item unit. Halts if ItemsTxt lookup fails.
BOOL __stdcall IsStackable(struct D2UnitStrc * pUnit);
BOOL __stdcall InventoryCheckIfItemCanBeAutoBelted(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit);
int32_t __stdcall IsUseable(struct D2UnitStrc * pUnit);
int32_t __stdcall IsUnique(struct D2UnitStrc * pUnit);
int32_t __stdcall IsQuestItem(struct D2UnitStrc * pUnit);
// Returns max stack size (base from ItemsTxt + stat bonus), capped at 511. Halts if unit is null or not an item.
int __stdcall GetMaxStack(struct D2UnitStrc * pUnit);
int32_t __stdcall GetItemsTxtSpawnStack(struct D2UnitStrc * pUnit);
int32_t __stdcall GetItemsTxtMinStack(struct D2UnitStrc * pUnit);
uint8_t __stdcall GetItemsTxtQntWarning(struct D2UnitStrc * pUnit);
int16_t __stdcall GetItemsTxtStrBonus(struct D2UnitStrc * pUnit);
int16_t __stdcall GetItemsTxtDexBonus(struct D2UnitStrc * pUnit);
int32_t __stdcall GetItemsTxtHasInv(struct D2UnitStrc * pUnit);
uint32_t __stdcall CheckIfItemHasDurability(struct D2UnitStrc * pUnit);
uint8_t __stdcall GetSocketsCount(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetItemsTxtGemApplyType(struct D2UnitStrc * pUnit);
uint32_t __stdcall ItemTypesCheckEquivalence(uint32_t nItemClassId, eD2ItemTypes eItemType);
uint32_t __stdcall CheckItemTypeEquivalence(eD2ItemTypes eItemType1, eD2ItemTypes eItemType2);
uint32_t __stdcall ITEMSIsA(struct D2UnitStrc * pUnit, eD2ItemTypes eItemType);
uint32_t __stdcall GetBitFieldAnd0x01(uint32_t nItemClassId);
uint32_t __stdcall GetBitFieldAnd0x02(uint32_t nItemClassId);
// Returns dwFileIndex from D2UnitDataItemStrc. Halts if unit is null, not an item, or has no item data.
int __stdcall GetItemDataFileIndex(struct D2UnitStrc * pUnit);
void __stdcall SetItemDataFileIndex(struct D2UnitStrc * pUnit, DWORD dwFileIndex);
void __stdcall SetItemDataPlayerGUID(struct D2UnitStrc * pUnit, int32_t nPlayerGUID);
int32_t __stdcall GetItemDataPlayerGUID(struct D2UnitStrc * pUnit);
uint16_t __stdcall GetWeaponAnimClass(struct D2UnitStrc * pUnit);
int32_t __stdcall CheckItemsTxtTransmogrify(struct D2UnitStrc * pUnit);
// Returns 1 when the unit is an item whose quality is Magic or better (quality in [4,9]), 0 otherwise.
int32_t __stdcall CheckItemDataItemQualityIsMagicOrBetter(struct D2UnitStrc * pUnit);
BOOL __stdcall CheckItemDataD2ItemFlagMonster(struct D2UnitStrc * pUnit);
int32_t __stdcall BarbarianCheckItemDataB1or2HandedIsTrue(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
BOOL __stdcall CheckItemQuantity(struct D2UnitStrc * pUnit);
BOOL __stdcall ReturnFalseForUnitItem1(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
uint32_t __stdcall GetEquippedSetItemsMask(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, int32_t bIncludeItem);
struct D2SetItemsTxt * __stdcall GetSetItemsLine(struct D2UnitStrc * pUnit);
BOOL __stdcall CheckIfItemIsNotBrokenAndNotDisabled(struct D2UnitStrc * pUnit);
int32_t __stdcall PlayerGetUnidentifiedItemsCount(struct D2UnitStrc * pUnit);
int32_t __stdcall GetBonusLifeBasedOnClass(struct D2UnitStrc * pPlayer, int32_t nValue);
int32_t __stdcall GetBonusManaBasedOnClass(struct D2UnitStrc * pPlayer, int32_t nValue);
uint16_t __stdcall GetItemDataItemVersion(struct D2UnitStrc * pUnit);
void __stdcall SetItemDataItemVersion(struct D2UnitStrc * pUnit, int16_t wItemVersion);
int __stdcall CalcWeaponAttackSpeed(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
BOOL __stdcall CheckChargedSkillFullyCharged(struct D2UnitStrc * pItem, BOOL * pOutFullyCharged);
uint32_t __stdcall GetItemDataD2ItemFlagIsEthereal(struct D2UnitStrc * pUnit);
BOOL __stdcall ITEMSReadInfoFromStreamVersioned(uint8_t * pBytesAfterId, size_t size, BOOL isSave, struct D2UnitDataItemDetailsStrc * itemData, int32_t nFileVersion);
int32_t __stdcall GetTxtSetItemsSetIndex(struct D2UnitStrc * pUnit);
eD2ItemTypes __stdcall GetItemDataType(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetRequiredLevel(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
int32_t __stdcall GetTxtItemTypesThrowable(struct D2UnitStrc * pUnit);
int32_t __stdcall GetTxtItemTypesBeltable(struct D2UnitStrc * pUnit);
int __stdcall GetSpellIcon(struct D2UnitStrc * pUnit);
int32_t __stdcall GetTxtItemTypesStaffmods(struct D2UnitStrc * pUnit);
uint8_t __stdcall GetMaxSockCount(struct D2UnitStrc * pUnit);
void __stdcall RollSocketCount(struct D2UnitStrc * pUnit, int nMaxSocksRandom);
uint32_t __stdcall IsSocketable(struct D2UnitStrc * pUnit);
struct D2RuneTableStrc * __stdcall CalcRunewordByItem(struct D2UnitStrc * pItem);
int32_t __stdcall ItemTypesCheckClass(struct D2UnitStrc * pUnit);
eD2PlayerClassIDDWORD __stdcall ItemTypesGetClass(struct D2UnitStrc * pUnit);
uint8_t * __stdcall GetItemColor(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, char * pColor, int32_t nTransType);
BOOL __stdcall IsValidImbumeItem(struct D2UnitStrc * pUnit);
BOOL __stdcall CheckIfItemCanBeNamed(struct D2UnitStrc * pUnit);
BOOL __stdcall CheckIfItemCanHaveSockets(struct D2UnitStrc * pUnit);
BOOL __stdcall AreStackablesEqual(struct D2UnitStrc * pItem1, struct D2UnitStrc * pItem2);
BOOL __stdcall IsItemStreamSound(uint8_t * pBytesAfterId, size_t nSize);
void __stdcall ExtractItemDetails(uint8_t * pBytesAfterId, size_t size, BOOL isSave, struct D2UnitDataItemDetailsStrc * itemData);
int32_t __stdcall LoadFromSaveData(struct D2UnitStrc * pUnit, uint8_t * pSaveData, size_t nSize, uint32_t bCheckHeader, uint32_t * pnSocketedItemCount, uint32_t nVersion, int * pUnitDataItemDetails);
uint32_t __stdcall CanBeRepaired(struct D2UnitStrc * pUnit);
int32_t __stdcall GetTxtItemTypesShoots(struct D2UnitStrc * pUnit);
int32_t __stdcall GetTxtItemTypesQuiver(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetTxtItemTypesAutostack(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetTxtItemTypesReload(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetTxtItemTypesReequip(struct D2UnitStrc * pUnit);
uint8_t __stdcall GetTxtItemTypesStorepage(struct D2UnitStrc * pUnit);
uint8_t __stdcall GetTxtItemTypesVarinvgfx(struct D2UnitStrc * pUnit);
D2Row_char_32 * __stdcall GetTxtItemTypesInvgfx(struct D2UnitStrc * pUnit, uint32_t nGfxIndex);
uint32_t __stdcall GetTxtItemTypesRare(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetTxtItemTypesMagic(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetTxtItemTypesNormal(struct D2UnitStrc * pUnit);
void __stdcall GetTxtItemTypesBodyLoc1andBodyLoc2(struct D2UnitStrc * pUnit, eD2BodyLoc * nBodyLoc1, eD2BodyLoc * nBodyLoc2);
BOOL __stdcall CheckEquipRequirements(struct D2UnitStrc * pUnit, struct D2UnitStrc * pCharUnit, int32_t bIncludeSocketedStats, int * pnStrength, int * pnDexterity, int * pnLevel);
int32_t __stdcall CheckBodyLocationFit(struct D2UnitStrc * pItem, uint32_t eBodyLoc);
int32_t __stdcall CalcTransactionCostThunk(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, int32_t nDifficulty, struct D2BitBufferStrc * pQuestBitBuffer, int32_t nNpcId, int32_t nTransactionType);
// Takes only pItem.
uint32_t __stdcall GetRequiredBodyType(struct D2UnitStrc * pItem);
int32_t __stdcall CalcRepairAllCost(::SGAMEDATA * unk, struct D2UnitStrc * pPlayer, int32_t nNpcId, int32_t nDifficulty, struct D2BitBufferStrc * pBitBuffer, pfnItemTransactionCb pfnCallback);
uint32_t __stdcall IsActiveCharm(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
int32_t __stdcall SerializeItem(struct D2UnitStrc * pUnit, uint8_t * pBitStream, size_t nBitStreamSize, struct D2StatListExStrc * pStatListEx, BOOL bAllItems, BOOL bIsCrude);
struct D2ItemTypesTxt * __fastcall GetLine(int32_t nItemType);
eD2ItemCmd __stdcall GetItemDataD2ItemCmd(struct D2UnitStrc * pUnit);
uint8_t __stdcall GetItemDataExchangePage(struct D2UnitStrc * pUnit);
int32_t __stdcall GetAmmoTypeFromItemType(int32_t nItemType);
BOOL __stdcall IsAutostack(int32_t nItemType);
int32_t __stdcall GetItemsTxtWClass(struct D2UnitStrc * pUnit);
int32_t __stdcall GetItemsTxtDw2HandedWClass(struct D2UnitStrc * pUnit);
int32_t __stdcall IItemGetItemsTxtNormCode(struct D2UnitStrc * pUnit);
uint8_t __stdcall GetItemsTxtRangeAdder(struct D2UnitStrc * pUnit);
BOOL __stdcall ConfirmWClass(uint32_t nClassId, int32_t dwWClass);
BOOL __stdcall HasWeaponClass(struct D2UnitStrc * pUnit, int32_t dwWClass);
BOOL __stdcall Getb2Handed(uint32_t nClassId);
BOOL __stdcall CheckIfBothItemsAreSameTypeOfPotions(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemEx);
int32_t __fastcall CalcChargedSkillPriceModifier(struct D2UnitStrc * pUnit, int32_t nMultiplier);
void __fastcall AddStatCostsToPrices(struct D2UnitStrc * pItem, int * pnSellPrice, int * pnBuyPrice, int * pnRepairPrice, uint32_t nDivisor);
int32_t __stdcall ItemsGetMaxStack(uint32_t nItemClassId);
int32_t __stdcall GetSpawnStack(uint32_t nItemClassId);
int32_t __stdcall GetMinStack(uint32_t nItemClassId);
uint32_t __stdcall GetBitFieldAnd0x08(struct D2UnitStrc * pUnit);
uint8_t __stdcall GetItemsTxtDurWarning(struct D2UnitStrc * pUnit);
BOOL __stdcall GetHavInv(uint32_t nItemClassId);
uint8_t __stdcall GetGemSockets(uint32_t nItemClassId);
uint32_t __stdcall GetGemApplyType(uint32_t nItemClassId);
uint32_t __stdcall GetBitFieldAnd0x04(uint32_t nItemClassId);
uint32_t __stdcall IsNotQuestOrHammerType(uint32_t nItemClassId);
void __stdcall GetRealmData(struct D2UnitStrc * pUnit, int * pnRealmData0, int * pnRealmData1);
void __stdcall SetRealmData(struct D2UnitStrc * pUnit, int32_t nRealmData0, int32_t nRealmData1);
BOOL __stdcall CheckIfHasClass(uint32_t nItemClassId);
BOOL __stdcall CheckTransmogrify(uint32_t nItemClassId);
uint8_t __stdcall GetItemsTxtHitClass(struct D2UnitStrc * pUnit);
static void __stdcall WriteClampedValueToBitBuffer(struct D2BitBufferStrc * pBitBuffer, uint32_t nValue, int32_t nBits);
uint32_t __stdcall CheckIfUpgradeable(uint32_t nItemClassId);
uint32_t __stdcall CheckAndGetClass(struct D2UnitStrc * pUnit);
uint32_t __fastcall CalcRequiredLevel(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
void __stdcall SetSocketCount(struct D2UnitStrc * pUnit, int nSockCount);
static int32_t __stdcall DeserializeFromBitBuffer(struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, uint32_t bSaveData, int32_t bIsExtended, uint32_t * pnSocketedItemCount, uint32_t nFileVersion);
int32_t __fastcall CalcTransactionCost(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, int32_t nDifficulty, struct D2BitBufferStrc * pQuestBitBuffer, int32_t nNpcId, int32_t nTransactionType);
static void __stdcall SerializeComplexItem(struct D2UnitStrc * pItemUnit, struct D2BitBufferStrc * pBitBuffer, struct D2StatListExStrc * pStatListEx, uint32_t bIncludeNorm);
void __fastcall SerializeItemToBitBuffer(struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2StatListExStrc * pStatListEx, BOOL bAllItems, BOOL bIsCrude);
BOOL __stdcall ReturnFalseForUnitItem2(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
BOOL __stdcall ReturnFalseForUnitItem3(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
BOOL __stdcall ReturnFalseForUnitItem4(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
BOOL __stdcall ReturnFalseForUnitItem5(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
// 15 internal functions (defined in .cpp)

} // namespace D2Common::ITEMS::Items