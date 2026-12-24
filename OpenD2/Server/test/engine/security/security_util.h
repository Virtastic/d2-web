// Shared helpers of the cases that play a hostile peer against the engine's packet handlers. Every
// packet is put in a heap block of exactly its size, so a checked build (-DOPEND2_CHECKED=asan)
// reports a handler that reads past what was received.
#pragma once

#include "OpenD2/Server/test/engine/d2game_player2/msg_common.h"
#include "OpenD2/Server/test/engine/d2game_items/items_fixture.h"

#include "Source/D2Game/Game/CCmd.h"
#include "Source/D2Game/Game/Server.h"
#include "Source/D2Game/Game/Server.data.h"

#include <stdlib.h>
#include <string.h>

#include <map>
#include <set>
#include <string>
#include <vector>

#include "Source/D2Common/D2InventoryStrc.h"
#include "Source/D2Common/D2UnitDataItemStrc.h"
#include "Source/D2Game/Unit/sunitproxy.h"
#include "Source/D2Net/Src/Server.h"

namespace D2Security {

using namespace D2GamePlayer2Msg;

// A game-setup packet (0x67..0x70) from client nClientId, as the server queues it for CCmd.
inline void SendSetup(uint32_t nClientId, const std::vector<uint8_t> & aPacket) {
    std::vector<uint8_t> a(4 + aPacket.size());
    memcpy(a.data(), &nClientId, 4);
    memcpy(a.data() + 4, aPacket.data(), aPacket.size());
    D2Game::GAME::CCmd::ProcessClientMessageGameSetup((D2GSClientMsgEnvelopeStrc *)a.data(), (int32_t)aPacket.size());
}

// An in-game packet through the dispatcher, in a block of exactly its size.
inline int32_t SendExact(TestPlayer & tPlayer, const std::vector<uint8_t> & aPacket) {
    std::vector<char> a(aPacket.begin(), aPacket.end());
    return (int32_t)D2Game::PLAYER::PlayerMsg::HandleIncomingPacketAfterClientCheck(tPlayer.pGame, tPlayer.pUnit, a.data(),
                                                                                    (uint32_t)a.size());
}

// An upload chunk (0x6C): [op][chunk size u8][total size u32][chunk].
inline std::vector<uint8_t> UploadChunk(uint32_t nTotalSize, uint8_t nChunkSize) {
    std::vector<uint8_t> a = Pkt(0x6c).U8(nChunkSize).U32(nTotalSize).a;
    a.resize(a.size() + nChunkSize, 0x41);
    return a;
}

// A server that is no realm: a game hosted for TCP/IP players, who bring their own characters.
struct NoRealmScope {
    D2BattleNetEventCallbackTable * pSaved;
    NoRealmScope() : pSaved(BattleNetServerService) { BattleNetServerService = nullptr; }
    ~NoRealmScope() { BattleNetServerService = pSaved; }
};

inline int32_t CountItems(D2UnitStrc * pUnit) {
    int32_t n = 0;
    for (D2UnitStrc * p = Inv::GetFirstItem(pUnit->pInventory); p; p = Inv::GetNextItem(p)) {
        n++;
    }
    return n;
}

// The first item of the game whose links to an inventory do not agree, empty when all do: an item
// naming an inventory is in that inventory (its list or its cursor) and a unit of the game owns it,
// and what an inventory lists or shows in a cell is an item of the game naming it. Pointers that are
// not in the unit table are compared only, never followed.
// What the client would not take of what the server sent: the stream split by the client's own
// size function, each message asked of its check. Empty when all passed.
inline std::string RefusedByClient(const std::vector<uint8_t> & aStream, uint32_t * pnMessages = nullptr) {
    size_t nAt = 0;
    while (nAt < aStream.size()) {
        char * p = (char *)aStream.data() + nAt;
        int nSize = 0;
        const size_t nLeft = aStream.size() - nAt;
        if (!D2Net::Game::Server::GetIncomingPacketSizeFromTableAndVariableSize(p, nLeft, &nSize) || nSize <= 0 || (size_t)nSize > nLeft) {
            return "no size for opcode " + std::to_string((uint8_t)p[0]);
        }
        if ((uint8_t)p[0] < 0xaf && !D2Net::Game::Server::IsServerMessageSound(p, nSize)) {
            return "refused opcode " + std::to_string((uint8_t)p[0]) + " of " + std::to_string(nSize) + " bytes";
        }
        if (pnMessages) {
            (*pnMessages)++;
        }
        nAt += nSize;
    }
    return "";
}

inline std::string CheckItemLinks(::SGAMEDATA * pGame) {
    std::set<D2UnitStrc *> aItems;
    std::map<D2InventoryStrc *, D2UnitStrc *> aInventories;
    for (int nRow = 0; nRow < 5; nRow++) {
        for (int i = 0; i < 128; i++) {
            for (D2UnitStrc * p = pGame->pUnitList[nRow][i]; p; p = p->pListNext) {
                if (UnitGetType(p) == UNIT_ITEM) {
                    aItems.insert(p);
                }
                if (p->pInventory) {
                    aInventories[p->pInventory] = p;
                }
            }
        }
    }
    // The shops' and gamblers' stores hang on the NPC control, with no unit.
    if (pGame->pNpcControl && pGame->pNpcControl->pNpc) {
        for (int i = 0; i < pGame->pNpcControl->nNpcCount; i++) {
            const D2GameNpcStrc & tNpc = pGame->pNpcControl->pNpc->pNpc[i];
            if (tNpc.pInventory) {
                aInventories.emplace(tNpc.pInventory, nullptr);
            }
            for (D2NpcProxyInventoryStrc * p = tNpc.pProxyInventories; p; p = p->pNext) {
                aInventories.emplace(p->pInventory, nullptr);
            }
        }
    }
    auto Name = [&](D2UnitStrc * p) {
        std::string s = "item " + std::to_string(UnitGetId(p)) + " (";
        const uint32_t nCode = ItemCode(p);
        s.append((const char *)&nCode, 3);
        return s + ", grid " + std::to_string((int)p->pUnitData.pUnitDataItem->sInvNode.eInventoryGrid) + ")";
    };
    std::set<std::pair<D2InventoryStrc *, D2UnitStrc *>> aHeld;
    for (const auto & [pInv, pOwner] : aInventories) {
        const std::string sOwner = pOwner ? "inventory of unit type " + std::to_string((int)UnitGetType(pOwner)) + " id " +
                                                std::to_string(UnitGetId(pOwner))
                                          : std::string("a store");
        // A vendor's store is made with no owner (sunitproxy.cpp, CreatePlayerInventory(pool, nullptr)).
        const bool bStore = !pInv->pOwner && (!pOwner || UnitGetType(pOwner) == UNIT_MONSTER);
        if (pInv->pOwner != pOwner && !bStore) {
            return sOwner + " names another owner";
        }
        std::vector<D2UnitStrc *> aListed;
        for (D2UnitStrc * p = pInv->pFirstItem; p; p = p->pUnitData.pUnitDataItem->sInvNode.pNextItem) {
            if (!aItems.count(p)) {
                return sOwner + " lists what is no item of the game";
            }
            aListed.push_back(p);
            if (aListed.size() > aItems.size()) {
                return sOwner + " has a list that loops";
            }
        }
        // Only an item's count (its sockets) is read back. A player's drifts below its list in 1.14d too:
        // swapping the cursor's item with a worn one takes one off for the item that was on the cursor
        // (RemoveItemFromInventory), so it is not checked.
        if (pOwner && UnitGetType(pOwner) == UNIT_ITEM &&(int)aListed.size() != pInv->nItemCount) {
            return sOwner + " counts " + std::to_string(pInv->nItemCount) + " items and lists " + std::to_string(aListed.size());
        }
        if (pInv->pCursorItem) {
            if (!aItems.count(pInv->pCursorItem)) {
                return sOwner + " holds on its cursor what is no item of the game";
            }
            aListed.push_back(pInv->pCursorItem);
        }
        for (D2UnitStrc * p : aListed) {
            if (p->pUnitData.pUnitDataItem->sInvNode.pInventory != pInv) {
                return sOwner + " holds " + Name(p) + " which does not name it";
            }
            aHeld.insert({pInv, p});
        }
        for (int nGrid = 0; nGrid < pInv->nGridCount; nGrid++) {
            const D2InventoryGridInfoStrc & tGrid = pInv->pGrids[nGrid];
            for (int i = 0; tGrid.pGridCells && i < tGrid.bWidth * tGrid.bHeight; i++) {
                D2UnitStrc * p = tGrid.pGridCells[i];
                if (p && p == pInv->pCursorItem) {
                    std::string s = sOwner + " shows the cursor's " + Name(p) + " in";
                    for (int g = 0; g < pInv->nGridCount; g++) {
                        const D2InventoryGridInfoStrc & t = pInv->pGrids[g];
                        for (int c = 0; t.pGridCells && c < t.bWidth * t.bHeight; c++) {
                            if (t.pGridCells[c] == p) {
                                s += " grid " + std::to_string(g) + " cell " + std::to_string(c);
                            }
                        }
                    }
                    POINT tAt = {D2Common::Units::GetXPosFromDynamicPathUnit(p), D2Common::Units::GetYPosFromDynamicPathUnit(p)};
                    return s + "; page " + std::to_string((int)p->pUnitData.pUnitDataItem->ePage) + " at " + std::to_string((int)tAt.x) +
                           "," + std::to_string((int)tAt.y);
                }
                // In a page grid (2..) the item's own page and place are the cell it starts in.
                if (p && nGrid >= 2 && aHeld.count({pInv, p})) {
                    POINT tAt = {D2Common::Units::GetXPosFromDynamicPathUnit(p), D2Common::Units::GetYPosFromDynamicPathUnit(p)};
                    bool bFirst = true;
                    for (int c = 0; c < i; c++) {
                        bFirst = bFirst && tGrid.pGridCells[c] != p;
                    }
                    const int nPage = (int)p->pUnitData.pUnitDataItem->ePage;
                    if (bFirst && (nPage + 2 != nGrid || tAt.y * tGrid.bWidth + tAt.x != i)) {
                        return sOwner + " grid " + std::to_string(nGrid) + " cell " + std::to_string(i) + " starts " + Name(p) +
                               " which is at page " + std::to_string(nPage) + " " + std::to_string((int)tAt.x) + "," +
                               std::to_string((int)tAt.y);
                    }
                }
                if (p && !aHeld.count({pInv, p})) {
                    return sOwner + " grid " + std::to_string(nGrid) + " cell " + std::to_string(i) + " shows " +
                           (aItems.count(p) ? Name(p) : std::string("what is no item of the game")) + " it does not hold";
                }
            }
        }
    }
    for (D2UnitStrc * p : aItems) {
        D2InventoryStrc * pInv = p->pUnitData.pUnitDataItem->sInvNode.pInventory;
        if (pInv && !aHeld.count({pInv, p})) {
            // The inventory is compared only: it may be freed.
            return Name(p) + " (mode " + std::to_string((int)UnitGetMode(p)) + ") names an inventory " +
                   (aInventories.count(pInv) ? "that does not hold it" : "no unit has");
        }
    }
    return std::string();
}

}  // namespace D2Security
