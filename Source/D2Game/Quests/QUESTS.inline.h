#pragma once

#include "Source/D2Game/Quests/QUESTS.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/Units/Units.h"
#include "Source/D2Common/D2BitBufferStrc.h"
#include "Source/D2Common/Unit.h"
#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Game/Player/PlayerTrade.h"

namespace D2Game::Quests::QUESTS {

inline D2BitBufferStrc * __fastcall GetQuestBitBuffer(::SGAMEDATA * pGame, D2UnitStrc * pUnit) {
    return D2Common::Units::GetPlayerData(pUnit)->pQuestRecord[pGame->nDifficulty];
}

} // namespace D2Game::Quests::QUESTS
