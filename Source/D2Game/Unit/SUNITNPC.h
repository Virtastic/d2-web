#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2GameNpcStrc;
struct D2InventoryStrc;
struct D2NpcTradeStateStrc;
struct D2SeedStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2ItemQuality;
typedef uint32_t eD2QuestState;
typedef uint32_t eD2ServerIncomingStatus;
typedef uint32_t eD2Skills;

D2_PACKED_BEGIN struct __attribute__((packed)) D2UseMenuTmp {
    D2UseMenuTmp() = default;
    D2UseMenuTmp(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2UseMenuTmp(uint8_t byInitCmd, uint32_t dwInitGuid, uint8_t byInitMenuType, uint16_t wInitTail) : byCmd(byInitCmd), dwGuid(dwInitGuid), byMenuType(byInitMenuType), wTail(wInitTail) {}

    uint8_t byCmd;
    uint32_t dwGuid;
    uint8_t byMenuType;
    uint16_t wTail;
}; D2_PACKED_END

namespace D2Game::UNIT::SUNITNPC {

// Server-side: allocates and
// initializes the NPC inventory/hireling-slot block for a newly spawned NPC unit if not already
// initialized. Fills up to 10 hireling name slots drawn from GetHirelingNamesAndSize, seeding each slot via
// the NPC control RNG. Halts fatally if hireling name lookup fails.
void __fastcall InitNpcInventory(::SGAMEDATA * pGame, int32_t nNpcClassId, struct D2GameNpcStrc * nNpcUnit);
void __fastcall RepairItem(::SGAMEDATA * pGame, struct D2UnitStrc * pItem, struct D2UnitStrc * pPlayer);
void __fastcall RepairAllItemCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pItem, struct D2UnitStrc * pUnit);
void __fastcall SetItemForNpc(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, ::SGAMEDATA * pGame, int32_t bVendorItem, uint32_t dwUnused);
// Generates a single restocked NPC vendor item of a requested item code and stores it into the NPC's store
// inventory. Resolves the base item code, then on Nightmare/Hell difficulty (and high enough item level) may
// upgrade the code toward the item's uber/ultra/nightmare/hell upgrade variants via weighted RANDOM rolls
// against the NPC seed. Repeatedly calls CreateFromTemplate until the generated item matches the target code
// and is not a 'Cracked' low-quality item (rejected items are deleted). On success picks the item's store
// page, attaches it to the NPC inventory grid via ItemToInventory (falling back to the MERC page), or adds it
// to the NPC proxy if it doesn't fit. Returns the created item unit or NULL. Halts on null game/unit.
// Server-side D2Common SUnitNpc. Stack-slot reuse: the low byte of the eQuality slot holds eStorePage
// (ItemTypes storepage of the created item); then the whole slot holds pCreatedItem->nUnitGUID, passed as the
// item GUID to ItemToInventory.
struct D2UnitStrc * __fastcall GenerateNpcItems(struct D2UnitStrc * pUnit, uint32_t dwItemCode, ::SGAMEDATA * pGame, int32_t bIsVendorItem, eD2ItemQuality eQuality, uint32_t nItemLevel, int32_t nPlayerLevel);
void __fastcall RefreshNpcItem(struct D2UnitStrc * pPlayerUnit, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, ::SGAMEDATA * pGame, int32_t bQueueDelete);
void __fastcall RemoveStoreItem(struct D2UnitStrc * pNpc, struct D2UnitStrc * pItem, ::SGAMEDATA * pGame, int32_t bQueueDelete);
void __fastcall SendMercForHireList(::SGAMEDATA * pGame, struct D2ClientStrc * pClient, struct D2UnitStrc * pNpcUnit, BOOL bFirstInteraction);
// In Normal difficulty returns min(nLevel, {12,20,28,36,45}[npc act]); otherwise nLevel unchanged.
int32_t __fastcall GetActCappedLevel(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nLevel);
// Rolls the quality of a store item: advances pSeed, takes roll = seed % 100, and returns QUALITY_LOW (1) for
// item level < 5 and roll > 90, QUALITY_SUPERIOR (3) for level 5..9 and roll > 85 or level >= 10 and roll >
// 74, else QUALITY_NORMAL (2).
eD2ItemQuality __fastcall RollStoreItemQuality(struct D2SeedStrc * pSeed, uint32_t dwItemCode, int32_t nItemLevel);
void __fastcall FillNpcStore(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pNpcUnit, struct D2NpcTradeStateStrc * pTradeState);
void __fastcall RepairAllItems(struct D2UnitStrc * pPlayer, struct D2InventoryStrc * pInventory);
int __fastcall RollTradeListItemCode(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2SeedStrc * pSeed, uint32_t dwReserved, uint32_t * pdwOutItemCode, uint32_t * pdwReservedOut);
BOOL __fastcall CheckIfPlayerCanAffordCost(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nCost);
void __fastcall ApplyScrollSkill(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nQuantityUsed);
bool __fastcall CheckNpcCanSellItem(::SGAMEDATA * pGame, struct D2UnitStrc * pNpcUnit, struct D2UnitStrc * pUnit);
void __fastcall GiveGoldOrDrop(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nGoldAmount);
void __fastcall RemovePurchasedItemFromStore(::SGAMEDATA * pGame, struct D2UnitStrc * pNpc, struct D2UnitStrc * pItem, struct D2UnitStrc * pPlayer, int32_t nTransactionType);
void __fastcall ResetNpcHireListIfEmpty(::SGAMEDATA * pGame, int32_t nNpcClassId, struct D2GameNpcStrc * nFilledSlots);
void __fastcall ProcessMercHire(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pNPC, uint16_t nMarcNameId);
void __fastcall UpdateHirelingPosition(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer);
BOOL __fastcall RefreshHirelingItemStats(struct D2UnitStrc * pHireling);
struct D2UnitStrc * __fastcall CreateMerc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint16_t nMercNameId, uint32_t dwHireFlags, uint16_t nNameIdOverride, int32_t nClassIdOverride, int32_t nReplaceFlag);
struct D2UnitStrc * __fastcall GetBuyableStackSize(struct D2UnitStrc * pNpcUnit, int32_t nTargetClassId);
struct D2UnitStrc * __fastcall FindExistingStackInInventory(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pUnit, int * pnStackOut);
BOOL __fastcall BuyItem(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pNpc, uint32_t nItemGUID, int32_t nClientGUID, uint16_t nBuyMode, int32_t nCursorItemGUID, uint32_t bStackBuy);
BOOL __fastcall HandleBuyConfirmation(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nNpcGUID, uint32_t nItemGUID, int32_t nClientGUID, uint16_t nBuyMode, int32_t nCursorItemGUID, uint32_t bStackBuy);
void __fastcall CheckAndProcessMercHire(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nNpcGUID, uint16_t nMercNameId);
int32_t __fastcall ProcessRepair(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nNpcGUID, DWORD nItemGUID, uint32_t dwUnused, uint32_t nRepairFlags);
void __fastcall HandleIdentify(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nNpcGUID);
void __fastcall CheckCanIdentify(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nItemGUID);
void __fastcall GambleGenerateGambleInventory(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pPlayerUnit, struct D2GameNpcStrc * nNpcGameData);
void __fastcall CheckNpcInteraction(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pPlayerUnit, struct D2GameNpcStrc * nNpcGameData);
void __fastcall ProcessNpcAction(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pNpc, int32_t nMode);
BOOL __fastcall RemoveCurableStates(struct D2UnitStrc * pUnit);
void __fastcall HealByPlayerByNPC(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pNpc);
void __fastcall OnInteractHeal(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pNpc);
void __fastcall ExecutePray(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nNpcGUID);
// Rolls up to 5 item codes from the NPC's trade list 1 with RollTradeListItemCode, using the NPC-control seed
// (GetNpcControl) and GetActCappedLevel(pGame, pUnit, nQueueEntryField0) as the unused level argument,
// stopping at the first roll that returns 0. Every rolled code is discarded and the function always returns
// 0, so its only effect is advancing that seed; the caller's free-the-queue-node branch on a nonzero result
// never runs.
BOOL __fastcall DiscardTradeListRolls(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pPlayer, uint32_t dwTradeEntryValue);
void __fastcall HandleResurrect(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall CloseNpcInteraction(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pNpc);
void __fastcall HireMercFromNpc(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, int32_t nNpcClassId);
BOOL __fastcall OpenTradeScreen(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pNpc, struct D2UnitStrc * pItem, int32_t nNpcDataIdx);
void __fastcall HandleTradeAction(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pNpc, struct D2ClientStrc * pClient, int32_t nMode);
// Handle NPC sell transaction - transfer item from NPC to player inventory with cost calculation
eD2ServerIncomingStatus __fastcall SellItem(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, int32_t nNpcGUID, int32_t nItemGUID, uint16_t nMode, int32_t nPrice);
void __fastcall ResurrectHireling(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pHireling);
void __fastcall ResurrectMerc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nNpcGUID);
// Server-side NPC "use/talk" dispatcher: given the interacted NPC monster GUID and quest-state selector,
// performs the right NPC menu action and replies with a 0x58 OpenUI packet. Validates the monster (monstats
// interact flag, UNIT_MONSTER, has AI) then branches: trade-reward states route to NpcStateMoveState1To2 +
// HandleTradeAction for the appropriate vendor set; mercenary state sends the for-hire list. Handles
// act-specific quest actions by NPC class: Charsi imbue (A1Q3 ToolsOfTheTrade), Akara respec/skill-clear
// (A1Q1 Respec), Larzuk socketing (A5Q1), Anya personalize (A5Q4), and travel NPCs
// (Warriv/Meshif/Tyrael/Cain) loading the destination act level and enabling its waypoint.
int __fastcall UseMenu(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2QuestState pQState, DWORD guid, DWORD nGuid);
// 3 internal functions (defined in .cpp)

} // namespace D2Game::UNIT::SUNITNPC