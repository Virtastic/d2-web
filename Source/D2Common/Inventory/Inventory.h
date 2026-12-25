#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2InventoryGridInfoStrc;
struct D2InventoryStrc;
struct D2ItemInventoryNodeStrc;
struct D2PoolManagerStrc;
struct D2UnitStrc;
typedef uint32_t eD2BodyLocDWORD;
typedef uint32_t eD2ItemTypes;
typedef uint32_t eD2UnitType;

#ifndef D2_DEFINED_D2ArmTypeTxt
#define D2_DEFINED_D2ArmTypeTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2ArmTypeTxt {
    char name[32];
    char token[4];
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
}; D2_PACKED_END

#endif // D2_DEFINED_D2ArmTypeTxt
#ifndef D2_DEFINED_D2BeltsEntryStrc
#define D2_DEFINED_D2BeltsEntryStrc
struct D2BeltsEntryStrc {
    int nLeft;
    int nRight;
    int nTop;
    int nBottom;
};

#endif // D2_DEFINED_D2BeltsEntryStrc
#ifndef D2_DEFINED_D2BeltsTxt
#define D2_DEFINED_D2BeltsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2BeltsTxt {
    uint8_t nIndex;
    uint8_t pad0x01[3];
    uint8_t nBoxes;
    uint8_t pad0x05[3];
    D2BeltsEntryStrc beltBoxes[16];
}; D2_PACKED_END

#endif // D2_DEFINED_D2BeltsTxt
#ifndef D2_DEFINED_D2CorpseStrc
#define D2_DEFINED_D2CorpseStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2CorpseStrc {
    eD2UnitType eUnitType; // corpse unit type; nCorpseCount counts non-player entries
    int nUnitGUID; // corpse unit GUID (RoomCorpseGetGUID)
    uint32_t dwFlags; // third argument of AddCorpse
    struct D2CorpseStrc * pNext; // next corpse
}; D2_PACKED_END

#endif // D2_DEFINED_D2CorpseStrc
#ifndef D2_DEFINED_D2GridScreenCoordinates
#define D2_DEFINED_D2GridScreenCoordinates
struct D2GridScreenCoordinates {
    uint8_t nGridCols; // Grid column count (low byte of former nGridX int)
    uint8_t nGridRows; // Grid row count (high byte of former nGridX int)
    short pad_02; // Padding
    int nPixelLeft; // Grid left pixel edge (screen X)
    int nRight;
    int nTop;
    int nBottom;
    uint8_t nCellWidth; // Cell pixel width
    uint8_t nCellHeight; // Cell pixel height
    short pad_16; // Padding to maintain size 24
};

#endif // D2_DEFINED_D2GridScreenCoordinates
#ifndef D2_DEFINED_D2InventoryEntryStrc
#define D2_DEFINED_D2InventoryEntryStrc
struct D2InventoryEntryStrc {
    int nLeft;
    int nRight;
    int nTop;
    int nBottom;
    uint8_t nWidth;
    uint8_t nHeight;
    uint16_t wPad; // Copied as an opaque 16-bit value in GetBodyDimensions
};

#endif // D2_DEFINED_D2InventoryEntryStrc
#ifndef D2_DEFINED_D2InventorySizesStrc
#define D2_DEFINED_D2InventorySizesStrc
struct D2InventorySizesStrc {
    operator uint16_t() const { return *reinterpret_cast<const uint16_t*>(this); }

    uint8_t Width;
    uint8_t Height;
};

#endif // D2_DEFINED_D2InventorySizesStrc
#ifndef D2_DEFINED_D2InventoryToBeUpdatedStrc
#define D2_DEFINED_D2InventoryToBeUpdatedStrc
struct D2InventoryToBeUpdatedStrc {
    uint32_t nUnitGuid;
    struct D2InventoryToBeUpdatedStrc * pNext;
};

#endif // D2_DEFINED_D2InventoryToBeUpdatedStrc
#ifndef D2_DEFINED_D2InventoryBodyStrc
#define D2_DEFINED_D2InventoryBodyStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2InventoryBodyStrc {
    D2InventoryEntryStrc rArm;
    D2InventoryEntryStrc torso;
    D2InventoryEntryStrc lArm;
    D2InventoryEntryStrc head;
    D2InventoryEntryStrc neck;
    D2InventoryEntryStrc rHand;
    D2InventoryEntryStrc lHand;
    D2InventoryEntryStrc belt;
    D2InventoryEntryStrc feet;
    D2InventoryEntryStrc gloves;
}; D2_PACKED_END

#endif // D2_DEFINED_D2InventoryBodyStrc
#ifndef D2_DEFINED_D2InventoryTxt
#define D2_DEFINED_D2InventoryTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2InventoryTxt {
    int invLeft;
    int invRight;
    int nTop;
    int invBottom;
    D2GridScreenCoordinates sGrid;
    D2InventoryBodyStrc pBody;
}; D2_PACKED_END

#endif // D2_DEFINED_D2InventoryTxt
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
#ifndef D2_DEFINED_D2ItemTypeDefaultSlotStrc
#define D2_DEFINED_D2ItemTypeDefaultSlotStrc
struct D2ItemTypeDefaultSlotStrc {
    int nItemTypeEquiv;
    char szItemCode[4];
};

#endif // D2_DEFINED_D2ItemTypeDefaultSlotStrc
namespace D2Common::INVENTORY::Inventory {

struct D2InventoryStrc * __stdcall CreatePlayerInventory(struct D2PoolManagerStrc * pMemory, struct D2UnitStrc * pUnit);
void __stdcall FreeInventory(struct D2InventoryStrc * pInventory);
BOOL __stdcall CheckDoItemBelongToInventory(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit);
struct D2UnitStrc * __stdcall RemoveItem(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pItem);
BOOL __stdcall PutItemInInventory(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, uint32_t dwUnused);
struct D2UnitStrc * __stdcall GetFirstItem(struct D2InventoryStrc * pInventory);
int __stdcall FindItemGridPosition(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, int32_t eInvPage, int * ppnOutX, int * pnOutY, uint8_t byPage);
BOOL __stdcall AutoPlaceItemInGrid(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, int32_t eInvPage, int32_t nGridX, uint8_t nPage, char * szFile, int32_t nLine);
BOOL __stdcall CheckGridCollisions(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, int32_t nGridX, int32_t nGridY, int32_t eInvPage, struct D2UnitStrc * * ppCollidedItemOut, int * pnCollidingItemCount, uint8_t nPage);
BOOL __stdcall CheckGridOccupancy(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, int32_t nGridX, int32_t nGridY, int32_t eInvPage, struct D2UnitStrc * * pnOutItem, uint8_t nPageByte, int bCheckBox);
BOOL __stdcall PlaceItemAtCoords(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, int32_t nGridX, int32_t nGridY, int32_t eInvPage, int32_t nUnused, uint8_t bGridIndex);
void __stdcall CheckDebug(char * szFilename, uint32_t nLine, struct D2InventoryStrc * pInventory, int32_t nX, int32_t nY, eInventoryPage eDebugPage, uint32_t dwUnused, uint8_t nInvPage);
void __stdcall GetResurrectLevelOverride(struct D2InventoryStrc * pInventory);
struct D2UnitStrc * __stdcall GetUnitAndXAndY(struct D2InventoryStrc * pInventory, int32_t nGridX, int32_t nGridY, int * pnOutX, int * pnOutY, int32_t eInvPage, uint8_t nGridSize);
BOOL __stdcall GetItemAtBodyLoc(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, int32_t eBodyLoc);
struct D2UnitStrc * __stdcall GetItemByGridOffset(struct D2InventoryStrc * pInventory, int32_t nGridOffset);
void __stdcall NoOpBodyLoc(struct D2InventoryStrc * pInventory, uint32_t nBodyLoc);
struct D2UnitStrc * __stdcall GetEquipedWeapon(struct D2InventoryStrc * pInventory);
struct D2UnitStrc * __stdcall GetPrimaryWeapon(struct D2InventoryStrc * pInventory);
struct D2UnitStrc * __stdcall FindWornItemByType(struct D2InventoryStrc * pInventory, uint32_t nItemType);
uint32_t __stdcall IsItemLocationValid(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pItem);
int32_t __stdcall GetItemXPosition(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit);
void __stdcall SetCursorItem(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pItem);
struct D2UnitStrc * __stdcall INVENTORYGetHandItem(struct D2InventoryStrc * pInventory);
struct D2UnitStrc * __stdcall FindBackpackItemForStack(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit1, struct D2UnitStrc * pUnit2);
struct D2UnitStrc * __stdcall FindEquippedItemForStack(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit1, struct D2UnitStrc * pUnit2);
struct D2UnitStrc * __stdcall FindMatchingScrollBook(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pScrollItem, struct D2UnitStrc * pStartAfterItem);
BOOL __stdcall CanPlaceItemInBelt(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, uint32_t nBeltSlot);
void __stdcall OnBeltChanged(struct D2InventoryStrc * pInventory, uint32_t dwUnused);
BOOL __stdcall FindBeltSlotForPotion(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, int * pnOutSlotIndex);
int __stdcall PlacePotionInBelt(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit);
struct D2UnitStrc * __stdcall GetItemInBeltSlot(struct D2InventoryStrc * pInventory, uint32_t nBeltSlot);
BOOL __stdcall CheckBeltSlotAndGetItem(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pItemUnit, uint32_t nBeltSlot, struct D2UnitStrc * * ppOutItem);
BOOL __stdcall GetEquippedShield(struct D2InventoryStrc * pInventory, struct D2UnitStrc * * ppUnit);
BOOL __stdcall GetEquippedWeaponInfo(struct D2InventoryStrc * pInventory, struct D2UnitStrc * * ppUnit, int32_t * eBodyLoc, BOOL * bResult);
uint32_t __stdcall CanMoveEquippedToPage(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pPlayer, uint32_t nBodyLoc, int32_t ePage);
void __stdcall RemoveAllItems(struct D2InventoryStrc * pInventory);
struct D2InventoryToBeUpdatedStrc * __stdcall GetUpdates(struct D2InventoryStrc * pInventory);
void __stdcall FreeUpdatesFromInventory(struct D2InventoryStrc * pInventory);
void __stdcall UpsertToUpdateList(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pItem);
struct D2InventoryToBeUpdatedStrc * __stdcall GetNextUpdate(struct D2InventoryToBeUpdatedStrc * pUpdate);
uint32_t __stdcall GetUpdatesUUid(struct D2InventoryToBeUpdatedStrc * pInventoryToBeUpdated);
int32_t __stdcall ItemItemsInItem(struct D2InventoryStrc * pInventory);
struct D2UnitStrc * __stdcall FindItemByType(struct D2InventoryStrc * pInventory, int nItemType, struct D2UnitStrc * pAfterItem);
void __stdcall UpdatePrimaryWeapon(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit);
void __stdcall SwapPrimaryWeaponOnRemoval(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit);
int __stdcall GetWeaponHandedness(struct D2UnitStrc * pUnit, struct D2InventoryStrc * pInventory);
void __stdcall SetOwnerGUID(struct D2InventoryStrc * pInventory, int32_t nUnitGUID);
int32_t __stdcall GetOwnerGUID(struct D2InventoryStrc * pInventory);
void __stdcall AddCorpse(struct D2InventoryStrc * pInventory, int32_t nUnitGUID, uint32_t dwFlags, eD2UnitType eUnitType);
BOOL __stdcall RemoveCorpse(struct D2InventoryStrc * pInventory, int32_t nGUID, int32_t eUnitType);
struct D2CorpseStrc * __stdcall GetCorpse(struct D2InventoryStrc * pInventory);
uint32_t __stdcall GetCorpseCount(struct D2InventoryStrc * pInventory);
// Returns pCorpse->pNext.
struct D2CorpseStrc * __stdcall GetNextCorpse(struct D2CorpseStrc * pCorpse);
int32_t __stdcall RoomCorpseGetGUID(struct D2CorpseStrc * pCorpse);
int32_t __stdcall CorpseGetMercClassId(struct D2CorpseStrc * pCorpse);
eD2UnitType __stdcall CorpseGetData(struct D2CorpseStrc * pRoom);
int32_t __stdcall GetEquipActionForBodySlot(struct D2UnitStrc * pUnit, eD2BodyLocDWORD nBodyLoc, struct D2UnitStrc * pItem, int bSkipRequirementsCheck);
struct D2UnitStrc * __stdcall GetNextItem(struct D2UnitStrc * pUnit);
// Returns the item unit if pUnit is of type ITEM (unitType == 4), otherwise returns null.
struct D2UnitStrc * __stdcall GetCarriedItem(struct D2UnitStrc * pUnit);
int32_t __stdcall ItemGetGUID(struct D2UnitStrc * pUnit);
int32_t __stdcall ItemGetItemDataD2InventoryGridType(struct D2UnitStrc * pUnit);
BOOL __stdcall FreeRecursiveInventorysWithChilds(struct D2InventoryStrc * pInventory);
BOOL __stdcall CanItemsBeTraded(struct D2PoolManagerStrc * pMemory, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, BOOL * pnFailedSide);
void __stdcall GetCurrentItemOnBodyLocation(struct D2UnitStrc * pUnit, struct D2InventoryStrc * pInventory, struct D2UnitStrc * * ppUnit, uint32_t bodyLoc);
void __stdcall SaveCharAppearance(struct D2UnitStrc * pUnit, char * pArray1, char * pArray2);
void __stdcall NoOpInventory1(struct D2InventoryStrc * pInventory);
void __stdcall NoOpInventory2(struct D2InventoryStrc * pInventory);
int __fastcall IsUnitItem(struct D2UnitStrc * pUnit);
BOOL __fastcall RemoveItemFromInventory(struct D2UnitStrc * pItem);
struct D2UnitStrc * __stdcall GetLastItem(struct D2InventoryStrc * pInventory);
int __stdcall ReturnOne(int nUnused, int nUnused2, int nUnused3, int nUnused4);
BOOL __stdcall HasEquippedWeaponClass(struct D2InventoryStrc * pInventory, int32_t ConfirmWClass);
BOOL __stdcall CanAutoBeltItem(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pItem);
BOOL __stdcall CheckHasArmorEquipped(struct D2InventoryStrc * pInventory);
BOOL __stdcall IsInToBeUpdatedList(struct D2InventoryStrc * pInventory, int32_t nUnitGuid);
struct D2UnitStrc * __stdcall GetEquippedItemByType(struct D2InventoryStrc * pInventory, eD2ItemTypes nItemTypeToFind, struct D2UnitStrc * pAfterItem);
struct D2UnitStrc * __stdcall FindItemByCodeInMain(struct D2InventoryStrc * pInventory, uint32_t nItemCode, struct D2UnitStrc * pAfterItem);
struct D2UnitStrc * __stdcall FindItemByCodeInStash(struct D2InventoryStrc * pInventory, uint32_t nItemCode, struct D2UnitStrc * pAfterItem);
int32_t __stdcall CountEquippedSetItems(struct D2InventoryStrc * pInventory, int32_t nItemFileIndex);
void __fastcall SetOrClearCursorItem(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, BOOL bSet);
void __stdcall FreeNotifications(struct D2InventoryStrc * pInventory);
void __stdcall InitItemTypeTable();
struct D2UnitStrc * __stdcall IsItemOwnedBy(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit);
void __stdcall NoOpInventory3(struct D2InventoryStrc * pInventory);
void __stdcall NoOpInventory4(struct D2InventoryStrc * pInventory);
void __stdcall NoOpInventory5(struct D2InventoryStrc * pInventory);
// 30 internal functions (defined in .cpp)

} // namespace D2Common::INVENTORY::Inventory