#include "Source/D2Game/Player/AutoGold.h"

#include <stdlib.h>
#include <string.h>

#include <set>
#include <vector>

#include "Source/D2Client/D2ClientStrc.h"
#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/D2RoomStrc.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Common/Items/Items.h"
#include "Source/D2Common/Units/Units.h"
#include "Source/D2Game/D2Game.h"
#include "Source/D2Game/D2GameRoot.h"
#include "Source/D2Game/Game/Clients.h"
#include "Source/D2Game/Game/SCmd.h"
#include "Source/D2Game/Items/ItemMode.h"
#include "Source/D2Game/Player/Player.h"
#include "Source/D2Game/Unit/SUnit.h"
#include "Source/D2Headers/D2UnitAccess.h"
#include "Source/D2Headers/d2_enums.h"

namespace D2Game::PLAYER::AutoGold {

namespace {

namespace Items = D2Common::ITEMS::Items;
namespace StatsEx = D2Common::Stats::StatsEx;

constexpr uint32_t kFramesBetween = 4;  // a running player crosses less than the reach in them
constexpr int32_t kReach = 4;           // as for a click (PlayerMsg.cpp InteractOrPick)
constexpr int32_t kObstacles = 0x804;   // the same
constexpr int kStateInGame = 4;         // of a client's connection

bool gbOn = false;
bool gbConfigured = false;
// Those told of it, and those of them who asked. The engine runs its games on one thread.
std::set<D2ClientStrc *> gOffered, gAsked;

// Whether a player put it there: dropped on purpose, or lost by dying.
bool IsAnothers(D2UnitStrc * pPile, D2UnitStrc * pUnit) {
    if ((pPile->eUnitFlagsEx >> 10 & 1) && pPile->eOwnerType == UNIT_PLAYER) {
      return true;
    }
    const int32_t nLostBy = Items::GetItemDataPlayerGUID(pPile);
    return nLostBy != 0 && nLostBy != -1 && nLostBy != (int32_t)UnitGetId(pUnit);
}

void PickUpAround(::SGAMEDATA * pGame, D2UnitStrc * pUnit) {
    D2RoomStrc * pRoom = D2Common::Units::UnitGetRoom(pUnit);
    if (!pRoom || UnitGetMode(pUnit) == eD2PlayerAnimMode_ns::Death || UnitGetMode(pUnit) == eD2PlayerAnimMode_ns::Dead) {
      return;
    }

    // Picking one up changes the rooms' lists.
    std::vector<uint32_t> aPiles;
    D2RoomStrc ** ppRooms = nullptr;
    int nRooms = 0;
    D2Common::DUNGEON::Dungeon::DrlgRoomGetAdjacentRoomsList(pRoom, &ppRooms, &nRooms);
    for (int i = 0; i < nRooms; i++) {
      for (D2UnitStrc * pPile = ppRooms[i]->pUnitList; pPile; pPile = pPile->pRoomNext) {
        if (UnitGetType(pPile) == UNIT_ITEM && UnitGetMode(pPile) == eD2ItemAnimMode_ns::Ground &&
            Items::GetItemDataType(pPile) == ITEMTYPE_Gold && !IsAnothers(pPile, pUnit) &&
            D2Common::Collision::GetDistanceBetweenUnits(pUnit, pPile) <= kReach &&
            !D2Common::Units::TestCollisionBetweenInteractingUnits(pUnit, pPile, kObstacles)) {
          aPiles.push_back(UnitGetId(pPile));
        }
      }
    }

    for (uint32_t nPile : aPiles) {
      // Trading, at a shop or with an item in the hand.
      if (Player::GetPlayerTradeTickOrBusy(pUnit)) {
        return;
      }
      D2UnitStrc * pPile = UNIT::SUnit::FindUnitFromTable(pGame, UNIT_ITEM, nPile);
      if (!pPile) {
        continue;
      }
      // One that does not fit whole stays: the rest of it would fall at the player's feet each time.
      const int64_t nAfter = (int64_t)StatsEx::StatsGetCurrentStat(pUnit, UNITSTAT_gold, 0) + StatsEx::StatsGetCurrentStat(pPile, UNITSTAT_gold, 0);
      if (nAfter <= D2Common::Units::GetInventoryGoldLimit(pUnit)) {
        uint32_t nResult = 0;
        ITEMS::ItemMode::PickToInventory(pGame, pUnit, nPile, &nResult);
      }
    }
}

} // namespace

void Configure(bool bOn) {
    gbConfigured = true;
    gbOn = bOn;
}

bool On() {
    if (!gbConfigured) {
      const char * sz = getenv("D2_AUTO_GOLD");
      Configure(sz && atoi(sz) == 1);
    }
    return gbOn;
}

void OnClientEntered(D2ClientStrc * pClient) {
    if (!On()) {
      return;
    }
    D2SCmdSystemMsgStrc message;
    memset(&message, 0, sizeof(message));
    message.nPacketId = 0x5a;
    message.nMessageType = MESSAGE_OFFER;
    GAME::SCmd::SendEventMessagesThunk(pClient, &message);
    gOffered.insert(pClient);
}

void OnClientRemoved(D2ClientStrc * pClient) {
    gOffered.erase(pClient);
    gAsked.erase(pClient);
}

bool OnChoice(D2UnitStrc * pUnit, uint32_t nValue) {
    D2ClientStrc * pClient = gOffered.empty() ? nullptr : UNIT::SUnit::UnitGetClient(pUnit, __FILE__, __LINE__);
    if (!pClient || !gOffered.count(pClient)) {
      return false;
    }
    if (nValue == 1) {
      gAsked.insert(pClient);
    } else {
      gAsked.erase(pClient);
    }
    return true;
}

void Tick(::SGAMEDATA * pGame) {
    if (gAsked.empty() || !On() || (uint32_t)pGame->dwGameFrame % kFramesBetween) {
      return;
    }
    for (D2ClientStrc * pClient = pGame->pClient; pClient; pClient = pClient->pNext) {
      if (pClient->ConnectionState != kStateInGame || !gAsked.count(pClient)) {
        continue;
      }
      D2UnitStrc * pUnit = GAME::Clients::ClientGetControlUnit(pClient, 0);
      if (pUnit) {
        PickUpAround(pGame, pUnit);
      }
    }
}

} // namespace D2Game::PLAYER::AutoGold
