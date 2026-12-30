#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2InventoryStrc;
struct D2ItemsTxt;
struct D2ParsedTreasureClassStrc;
struct D2RoomStrc;
struct D2SeedStrc;
struct D2UnitDataItemDetailsStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef int eD2ItemFlag;
typedef uint32_t eD2ItemQuality;
typedef uint32_t eD2LevelId;

struct D2ItemClassCandidateStrc {
    int32_t nItemsTxtIdx;
    struct D2ItemsTxt * pItemsTxt;
};

#ifndef D2_DEFINED_D2ItemGenContextStrc
#define D2_DEFINED_D2ItemGenContextStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ItemGenContextStrc {
    struct D2UnitStrc * pUnit;
    struct D2SeedStrc * pSeed; // seed the new item is rolled from: &pUnit->sSeed, the room seed, or 0
    struct SGAMEDATA * pGame;
    int nItemLevel;
    uint32_t field_0x10;
    int nItemClassid;
    int dwMode;
    int nPosX;
    int nPosY;
    struct D2RoomStrc * pDrlgRoom;
    uint16_t usually_one;
    short wItemFormat;
    int bFromCustomData; // Nonzero => item built from custom/preset data (save load, transmute, named/ear item) rather than a fresh random drop; gates seed/flag/durability copy in CreateItemInstance (read as *(int*)&somethingCustom)
    eD2ItemQuality eQuality;
    int nQuantity;
    uint32_t durability;
    uint32_t maxDurability;
    uint32_t dwFileIndex;
    eD2ItemFlag neD2ItemFlag;
    int nInitSeed;
    int nModSeed;
    BYTE bGrade;
    uint8_t field_0x51;
    uint8_t field_0x52;
    uint8_t field_0x53;
    int nPresetQuantity; // Preset item quantity/stack count; overrides computed amount (gold/quiver count) in InitItemBaseStats when > 0
    char szCustomName[16];
    int nForcePrefix[3]; // Forced magic prefix ids (>0 forces, <0 disables prefix); sRollMagicPrefixSuffix, the rare rolls and the cube outputs
    int nForceSuffix[3]; // Forced magic suffix ids (>0 forces); sRollMagicPrefixSuffix, the rare rolls and the cube outputs
    eD2ItemFlag nFlags;
}; D2_PACKED_END

#endif // D2_DEFINED_D2ItemGenContextStrc
struct D2TCStackEntryStrc {
    struct D2ParsedTreasureClassStrc * pTC;
    int32_t nPicks;
    uint16_t aQualityRatios[6];
};

namespace D2Game::ITEMS::Items::Drop {

int GetItemsTxtCount();
void __fastcall AddToDropList(int * pnDropCount, uint32_t * pDropListArr, uint32_t dwItemTxtEntry, uint32_t dwWeightOffset);
void __fastcall InitDroppedItem(struct D2UnitStrc * pUnit, ::SGAMEDATA * pGame, int32_t dwUnitGUID, struct D2RoomStrc * dwUnused);
// Find collision-free coords near drop point. Offset (+2,+3), check if better room exists, then scan for free
// space using SPAWN_ITEM_COLLISION + COLLISION_ITEMS flags. Returns room or NULL if no space found.
struct D2RoomStrc * __fastcall FindBestSpotToSpawnItem(struct D2RoomStrc * pRoom, POINT * pPoint, POINT * pNewPosition, uint32_t nCollisionMask, uint8_t nMaxSearchRadius);
int32_t __fastcall RollArmorItemClass(::SGAMEDATA * pGame, struct D2SeedStrc * pSeed, int32_t nItemLevel, int32_t nItemTypeFilter, int32_t bSkipRarityRoll);
int32_t __fastcall RollWeaponItemClass(::SGAMEDATA * pGame, struct D2SeedStrc * pSeed, int32_t nItemLevel, int32_t nItemTypeFilter, int32_t bSkipRarityRoll);
int32_t __fastcall RollMiscItemClass(::SGAMEDATA * pGame, struct D2SeedStrc * pSeed, int32_t nItemLevel, int32_t nItemTypeFilter, int32_t bSkipRarityRoll, int32_t bIsMonsterDrop);
uint32_t __fastcall IsUniqueAlreadyDropped(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __stdcall RollUniqueItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2ItemGenContextStrc * pItemGenContext);
uint32_t __stdcall RollItemQuality(struct D2UnitStrc * pUnit, struct D2ItemGenContextStrc * pItemGenContext);
// Apply quality tier to item and generate affixes based on quality type (magic/rare/set/unique/superior)
int __fastcall ApplyQualityAndAffixes(::SGAMEDATA * pGame, struct D2UnitStrc * * ppItem, struct D2ItemGenContextStrc * pItemGenContext);
int __fastcall InitItemBaseStats(::SGAMEDATA * pGame, struct D2UnitStrc * * ppItem, struct D2ItemGenContextStrc * pItemGenCtx, int32_t bApplyQuality);
void __fastcall FreeItemInventoryAndTimers(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
// IterateAllUnits per-unit callback: removes pItem from this unit's inventory.
void __fastcall RemoveFromOwnerInventory(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
void __fastcall DeleteItemAndFreeUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall AlreadyHoldingItem(struct D2UnitStrc * punit, struct D2UnitStrc * pItem, struct D2InventoryStrc * pInventory);
struct D2UnitStrc * __fastcall HasQuestItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwItemCode);
int32_t __fastcall GetLevel(struct D2UnitStrc * pUnit, eD2LevelId eLevel);
void __fastcall FillItemGenerationData(::SGAMEDATA * pGame, struct D2ItemGenContextStrc * pItemGenCtx, struct D2UnitStrc * pUnit);
int32_t __fastcall UnitGetMaxAvailableHPCharCode(struct D2UnitStrc * pUnit);
int32_t __fastcall UnitGetMaxAvailableMPCharCode(struct D2UnitStrc * pUnit);
void __fastcall RefreshDurability(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall RefreshQuantity(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int32_t __fastcall AdjustDrop(int32_t nMagicFind, int32_t nDiminishFactor, int32_t nMFAdjusted);
int32_t __fastcall CalcDespawnTimer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall DropItem(::SGAMEDATA * pGame, struct D2UnitStrc * pSourceUnit, struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom, int32_t x, int32_t y);
// Scans all rooms in an act and despawns expired ground items. For each UNIT_ITEM whose despawn frame (stored
// in nLinkedPortalY) has passed, removes it from collision, detaches it from any owner inventory via unit
// iteration, and frees the server unit.
void __fastcall FreeUnusedItems(::SGAMEDATA * pGame, int32_t nAct);
void __fastcall RemoveRuneword(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
struct D2UnitStrc * __fastcall ITEMSCreateEx(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, uint8_t * pSaveData, size_t nSaveDataSize, uint32_t bCheckItemHeader, struct D2UnitDataItemDetailsStrc * pUnitDataItemDetails, int * pnBytesConsumed, uint32_t nVersion);
struct D2UnitStrc * __fastcall CreateItemInstance(::SGAMEDATA * pGame, struct D2ItemGenContextStrc * pItemGenCtx, int32_t bFromCustomData);
struct D2UnitStrc * __fastcall SpawnRandomItemInRoom(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, POINT * pCoords, struct D2ItemGenContextStrc * pItemGenCtxOut);
struct D2UnitStrc * __fastcall SpawnGoldInRoom(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, POINT * pCoords);
struct D2UnitStrc * __fastcall SpawnArmorItem(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, POINT * pCoords, int32_t nItemTypeFilter, int32_t bSkipRarityRoll, struct D2UnitStrc * pUnit);
struct D2UnitStrc * __fastcall SpawnWeaponItem(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, POINT * pCoords, int32_t nItemTypeFilter, int32_t bSkipRarityRoll, struct D2UnitStrc * pUnit);
struct D2UnitStrc * __fastcall SpawnMiscItem(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, POINT * pCoords, int32_t nItemTypeFilter, int32_t bSkipRarityRoll, struct D2UnitStrc * pUnit);
struct D2UnitStrc * __fastcall RewardItemToDrop(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2ItemQuality eQuality, int32_t * pnItemLevel, struct D2ItemGenContextStrc * pItemGenContextOut, int32_t nItemTypeFilter, int32_t bSkipRarityRoll);
// Explicit GuardStack((int)pCreatedItem) tail: return value is the newly-created item unit, or NULL on failure.
struct D2UnitStrc * __fastcall CreateFromTemplate(struct D2UnitStrc * pUnit, int32_t nItemClassId, ::SGAMEDATA * pGame, int32_t dwMode, eD2ItemQuality eQuality, BOOL bIgnoreFlag, BOOL bBoughtFlag, int32_t nItemLevel, int32_t nCreateParam, int32_t nInitSeed, int32_t nModSeed);
void __fastcall ReduceDurability(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
void __fastcall SpawnGoldPiles(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t nGoldAmount, struct D2UnitStrc * * pUnitTable, int * pnUnitCount, int32_t nMaxPiles);
void __fastcall DropEarOnPvpDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
// Two explicit GuardStack tails: GuardStack((int)pClonedItem) on success, GuardStack(0) on failure. Returns the cloned item unit or NULL.
struct D2UnitStrc * __fastcall DuplicateFromSerializedData(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pSourceItem, BOOL bCloneSockets);
void __fastcall RollItemToDrop(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pAttacker, struct D2ParsedTreasureClassStrc * pTreasure, eD2ItemQuality eQuality, int32_t nVictimLevel, int32_t bIsItemFindDrop, struct D2UnitStrc * * pUnitTable, int * pUnitIndex, int32_t nItemsCountToGenerate);
void __fastcall RollItemAndGetTreasureClass(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pAttacker, uint16_t nSelectedTC, eD2ItemQuality eQuality, int32_t nVictimLevel, BOOL bIsItemFindDrop, struct D2UnitStrc * * pUnitTable, int * pUnitIndex, int32_t nItemsCountToGenerate);
// The unique item of a row of uniqueitems.txt, on the ground beside the unit, as its drops are.
struct D2UnitStrc * DropUnique(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nRow);
void __fastcall SpawnGoldOnGround(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nGoldAmount);
void __fastcall GiveGoldOrDrop(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nGoldAmount);
// 26 internal functions (defined in .cpp)

} // namespace D2Game::ITEMS::Items::Drop