#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2InventoryStrc;
struct D2ItemGenContextStrc;
struct D2ItemsTxt;
struct D2MonStatsTxt;
struct D2SkillStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2Skills;
typedef uint32_t eD2TimerTypeDWORD;
typedef uint32_t eD2UnitStat;
typedef uint8_t eD2BodyLoc;

D2_PACKED_BEGIN struct __attribute__((packed)) D2WeaponSwapSlotStrc {
    eD2BodyLocDWORD eSourceBodyLoc; // Slot the item is moved OUT of. Passed to GetItemByGridOffset and NoOpBodyLoc.
    struct D2UnitStrc * pItem; // The item found in eSourceBodyLoc, filled in by the first loop.
    eD2BodyLocDWORD eTargetBodyLoc; // Slot the item is moved INTO. Passed to GetItemAtBodyLoc and SetBodyLoc.
    int32_t nPutItemParam; // Fourth dword, passed to PutItemInInventory (4 on the outbound pair, 3 on the return pair).
}; D2_PACKED_END

namespace D2Game::ITEMS::ItemMode {

int32_t __fastcall GetSaveChecksum(struct D2ClientStrc * pClient);
// A setter had been given the getter's name.
void __fastcall SetSaveChecksum(struct D2ClientStrc * pClient, int32_t nSaveChecksum);
void __fastcall NoOpGameUnit1(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
struct D2MonStatsTxt * __fastcall GetMonsterData(struct D2UnitStrc * pUnit);
void __fastcall StatsListExFuncCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemOwner, eD2Skills eSkill, int nOldValue, int nNewValue);
void __fastcall SendDropItemPacket(struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient);
void __fastcall PacketUpdateForClient(struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient);
void __fastcall SendStackableUsagePackets(struct D2UnitStrc * pUnit, char * szFile, int32_t nLine);
void __fastcall ApplyItemToOwner(struct D2UnitStrc * pOwner, struct D2UnitStrc * pItem);
void __fastcall sITEMSAddStatsList(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, int32_t nApply);
void __fastcall AddStatsListForMercSwap(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, int32_t nApply);
void __fastcall RemoveItemStates(struct D2UnitStrc * pOwner, struct D2UnitStrc * pItem);
void __fastcall UnequipItemStats(::SGAMEDATA * pGame, struct D2UnitStrc * pItem, struct D2UnitStrc * pUnit, int32_t nEquipState, int32_t bUpdateResourceStats);
uint32_t __fastcall CheckQuestItemCodePair(struct D2ItemsTxt * pItemsTxt1, struct D2ItemsTxt * pItemsTxt2, int32_t nCode1, int32_t nCode2);
BOOL __fastcall CheckIfPickable(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
void __fastcall PickToCursor(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nItemGUID, uint32_t * pbResult);
BOOL __stdcall CheckAutoStack(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
BOOL __fastcall FindBestBodyLocForItem(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, uint32_t * pnBodyLoc, uint32_t bAutoEquip);
void __fastcall NoOpGameUnit2(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall NoOpUnitItem(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, int32_t nUnused);
int32_t __fastcall CheckItemRequirements(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
struct D2ClientStrc * __fastcall GetPlayerOrOwnerClient(struct D2UnitStrc * pUnit);
void __fastcall RecalcEquippedItemStates(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t bSendPacket);
void __fastcall RecalcAndRefreshInventory(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused, int32_t bSendPacket);
void __fastcall DeleteItemFromInventory(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, int32_t bSendRemovePacket);
BOOL __fastcall SpecialItemsBonuses(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nUnitGUID, int32_t nX, int32_t nY, BOOL * bResult);
BOOL __fastcall StackItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nItemGUID, DWORD nScrollGUID, BOOL * pbBadParams);
BOOL __fastcall RemoveStackItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwItemGUID, uint32_t * pnSize);
BOOL __fastcall TryPlaceInBelt(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nItemGUID, uint32_t nBeltSlot, int32_t bAutoPlace, BOOL * pbBadParams);
BOOL __fastcall BeltSwapItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nItemGUID, DWORD nBeltSlot, BOOL * pbBadParams);
void __fastcall RemoveInventoryItem(::SGAMEDATA * pGame, struct D2UnitStrc * pOwnerUnit, struct D2UnitStrc * pItem);
void __fastcall SortBeltColumn(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit, int nColumn);
BOOL __fastcall RemoveItemIfOnCursor(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pItem);
BOOL __fastcall InsertScrollIntoBook(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nScrollGUID, DWORD nBookGUID, BOOL * pbBadParams);
void __fastcall TrapEventHandler(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall RemoveExpiredStatLists(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall ConsumeKey(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
// Maps a body location to its alternate (weapon-swap) slot.
int __fastcall GetAlternateBodyLoc(eD2BodyLocDWORD eBodyLoc);
uint32_t __fastcall ResolveEquipConflict(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2UnitStrc * * ppConflict1, struct D2UnitStrc * * ppConflict2, eD2BodyLocDWORD * peBodyLoc);
void __fastcall OnInventoryRefreshed(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused);
void __fastcall RecalcAllEquippedStats(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit);
BOOL __fastcall HasSocketedItems(struct D2UnitStrc * pUnit, char * szFile, int32_t nLine);
// For a scroll unit, searches the owner unit's inventory for a matching book.
struct D2UnitStrc * __fastcall FindBookWithSpaceForScroll(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pOwnerUnit, struct D2UnitStrc * pUnit, int * pnBrokenCount);
void __fastcall AddItemQuantity(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, int32_t nAmount);
struct D2UnitStrc * __fastcall HandleItemDurability(uint32_t dwUnused, struct D2UnitStrc * pUnit, struct D2UnitStrc * pScroll, int32_t bDryRun);
void __fastcall BreakItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
void __fastcall ProcessItemFlags(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
void __fastcall ResetBookScrollSkillQuantity(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
void __fastcall RebuildBookScrollSkillQuantities(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit);
BOOL __fastcall PutItemOnCursor(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
// Randomly selects an item code from a weighted pickup table (pItemCodeTable encodes two pools: normal and
// good), using the unit's seed RNG. For the selected item, checks difficulty-based upgrade odds (UberCode /
// UltraCode from DifficultyLevels.txt) and potentially promotes the code to its uber or ultra variant.
// Returns the final item code string pointer. One weighted pool of HandleItemPickup's table: a count byte,
// then up to 30 item codes.
struct D2ItemCodePoolStrc {
    uint8_t nCount;
    uint8_t pad0x01[3];
    uint32_t adwCodes[30];
};
// The table HandleItemPickup rolls from: the normal pool, then the good pool.
struct D2ItemCodeTableStrc {
    D2ItemCodePoolStrc aPools[2];
};
uint32_t __fastcall HandleItemPickup(::SGAMEDATA * pGame, D2ItemCodeTableStrc * pItemCodeTable, struct D2UnitStrc * pUnit, int32_t bPreferGood);
void __fastcall RemoveEquippedItemsAndStats(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall UpdatePlayerItemState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t connectionIsUp);
void __fastcall SetItemIdentified(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOwner);
void __fastcall ApplyItemStats(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOwner);
BOOL __fastcall RechargeItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
int __fastcall ItemToInventory(char * szSourceFile, int32_t bAutoPlaceGrid2, ::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nItemGUID, int32_t nDestX, int32_t nDestY, int32_t bAutoPlace, int32_t bSendUpdate, struct D2InventoryStrc * pInventory);
BOOL __fastcall TakeItemToCursor(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nItemGUID, uint32_t * pdwResult, int32_t bFinalizeTake, int32_t bSetRemovedFlag, struct D2InventoryStrc * pInventory, int32_t bIgnoreHandItem);
BOOL __fastcall EquipItemToBodyLoc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nItemGUID, eD2BodyLoc eTargetBodyLoc, int32_t bSkipRequirementsCheck, BOOL * pbBadParams);
void __fastcall RemoveItemFromBelt(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pBeltItem);
BOOL __fastcall TakeItemFromBodyLoc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2BodyLoc eBodyLoc, int32_t bRemoveItem, uint32_t * pbBadParams);
BOOL __fastcall Swap2HandItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nItemGUID, eD2BodyLoc eTargetBodyLoc, int32_t nForceEquip, uint32_t * pbBadParams);
BOOL __fastcall EquipItemToBodyLoc2(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nItemGUID, eD2BodyLoc eTargetBodyLoc, int * pOutToken);
BOOL __fastcall WeaponSwap(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, BOOL * pbSwapDone);
int __fastcall ExchangeInventoryItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nCursorItemGUID, uint32_t nGridItemGUID, int32_t nDestX, int32_t nDestY, uint32_t * pbBadParams);
void __fastcall ConsumeItemAndRemove(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
BOOL __fastcall UseItemOnItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nItemGUID, int32_t nScrollGUID, BOOL * bResult);
BOOL __fastcall BeltTakeItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nItemGUID, uint32_t * pdwResult);
BOOL __fastcall UseItemAtCoords(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nItemGUID, int32_t nX, int32_t nY, int32_t * pbBadItem, int32_t bUseMerc);
void __fastcall IdentifyItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
BOOL __fastcall PutItemInItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nItemGUID, DWORD nContainerGUID, int32_t * pnOutResult, int32_t bApplyRuneword, int32_t bCopyInv, int32_t bCheckAnimMode, int32_t bHandleCursor);
BOOL __fastcall PlaceItemInCube(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nCursorItemGUID, int32_t nCubeGUID, int * eResult);
BOOL __fastcall EquipStoredItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nUnitGUID, eD2BodyLoc eBodyLoc);
void __fastcall ReplenishItem(::SGAMEDATA * pGame, struct D2UnitStrc * pItem);
void __fastcall DefaultCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2TimerTypeDWORD eTimerType);
BOOL __fastcall EquipItemAtBestBodyLoc(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, int32_t eBodyLoc);
int32_t __fastcall EquipCorpseItems(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * nCorpseIndex);
BOOL __fastcall ProcessCorpsePickup(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCorpse, struct D2UnitStrc * pItem, int32_t bApplyRuneword);
void __fastcall RemoveItemFromCurrentLocation(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pItem);
BOOL __fastcall PickToInventory(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD itemUID, uint32_t * pbResult);
void __fastcall DropItemFromPlayer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nItemGUID);
BOOL __fastcall EquipItemToSwapBodyLoc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nItemGUID, eD2BodyLoc eTargetBodyLoc, int32_t bSkipRequirementsCheck, BOOL * pbBadParams);
// Explicit GuardStack(0)/GuardStack(1) tails on the two normal-completion paths; all error paths tail into a noreturn halt.
BOOL __fastcall Transmorgify(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
void __fastcall NoOpGameUnitDword(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused);
// 30 internal functions (defined in .cpp)

} // namespace D2Game::ITEMS::ItemMode