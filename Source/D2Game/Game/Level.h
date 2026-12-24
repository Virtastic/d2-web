#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2RoomStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2LevelId;

namespace D2Game::GAME::Level {

void __fastcall SendAdjacentRoomUpdates(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, struct D2ClientStrc * pClient);
void __fastcall SendRemoveObjectsForAdjacentRooms(struct D2RoomStrc * pRoom, struct D2ClientStrc * pClient);
void __fastcall RevealRoomAndSendUnits(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, struct D2ClientStrc * pClient);
void __fastcall RoomClearForClientAndHideMap(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, struct D2ClientStrc * pClient);
void __fastcall RemoveFromAdjacentRooms(struct D2RoomStrc * pRoom, struct D2ClientStrc * nClientId);
void __fastcall TellClientToLoadAct(::SGAMEDATA * pGame, struct D2ClientStrc * pClient);
void __fastcall WarpToAct(::SGAMEDATA * pGame, struct D2ClientStrc * pClient, eD2LevelId eLevel, int32_t nSpawnTypeOrMode);
void __fastcall InitLevel(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2LevelId eLevel, int32_t nMasks);
void __fastcall EnsureDrlgActLoaded(::SGAMEDATA * pGame, char nActNo);
void __fastcall FreeAllUnits(::SGAMEDATA * pGame);
void __fastcall ProcessUnitUpdateFlags(::SGAMEDATA * pGame);
// Counts the rooms of pGame->pAct[nAct] (DrlgRoomGetRoomFromAct, pDrlgRoomNext chain); halts when nAct >= 5.
int __fastcall CountRoomsInAct(::SGAMEDATA * pGame, uint8_t nAct);
// 3 internal functions (defined in .cpp)

} // namespace D2Game::GAME::Level