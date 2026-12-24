#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2InventoryStrc;
struct D2MonsterAiStrc;
struct D2SeedStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2LevelId;

#ifndef D2_DEFINED_D2LevelPlayerCountArgStrc
#define D2_DEFINED_D2LevelPlayerCountArgStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2LevelPlayerCountArgStrc {
    eD2LevelId eLevelId; // Level to count in; compared with DrlgRoomGetLevelIdFromRoom of each unit's room
    int32_t nCount; // Incremented by the IterateAllUnits callback for each unit whose room is in eLevelId; IterateAllUnits walks only pUnitList[0], so these are players
}; D2_PACKED_END

#endif // D2_DEFINED_D2LevelPlayerCountArgStrc
#ifndef D2_DEFINED_D2MercForHire
#define D2_DEFINED_D2MercForHire
struct D2MercForHire {
    uint16_t nNameStringId;
    uint8_t field_0x2;
    uint8_t field_0x3;
    int nSeed;
    int bActive;
    int field5_0xc;
};

#endif // D2_DEFINED_D2MercForHire
#ifndef D2_DEFINED_D2NpcItemTablesStrc
#define D2_DEFINED_D2NpcItemTablesStrc
struct D2NpcItemTablesStrc {
    uint8_t * pTradeItems; // allocated trade item array, 12 bytes per entry
    int nTradeCount;
    void * pQuestItems; // allocated quest item array, 4 bytes per entry
    int nQuestCount;
};

#endif // D2_DEFINED_D2NpcItemTablesStrc
#ifndef D2_DEFINED_D2NpcPlayerInteractionStrc
#define D2_DEFINED_D2NpcPlayerInteractionStrc
struct D2NpcPlayerInteractionStrc {
    int nPlayerGUID; // player GUID; AddPlayerInteraction stores it
    uint32_t bGambling;
    struct D2NpcPlayerInteractionStrc * pNext; // next entry
};

#endif // D2_DEFINED_D2NpcPlayerInteractionStrc
#ifndef D2_DEFINED_D2NpcProxyInventoryStrc
#define D2_DEFINED_D2NpcProxyInventoryStrc
struct D2NpcProxyInventoryStrc {
    struct D2InventoryStrc * pInventory; // per-player proxy inventory returned by GetPlayerProxyInventory
    int nPlayerGUID; // matched against the player's GUID
    struct D2NpcProxyInventoryStrc * pNext; // next entry
};

#endif // D2_DEFINED_D2NpcProxyInventoryStrc
#ifndef D2_DEFINED_D2NpcTradeItemStrc
#define D2_DEFINED_D2NpcTradeItemStrc
struct D2NpcTradeItemStrc {
    uint8_t nMin;
    uint8_t nMax;
    uint8_t nMagicMin;
    uint8_t nMagicMax;
    uint32_t dwItemCode;
    uint8_t nMagicLvl;
    uint8_t field_0x9;
    uint8_t field_0xa;
    uint8_t field_0xb;
};

#endif // D2_DEFINED_D2NpcTradeItemStrc
#ifndef D2_DEFINED_D2NpcTradeStateStrc
#define D2_DEFINED_D2NpcTradeStateStrc
struct D2NpcTradeStateStrc {
    uint8_t bStoreFilled; // set to 1 after FillNpcStore runs; callers skip the refill while it is set
    uint8_t bHirelingsInitialized; // ProcessNpcAction sets it to 1 the first time it runs
    uint8_t nAct; // NPC act; GetActCappedLevel indexes the Normal level caps with it
    uint8_t bHasStore; // must be set before ProcessNpcAction / HandleResurrect refill the store
    uint8_t unk0x04;
    uint8_t unk0x05;
    uint8_t unk0x06;
    uint8_t bRefillStorePending; // HandleTradeAction clears it, resets the proxy and refills the store
    uint32_t dwLastTradeTick; // GetTickCount() stored by QueueTradeAction and FillNpcStore
    struct D2NpcTradeItemStrc * pTradeList1; // 0xc-byte rows read by FillNpcStore
    int nTradeList1;
    uint32_t * pTradeList2; // dword item codes read by FillNpcStore
    int nTradeList2;
};

#endif // D2_DEFINED_D2NpcTradeStateStrc
#ifndef D2_DEFINED_D2SUnitProxyStrc_Line0x85
#define D2_DEFINED_D2SUnitProxyStrc_Line0x85
struct D2SUnitProxyStrc_Line0x85 {
    struct D2UnitStrc * pUnit;
    int nAction; // trade action (sAddTradeQueueEntry p2); ProcessNpcItemQueue counts entries with 4
    uint32_t dwTradeParam; // trade parameter (AddTradeQueueEntry p1; 0 from AddItemToNpcProxy); ProcessNpcItemQueue tests it nonzero and clears it
    int nEntryType; // 1 = item held for the NPC (AddItemToNpcProxy), 0 = queued trade action (AddTradeQueueEntry)
    struct D2SUnitProxyStrc_Line0x85 * pNext; // Next node in the NPC proxy singly-linked list; push-front in AddItemToNpcProxy and sAddTradeQueueEntry, walked by ProcessNpcItemQueue and sFreeNpcProxyData
};

#endif // D2_DEFINED_D2SUnitProxyStrc_Line0x85
#ifndef D2_DEFINED_D2GameNpcStrc
#define D2_DEFINED_D2GameNpcStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GameNpcStrc {
    int nMonStatsId;
    struct D2InventoryStrc * pInventory;
    struct D2NpcProxyInventoryStrc * pProxyInventories; // head of D2NpcProxyInventoryStrc nodes (GetPlayerProxyInventory walks it, RemovePlayerProxyInventory unlinks)
    int bGambler;
    struct D2MercForHire * pHirelingSlots;
    struct D2SUnitProxyStrc_Line0x85 * pProxyQueue; // head of D2SUnitProxyStrc_Line0x85 entries: pushed by AddItemToNpcProxy/AddTradeQueueEntry, drained by ProcessNpcItemQueue, freed by FreeNpcProxyData
    struct D2NpcPlayerInteractionStrc * pPlayerInteractions; // head of D2NpcPlayerInteractionStrc nodes (AddPlayerInteraction pushes, RemovePlayerFromNpc unlinks)
    int bTrading;
    D2NpcTradeStateStrc sTrade; // trade/shop state block; callers pass its address as one object
    int unk0x3C;
    int nNpcGUID;
}; D2_PACKED_END

#endif // D2_DEFINED_D2GameNpcStrc
typedef struct D2SUnitProxyStrc_Line0x85 * * PD2GameNpcProxyQueue;

namespace D2Game::UNIT::sunitproxy {

struct D2MonsterAiStrc * __fastcall GetMonsterAI(struct D2UnitStrc * pUnit);
struct D2GameNpcStrc * __fastcall GetGameNpcbyClassId(::SGAMEDATA * pGame, int32_t nNpcClassId, int * pNpcIndex);
struct D2GameNpcStrc * __fastcall GetGameNpcByUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int * pNpcIndex);
void __fastcall AddItemToNpcProxy(struct D2UnitStrc * pNpcUnit, ::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwTradeParam);
void __fastcall AllocNpcControl(::SGAMEDATA * pGame);
void __fastcall FreeNpcControl(::SGAMEDATA * pGame);
void __fastcall QueueTradeAction(struct D2UnitStrc * pNpcUnit, ::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwTradeParam, uint32_t nTradeAction);
void __fastcall CountPlayerInLevel(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2LevelPlayerCountArgStrc * pArgs);
void __fastcall RefreshGambleForAllNpcs(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nPlayerLevel);
void __fastcall ProcessNpcItemQueue(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
struct D2InventoryStrc * __fastcall GetNpcInventory(::SGAMEDATA * pGame, int32_t nNpcClassId);
struct D2SeedStrc * __fastcall GetNpcControl(::SGAMEDATA * pGame);
void __fastcall RemovePlayerFromNpc(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pNpcUnit);
struct D2InventoryStrc * __fastcall GetPlayerProxyInventory(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pNpcUnit);
struct D2NpcPlayerInteractionStrc * __fastcall AddPlayerInteraction(::SGAMEDATA * pGame, struct D2GameNpcStrc * pNpcProxy, struct D2UnitStrc * pPlayerUnit);
void __fastcall ResetNpcProxy(::SGAMEDATA * pGame, struct D2GameNpcStrc * pNpcProxy, struct D2UnitStrc * pUnit);
void __stdcall BuildNpcItemTables(int32_t nNpcIndex);
void __stdcall InitAllNpcItemTables();
void __stdcall FreeAllNpcItemTables();
void __fastcall RemovePlayerProxyInventory(::SGAMEDATA * pGame, struct D2UnitStrc * pProxyUnit, struct D2UnitStrc * pPlayerUnit);
void __stdcall UpdateNpcProxiesForAct(::SGAMEDATA * pGame, char nAct, BOOL bResult);
void __fastcall IterateNpcIntroUnits(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2LevelId eLevel, eD2LevelId eLevelIdTwo);
void __fastcall OnClientRemoved(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer);
void __fastcall SendProxyItemsToClient(::SGAMEDATA * pGame, struct D2UnitStrc * pNpc, struct D2UnitStrc * pPlayer, struct D2ClientStrc * pClient);
// 4 internal functions (defined in .cpp)

} // namespace D2Game::UNIT::sunitproxy