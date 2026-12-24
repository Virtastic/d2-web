#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2ClientStrc;
struct D2CubeMainTxt;
struct D2InventoryStrc;
struct D2ObjectOperateFnArg;
struct D2PetListStrc;
struct D2UnitDataPlayerStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2ItemTypes;
typedef uint32_t eD2ServerIncomingStatus;

struct D2CubeSetupEntryStrc {
    struct D2UnitStrc * pUnit1;
    int32_t nClassId;
    int32_t nItemLevel;
};

#ifndef D2_DEFINED_D2TradeItemUidPairStrc
#define D2_DEFINED_D2TradeItemUidPairStrc
struct D2TradeItemUidPairStrc {
    int nUID; // CreateStructure0xc stores its nUID argument
    uint32_t nUIDOther;
    struct D2TradeItemUidPairStrc * pNext; // next node; SetUidOther and PlrTradeFreeTradeCopyInventory walk it
};

#endif // D2_DEFINED_D2TradeItemUidPairStrc
#ifndef D2_DEFINED_D2TradeRecordStrc
#define D2_DEFINED_D2TradeRecordStrc
struct D2TradeRecordStrc {
    int32_t nSaveSize;
    void * pSaveBuffer;
    struct D2TradeItemUidPairStrc * pUidPairList;
    uint32_t nGoldOffered;
    uint32_t nGold;
    uint32_t dwAcceptLockEndTick;
};

#endif // D2_DEFINED_D2TradeRecordStrc
#ifndef D2_DEFINED_D2UnitDataPlayerArenaStrc
#define D2_DEFINED_D2UnitDataPlayerArenaStrc
struct D2UnitDataPlayerArenaStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    int nScore; // Arena score accumulator - modified by kills/deaths/suicides via D2ArenaTxt. Sent to clients as int16.
    int bScoreDirty; // Set to 1 when score changes, triggers broadcast via UpdatePlayerKillState
};

#endif // D2_DEFINED_D2UnitDataPlayerArenaStrc
#ifndef D2_DEFINED_D2UnitDataPlayerInteractedNPCStrc
#define D2_DEFINED_D2UnitDataPlayerInteractedNPCStrc
struct D2UnitDataPlayerInteractedNPCStrc {
    struct D2BitBufferStrc * pIntro;
    struct D2BitBufferStrc * pIntro2;
};

#endif // D2_DEFINED_D2UnitDataPlayerInteractedNPCStrc
#ifndef D2_DEFINED_D2UnitDataPlayerPetsStrc
#define D2_DEFINED_D2UnitDataPlayerPetsStrc
struct D2UnitDataPlayerPetsStrc {
    struct D2PetListStrc * pPetList; // Lists for each pet type
};

#endif // D2_DEFINED_D2UnitDataPlayerPetsStrc
struct D2CubeSetupStrc {
    D2CubeSetupEntryStrc entry[3];
};

namespace D2Game::PLAYER::PlayerTrade {

// Object operate callback (fn index
// 32) for the player stash (class ID 0x10B). Validates that both the player and the stash object are in town,
// then sets the player's interact info to the stash GUID, sends trade-action packet 0x10 (open stash) to the
// client, and checks item levels. Returns 0 always.
BOOL __fastcall OperateFuncOpenStash(struct D2ObjectOperateFnArg * pOperation);
uint32_t __fastcall CubeMatchInputDescriptorToCubeItems(::SGAMEDATA * pGame, struct D2InventoryStrc * pInventory, struct D2CubeMainTxt * pRecipe, int32_t nInputSlotIndex, struct D2CubeSetupStrc * pMatchedItems, int32_t * pItemUsedFlags);
uint16_t __fastcall ItemSelectRandomItemClassByType(::SGAMEDATA * pGame, int32_t nItemLevel, eD2ItemTypes eItemType);
BOOL __fastcall CubeSpecialOutputCowPortalRecipe(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer);
// Special cube output type 2 (unused stub). Always returns 0. Reserved for future cube recipe special effects that were never implemented.
BOOL __fastcall CubeSpecialOutput(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
// Special cube output type 3 (unused stub). Always returns 0. Reserved for future cube recipe special effects that were never implemented.
BOOL __fastcall CubeSpecialOutput2(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
struct D2UnitStrc * __fastcall CubeGenerateOutput(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CubeMainTxt * pRecipe, struct D2CubeSetupStrc * pMatchedItems, uint32_t nUnused);
void __stdcall GetDate(int * pnDate);
void __fastcall PlrTradeFreeTradeCopyInventory(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall SendRemoveItemDisplayPacket0x92(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOtherUnit);
void __fastcall TradeRestoreInventoryFromBackup(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall SendEventMsg(struct D2UnitStrc * pUnit, uint8_t nMessageType, char * szName);
void __fastcall CheckIfCanStartTradeWithPlayer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOtherUnit);
void __thiscall TradeSendTradeCompleteToPlayers(struct D2UnitStrc * pThis, struct D2UnitStrc * pUnit, struct D2UnitDataPlayerStrc * pData, struct D2UnitDataPlayerStrc * pDataOther);
void __fastcall CubeOnCubeInteractionEnd(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer);
void __fastcall TradeTransferItemToCursor(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
int32_t __fastcall CopyInventory(struct D2UnitStrc * pUnit, uint8_t * pBuffer, int32_t nBufSize);
uint32_t __fastcall PlrTradeCheckAndInitiateTrade(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit);
BOOL __fastcall CheckNoEquippedTradeItems(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit);
BOOL __fastcall IsInteractingWithPlayer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused);
void __fastcall RemoveTradeItemMabye(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwUnused);
void __fastcall PlrTradeCancelTradeAndCleanup(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2UnitDataPlayerStrc * pPlayerData, struct D2UnitDataPlayerStrc * pPlayerData2, uint32_t dwTradeStateForUnit);
eD2ServerIncomingStatus __fastcall ClickButton(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint16_t nButtonId, uint32_t nGoldAmount);
void __fastcall PlrTradeAbortTrade(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall PlrTradeAbortTradeThunk(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall PlrTradeAddItemToTrade(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
void __fastcall PlrTradeProcessTradeStateTick(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitDataPlayerStrc * pPlayerData1, struct D2UnitDataPlayerStrc * pPlayerData2);
// 15 internal functions (defined in .cpp)

} // namespace D2Game::PLAYER::PlayerTrade