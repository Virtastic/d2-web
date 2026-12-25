#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SCmdSetSpellIconStrc;
struct D2SCmdItemSetFlagStrc;
struct D2SCmdItemUpdateModifiersStrc;
struct D2SCmdItemUpdateRequirementsMetStrc;
struct D2SCmdSetItemBrokenStrc;
struct D2InventoryStrc;
struct D2ItemsTxt;
struct D2RoomStrc;
struct D2SkillStrc;
struct D2StatListExStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef int eD2ItemFlag;
typedef uint32_t eD2Skills;
typedef uint32_t eD2States;
typedef uint32_t eD2UnitStat;
typedef uint8_t eInventoryPage;
#ifndef D2_DEFINED_FN_pfnSkillCalcOp
#define D2_DEFINED_FN_pfnSkillCalcOp
typedef int (__fastcall *pfnSkillCalcOp)(int32_t nOperand1, int32_t nOperand2, uint32_t nOperand3, void * pContext);
#endif

#ifndef D2_DEFINED_D2SCmdDestroyHandItemStrc
#define D2_DEFINED_D2SCmdDestroyHandItemStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdDestroyHandItemStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdDestroyHandItemStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdSetItemUnusedStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
}; D2_PACKED_END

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
#ifndef D2_DEFINED_D2ItemsEventMethodStrc
#define D2_DEFINED_D2ItemsEventMethodStrc
struct D2ItemsEventMethodStrc {
    int (__fastcall *pfnMethod)(int32_t, int32_t, uint32_t, void *);
    int nArgCount; // Number of stack args to pop before call (0=none, 1=one, 2=two, 3=three+return)
};

#endif // D2_DEFINED_D2ItemsEventMethodStrc
#ifndef D2_DEFINED_D2ItemSpellStrc
#define D2_DEFINED_D2ItemSpellStrc
struct D2ItemSpellStrc {
    BOOL (__fastcall *pSpellInit)(::SGAMEDATA *, struct D2UnitStrc *, struct D2UnitStrc *, struct D2UnitStrc *, int, int, eD2Skills);
    BOOL (__fastcall *pSpellDestroy)(::SGAMEDATA *, struct D2UnitStrc *, struct D2UnitStrc *, struct D2UnitStrc *, int, int, eD2Skills);
};

#endif // D2_DEFINED_D2ItemSpellStrc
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
struct D2ItemTypeBaseIdEntryStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    uint32_t nBaseTypeId;
    int nItemTypeEquiv;
};

#ifndef D2_DEFINED_D2ItemTypeDefaultSlotStrc
#define D2_DEFINED_D2ItemTypeDefaultSlotStrc
struct D2ItemTypeDefaultSlotStrc {
    int nItemTypeEquiv;
    char szItemCode[4];
};

#endif // D2_DEFINED_D2ItemTypeDefaultSlotStrc
#ifndef D2_DEFINED_D2ItemWeaponClassCodeStrc
#define D2_DEFINED_D2ItemWeaponClassCodeStrc
struct D2ItemWeaponClassCodeStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    uint32_t dwCode; // ItemsTxt wclass code, e.g. 'bow ', '1hs '
    uint32_t nWeaponClass; // value GetWeaponAnimClass returns for that code
};

#endif // D2_DEFINED_D2ItemWeaponClassCodeStrc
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
#ifndef D2_DEFINED_Item
#define D2_DEFINED_Item
struct Item {
};

#endif // D2_DEFINED_Item
namespace D2Client::UNIT {

void __fastcall RemoveItemStatsFromOwner(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, int32_t bRecalc, int32_t bUpdateResources);
BOOL __fastcall CanUseSkill(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill);
int32_t __fastcall CheckItemEquipRequirements(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
void __fastcall SetAnimModeAndPlace(struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, int32_t nAnimMode, int32_t bInitItemData);
void __fastcall FreeItemUnit(struct D2UnitStrc * pUnit);
void __fastcall UpdateItemAnimation(struct D2UnitStrc * pUnit);
void __fastcall ItemMessage(int32_t eMessageType, struct D2UnitStrc * pUnit, int32_t pMessage, int32_t nUpdateFlag);
void __fastcall CltRecalcAllEquippedItems(struct D2SCmdItemUpdateModifiersStrc * pBytes, int32_t bFromNetwork);
void __fastcall CltRecalcAllEquippedItems2(struct D2SCmdItemUpdateRequirementsMetStrc * pBytes);
void __fastcall RecalcAllEquippedItemsECX(struct D2UnitStrc * pUnit);
uint32_t __fastcall SetItemInBodyLocation(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pItem, uint32_t eBodyLoc);
int32_t __fastcall SoundGetIdFromUnit(struct D2UnitStrc * pUnit);
int32_t __fastcall PlayItemUseSound(struct D2UnitStrc * pUnit);
void __stdcall ResetWeaponHandClassIds();
BOOL __fastcall UpdateChargedSkillStat(struct D2UnitStrc * pUnit, int32_t nSkillId, uint32_t nStatLevel, int32_t nMaxCharge);
void __fastcall HandleStatUpdatePacket(DWORD nUnitGUID, char bSetStat, eD2UnitStat eUnitStat, int32_t nValue, uint16_t nStatParam);
void __fastcall HandleItemFlagEditPacket(struct D2SCmdItemSetFlagStrc * pbPacket);
void __fastcall HandleCursorItemRemoval(struct D2SCmdDestroyHandItemStrc * pbPacket);
void __fastcall HandleItemToCursor(uint8_t * pBytes);
int __fastcall GetAutoOpenCodeForInvType(int nInvType);
void __fastcall RemoveUninterruptableState(struct D2UnitStrc * pUnit);
void __fastcall ClearUnitState(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
void __fastcall RemoveClientSide(struct D2UnitStrc * pUnit);
BOOL __fastcall PlayerIsUnInterruptable(struct D2UnitStrc * pUnit);
void __fastcall HandleItemRepairBreak(struct D2SCmdSetItemBrokenStrc * pPacket);
void __fastcall HandleItemCopyToCursor(uint8_t * pBytes);
void __fastcall HandleUnsocketItems(struct D2UnitStrc * pUnit);
void __fastcall HandleItemAddToGround(uint8_t * pBytes);
void __fastcall HandleItemPickedFromGround(uint8_t * pBytes);
void __fastcall HandleItemDroppedToGround(uint8_t * pBytes);
void __fastcall HandleItemOnGround(uint8_t * pBuffer);
void __fastcall HandleItemPutInContainer(uint8_t * pBytes);
void __fastcall HandleItemRemoveFromContainer(uint8_t * pBytes);
void __fastcall HandleItemEquip(uint8_t * pBytes);
void __fastcall HandleItemIndirectSwapBodyItem(uint8_t * pBytes);
void __fastcall HandleItemUnequip(uint8_t * pBytes);
void __stdcall HandleSwapBodyEquipItem(uint8_t * pPacket, struct D2UnitDataItemDetailsStrc * pItemDetails);
void __fastcall HandleItemSwapBodyItem(uint8_t * pBytes);
void __fastcall HandleItemWeaponSwitch(uint8_t * pPacket);
void __fastcall D2GSHandleItemAddQuantity(uint8_t * pPacket);
void __fastcall HandleItemInShop(uint8_t * pPacket);
void __fastcall HandleItemSwapInContainer(uint8_t * pPacket);
void __fastcall HandleItemPutInBelt(uint8_t * pPacket);
void __fastcall HandleItemRemoveFromBelt(uint8_t * pPacket);
void __stdcall HandleSwapBeltOldItem(uint8_t * pBytes, struct D2UnitDataItemDetailsStrc * itemDetails);
void __fastcall HandleItemSwapInBelt(uint8_t * pBytes);
void __fastcall HandleItemCursorAssign(struct D2SCmdSetSpellIconStrc * pPacket);
// Process auto-unequip packet from client when item no longer meets requirements
void __fastcall HandleItemAutoUnequip(uint8_t * pPacketData);
void __fastcall HandleItemInSocket(uint8_t * pPacket);
void __fastcall HandleItemMoveToBodyLoc(uint8_t * pPacket);
struct D2UnitStrc * __fastcall HandleItemUpdateStats(uint8_t * pbPacket);
void __fastcall HandleServerItemAction(struct D2SCmdSetItemUnusedStrc * pPacket);
// 22 internal functions (defined in .cpp)

} // namespace D2Client::UNIT