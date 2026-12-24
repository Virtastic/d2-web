#pragma once

#include "Source/D2Game/Player/PlayerMsg.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/Units/Units.h"
#include "Source/D2Common/D2WaypointStrc.h"
#include "Source/D2Common/Unit.h"
#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2Common/D2UnitStrc.h"

namespace D2Game::PLAYER::PlayerMsg {

inline D2WaypointStrc * __fastcall GetWaypointsForCurrentDifficulty(::SGAMEDATA * pGame, D2UnitStrc * pUnit) {
    return D2Common::Units::GetPlayerData(pUnit)->pWaypoint[pGame->nDifficulty];
}

} // namespace D2Game::PLAYER::PlayerMsg
