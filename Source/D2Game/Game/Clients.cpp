#include "Source/D2Game/Game/TerrorZones.h"
#include "Source/D2Game/Game/Clients.h"
#include "Source/Bnclient/net_sid.h"
#include "Source/D2Client/D2BattleNetEventCallbackTable.h"
#include "Source/D2Client/D2ClientStrc.h"
#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2Client/Unit/Monster.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/D2BitBufferStrc.h"
#include "Source/D2Common/D2CharStatsTxt.h"
#include "Source/D2Common/D2InventoryStrc.h"
#include "Source/D2Common/D2MissilesTxt.h"
#include "Source/D2Common/D2MonStatsTxt.h"
#include "Source/D2Common/D2RoomExStrc.h"
#include "Source/D2Common/D2RoomStrc.h"
#include "Source/D2Common/D2SkillStrc.h"
#include "Source/D2Common/D2SkillsTxt.h"
#include "Source/D2Common/D2StatListExStrc.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Common/D2WaypointStrc.h"
#include "Source/D2Common/DataTbls/AnimTbls.h"
#include "Source/D2Common/DataTbls/ArenaTbls.h"
#include "Source/D2Common/Dungeon/Dungeon.h"
#include "Source/D2Common/Drlg/D2DrlgActStrc.h"
#include "Source/D2Common/Drlg/D2DrlgDeleteStrc.h"
#include "Source/D2Common/Drlg/D2DrlgRoomCoordsStrc.h"
#include "Source/D2Common/Drlg/D2DrlgStrc.h"
#include "Source/D2Common/Drlg/Preset.h"
#include "Source/D2Common/Inventory/Inventory.h"
#include "Source/D2Common/Merc.h"
#include "Source/D2Common/Path/DynamicPath.h"
#include "Source/D2Common/Stats/StatsEx.h"
#include "Source/D2Common/Skills/Skills.h"
#include "Source/D2Common/Unit.h"
#include "Source/D2Common/Units/Units.h"
#include "Source/D2Common/D2ParsedTreasureClassStrc.h"
#include "Source/D2Game/Game/Arena.h"
#include "Source/D2Game/Game/Event.h"
#include "Source/D2Game/Game/Level.h"
#include "Source/D2Game/Game/SCmd.h"
#include "Source/D2Game/Game/Server.h"
#include "Source/D2Game/Game/Targets.h"
#include "Source/D2Game/Items/ItemMode.h"
#include "Source/D2Game/Monster/Monster.h"
#include "Source/D2Game/Player/Player.h"
#include "Source/D2Game/Player/PlayerMsg.h"
#include "Source/D2Game/Player/PlayerPets.h"
#include "Source/D2Game/Player/PlayerSave.h"
#include "Source/D2Game/Player/PlayerTrade.h"
#include "Source/D2Game/Player/AutoGold.h"
#include "Source/D2Game/Player/StashPages.h"
#include "Source/D2Game/Quests/QUESTS.h"
#include "Source/D2Game/Quests/A5Q3.h"
#include "Source/D2Game/Skills/SkillsServer.h"
#include "Source/D2Game/Unit/Item.h"
#include "Source/D2Game/Unit/Party.h"
#include "Source/D2Game/Unit/PlayerList.h"
#include "Source/D2Game/Unit/SUNITNPC.h"
#include "Source/D2Game/Unit/SUnit.h"
#include "Source/D2Game/Unit/SUnitDmg.h"
#include "Source/D2Game/Unit/SUnitInactive.h"
#include "Source/D2Game/Unit/SUnitMsg.h"
#include "Source/D2Game/Unit/sunitproxy.h"
#include "Source/Fog/Fog.h"
#include "Source/Fog/D2PoolManagerStrc.h"
#include "Source/Fog/Memory.h"
#include "Source/Fog/SMem.h"
#include "Source/Fog/Save.h"
#include "Source/Fog/Src/ErrorManager.h"
#include "Source/Fog/Src/LogManager.h"
#include "Source/Storm/Storm.h"
#include "Source/Storm/Source/SMem.h"
#include "Source/Storm/Source/SSTR.h"
#include "Source/Bnclient/net_sid.h"
#include "Source/D2CMP/D2CMP.h"
#include "Source/D2CMP/Src/Codec.h"
#include "Source/D2CMP/Src/LRUCache.h"
#include "Source/D2CMP/Src/Tilecmp.h"
#include "Source/D2Common/Composit/Composit.h"
#include "Source/D2Common/D2Common.globals.h"
#include "Source/D2Common/D2SeedStrc.h"
#include "Source/D2Common/DataTbls/ItemTbls.h"
#include "Source/D2Common/DataTbls/MonsterTbls.h"
#include "Source/D2Common/Dungeon/Dungeon.h"
#include "Source/D2Common/Drlg/D2DrlgLevelDataList.h"
#include "Source/D2Common/Drlg/D2DrlgReplaceRoomStrc.h"
#include "Source/D2Common/Drlg/Drlg.h"
#include "Source/D2Common/Drlg/OutSiege.h"
#include "Source/D2Common/Inventory/Inventory.h"
#include "Source/D2Common/Items/ItemMods.h"
#include "Source/D2Common/Items/Items.h"
#include "Source/D2Common/Logging/ProfCore.h"
#include "Source/D2Common/Merc.h"
#include "Source/D2Common/Skills/Skills.h"
#include "Source/D2Common/Unit.h"
#include "Source/D2Game/D2Game.globals.h"
#include "Source/D2Game/D2QuestDataStrc.h"
#include "Source/D2Game/Game/Arena.h"
#include "Source/D2Game/Game/Task.h"
#include "Source/D2Game/Monster/Ai/AI.h"
#include "Source/D2Game/Monster/Ai/Baal.h"
#include "Source/D2Game/Monster/MonsterMode.h"
#include "Source/D2Game/Objects/Objects.h"
#include "Source/D2Game/Player/PlayerMsg.h"
#include "Source/D2Game/Quests/QUESTS.h"
#include "Source/D2Game/Skills/Items.h"
#include "Source/D2Game/Skills/SkillAss.h"
#include "Source/D2Game/Unit/SUnitDmg.h"
#include "Source/D2Game/Unit/sunitproxy.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/D2Lang/D2LangRoot.h"
#include "Source/D2Lang/StrTable/strtable.h"
#include "Source/D2Win/D2Win.globals.h"
#include "Source/Fog/D2MemoryManagerStrc.h"
#include "Source/Fog/D2PoolManagerStrc.h"
#include "Source/Fog/D2QServerStrc.h"
#include "Source/Fog/Memory.h"
#include "Source/Fog/Save.h"
#include "Source/Fog/Source/SFile.h"
#include "Source/Fog/Source/SSComp.h"
#include "Source/Fog/Src/LogManager.h"
#include "Source/Storm/3rdparty/zlib/deflate.h"
#include "Source/Storm/H/stpl.h"
#include "Source/Storm/Source/SCMD.h"
#include "Source/Storm/Source/SComp.h"
#include "Source/Storm/Source/SErr.h"
#include "Source/Storm/Source/SFile.h"
#include "Source/Storm/Source/SMem.h"
#include "Source/Storm/StormRoot.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/UI/Automap.h"
#include "Source/D2Common/Units/Units.inline.h"
#include "Source/D2Game/Game/Clients.data.h"
#include "Source/D2Game/Game/Server.data.h"
#include "Source/D2Game/Monster/Ai/AI.h"
#include "Source/D2Game/Player/PlayerModes.h"
#include "Source/D2Common/Units/Units.twin.inline.h"
#include "Source/D2Headers/D2UnitAccess.h"
#include "Source/D2Headers/D2MaxPlayers.h"

#ifndef D2_FREE_POOL_AT
#define D2_FREE_POOL_AT(pPool, p, szFile, nLine) Fog::Memory::FreeServerMemory((pPool), (p), (szFile), (nLine), 0)
#endif

#ifndef D2_ALLOC_POOL_AT
#define D2_ALLOC_POOL_AT(pPool, size, szFile, nLine) Fog::Memory::AllocServerMemory((pPool), (size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_POOL_AT
#define D2_NEW_POOL_AT(pPool, T, szFile, nLine) ((T*)D2_ALLOC_POOL_AT((pPool), sizeof(T), (szFile), (nLine)))
#endif

static D2ClientStrc * QServerClientBucketByName[256] = {};
D2ClientStrc * QServerClientBucketById[256] = {};
CRITICAL_SECTION gQServerClientByIdCs = {};
static CRITICAL_SECTION gQServerClientByNameCs = {};

namespace D2Game::GAME::Clients {

// Host builds only: the by-name client table and its lock, for a host that puts a client it restored
// (OpenD2/Replay/ReplayGame.cpp) where CreateClient would have.
D2ClientStrc ** HostClientBucketByName(CRITICAL_SECTION ** ppLock) {
    *ppLock = &gQServerClientByNameCs;
    return QServerClientBucketByName;
}

void __stdcall QServerClearAll() {
    int nBucketIdx;
    InitializeCriticalSection(&gQServerClientByIdCs);
    EnterCriticalSection(&gQServerClientByIdCs);
    for (nBucketIdx = 0; nBucketIdx < (int)(sizeof(QServerClientBucketById) / sizeof(QServerClientBucketById[0])); nBucketIdx++) {
      QServerClientBucketById[nBucketIdx] = 0;
    }

    LeaveCriticalSection(&gQServerClientByIdCs);
    InitializeCriticalSection(&gQServerClientByNameCs);
    EnterCriticalSection(&gQServerClientByNameCs);
    for (nBucketIdx = 0; nBucketIdx < (int)(sizeof(QServerClientBucketByName) / sizeof(QServerClientBucketByName[0])); nBucketIdx++) {
      QServerClientBucketByName[nBucketIdx] = 0;
    }

    LeaveCriticalSection(&gQServerClientByNameCs);
    gQServerClientTablesInitialized = 1;
}

void __stdcall DeleteCriticalSections() {
    DeleteCriticalSection(&gQServerClientByIdCs);
    DeleteCriticalSection(&gQServerClientByNameCs);
    gQServerClientTablesInitialized = 0;
}

D2ClientStrc * __fastcall GetClientByToken(uint32_t nToken) {
    EnterCriticalSection(&gQServerClientByIdCs);
    D2ClientStrc* pClient = QServerClientBucketById[nToken & 0xff];
    while (true) {
      if (!pClient) {
        LeaveCriticalSection(&gQServerClientByIdCs);
        return nullptr;
      }
      if (pClient->nClientNo == nToken) {
        break;
      }

      pClient = pClient->pServerNext;
    }

    return pClient;
}

void __fastcall LeaveCriticalSectionClientById(uint32_t nClientId) {
    LeaveCriticalSection(&gQServerClientByIdCs);
}

D2ClientStrc * __fastcall GetClientFromGmeByClientId(::SGAMEDATA * pGame, int32_t nClientNo) {
    if (!pGame) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xe9);
      exit(-1);
    }

    D2ClientStrc* pClient = pGame->pClient;
    while (true) {
      if (!pClient) {
        return nullptr;
      }
      if (pClient->nClientNo == nClientNo) {
        break;
      }

      pClient = pClient->pNext;
    }

    return pClient;
}

D2UnitStrc * __stdcall ClientGetControlUnit(D2ClientStrc * pClient, int32_t alwaysZero) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xfb);
      exit(-1);
    }
    if (pClient->fClientFlags & 1) {
      return pClient->pPlayer;
    }
    if (alwaysZero) {
      return pClient->pPlayer;
    }
    if (!pClient->pPlayer) {
      return nullptr;
    }

    D2UnitStrc* pPlayer = UNIT::SUnit::FindUnitFromTable(pClient->pGame, pClient->nPlayerType, pClient->dwPlayerGUID);
    if (!pPlayer) {
      pClient->pPlayer = 0;
    }

    return pPlayer;
}

void __fastcall LinkServerPlayerUnitToClient(D2ClientStrc * pClient, D2UnitStrc * pUnit) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x114);
      exit(-1);
    }
    if (pUnit) {
      pClient->nPlayerType = UnitGetType(pUnit);
      pClient->dwPlayerGUID = UnitGetId(pUnit);
      pClient->pPlayer = pUnit;
      return;
    }

    pClient->pPlayer = 0;
}

using ::D2Common::Units::GetGUIDInline;

static void __stdcall sSendHandshakePacket0x0B(D2ClientStrc * pClient, D2UnitStrc * pUnit) {
    SCmd::SendCmdByteInt(pClient, 0xb, !pUnit ? 6 : UnitGetType(pUnit), GetGUIDInline(pUnit));
}

void __fastcall SetCientFlag0x01(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x206);
      exit(-1);
    }

    pClient->fClientFlags |= 1;
}

void __fastcall SetGameDataHook(::SGAMEDATA * pGame) {
    pGame->nClientsCount = 0;
    pGame->pClient = 0;
    if (!(BattleNetServerService && BattleNetServerService->fpSetGameData)) {
      return;
    }

    int pBnetGameData = BattleNetServerService->fpSetGameData();
    pGame->pBnetGameData = pBnetGameData;
}

void __fastcall AppearenceItems(D2ClientStrc * pClient, D2UnitStrc * pUnit, uint32_t * pAppearanceBuf, uint32_t nBufSize) {
    char szAppearanceTmp[16];
    if (nBufSize >= 0x10 && pUnit) {
      memset(pAppearanceBuf, 0xff, 4 * sizeof(*pAppearanceBuf));
      D2Common::INVENTORY::Inventory::SaveCharAppearance(pUnit, (char*)pAppearanceBuf, szAppearanceTmp);
      return;
    }

    Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x3d4);
    exit(-1);
}

void __fastcall AppearenceItems2(D2ClientStrc * pClient, D2UnitStrc * pUnit, uint32_t * pAppearanceBuf, uint32_t nBufSize) {
    char szAppearanceTmp[16];
    if (nBufSize >= 0x10 && pUnit) {
      memset(pAppearanceBuf, 0xff, 4 * sizeof(*pAppearanceBuf));
      D2Common::INVENTORY::Inventory::SaveCharAppearance(pUnit, szAppearanceTmp, (char*)pAppearanceBuf);
      return;
    }

    Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x3df);
    exit(-1);
}

void __fastcall FreeClientList(::SGAMEDATA * pGame) {
    D2ClientStrc* pClient = pGame->pClient;
    while (pClient) {
      D2ClientStrc* pMemoryToFree = pClient;
      pClient = pClient->pNext;
      D2_FREE_POOL_AT(pGame->pMemoryPool, pMemoryToFree, ".\\GAME\\Clients.cpp", 0x617);
    }
}

// Server-side handler invoked when a client's active room changes (pRoom = new room). If different from the
// client's current room, swaps room data/active-room-ex between the old and new levels, then diffs the
// adjacency lists: reveals and streams units for newly-adjacent rooms (RevealRoomAndSendUnits) and
// clears/hides map for rooms no longer adjacent (RoomClearForClientAndHideMap), re-resolving the client's
// player unit and issuing a movement/position packet update when the client's own room is cleared. Updates
// pClient->pRoom and OR-merges the new level's portal flag into the player's explored-portal flags.
static void __stdcall sOnClientRoomChange(D2RoomStrc * pRoom, D2ClientStrc * pClient) {
    int nOldRoomIdx;
    if (!(pClient && pClient->pGame)) {
      return;
    }

    D2RoomStrc* pPreviousRoom;
    pPreviousRoom = pClient->pRoom;
    if (pPreviousRoom == pRoom) {
      return;
    }

    D2Common::DUNGEON::Dungeon::DrlgRoomSwapRoomDataForRoomEx(pPreviousRoom, pRoom);
    D2Common::DUNGEON::Dungeon::DrlgRoomSwapActiveRoomExBetweenLevels(pPreviousRoom, pRoom);
    D2RoomStrc** ppNewAdjacentRooms;
    ppNewAdjacentRooms = 0;
    int nNewRoomCountTmp;
    nNewRoomCountTmp = 0;
    if (pRoom) {
      D2Common::DUNGEON::Dungeon::DrlgRoomGetAdjacentRoomsList(pRoom, &ppNewAdjacentRooms, &nNewRoomCountTmp);
    }

    D2RoomStrc** ppOldAdjacentRooms;
    ppOldAdjacentRooms = 0;
    int nOldRoomCount;
    nOldRoomCount = 0;
    if (pPreviousRoom) {
      D2Common::DUNGEON::Dungeon::DrlgRoomGetAdjacentRoomsList(pPreviousRoom, &ppOldAdjacentRooms, &nOldRoomCount);
    }

    int nNewRoomIdx;
    nNewRoomIdx = 0;
    int nNewRoomCount;
    nNewRoomCount = nNewRoomCountTmp;
    if (nNewRoomCountTmp > 0) {
      do {
        for (nOldRoomIdx = 0; nOldRoomIdx < nOldRoomCount; nOldRoomIdx++) {
          if (ppNewAdjacentRooms[nNewRoomIdx] == ppOldAdjacentRooms[nOldRoomIdx]) {
            if (nOldRoomIdx < nOldRoomCount) {
              goto next_new_room;
            }

            break;
          }
        }

        Level::RevealRoomAndSendUnits(pClient->pGame, ppNewAdjacentRooms[nNewRoomIdx], pClient);
        nNewRoomCount = nNewRoomCountTmp;
        next_new_room:
        nNewRoomIdx++;
      } while (nNewRoomIdx < nNewRoomCount);
    }

    nNewRoomIdx = 0;
    if (nOldRoomCount > 0) {
      D2UnitStrc* pUnit;
      do {
        for (nOldRoomIdx = 0; nOldRoomIdx < nNewRoomCount; nOldRoomIdx++) {
          if (ppOldAdjacentRooms[nNewRoomIdx] == ppNewAdjacentRooms[nOldRoomIdx]) {
            if (nOldRoomIdx < nNewRoomCount) {
              goto next_old_room;
            }

            break;
          }
        }

        Level::RoomClearForClientAndHideMap(pClient->pGame, ppOldAdjacentRooms[nNewRoomIdx], pClient);
        nNewRoomCount = nNewRoomCountTmp;
        if (pClient->pRoom == ppOldAdjacentRooms[nNewRoomIdx]) {
          if (pClient->fClientFlags & 1) {
            pUnit = pClient->pPlayer;
          } else {
            if (!pClient->pPlayer) {
              pUnit = 0;
            } else {
              D2UnitStrc* const pLookupUnit = UNIT::SUnit::FindUnitFromTable(pClient->pGame, pClient->nPlayerType, pClient->dwPlayerGUID);
              if (!pLookupUnit) {
                pClient->pPlayer = 0;
              }
              pUnit = pLookupUnit;
            }
          }

          PLAYER::PlayerModes::PacketUpdateForClient(pClient->pGame, pUnit, pClient, 0);
          nNewRoomCount = nNewRoomCountTmp;
        }

        next_old_room:
        nNewRoomIdx++;
      } while (nNewRoomIdx < nOldRoomCount);
    }

    pClient->pRoom = pRoom;
    if (!(pRoom && pClient->pPlayer)) {
      return;
    }

    eD2LevelId eNewLevelId = D2Common::DUNGEON::Dungeon::DrlgRoomGetLevelIdFromRoom(pRoom);
    uint32_t dwCurrentPortalFlags = D2Common::Units::GetPlayerPortalFlags(pClient->pPlayer);
    dwCurrentPortalFlags |= D2Common::DUNGEON::Dungeon::GetPortalFlagFromLevelId(eNewLevelId);
    D2Common::Units::SetPlayerPortalFlags(pClient->pPlayer, dwCurrentPortalFlags);
}

// Inserts a player unit into a client's bounded nearest-units list kept sorted by Manhattan distance.
// Computes |nX-unitX|+|nY-unitY| using the unit's static (objects) or dynamic path position, then maintains
// an intrusive singly-linked sorted list of up to nMaxSlots entries (each entry = {pUnit, dist, nextLink},
// head link at pSortList[2]; current count at pClient->nPacketBuffer+500). If full and the new unit is nearer
// than the farthest, evicts the tail; otherwise allocates the next free slot. Splices the entry into distance
// order and updates *ppnMaxDist (the running worst kept distance). Only acts on UNIT_PLAYER units.
static void __stdcall sAddUnitToProximitySortedList(int32_t nX, D2UnitStrc * pUnit, int32_t nY, int32_t * ppnMaxDist, D2ClientStrc * pClient, uint32_t nMaxSlots, D2UnitProximityNodeStrc * pNodes) {
    if (D2Common::Units::GetTypeInline(pUnit) != UNIT_PLAYER) {
      return;
    }

    const int nDeltaX = nX - D2Common::Units::GetXPosFromDynamicPathUnitInline(pUnit);
    const int nAbsDeltaX = nDeltaX < 0 ? -nDeltaX : nDeltaX;
    const int nDeltaY = nY - D2Common::Units::GetYPosFromDynamicPathUnitInline(pUnit);
    const int nAbsDeltaY = nDeltaY < 0 ? -nDeltaY : nDeltaY;
    const uint32_t nDistance = nAbsDeltaY + nAbsDeltaX;
    if (pClient->nPacketBuffer.nCount >= nMaxSlots && nDistance >= (uint32_t)*ppnMaxDist) {
      return;
    }

    uint32_t nPrevSlot = 0;
    while (pNodes[nPrevSlot].nNext) {
      if (nDistance <= pNodes[pNodes[nPrevSlot].nNext].nDistance) {
        break;
      }
      nPrevSlot = pNodes[nPrevSlot].nNext;
    }

    uint32_t nNewSlot;
    if (pClient->nPacketBuffer.nCount == nMaxSlots) {
      uint32_t nLastSlot = 0;
      if (pNodes[pNodes[0].nNext].nNext) {
        uint32_t* pnLink = &pNodes[0].nNext;
        do {
          nLastSlot = *pnLink;
          pnLink = &pNodes[nLastSlot].nNext;
        } while (pNodes[pNodes[nLastSlot].nNext].nNext);
      }

      D2UnitProximityNodeStrc* pLastNode = &pNodes[nLastSlot];
      nNewSlot = pLastNode->nNext;
      if (pClient->nPacketBuffer.nCount && nDistance >= pNodes[nNewSlot].nDistance) {
        return;
      }
      if (pClient->nPacketBuffer.nCount == 1) {
        *ppnMaxDist = nDistance;
      } else {
        *ppnMaxDist = pLastNode->nDistance;
      }
      pLastNode->nNext = 0;
    } else {
      nNewSlot = pClient->nPacketBuffer.nCount;
      pClient->nPacketBuffer.nCount = nNewSlot + 1;
    }

    if (!nPrevSlot && nDistance < pNodes[0].nDistance) {
      if (pClient->nPacketBuffer.nCount - 1 != 0) {
        pNodes[nNewSlot].nNext = pNodes[0].nNext;
        pNodes[nNewSlot].pUnit = pNodes[0].pUnit;
        pNodes[nNewSlot].nDistance = pNodes[0].nDistance;
      }
      pNodes[0].nNext = nNewSlot;
      nNewSlot = 0;
    } else {
      pNodes[nNewSlot].nNext = pNodes[nPrevSlot].nNext;
      pNodes[nPrevSlot].nNext = nNewSlot;
    }

    pNodes[nNewSlot].nDistance = nDistance;
    pNodes[nNewSlot].pUnit = pUnit;
    if (nDistance > (uint32_t)*ppnMaxDist) {
      *ppnMaxDist = nDistance;
    }
}

// Serialises a proximity-sorted unit list into the client's nPacketBuffer for the visibility update packet.
// Iterates slots in the sort list writing 9-byte records: unit type (byte), GUID (dword), X position (word),
// Y position (word). Increments the buffer count per slot and follows the linked sort-list until a null slot
// is encountered. Called by CollectNearbyUnitPositions after building the sorted list.
static void __stdcall sPopulateVisibilityPacketBuffer(D2UnitProximityNodeStrc * pNodes, D2ClientStrc * pClient) {
    int32_t nPosY;
    uint32_t byUnitType;
    int nCoord;
    eD2UnitType eUnitType;
    D2UnitStrc* pSlotUnit;
    pClient->nPacketBuffer.nCount = 0;
    D2UnitProximityNodeStrc* ppnSlotCursor = pNodes;
    do {
      int32_t wCoord;
      byUnitType = '\x06';
      if (ppnSlotCursor->pUnit) {
        byUnitType = UnitGetType(ppnSlotCursor->pUnit);
      }

      pClient->nPacketBuffer.aEntries[pClient->nPacketBuffer.nCount].nUnitType = (uint8_t)byUnitType;
      if (!ppnSlotCursor->pUnit) {
        nCoord = -1;
      } else {
        nCoord = UnitGetId(ppnSlotCursor->pUnit);
      }

      pClient->nPacketBuffer.aEntries[pClient->nPacketBuffer.nCount].nUnitGUID = nCoord;
      pSlotUnit = ppnSlotCursor->pUnit;
      eUnitType = UnitGetType(pSlotUnit);
      if (eUnitType == UNIT_OBJECT || (int)eUnitType > 3 && (int)eUnitType <= 5) {
        wCoord = pSlotUnit->pPath.pStaticPath->nPosX;
      } else if (pSlotUnit->pPath.pDynamicPath) {
        wCoord = D2Common::PATH::DynamicPath::GetXPos(pSlotUnit->pPath.pDynamicPath);
      } else {
        wCoord = 0;
      }

      pClient->nPacketBuffer.aEntries[pClient->nPacketBuffer.nCount].nX = (uint16_t)wCoord;
      pSlotUnit = ppnSlotCursor->pUnit;
      eUnitType = UnitGetType(pSlotUnit);
      if (eUnitType == UNIT_OBJECT || (int)eUnitType > 3 && (int)eUnitType <= 5) {
        nPosY = pSlotUnit->pPath.pStaticPath->nPosY;
      } else if (pSlotUnit->pPath.pDynamicPath) {
        nPosY = D2Common::PATH::DynamicPath::GetYPos(pSlotUnit->pPath.pDynamicPath);
      } else {
        nPosY = 0;
      }

      pClient->nPacketBuffer.aEntries[pClient->nPacketBuffer.nCount].nY = (uint16_t)nPosY;
      pClient->nPacketBuffer.nCount++;
      ppnSlotCursor = pNodes + ppnSlotCursor->nNext;
    } while (ppnSlotCursor->nNext);
}

// Builds a proximity-sorted list of up to nUnitLimit units from all adjacent rooms around the client's
// current room and serialises them into the client's packet buffer. Gets the player unit's world position,
// iterates every unit in adjacent rooms via sAddUnitToProximitySortedList, then calls
// sPopulateVisibilityPacketBuffer. Halts fatally if pClient->pRoom is null or the adjacent-room list is
// unavailable.
void __fastcall CollectNearbyUnitPositions(D2ClientStrc * pClient, uint32_t nUnitLimit) {
    D2UnitProximityNodeStrc aProximityNodes[55];
    int32_t pnMaxDist;
    int32_t nX;
    int32_t nY;
    uint32_t nAdjacentRoomCount;
    D2RoomStrc** ppAdjacentRooms;
    uint32_t nRoomIdx;
    uint32_t nMaxUnits = nUnitLimit;
    if (!pClient->pRoom) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x70b);
      exit(-1);
    } else {
      D2UnitStrc* pPlayerUnit_lcl;
      D2Common::DUNGEON::Dungeon::DrlgRoomGetAdjacentRoomsList(pClient->pRoom, &ppAdjacentRooms, (int*)&nAdjacentRoomCount);
      if (!ppAdjacentRooms) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x70d);
        exit(-1);
      }

      pPlayerUnit_lcl = ClientGetControlUnit(pClient, 0);
      if (!pPlayerUnit_lcl) {
        return;
      }

      nX = D2Common::Units::GetXPosFromDynamicPathUnit(pPlayerUnit_lcl);
      nY = D2Common::Units::GetYPosFromDynamicPathUnit(pPlayerUnit_lcl);
      pnMaxDist = 0;
      pClient->nPacketBuffer.nCount = 0;
      aProximityNodes[0].nNext = 0;
      aProximityNodes[0].nDistance = 0;
      for (nRoomIdx = 0; nRoomIdx < nAdjacentRoomCount; nRoomIdx++) {
        for (pPlayerUnit_lcl = ppAdjacentRooms[nRoomIdx]->pUnitList; pPlayerUnit_lcl; pPlayerUnit_lcl = pPlayerUnit_lcl->pRoomNext) {
          sAddUnitToProximitySortedList(nX, pPlayerUnit_lcl, nY, &pnMaxDist, pClient, nMaxUnits, aProximityNodes);
        }
      }

      sPopulateVisibilityPacketBuffer(aProximityNodes, pClient);
      return;
    }
}

static D2_FORCEINLINE uint32_t FlagBit_D2UnitStrc_eUnitFlagsEx_21(D2UnitStrc * p) {
    if (!p) {
        return 0;
    }
    return p->eUnitFlagsEx >> 21 & 1;
}

// Per-frame update for one connected client. Sends remove-object packets for stale adjacent rooms, sends
// adjacent-room unit updates, flushes changed stats to the player, recalculates inventory if the refresh flag
// is set, increments the room ticker, and on a room change fires quest and NPC-intro callbacks and calls
// sOnClientRoomChange. Finishes by linking the player unit into the update list.
void __fastcall UpdateSingleClient(::SGAMEDATA * pGame, D2ClientStrc * pClient) {
    eD2LevelId eLevelIdTwo;
    if (!(pGame && pClient)) {
      return;
    }

    D2RoomStrc* pOldRoom = pClient->pRoom;
    D2UnitStrc* pUnit = ClientGetControlUnit(pClient, 0);
    if (!pUnit) {
      return;
    }

    D2RoomStrc* pRoom = D2Common::Units::UnitGetRoom(pUnit);
    Level::SendRemoveObjectsForAdjacentRooms(pOldRoom, pClient);
    Level::SendAdjacentRoomUpdates(pGame, pOldRoom, pClient);
    D2Common::Stats::StatsEx::IterateChangedStats(pUnit, pUnit, PLAYER::PlayerMsg::SendAttributeUpdate);
    if (FlagBit_D2UnitStrc_eUnitFlagsEx_21(pUnit)) {
      ITEMS::ItemMode::RecalcAndRefreshInventory(pGame, pUnit, 1, 1);
      ITEMS::ItemMode::OnInventoryRefreshed(pGame, pUnit, 1);
    }

    pClient->dwRoomTicker++;
    if (pOldRoom != pRoom) {
      eD2LevelId eLevel;
      eLevel = D2Common::DUNGEON::Dungeon::DrlgRoomGetLevelIdFromRoom(pOldRoom);
      eLevelIdTwo = D2Common::DUNGEON::Dungeon::DrlgRoomGetLevelIdFromRoom(pRoom);
      if (eLevel != eLevelIdTwo) {
        Quests::QUESTS::OnPlayerEnteredArea(pGame, eLevel, eLevelIdTwo, pUnit);
        UNIT::sunitproxy::IterateNpcIntroUnits(pGame, pUnit, eLevel, eLevelIdTwo);
      }

      sOnClientRoomChange(pRoom, pClient);
    }

    Arena::UpdatePlayerKillState(pGame, pClient);
    pOldRoom = D2Common::Units::UnitGetRoom(pUnit);
    if (!pOldRoom) {
      return;
    }

    D2Common::Unit::RoomLinkUnitToUpdateList(pUnit);
}

BOOL __fastcall IsClientInGame(::SGAMEDATA * pGame, int32_t nClientid) {
    D2ClientStrc* pClientIter = pGame->pClient;
    while (true) {
      if (!pClientIter) {
        return 0;
      }
      if (pClientIter->nClientNo == nClientid) {
        break;
      }

      pClientIter = pClientIter->pNext;
    }

    return 1;
}

void __fastcall SetRoom(D2ClientStrc * pClient, D2RoomStrc * pRoom) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x79f);
      exit(-1);
    }
    if (pRoom != pClient->pRoom) {
      sOnClientRoomChange(pRoom, pClient);
    }

    pClient->pRoom = pRoom;
}

// Returns pClient->pRoom (the field SetRoom writes); halts on NULL.
D2RoomStrc * __fastcall GetRoom(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x7ae);
      exit(-1);
    }

    return pClient->pRoom;
}

void __fastcall AttachUnitType(D2ClientStrc * pClient, uint32_t * pUnitDesc) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x7ce);
      exit(-1);
    }
    if (!pUnitDesc) {
      pClient->fClientFlags &= -3;
      return;
    }

    pClient->nAttachedUnitType = *pUnitDesc;
    int dwAttachedGUID = pUnitDesc[3];
    pClient->fClientFlags |= 2;
    pClient->dwAttachedUnitGUID = dwAttachedGUID;
}

uint8_t __fastcall GetAct(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x7df);
      exit(-1);
    }

    return pClient->nAct;
}

// Sets the current act (0-4) for a client connection. Called during game join flow and act transitions.
// Validates act range (must be 0-4) before updating client structure, halts on invalid act.
void __fastcall SetAct(D2ClientStrc * pClient, uint8_t nAct) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x7ea);
      exit(-1);
    } else {
      if (!(nAct < 5)) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x7eb);
        exit(-1);
      }

      pClient->nAct = nAct;
      return;
    }
}

void __fastcall ClientSetSaveTo1(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x7f5);
      exit(-1);
    }

    pClient->dwSave = 1;
}

// Returns the client byte beside nAct; halts on NULL.
uint8_t __fastcall GetByte0x1AD(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x816);
      exit(-1);
    }

    return pClient->unk0x1AD;
}

// Stores nValue in the client byte beside nAct; halts on NULL.
void __fastcall SetByte0x1AD(D2ClientStrc * pClient, uint8_t nValue) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x822);
      exit(-1);
    }

    pClient->unk0x1AD = nValue;
}

// Sends an init-unit packet to pClient for a non-player unit that has just entered the client's visibility.
// Verifies pUnit is not the client's own player, resolves the unit's room, then checks whether that room
// appears in the client's adjacent-room list. If the unit's room is not adjacent the packet is skipped; if it
// is in the list but the check passes, SendInitUnitPacket is called. Halts fatally on a null room or null
// adjacent-room entry.
void __fastcall InitUnitForClient(D2ClientStrc * pClient, D2UnitStrc * pUnit) {
    ::SGAMEDATA* pGame = pClient->pGame;
    if (pUnit == ClientGetControlUnit(pClient, 0)) {
      return;
    }

    D2RoomStrc* pUnitRoom = UNIT::SUnit::GetTargetRoom(pGame, pUnit);
    if (!pUnitRoom) {
      return;
    }

    D2RoomStrc* pClientRoom = pClient->pRoom;
    if (!pClientRoom) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x83b);
      exit(-1);
    }

    D2RoomStrc** ppAdjacentRooms;
    uint32_t nAdjacentRooms;
    D2Common::DUNGEON::Dungeon::DrlgRoomGetAdjacentRoomsList(pClientRoom, &ppAdjacentRooms, (int*)&nAdjacentRooms);
    uint32_t nRoom = 0;
    for (; nRoom < nAdjacentRooms; ++nRoom) {
      D2RoomStrc* pRoom = ppAdjacentRooms[nRoom];
      if (!pRoom) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x840);
        exit(-1);
      }

      if (pUnitRoom == pRoom) {
        break;
      }
    }

    if (nRoom >= nAdjacentRooms) {
      UNIT::SUnitMsg::SendInitUnitPacket(pGame, pUnit, pClient);
    }
}

// Sends a remove-object packet to pClient for a unit that is leaving its visibility. Resolves the unit's
// current room, then scans the client's adjacent-room list; if the unit's room is still adjacent the packet
// is suppressed (unit still visible). If the room is not in the list, SendRemoveObject is called. Halts
// fatally if pClient is null, pClient->pRoom is null, or an adjacent-room slot is null.
void __fastcall RemoveUnitForClient(D2ClientStrc * pClient, D2UnitStrc * pUnit) {
    uint32_t nRoomIdx;
    D2RoomStrc** ppAdjacentRooms;
    uint32_t nAdjacentRoomCount;
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x853);
      exit(-1);
    } else {
      D2RoomStrc* pUnitRoom;
      pUnitRoom = D2Common::Units::UnitGetRoom(pUnit);
      if (!pClient->pRoom) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x859);
        exit(-1);
      }

      D2Common::DUNGEON::Dungeon::DrlgRoomGetAdjacentRoomsList(pClient->pRoom, &ppAdjacentRooms, (int*)&nAdjacentRoomCount);
      nRoomIdx = 0;
      if (nAdjacentRoomCount > 0) {
        while (true) {
          if (!ppAdjacentRooms[nRoomIdx]) {
            Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x85e);
            exit(-1);
          }
          if (pUnitRoom == ppAdjacentRooms[nRoomIdx]) {
            break;
          }

          nRoomIdx++;
          if (nRoomIdx < nAdjacentRoomCount) {
            continue;
          }

          UNIT::SUnitMsg::SendRemoveObject(pUnit, pClient);
          return;
        }

        if (nRoomIdx < nAdjacentRoomCount) {
          return;
        }
      }

      UNIT::SUnitMsg::SendRemoveObject(pUnit, pClient);
      return;
    }
}

int32_t __fastcall GetClientNo(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x870);
      exit(-1);
    }

    return pClient->nClientNo;
}

int __fastcall ReturnFFFFFFFF(D2ClientStrc * pClient) {
    return -1;
}

void __fastcall NoOpClient(D2ClientStrc * pClient, int nUnused, int nUnused2) {

}

uint32_t __fastcall GetPlayerClassId(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x8b8);
      exit(-1);
    }

    return (uint32_t)pClient->nClass;
}

void __fastcall SetClassOfClient(D2ClientStrc * pClient, int nClass) {
    pClient->nClass = (uint8_t)nClass;
}

void __fastcall SetFileFlags(D2ClientStrc * pClient, int16_t nCharStatus) {
    pClient->nCharacterStatus = nCharStatus;
}

uint32_t __fastcall GetCharacterStatus(D2ClientStrc * pClient) {
    return (uint32_t)pClient->nCharacterStatus;
}

void __fastcall SetFlagIf(D2ClientStrc * pClient, uint16_t nFlag, BOOL nSet) {
    if (nSet) {
      pClient->nCharacterStatus |= nFlag;
      return;
    }

    pClient->nCharacterStatus &= ~nFlag;
}

uint32_t __fastcall TestFileFlags(D2ClientStrc * pClient, uint16_t fFileFlag) {
    return (uint32_t)(pClient->nCharacterStatus & fFileFlag);
}

void __fastcall SetClientStatus(D2ClientStrc * pClient, int32_t nQuestProgress, int32_t nDifficulty) {
    // Acts per difficulty: 5 with the expansion flag (0x20), else 4.
    int nActsPerDifficulty;
    if (pClient->nCharacterStatus & 0x20) {
      nActsPerDifficulty = 5;
    } else {
      nActsPerDifficulty = 4;
    }

    const int nNewProgress = nQuestProgress + nDifficulty * nActsPerDifficulty;
    if (nNewProgress >= (int)((pClient->nCharacterStatus >> 8) & 0x1f)) {
      uint16_t* pStatus = &pClient->nCharacterStatus;
      *pStatus = (*pStatus & 0xe0ff) | ((uint16_t)(nDifficulty * nActsPerDifficulty + nQuestProgress) << 8);
    }
}

// Sets client connection state (0=Initial, 1=GameCreated, 2=LoadingAct, 3=WaitingRooms, 4=FullyPlaying,
// 5/6=ChangingAct teardown). Simple state machine transition with validation. Part of 6-state join flow from
// Initial through FullyPlaying.
void __fastcall SetConnectionState(D2ClientStrc * pClient, int32_t nConnectionState) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x973);
      exit(-1);
    }

    pClient->ConnectionState = nConnectionState;
}

void __fastcall SetGolem(D2ClientStrc * pClient, int32_t nGolemGUID) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x97e);
      exit(-1);
    }

    pClient->dwGolemGUID = nGolemGUID;
}

// Returns pClient->dwGolemGUID (the field SetGolem writes); halts on NULL.
int __fastcall GetGolemGUID(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x989);
      exit(-1);
    }

    return pClient->dwGolemGUID;
}

void __fastcall SetCreateTime(D2ClientStrc * pClient, __time32_t nCreateTime) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x994);
      exit(-1);
    }

    pClient->dwCreateTime = nCreateTime;
}

int32_t __fastcall GetCreateTime(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x99f);
      exit(-1);
    }

    return pClient->dwCreateTime;
}

::SGAMEDATA * __fastcall GetGame(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x9aa);
      exit(-1);
    }

    return pClient->pGame;
}

BOOL __fastcall IsUnitNearClient(D2UnitStrc * pUnit, D2ClientStrc * pClient) {
    D2RoomStrc* pRoom = D2Common::Units::UnitGetRoom(pUnit);
    if (!pRoom) {
      return 0;
    }

    uint32_t nClientsCount = pRoom->nClientsCount;
    D2ClientStrc** ppClients = pRoom->pClients;
    for (uint32_t nClientIdx = 0; nClientIdx < nClientsCount; nClientIdx++) {
      if (ppClients[nClientIdx] == pClient) {
        return 1;
      }
    }

    return 0;
}

char * __fastcall GetCharName(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x9ed);
      exit(-1);
    }

    return pClient->szCharName;
}

void __fastcall ArenaSetClientDead(D2ClientStrc * pClient, int32_t isDeadMaybe) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x9f7);
      exit(-1);
    }
    if (isDeadMaybe) {
      if (!(pClient->fClientFlags & 4)) {
        Arena::BroadcastScoreOnJoin(pClient->pGame, pClient);
      }

      pClient->fClientFlags |= 4;
      return;
    }

    pClient->fClientFlags &= -5;
}

uint32_t __fastcall ArenaIsClientDead(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xa05);
      exit(-1);
    }

    return (uint8_t)((uint8_t)pClient->fClientFlags >> 2) & 1;
}

uint32_t __fastcall QServerIsClientAllowedToJoin(uint32_t nClientId, uint32_t nExpectedState) {
    if (!gQServerClientTablesInitialized) {
      return 0;
    }

    uint32_t bResult = 0;
    EnterCriticalSection(&gQServerClientByIdCs);
    for (D2ClientStrc* pClient = QServerClientBucketById[nClientId & 0xff]; pClient; pClient = pClient->pServerNext) {
      if (pClient->nClientNo == nClientId) {
        bResult = pClient->ConnectionState == nExpectedState;
        break;
      }
    }

    LeaveCriticalSection(&gQServerClientByIdCs);
    return bResult;
}

// Handles a heartbeat pong response for a client identified by nClientId. Computes round-trip ping as (now -
// dwSendTick) - dwClientTick. In-game path: stores the sample in a 16-slot ring buffer and recomputes the
// rolling average across up to 16 samples. Pre-game (QServer) path: accumulates an average over up to 10
// samples using 64-bit arithmetic. In both cases sends the 0x8F Pong packet back to the client and resets its
// timeout watchdog timestamp.
void __fastcall SendPongByClientId(uint32_t nClientId, int32_t dwSendTick, int32_t dwClientTick, uint32_t dwUnused) {
    ::SGAMEDATA* pGame = Server::FindGameByClientId(nClientId);
    if (pGame) {
      for (D2ClientStrc* pClient = pGame->pClient; pClient; pClient = pClient->pNext) {
        if (pClient->nClientNo == nClientId) {
          const DWORD dwNowTick = GetTickCount();
          pClient->tQServerExt.dwPingSamples[pClient->tQServerExt.nHeartbeatSampleCount & 0xf] = dwNowTick - dwSendTick - dwClientTick;
          ++pClient->tQServerExt.nHeartbeatSampleCount;
          uint64_t qwPingSum = 0;
          const int nSamples = pClient->tQServerExt.nHeartbeatSampleCount > 0x10 ? 0x10 : pClient->tQServerExt.nHeartbeatSampleCount;
          for (int nSample = 0; nSample < nSamples; ++nSample) {
            qwPingSum += pClient->tQServerExt.dwPingSamples[nSample];
          }
          pClient->tQServerExt.qwAveragePingTicks = qwPingSum / nSamples;
          SCmd::SendHeartbeatPing(pClient, dwSendTick);
          pClient->dwTimeOut = dwNowTick;
          break;
        }
      }

      Server::Unlock(pGame);
    } else if (gQServerClientTablesInitialized) {
      EnterCriticalSection(&gQServerClientByIdCs);
      for (D2ClientStrc* pClient = QServerClientBucketById[nClientId & 0xff]; pClient; pClient = pClient->pServerNext) {
        if (pClient->nClientNo == nClientId) {
          const DWORD dwNowTick = GetTickCount();
          if (pClient->tQServerExt.nHeartbeatSampleCount < 10) {
            const int64_t qwWeighted = pClient->tQServerExt.nHeartbeatSampleCount * pClient->tQServerExt.qwAveragePingTicks;
            const int nDelta = dwNowTick - dwSendTick - dwClientTick;
            ++pClient->tQServerExt.nHeartbeatSampleCount;
            pClient->tQServerExt.qwAveragePingTicks = (qwWeighted + nDelta) / pClient->tQServerExt.nHeartbeatSampleCount;
          }
          SCmd::SendHeartbeatPing(pClient, dwSendTick);
          ++pClient->tQServerExt.nHeartbeatSampleCount;
          pClient->dwTimeOut = dwNowTick;
          break;
        }
      }

      LeaveCriticalSection(&gQServerClientByIdCs);
    }
}

BOOL __fastcall GetPlayerNameByClientId(int32_t nClientId, char * szPlayerName) {
    int _bNotFound;
    if (!gQServerClientTablesInitialized) {
      return 1;
    }

    _bNotFound = 1;
    EnterCriticalSection(&gQServerClientByIdCs);
    D2ClientStrc* pClient = QServerClientBucketById[nClientId & 0xff];
    while (pClient && _bNotFound) {
      if (pClient->nClientNo == nClientId) {
        if (szPlayerName) {
          Storm::Source::SSTR::SStrCopy(szPlayerName, pClient->szCharName, sizeof(pClient->szCharName));
        }

        _bNotFound = 0;
      }

      pClient = pClient->pServerNext;
    }

    LeaveCriticalSection(&gQServerClientByIdCs);
    return _bNotFound;
}

int32_t __fastcall GetClientId(char * szCharName) {
    int nFoundClientId = 0;
    int nBucket = (uint16_t)Fog::SMem::HashForName(szCharName) & 0xff;
    EnterCriticalSection(&gQServerClientByNameCs);
    D2ClientStrc* pClient = QServerClientBucketByName[nBucket];
    while (pClient && !nFoundClientId) {
      int32_t nCmpResult;
      nCmpResult = Storm::Source::SSTR::SStrCmpI(pClient->szCharName, szCharName, sizeof(pClient->szCharName));
      if (!nCmpResult) {
        nFoundClientId = pClient->nClientNo;
      }

      pClient = pClient->pNextInListByName;
    }

    LeaveCriticalSection(&gQServerClientByNameCs);
    return nFoundClientId;
}

BOOL __fastcall IsCharacterNameFree(char * szCharName, char * szCharNameOut) {
    int bNotFound = 1;
    int nBucket = (uint16_t)Fog::SMem::HashForName(szCharName) & 0xff;
    EnterCriticalSection(&gQServerClientByNameCs);
    for (D2ClientStrc* pClient = QServerClientBucketByName[nBucket]; pClient; pClient = pClient->pNextInListByName) {
      if (!Storm::Source::SSTR::SStrCmpI(pClient->szCharName, szCharName, sizeof(pClient->szCharName))) {
        if (szCharNameOut) {
          Storm::Source::SSTR::SStrCopy(szCharNameOut, pClient->szCharName, 0x10);
        }

        bNotFound = 0;
        break;
      }
    }

    LeaveCriticalSection(&gQServerClientByNameCs);
    return bNotFound;
}

#if D2_TARGET_SERVER
// An addition (Clients.h). : the client holding szCharName, found as IsCharacterNameFree finds it.
BOOL __fastcall FindSeatByName(const char * szCharName, int32_t * pnClientNo, uint32_t * pnGameToken) {
    BOOL bFound = FALSE;
    int nBucket = (uint16_t)Fog::SMem::HashForName((char *)szCharName) & 0xff;
    EnterCriticalSection(&gQServerClientByNameCs);
    for (D2ClientStrc* pClient = QServerClientBucketByName[nBucket]; pClient; pClient = pClient->pNextInListByName) {
      if (!Storm::Source::SSTR::SStrCmpI(pClient->szCharName, (char *)szCharName, sizeof(pClient->szCharName))) {
        *pnClientNo = pClient->nClientNo;
        *pnGameToken = pClient->pGame ? pClient->pGame->m_hashval : 0;
        bFound = TRUE;
        break;
      }
    }

    LeaveCriticalSection(&gQServerClientByNameCs);
    return bFound;
}
#endif

// Appends an incoming save-data chunk to the client's in-progress save buffer. Looks up the client by
// nClientId in the QServer bucket table (under critical section), allocates pSaveGame on the first chunk,
// memcpys the chunk, advances nSaveOpenSize. When nSaveOpenSize reaches nTotalSize the save is complete: sets
// fClientFlags bit 3, runs PLAYERSAVE_CRC32MissileTable, and returns 1. Returns 0 if the QServer tables are
// uninitialised or the client is not found.
int __fastcall AccumulateSaveData(uint32_t nClientId, void * buffer, uint32_t size, uint32_t nTotalSize, uint32_t dwSaveFlags, uint32_t dwUnused, uint32_t dwUnused2) {
    D2SaveFileHeaderStrc* pSaveBuffer;
    uint32_t pSavePacketList;
    BOOL bComplete = 0;
    if (!gQServerClientTablesInitialized) {
      return 0;
    }

    EnterCriticalSection(&gQServerClientByIdCs);
    for (D2ClientStrc* pClient = QServerClientBucketById[nClientId & 0xff]; pClient; pClient = pClient->pServerNext) {
      if (pClient->nClientNo == nClientId) {
        if (!pClient->nSaveOpenSize) {
          // Every chunk names the total again, so the block holds any total an upload may
          // name (below 0x2000), not only the first chunk's.
          pSaveBuffer = (D2SaveFileHeaderStrc*)D2_ALLOC_POOL_AT(pClient->pGame->pMemoryPool, nTotalSize < 0x2000 ? 0x2000 : nTotalSize, ".\\GAME\\Clients.cpp", 0xb2a);
          pClient->pSaveGame = pSaveBuffer;
        } else {
          pSaveBuffer = (D2SaveFileHeaderStrc*)(pClient->pSaveGame->szCharacterName + (pClient->nSaveOpenSize - 0x14));
        }
        if ((int)(pClient->nSaveOpenSize + size) > (int)nTotalSize) {
          Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xb2f);
          exit(-1);
        }

        memcpy(pSaveBuffer, buffer, size);
        pClient->nSaveOpenSize += size;
        pClient->dwSave = dwSaveFlags;
        if (pClient->nSaveOpenSize == nTotalSize) {
          pClient->fClientFlags |= 8;
          pSavePacketList = PLAYER::PlayerSave::CalcChecksum(pClient->pSaveGame, pClient->nSaveOpenSize);
          pClient->nSaveChecksum = pSavePacketList;
          bComplete = 1;
        }

        break;
      }
    }

    LeaveCriticalSection(&gQServerClientByIdCs);
    return bComplete;
}

D2SaveFileHeaderStrc * __fastcall GetSaveGame(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xb55);
      exit(-1);
    }

    return pClient->pSaveGame;
}

uint32_t __fastcall GetSaveGameSize(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xb5f);
      exit(-1);
    }

    return pClient->nSaveOpenSize;
}

void __fastcall CopySafeBuffer(D2ClientStrc * pClient, void * pSaveBuffer, uint32_t nSaveSize) {
    D2SaveFileHeaderStrc* pNewSaveGame;
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xb69);
      exit(-1);
    }
    if (pClient->nSaveOpenSize != nSaveSize || pClient->pSaveGame) {
      if (pClient->pSaveGame) {
        D2_FREE_POOL_AT(pClient->pGame->pMemoryPool, pClient->pSaveGame, ".\\GAME\\Clients.cpp", 0xb6e);
      }

      pNewSaveGame = (D2SaveFileHeaderStrc*)D2_ALLOC_POOL_AT(pClient->pGame->pMemoryPool, nSaveSize, ".\\GAME\\Clients.cpp", 0xb70);
      pClient->pSaveGame = pNewSaveGame;
      pClient->nSaveOpenSize = nSaveSize;
    }

    memcpy(pClient->pSaveGame, pSaveBuffer, nSaveSize);
}

void __fastcall DeleteCurrentSave(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xb7d);
      exit(-1);
    }
    if (pClient->pSaveGame) {
      D2_FREE_POOL_AT(pClient->pGame->pMemoryPool, pClient->pSaveGame, ".\\GAME\\Clients.cpp", 0xb80);
      pClient->pSaveGame = 0;
    }

    pClient->fClientFlags &= -17;
    pClient->nSaveOpenSize = 0;
    pClient->nFileSize = 0;
    pClient->nSaveCurrentSize = 0;
}

void __fastcall ResetSaveTransferState(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xb91);
      exit(-1);
    }

    pClient->fClientFlags |= 0x10;
    pClient->nSaveCurrentSize = 5;
    pClient->nFileSize = 0;
}

BOOL __fastcall HasSaveData(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xb9e);
      exit(-1);
    }
    if (pClient->fClientFlags & 0x10 && pClient->pSaveGame) {
      return 1;
    }

    return 0;
}

void __fastcall SetFlags0x20(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xbaf);
      exit(-1);
    }

    pClient->fClientFlags |= 0x20;
}

uint32_t __fastcall GetSaveCompleteFlag(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xbba);
      exit(-1);
    }

    return (uint8_t)((uint8_t)pClient->fClientFlags >> 5) & 1;
}

D2ClientStrc * __fastcall GetFirstClientOfGame(::SGAMEDATA * pGame) {
    return pGame->pClient;
}

D2ClientStrc * __fastcall GetNext(D2ClientStrc * pClient) {
    return pClient->pNext;
}

void __fastcall SetGotkeyInfo(D2ClientStrc * pClient, int32_t nHotkey, uint16_t wSkillId, uint8_t byHand, int32_t nItemGUID) {
    if (!pClient) {
      return;
    }

    pClient->pHotKeys[nHotkey].wSkillId = wSkillId;
    pClient->pHotKeys[nHotkey].byHand = byHand;
    pClient->pHotKeys[nHotkey].nItemGUID = nItemGUID;
}

void __fastcall GetHotKey(D2ClientStrc * pClient, int32_t nHotKeyIndex, int * nSkillId, uint32_t * pSkillType, int * nItemGUID) {
    if (!pClient) {
      return;
    }

    *nSkillId = (int)pClient->pHotKeys[nHotKeyIndex].wSkillId;
    *pSkillType = (uint32_t)pClient->pHotKeys[nHotKeyIndex].byHand;
    *nItemGUID = pClient->pHotKeys[nHotKeyIndex].nItemGUID;
}

uint16_t __fastcall GetGuildFlags(D2ClientStrc * pClient) {
    return pClient->wGuildFlags;
}

void __fastcall SetGuildFlags(D2ClientStrc * pClient, short nGuildFlags) {
    pClient->wGuildFlags = nGuildFlags;
}

void __fastcall GetGuildTag(D2ClientStrc * pClient, char * pDest) {
    *(uint32_t*)pDest = *(uint32_t*)pClient->szGuildTag;
}

void __fastcall SetGuildTag(D2ClientStrc * pClient, char * szGuildTag) {
    *(uint32_t*)pClient->szGuildTag = *(uint32_t*)szGuildTag;
}

void __fastcall GetGuildName(D2ClientStrc * pClient, char * szGuildName) {
    char* pcSrc = pClient->szGuildName;
    strcpy(szGuildName, pcSrc);
}

void __fastcall SetGuildName(D2ClientStrc * pClient, char * szGuildName) {
    strcpy(pClient->szGuildName, szGuildName);
}

void __fastcall GetGuildInfo(D2ClientStrc * pClient, uint8_t * pGuildInfo1, uint8_t * pGuildInfo2, uint8_t * pGuildInfo3) {
    *pGuildInfo1 = pClient->nGuildInfo[0];
    *pGuildInfo2 = pClient->nGuildInfo[1];
    *pGuildInfo3 = pClient->nGuildInfo[2];
}

void __fastcall SetGuildInfo(D2ClientStrc * pClient, uint8_t byGuildInfo1, uint8_t byGuildInfo2, uint8_t byGuildInfo3) {
    pClient->nGuildInfo[0] = byGuildInfo1;
    pClient->nGuildInfo[1] = byGuildInfo2;
    pClient->nGuildInfo[2] = byGuildInfo3;
}

void __fastcall SetExperienceLoss(D2ClientStrc * pClient, int32_t nExpLoss) {
    if (nExpLoss < 0) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xc5e);
      exit(-1);
    }

    pClient->nExpLoss = nExpLoss;
}

int32_t __fastcall GetExperienceLoss(D2ClientStrc * pClient) {
    return pClient->nExpLoss;
}

BYTE __fastcall HasWeaponSwapped(D2ClientStrc * pClient) {
    return pClient->bWeaponSwap;
}

void __fastcall SetWeaponSwap(D2ClientStrc * pClient, uint8_t bWeaponSwapped) {
    pClient->bWeaponSwap = bWeaponSwapped;
}

void __fastcall PutPacketInQueueList(D2ClientStrc * pClient, D2PacketListStrc * pPacketList) {
    pPacketList->pNext = 0;
    if (!pClient->pPacketList) {
      pClient->pDispatchList = pPacketList;
    } else {
      pClient->pPacketList->pNext = pPacketList;
    }

    pClient->pPacketList = pPacketList;
}

void __fastcall SetPacketList(D2ClientStrc * pClient, D2PacketListStrc * pPacketList) {
    pPacketList->pNext = 0;
    if (!pClient->pDispatchList) {
      pPacketList->pNext = 0;
    } else {
      pClient->pPacketList = pPacketList;
    }

    pClient->pDispatchList = pPacketList;
}

D2PacketListStrc * __fastcall ClearDispatchList(D2ClientStrc * pClient) {
    D2PacketListStrc* pDispatchList = pClient->pDispatchList;
    if (pClient->pPacketList == pDispatchList) {
      pClient->pPacketList = 0;
      pClient->pDispatchList = 0;
    }
    if (pDispatchList) {
      pClient->pDispatchList = pDispatchList->pNext;
    }

    return pDispatchList;
}

D2PacketListStrc * __fastcall GetPacketList(D2ClientStrc * pClient) {
    return pClient->pPacketList;
}

D2PacketListStrc * __fastcall GetDispatchList(D2ClientStrc * pClient) {
    return pClient->pDispatchList;
}

void __fastcall GetAccountName(D2ClientStrc * pClient, char * szText) {
    Storm::Source::SSTR::SStrCopy(szText, pClient->szAccName, 0x32);
}

void __fastcall GetClientContainer(D2ClientStrc * pClient, uint32_t * pdwPlayerData) {
    *pdwPlayerData = pClient->dwPlayerData;
}

void __fastcall GetRealm(D2ClientStrc * pClient, uint32_t * pdwRealm) {
    *pdwRealm = pClient->pRealm;
}

void __fastcall SetRealm(D2ClientStrc * pClient, uint32_t dwRealm) {
    pClient->pRealm = dwRealm;
}

static_assert(sizeof(D2PlayerBasicsData) == 0x1C, "D2PlayerBasicsData: SendLifeManaStaminaLocationUpdate reads 0x1C bytes");

D2PlayerBasicsData * __fastcall GetPlayerBasicsData(D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xd10);
      exit(-1);
    }

    return &pClient->tPlayerBasics;
}

using ::D2Common::Units::GetTypeInline;

void __fastcall RecordSyncWarpTimestamp(::SGAMEDATA * pGame, D2UnitStrc * pUnit) {
    if (GetTypeInline(pUnit) != UNIT_PLAYER) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xd1b);
      exit(-1);
    }

    D2ClientStrc* pClient = UNIT::SUnit::UnitGetClient(pUnit, ".\\GAME\\Clients.cpp", 0xd1d);
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xd1e);
      exit(-1);
    }

    for (int i = 0; i < (int)_countof(pClient->dwLastWarpFrame); i++) {
      if (!pClient->dwLastWarpFrame[i] || (uint32_t)(pGame->dwGameFrame - pClient->dwLastWarpFrame[i]) > 0x8ca) {
        pClient->dwLastWarpFrame[i] = pGame->dwGameFrame;
        return;
      }
    }
}

BOOL __fastcall CheckSyncWarpRateExceeded(::SGAMEDATA * pGame, D2UnitStrc * pUnit) {
    if (GetTypeInline(pUnit) != UNIT_PLAYER) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xd2d);
      exit(-1);
    }

    D2ClientStrc* pClient = UNIT::SUnit::UnitGetClient(pUnit, ".\\GAME\\Clients.cpp", 0xd2f);
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xd30);
      exit(-1);
    }

    for (int i = 0; i < (int)_countof(pClient->dwLastWarpFrame); i++) {
      if (!pClient->dwLastWarpFrame[i] || (uint32_t)(pGame->dwGameFrame - pClient->dwLastWarpFrame[i]) > 0x8ca) {
        return 0;
      }
    }

    return 1;
}

// Places player unit into the game world (state 3→waiting rooms). Spawns unit at town coordinates (or
// provided room), sends ReassignPlayer packet, loads corpses from inventory (resurrects mercs or places
// corpse objects), restores iron golem from save if present. Core of server-side join flow after character
// load.
void __fastcall PlacePlayerInRoom(D2ClientStrc * pClient, D2UnitStrc * pUnit, ::SGAMEDATA * pGame, D2RoomStrc * pRoom, int32_t nXArg, int32_t nYArg) {
    if (!pGame || !pUnit || !pClient) {
      return;
    }

    const uint8_t bActNo = GetAct(pClient);
    int32_t nSpawnX;
    int32_t nSpawnY;
    if (!pRoom) {
      const eD2LevelId eTownLevelId = (eD2LevelId)D2Common::DUNGEON::Dungeon::GetTownLevelIdFromAct(pGame->pAct[bActNo]);
      pRoom = D2Common::DUNGEON::Dungeon::SpawnUnit(pGame->pAct[bActNo], eTownLevelId, 0, &nSpawnX, &nSpawnY, D2Common::Units::GetUnitSizeX(pUnit));
      if (!pRoom) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x1a1);
        exit(-1);
      }

      D2DrlgRoomCoordsStrc sRoomCoords;
      D2Common::DUNGEON::Dungeon::DrlgRoomGetRoomCoordinates(pRoom, &sRoomCoords);
      SCmd::SendMapReveal(pClient, D2Common::DUNGEON::Dungeon::DrlgRoomGetLevelIdFromRoom(pRoom), (uint16_t)sRoomCoords.sTileRect.left, (uint16_t)sRoomCoords.sTileRect.top);
    } else {
      nSpawnX = nXArg;
      nSpawnY = nYArg;
    }

    SetRoom(pClient, pRoom);
    UNIT::SUnit::PlaceUnitInRoom(pUnit, nSpawnX, nSpawnY, pGame, pRoom, 0);
    pClient->fClientFlags &= -2;
    const uint32_t nUnitGUID = UnitGetId(pUnit);
    const eD2UnitType eUnitType = pUnit ? UnitGetType(pUnit) : UNIT_COUNT;
    SCmd::SendWarpXY(pClient, '\x15', eUnitType, nUnitGUID, (uint16_t)nSpawnX, (uint16_t)nSpawnY, '\x01');
    SCmd::SendLoadMonsterCof(pClient, pGame->dwMonSeed);

    D2CorpseStrc* pCorpse = D2Common::INVENTORY::Inventory::GetCorpse(pUnit->pInventory);
    while (pCorpse) {
      const uint32_t dwCorpseGUID = D2Common::INVENTORY::Inventory::RoomCorpseGetGUID(pCorpse);
      if (D2Common::INVENTORY::Inventory::CorpseGetData(pCorpse) == UNIT_PLAYER) {
        const uint16_t wMercName = (uint16_t)D2Common::INVENTORY::Inventory::CorpseGetMercClassId(pCorpse);
        pCorpse = D2Common::INVENTORY::Inventory::GetNextCorpse(pCorpse);
        D2Common::INVENTORY::Inventory::RemoveCorpse(pUnit->pInventory, dwCorpseGUID, 0);
        if (dwCorpseGUID && wMercName) {
          UNIT::SUNITNPC::CreateMerc(pGame, pUnit, wMercName, dwCorpseGUID, 0xffff, 0, 0);
        }
      } else {
        D2UnitStrc* pCorpsePlayer = UNIT::SUnit::FindUnitFromTable(pGame, UNIT_PLAYER, dwCorpseGUID);
        if (pCorpsePlayer) {
          const eD2LevelId eLevelId = D2Common::DUNGEON::Dungeon::GetTownLevelIdFromActNo(bActNo);
          int32_t nCorpseX = 0;
          int32_t nCorpseY = 0;
          D2RoomStrc* pCorpseRoom = D2Common::DUNGEON::Dungeon::SpawnUnit(pGame->pAct[bActNo], eLevelId, 0, &nCorpseX, &nCorpseY, D2Common::Units::GetUnitSizeX(pCorpsePlayer));
          POINT ptCorpsePos;
          ptCorpsePos.x = nCorpseX;
          ptCorpsePos.y = nCorpseY;
          PLAYER::Player::PlaceCorpse(pGame, pCorpseRoom, dwCorpseGUID, &ptCorpsePos);
        }

        pCorpse = D2Common::INVENTORY::Inventory::GetNextCorpse(pCorpse);
      }
    }

    UNIT::SUNITNPC::UpdateHirelingPosition(pGame, pUnit);
    const uint32_t dwGolemGUID = pClient->dwGolemGUID;
    if (dwGolemGUID && dwGolemGUID != -1) {
      D2UnitStrc* pGolemItem = UNIT::SUnit::FindUnitFromTable(pGame, UNIT_ITEM, dwGolemGUID);
      if (pGolemItem) {
        D2SkillStrc* pSkill = D2Common::Skills::GetSkillByEnum(pUnit, SKILL_IronGolem);
        if (pSkill) {
          const int32_t nSkillLevel = D2Common::Skills::GetSkillLevel(pUnit, pSkill, 1);
          D2Common::Units::SetXForStaticUnit(pGolemItem, D2Common::Units::GetXPosFromDynamicPathUnit(pUnit));
          D2Common::Units::SetYForStaticUnit(pGolemItem, D2Common::Units::GetYPosFromDynamicPathUnit(pUnit));
          D2Common::Units::SetTargetUnitForDynamicUnit(pUnit, pGolemItem);
          SKILLS::SkillsServer::SpawnMissileFunc(pGame, pUnit, SKILL_IronGolem, nSkillLevel, 1, 0, 0);
        }
      }

      pClient->dwGolemGUID = -1;
    }
}

// A player refused after its unit was made leaves with the unit. The original game only forgets it: the unit
// and its items stay in the game pointing at a client that is freed next, and the game reads that client when
// it frees the items. A character file picks the refusal (its flags, or a fault after its items), so this is
// the sender's to trigger. Nothing is saved.
static void sDiscardRefusedPlayer(::SGAMEDATA * pGame, D2ClientStrc * pClient) {
    PLAYER::StashPages::OnClientRemoved(pClient);
    PLAYER::AutoGold::OnClientRemoved(pClient);
    TerrorZones::OnClientRemoved(pClient);
    D2UnitStrc* pUnit = pClient->pPlayer;
    if (pUnit) {
      UNIT::Party::RemoveUnitFromParty(pGame, pUnit);
      PLAYER::PlayerPets::FreePets(pGame, pUnit);
      UNIT::sunitproxy::OnClientRemoved(pGame, pUnit);
      Quests::QUESTS::OnPlayerDisconnect(pGame, pUnit);
      PLAYER::PlayerTrade::PlrTradeAbortTrade(pGame, pUnit);
      D2RoomStrc* pRoom = D2Common::Units::UnitGetRoom(pUnit);
      if (pRoom) {
        D2Common::DUNGEON::Dungeon::AllocDrlgDelete(pRoom, UnitGetType(pUnit), UnitGetId(pUnit));
      }

      UNIT::SUnit::FreeServerUnit(pGame, pUnit);
    }

    pClient->pPlayer = 0;
}

// Main client join handler: validates expansion/hardcore compatibility, loads or creates player unit, sends
// handshake packet (0x0B), portal flags (0x5F), stats, items, hotkeys, selected skills (left/right),
// life/mana/stamina. Computes A5Q3 resist bonuses if expansion. Returns error code on validation failure
// (kicks client). State 1→loading character data.
int32_t __fastcall LoadCharacterAndSendGameData(D2ClientStrc * pClient, ::SGAMEDATA * pGame, int32_t bLoadFromSave, D2RoomStrc * pRoom, uint32_t nX, uint32_t nY) {
    eD2ArenaFlags eArenaFlags;
    eD2ArenaFlags eArenaFlagsCheck;
    uint32_t uPortalFlags;
    D2UnitDataPlayerStrc* pPlayerData;
    int32_t byUnitType;
    int nHotkeyIdx;
    D2ClientHotKeyStrc* pHotKey;
    D2UnitStrc* pPlayerUnit_lcl;
    char* szErrorName;
    uint16_t wCharFlags;
    short int wSkillId;
    D2UnitStrc* pPlayerUnitOut = 0;
    if (!pGame) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x23f);
      exit(-1);
    } else {
      int32_t bLoadError;
      if (!pClient) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x242);
        exit(-1);
      }

      pClient->fClientFlags |= 1;
      if (!pGame->bExpansion && pClient->nClass >= 5) {
        szErrorName = "nError";
        Fog::Src::LogManager::TraceToModuleLog("", "[PLAYER CREATE]  ClientAddPlayerToGame()  Error Creating:%s  Error:%d=%s", GetCharName(pClient), 0x18, szErrorName);
        sDiscardRefusedPlayer(pGame, pClient);
        return 0x18;
      }

      bLoadError = PLAYER::PlayerSave::LoadOrCreatePlayerUnit(pGame, pClient, pClient->szCharName, bLoadFromSave, &pPlayerUnitOut, pRoom, nX, nY);
      if (bLoadError) {
        szErrorName = "nError";
        Fog::Src::LogManager::TraceToModuleLog("", "[PLAYER LOAD]  ClientAddPlayerToGame()  Error Loading:%s  Error:%d=%s", GetCharName(pClient), bLoadError, szErrorName);
        sDiscardRefusedPlayer(pGame, pClient);
        return bLoadError;
      }

      wCharFlags = pClient->nCharacterStatus;
      if (wCharFlags & 0x20) {
        if (!pGame->bExpansion) {
          sDiscardRefusedPlayer(pGame, pClient);
          return 0x18;
        }
      } else {
        if (pGame->bExpansion) {
          sDiscardRefusedPlayer(pGame, pClient);
          return 0x17;
        }
      }
      if (wCharFlags & 4) {
        if (wCharFlags & 8) {
          sDiscardRefusedPlayer(pGame, pClient);
          return 0x15;
        }

        eArenaFlags = Arena::GetFlags(pGame);
        if (!(eArenaFlags & ARENAFLAG_Hardcore)) {
          sDiscardRefusedPlayer(pGame, pClient);
          return 0x14;
        }
      } else {
        eArenaFlagsCheck = Arena::GetFlags(pGame);
        if (eArenaFlagsCheck & ARENAFLAG_Hardcore) {
          sDiscardRefusedPlayer(pGame, pClient);
          return 0x13;
        }
      }

      sSendHandshakePacket0x0B(pClient, pPlayerUnitOut);
      uPortalFlags = D2Common::Units::GetPlayerPortalFlags(pPlayerUnitOut);
      SCmd::SendPortalFlags(pClient, '_', uPortalFlags);
      D2Common::Stats::StatsEx::IterateChangedStats(pPlayerUnitOut, pPlayerUnitOut, PLAYER::PlayerMsg::SendAttributeUpdate);
      pPlayerUnit_lcl = pPlayerUnitOut;
      uPortalFlags = D2Common::Units::CheckFlagWithMask(pPlayerUnitOut, 1);
      if (uPortalFlags) {
        UNIT::SendUpdatedItemsToClient(pGame, pPlayerUnit_lcl, pClient, nullptr);
        if (pPlayerUnitOut) {
          pPlayerUnitOut->eUnitFlagsEx |= 0x200000;
        }
      }

      nHotkeyIdx = 0;
      pHotKey = pClient->pHotKeys;
      do {
        wSkillId = pHotKey->wSkillId;
        if (wSkillId >= 0 && (int)wSkillId < D2Common::ITEMS::Items::sgptDataTable->nTxtSkillsCount) {
          SCmd::SendSyncHotkeys(pClient, (uint8_t)nHotkeyIdx, (int)wSkillId, (uint32_t)pHotKey->byHand, pHotKey->nItemGUID);
        }

        nHotkeyIdx++;
        pHotKey++;
      } while (nHotkeyIdx < 0x10);

      pPlayerData = D2Common::Units::GetPlayerData(pPlayerUnitOut);
      if (pPlayerData) {
        uPortalFlags = !pPlayerUnitOut ? -1 : UnitGetId(pPlayerUnitOut);
        byUnitType = !pPlayerUnitOut ? '\x06' : UnitGetType(pPlayerUnitOut);

        SCmd::SendSetSkill(pClient, byUnitType, uPortalFlags, '\x01', (short int)pPlayerData->eLeftSkillId, pPlayerData->nLeftSkillOwnerGUID);
        uPortalFlags = !pPlayerUnitOut ? -1 : UnitGetId(pPlayerUnitOut);
        byUnitType = !pPlayerUnitOut ? '\x06' : UnitGetType(pPlayerUnitOut);

        SCmd::SendSetSkill(pClient, byUnitType, uPortalFlags, '\0', (short int)pPlayerData->eRightSkillId, pPlayerData->nRightSkillOwnerGUID);
      }

      D2Common::Stats::StatsEx::IterateChangedStats(pPlayerUnitOut, pPlayerUnitOut, PLAYER::PlayerMsg::SendAttributeUpdate);
      PLAYER::PlayerMsg::SendLifeManaStaminaLocationUpdate(pPlayerUnitOut, pPlayerUnitOut, 1);
      UNIT::ProcessInventoryUpdates(pGame, pPlayerUnitOut);
      if (pGame->bExpansion) {
        Quests::QUESTS::A5Q3::CalcBonusResistances(pGame, pPlayerUnitOut);
      }

      return 0;
    }
}

// Allocates and initializes D2ClientStrc (1304 bytes). Sets client ID, 180-second timeout, class (arena
// template override), char/account names, language. Initializes 16 hotkey slots to -1, zeroes packet lists.
// Inserts into game's client linked list and two hash tables (by ID and name). Max D2_MAX_PLAYERS (8) clients
// per game. Returns new client or null if full.
D2ClientStrc * __fastcall CreateClient(::SGAMEDATA * pGame, uint32_t nClientId, uint8_t nClass, char * pCharName, char * szAccountName, uint32_t dwPlayerData, uint8_t nLanguageId, uint32_t dwUnused1, uint32_t dwUnused2) {
    D2ClientStrc* pClient;
    DWORD dwTick;
    uint32_t bIsArenaMode;
    uint32_t nArenaClass;
    int nHotkeyIdx;
    if (gQServerClientTablesInitialized && pGame && pGame->nClientsCount < D2_MAX_PLAYERS) {
      uint16_t wNameHash;
      pClient = D2_NEW_POOL_AT(pGame->pMemoryPool, D2ClientStrc, ".\\GAME\\Clients.cpp", 0x347);
      memset(pClient, 0, sizeof(*pClient));
      pClient->nClientNo = nClientId;
      dwTick = GetTickCount();
      pClient->dwTimeOut = dwTick + 180000;
      pClient->pGame = pGame;
      bIsArenaMode = Arena::IsArenaMode(pGame);
      if (bIsArenaMode) {
        pClient->nCharTemplate = nClass;
        nArenaClass = Arena::GetTemplate(pGame);
        nArenaClass = D2Common::DATATBLS::ArenaTbls::GetClassFromCharTemplateTxt((uint32_t)nClass, nArenaClass);
        pClient->nClass = (uint8_t)nArenaClass;
      } else {
        pClient->nClass = nClass;
      }

      Storm::Source::SSTR::SStrCopy(pClient->szCharName, pCharName, 0x7fffffff);
      Storm::Source::SSTR::SStrCopy(pClient->szAccName, szAccountName, 0x7fffffff);
      pClient->dwPlayerData = dwPlayerData;
      pClient->pRealm = 0;
      pClient->dwLangId = (uint32_t)nLanguageId;
      pClient->ConnectionState = 0;
      pClient->pDispatchList = 0;
      pClient->pPacketList = 0;
      pClient->pEmpty = 0;
      for (nHotkeyIdx = 0; nHotkeyIdx < (int)(sizeof(pClient->pHotKeys) / sizeof(pClient->pHotKeys[0])); nHotkeyIdx++) {
        pClient->pHotKeys[nHotkeyIdx].wSkillId = -1;
        pClient->pHotKeys[nHotkeyIdx].byHand = 0;
        pClient->pHotKeys[nHotkeyIdx].nItemGUID = -1;
      }

      pClient->pNext = pGame->pClient;
      pGame->pClient = pClient;
      int nBucket = nClientId & 0xff;
      EnterCriticalSection(&gQServerClientByIdCs);
      pClient->pServerNext = QServerClientBucketById[nBucket];
      QServerClientBucketById[nBucket] = pClient;
      LeaveCriticalSection(&gQServerClientByIdCs);
      wNameHash = Fog::SMem::HashForName(pCharName);
      nBucket = wNameHash & 0xff;
      EnterCriticalSection(&gQServerClientByNameCs);
      pClient->pNextInListByName = QServerClientBucketByName[nBucket];
      QServerClientBucketByName[nBucket] = pClient;
      LeaveCriticalSection(&gQServerClientByNameCs);
      pGame->nClientsCount++;
      return pClient;
    }

    return nullptr;
}

// The realm character preview record that follows the 14-bit version word.
#pragma pack(push, 1)
struct D2CharPreviewRecordStrc {
    uint8_t aComponents[0xb]; // per-component gfx, 0xff = none
    uint8_t nClass; // class id + 1
    uint8_t aComponentColors[0xb]; // per-component colour, 0xff = none
    uint8_t nLevel;
    uint8_t aCharStatus[2]; // encoded 14-bit character status
    uint8_t aGuildFlags[2]; // encoded 14-bit guild flags
    uint8_t nGuildInfo[3]; // 0 stored as 0xff
    uint32_t dwGuildTag;
};
#pragma pack(pop)
static_assert(sizeof(D2CharPreviewRecordStrc) == 0x23, "D2CharPreviewRecordStrc is 0x23 bytes");

// Serializes a client's character header/appearance block into the save/wire buffer pPreview (used in the
// player save & "exit game" cleanup path). Writes a 0x0E length tag, then the player's level, two
// SaveCharAppearance blobs (head+body, 0xFF-padded), class code (nClassId+1, wrapped), a level byte, char
// status (sets the death-flag bit 8 when dead and bit 4 set), guild flags, 3 guild-info bytes (0->0xFF), and
// the 4-byte guild tag. Returns (in the guarded value) the buffer pointer when the record is invalid (bad
// level/class/status or wrong length), having zeroed the first byte; otherwise null.
void __fastcall FillCharacterPreviewInfo(D2ClientStrc * pClient, uint8_t * pPreview) {
    Fog::Save::WriteEncodedInt14Bit(pPreview, 0xe);
    D2CharPreviewRecordStrc* pRecord = (D2CharPreviewRecordStrc*)(pPreview + 2);
    D2UnitStrc* pUnit = ClientGetControlUnit(pClient, 0);
    if (pUnit) {
      char aColors[16];
      char aComponents[16];
      char aGfx[16];
      const uint8_t nLevel = (uint8_t)D2Common::Stats::StatsEx::StatsGetCurrentStat(pUnit, UNITSTAT_level, 0);
      const uint32_t nClassId = UnitGetClass(pUnit);

      memset(aComponents, 0xff, sizeof(aComponents));
      D2Common::INVENTORY::Inventory::SaveCharAppearance(pUnit, aComponents, aGfx);
      Storm::Source::SMem::SMemCopy(pRecord->aComponents, aComponents, sizeof(pRecord->aComponents));
      pRecord->nClass = (uint8_t)nClassId < 7 ? (uint8_t)nClassId + 1 : 1;

      memset(aColors, 0xff, sizeof(aColors));
      D2Common::INVENTORY::Inventory::SaveCharAppearance(pUnit, aGfx, aColors);
      for (int i = 0; i < (int)_countof(aColors); ++i) {
        if (!aColors[i]) {
          aColors[i] = -1;
        }
      }
      Storm::Source::SMem::SMemCopy(pRecord->aComponentColors, aColors, sizeof(pRecord->aComponentColors));

      const uint8_t nLevelIndex = nLevel - 1;
      pRecord->nLevel = nLevelIndex <= 0x62 ? nLevel : 1;

      const uint32_t eMode = UnitGetMode(pUnit);
      const uint16_t wCharStatus = pClient->nCharacterStatus;
      uint32_t nCharStatus = wCharStatus;
      if ((eMode == eD2PlayerAnimMode_ns::Dead || eMode == Death) && (wCharStatus & 4)) {
        nCharStatus |= 8;
      } else {
        nCharStatus &= 0xfff7;
      }
      Fog::Save::WriteEncodedInt14Bit(pRecord->aCharStatus, nCharStatus);
      Fog::Save::WriteEncodedInt14Bit(pRecord->aGuildFlags, pClient->wGuildFlags);

      uint8_t nGuildInfo0 = pClient->nGuildInfo[0];
      uint8_t nGuildInfo1 = pClient->nGuildInfo[1];
      uint8_t nGuildInfo2 = pClient->nGuildInfo[2];
      if (!nGuildInfo0) {
        nGuildInfo0 = 0xff;
      }
      if (!nGuildInfo1) {
        nGuildInfo1 = 0xff;
      }
      if (!nGuildInfo2) {
        nGuildInfo2 = 0xff;
      }
      pRecord->nGuildInfo[0] = nGuildInfo0;
      pRecord->nGuildInfo[1] = nGuildInfo1;
      pRecord->nGuildInfo[2] = nGuildInfo2;
      pRecord->dwGuildTag = *(uint32_t*)pClient->szGuildTag;

      const BOOL bBadLevel = nLevelIndex > 0x62;
      const BOOL bBadClass = (uint8_t)nClassId >= 7;
      const BOOL bBadStatus = (nCharStatus & 1) || (nCharStatus & 2) || (nCharStatus & 0x10);
      const BOOL bBadLength = Storm::Source::SSTR::SStrLen((char*)pPreview) != 0x21;
      if (bBadLevel || bBadClass || bBadStatus || bBadLength) {
        *pPreview = 0;
      }
    }
}

// Removes client from game and cleans up all resources. Optionally saves player (bSavePlayer), removes from
// hash tables (by ID and name), broadcasts 0x5A PlayerLeave event, frees player unit and pets, notifies
// quests, frees memory pools. Called on disconnect, timeout, or kick.
void __fastcall CleanUpClient(::SGAMEDATA * pGame, uint32_t nClientId, int32_t bSavePlayer) {
    void* hClientId = (void*)(uintptr_t)nClientId;
    if (!pGame) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x49f);
      exit(-1);
    }

    D2ClientStrc* pClient = GetClientFromGmeByClientId(pGame, (int)(intptr_t)hClientId);
    if (pClient) {
      FillCharacterPreviewInfo(pClient, (uint8_t*)&pClient->nStartSkill);
    }
    if (bSavePlayer == 1) {
      Server::SavePlayerOnCleanUp(GetClientFromGmeByClientId(pGame, (int)(intptr_t)hClientId), pGame);
    }

    char szCharName[16];
    szCharName[0] = '\0';
    const int nIdBucket = (int)(intptr_t)hClientId & 0xff;
    if (gQServerClientTablesInitialized) {
      EnterCriticalSection(&gQServerClientByIdCs);
      D2ClientStrc* pBucketClient = QServerClientBucketById[nIdBucket];
      if (pBucketClient) {
        if (pBucketClient->nClientNo == (int)(intptr_t)hClientId) {
          strcpy(szCharName, pBucketClient->szCharName);
          QServerClientBucketById[nIdBucket] = pBucketClient->pServerNext;
        } else {
          D2ClientStrc* pPrevious = QServerClientBucketById[nIdBucket];
          while (pPrevious->pServerNext->nClientNo != (int)(intptr_t)hClientId) {
            pPrevious = pPrevious->pServerNext;
          }
          if (!pPrevious->pServerNext) {
            Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x4ef);
            exit(-1);
          }
          strcpy(szCharName, pPrevious->pServerNext->szCharName);
          pPrevious->pServerNext = pPrevious->pServerNext->pServerNext;
        }
      }
      LeaveCriticalSection(&gQServerClientByIdCs);
    }

    pClient = nullptr;
    D2ClientStrc* pCurrent = pGame->pClient;
    if (pCurrent) {
      if (pCurrent->nClientNo == (int)(intptr_t)hClientId) {
        pClient = pCurrent;
        pGame->pClient = pCurrent->pNext;
      } else {
        while (pCurrent->pNext && pCurrent->pNext->nClientNo != (int)(intptr_t)hClientId) {
          pCurrent = pCurrent->pNext;
        }
        if (pCurrent->pNext) {
          pClient = pCurrent->pNext;
          pCurrent->pNext = pClient->pNext;
        }
      }
    }

    // The record leaves the name list by its address, not by its name. With two
    // records of one name, removal by name takes the other one and leaves the freed one linked.
    if (gQServerClientTablesInitialized && pClient) {
      const int nNameBucket = Fog::SMem::HashForName(pClient->szCharName) & 0xff;
      EnterCriticalSection(&gQServerClientByNameCs);
      for (D2ClientStrc** ppLink = &QServerClientBucketByName[nNameBucket]; *ppLink; ppLink = &(*ppLink)->pNextInListByName) {
        if (*ppLink == pClient) {
          *ppLink = pClient->pNextInListByName;
          break;
        }
      }
      LeaveCriticalSection(&gQServerClientByNameCs);
    }

    if (!pClient) {
      return;
    }

    Server::BroadcastPlayerLeave(pGame, pClient);
    D2UnitStrc* pUnit = ClientGetControlUnit(pClient, 0);
    if (pUnit) {
      const int64_t nExperience = D2Common::Stats::StatsEx::GetUnitStat(pUnit, UNITSTAT_experience, 0);
      const int nClassId = UnitGetClass(pUnit);
      const int nLevel = (uint16_t)D2Common::Stats::StatsEx::GetUnitStat(pUnit, UNITSTAT_level, 0);
      UNIT::Party::RemoveUnitFromParty(pGame, pUnit);
      PLAYER::PlayerPets::FreePets(pGame, pUnit);
      UNIT::sunitproxy::OnClientRemoved(pGame, pUnit);
      Quests::QUESTS::OnPlayerDisconnect(pGame, pUnit);
      PLAYER::PlayerTrade::PlrTradeAbortTrade(pGame, pUnit);
      D2RoomStrc* pRoom = D2Common::Units::UnitGetRoom(pUnit);
      if (pRoom) {
        D2Common::DUNGEON::Dungeon::AllocDrlgDelete(pRoom, !pUnit ? UNIT_COUNT : UnitGetType(pUnit), !pUnit ? (uint32_t)-1 : UnitGetId(pUnit));
      }

      UNIT::SUnit::FreeServerUnit(pClient->pGame, pUnit);
      D2Common::DUNGEON::Dungeon::DrlgRoomSwapRoomDataForRoomEx(pRoom, nullptr);
      D2Common::DUNGEON::Dungeon::DrlgRoomSwapActiveRoomExBetweenLevels(pRoom, nullptr);
      if (BattleNetServerService) {
        if (IsBadCodePtr((FARPROC)BattleNetServerService->fpLeaveGame)) {
          Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x5a6);
          exit(-1);
        }
        if (BattleNetServerService->fpLeaveGame) {
          BattleNetServerService->fpLeaveGame(&pClient->pRealm, (int)pGame->nServerToken, nClassId, nLevel, (int)nExperience, (int)(nExperience >> 32), (int)pClient->nCharacterStatus, pClient->szCharName, (uint8_t*)&pClient->nStartSkill, pClient->dwSave, 0, 0, pClient->szAccName, pClient->dwPlayerData, 0, 0, 0, 0, 0, (uint8_t*)&pClient->ftFileTime);
        }
      }
    } else if (BattleNetServerService) {
      *(uint8_t*)&pClient->nStartSkill = 0;
      if (IsBadCodePtr((FARPROC)BattleNetServerService->fpLeaveGame)) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x5ce);
        exit(-1);
      }
      if (BattleNetServerService->fpLeaveGame) {
        BattleNetServerService->fpLeaveGame(&pClient->pRealm, (int)pGame->nServerToken, 0, 0, 0, 0, 0, pClient->szCharName, (uint8_t*)&pClient->nStartSkill, pClient->dwSave, 0, 0, pClient->szAccName, pClient->dwPlayerData, 0, 0, 0, 0, 0, (uint8_t*)&pClient->ftFileTime);
      }
    }

    if (pClient->pRoom) {
      Level::RemoveFromAdjacentRooms(pClient->pRoom, pClient);
    }
    if (pClient->pSaveGame) {
      D2_FREE_POOL_AT(pClient->pGame->pMemoryPool, pClient->pSaveGame, ".\\GAME\\Clients.cpp", 0x5f5);
      pClient->pSaveGame = 0;
    }

    while (pClient->pEmpty) {
      D2PacketListStrc* pPacketList = pClient->pEmpty;
      pClient->pEmpty = pPacketList->pNext;
      D2_FREE_POOL_AT(nullptr, pPacketList, ".\\GAME\\Clients.cpp", 0x605);
    }

    PLAYER::StashPages::OnClientRemoved(pClient);
    PLAYER::AutoGold::OnClientRemoved(pClient);
    TerrorZones::OnClientRemoved(pClient);
    D2_FREE_POOL_AT(pClient->pGame->pMemoryPool, pClient, ".\\GAME\\Clients.cpp", 0x608);
    pGame->nClientsCount--;
}

// When fClientFlags bit 1 is set, looks up the unit (nAttachedUnitType, dwAttachedUnitGUID). Returns it if
// IsUnitNearClient, otherwise clears the bit and returns NULL. Halts on a NULL client.
D2UnitStrc * __fastcall GetAttachedUnit(::SGAMEDATA * pGame, D2ClientStrc * pClient) {
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x7b9);
      exit(-1);
    }
    if (!(pClient->fClientFlags & 2)) {
      return nullptr;
    }

    D2UnitStrc* pUnit = UNIT::SUnit::FindUnitFromTable(pGame, pClient->nAttachedUnitType, pClient->dwAttachedUnitGUID);
    if (pUnit) {
      if (IsUnitNearClient(pUnit, pClient)) {
        return pUnit;
      }

      pUnit = nullptr;
    }

    pClient->fClientFlags &= -3;
    return pUnit;
}

// Dead code / unused client join path. Sets pClient->nClass to nClass, resolves the player unit and its spawn
// coords, then deletes the existing unit from the room (AllocDrlgDelete + FreeServerUnit) and reloads it from
// scratch via LoadCharacterAndSendGameData + PlacePlayerInRoom. Clears the lowest fClientFlags bit and fires
// sOnClientRoomChange if the room changed. Halts with an internal error if pClient is null. Not referenced by
// any active join flow.
void __fastcall ClientJoinGame(D2ClientStrc * pClient, int nClass) {
    D2RoomStrc* pRoom;
    uint32_t nSpawnX;
    uint32_t nSpawnY;
    eD2UnitType eUnitType;
    int nOldUnitGUID;
    ::SGAMEDATA* pGame;
    if (!pClient) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x952);
      exit(-1);
    }

    D2UnitStrc* pUnit;
    pClient->nClass = (uint8_t)nClass;
    pUnit = ClientGetControlUnit(pClient, 0);
    pRoom = D2Common::Units::UnitGetRoom(pUnit);
    pClient->nClass = (uint8_t)nClass;
    eUnitType = UnitGetType(pUnit);
    if (eUnitType == UNIT_OBJECT || (int)eUnitType > 3 && (int)eUnitType <= 5) {
      nSpawnX = pUnit->pPath.pStaticPath->nPosX;
    } else if (pUnit->pPath.pDynamicPath) {
      nSpawnX = D2Common::PATH::DynamicPath::GetXPos(pUnit->pPath.pDynamicPath);
    } else {
      nSpawnX = 0;
    }

    eUnitType = UnitGetType(pUnit);
    if (eUnitType == UNIT_OBJECT || (int)eUnitType > 3 && (int)eUnitType <= 5) {
      nSpawnY = pUnit->pPath.pStaticPath->nPosY;
    } else if (pUnit->pPath.pDynamicPath) {
      nSpawnY = D2Common::PATH::DynamicPath::GetYPos(pUnit->pPath.pDynamicPath);
    } else {
      nSpawnY = 0;
    }

    nOldUnitGUID = UnitGetId(pUnit);
    eUnitType = UnitGetType(pUnit);
    pGame = pClient->pGame;
    D2Common::DUNGEON::Dungeon::AllocDrlgDelete(D2Common::Units::UnitGetRoom(pUnit), eUnitType, nOldUnitGUID);
    UNIT::SUnit::FreeServerUnit(pGame, pUnit);
    LoadCharacterAndSendGameData(pClient, pGame, 0, pRoom, nSpawnX, nSpawnY);
    PlacePlayerInRoom(pClient, pClient->pPlayer, pGame, pRoom, nSpawnX, nSpawnY);
    pClient->fClientFlags &= -2;
    if (pRoom != pClient->pRoom) {
      sOnClientRoomChange(pRoom, pClient);
    }

    pClient->pRoom = pRoom;
    return;
}

using ::D2Common::Units::GetTypeInline;
void __fastcall ClientJoinGame2(::SGAMEDATA * pGame, D2ClientStrc * pClient, uint8_t bActNo) {
    D2UnitStrc* pUnit = ClientGetControlUnit(pClient, 0);
    D2RoomStrc* pRoom = D2Common::Units::UnitGetRoom(pUnit);
    pClient->nClass = bActNo;
    int nSpawnX = D2Common::Units::GetXPosFromDynamicPathUnitInline(pUnit);
    int nSpawnY = D2Common::Units::GetYPosFromDynamicPathUnitInline(pUnit);
    D2Common::DUNGEON::Dungeon::AllocDrlgDelete(D2Common::Units::UnitGetRoom(pUnit), GetTypeInline(pUnit), GetGUIDInline(pUnit));
    UNIT::SUnit::FreeServerUnit(pGame, pUnit);
    LoadCharacterAndSendGameData(pClient, pGame, 0, pRoom, nSpawnX, nSpawnY);
    PlacePlayerInRoom(pClient, pClient->pPlayer, pGame, pRoom, nSpawnX, nSpawnY);
}

void __fastcall FreePendingDrlgDeletes(::SGAMEDATA * pGame) {
    D2RoomStrc* pRoom;
    D2DrlgActStrc** ppAct = pGame->pAct;
    int nActsLeft = 5;
    do {
      D2DrlgActStrc* pDrlgAct;
      pDrlgAct = *ppAct;
      if (pDrlgAct && pDrlgAct->bDrlgDeleteIsSet) {
        for (pRoom = D2Common::DUNGEON::Dungeon::DrlgRoomGetRoomFromAct(pDrlgAct); pRoom; pRoom = pRoom->pDrlgRoomNext) {
          D2Common::DUNGEON::Dungeon::DrlgRoomFreeDrlgDelete(pRoom);
        }

        pDrlgAct->bDrlgDeleteIsSet = 0;
      }

      ppAct++;
      nActsLeft--;
    } while (nActsLeft);
}

// Clears a player's or monster's target when it is pUnit.
static inline void ClearTargetIfMatch(::SGAMEDATA * pGame, D2UnitStrc * pRoomUnit, D2UnitStrc * pUnit) {
    switch (D2Common::Units::GetTypeInline(pRoomUnit)) {
      case UNIT_PLAYER:
        {
          PLAYER::Player::ClearTargetIfMatch(pGame, pRoomUnit, pUnit);
          break;
        }
      case UNIT_MONSTER:
        {
          Monster::ClearTargetIfMatch(pGame, pRoomUnit, pUnit);
          break;
        }
    }
}

void __fastcall MovementUpdateForClient(::SGAMEDATA * pGame, D2RoomStrc * * ppRoom, D2UnitStrc * pUnit) {
    D2UnitStrc* pRoomUnit;
    if (!ppRoom) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x131);
      exit(-1);
    }

    for (pRoomUnit = ((D2RoomStrc*)ppRoom)->pUnitList; pRoomUnit; pRoomUnit = pRoomUnit->pRoomNext) {
      ClearTargetIfMatch(pGame, pRoomUnit, pUnit);
    }
}

void __fastcall BroadcastMovementToAdjacentRooms(::SGAMEDATA * pGame, D2RoomStrc * pRoom, D2UnitStrc * pUnit) {
    D2RoomStrc** ppAdjacentRooms;
    uint32_t nRoomCount;
    if (!pRoom) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x141);
      exit(-1);
    }

    {
      uint32_t nRoomIdx;
      D2Common::DUNGEON::Dungeon::DrlgRoomGetAdjacentRoomsList(pRoom, &ppAdjacentRooms, (int*)&nRoomCount);
      for (nRoomIdx = 0; nRoomIdx < nRoomCount; nRoomIdx++) {
        MovementUpdateForClient(pGame, (D2RoomStrc**)ppAdjacentRooms[nRoomIdx], pUnit);
      }

      return;
    }
}

void __stdcall NoOpDword(uint32_t dwUnused) {

}

} // namespace D2Game::GAME::Clients