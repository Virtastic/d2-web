#pragma once

#include "Source/D2Game/Quests/QUESTS.h"
#include "Source/D2Game/D2QuestDataStrc.h"
#include "Source/D2Client/Game/Game/SGAMEDATA.h"

// Included only by those files.

namespace D2Game::Quests::QUESTS::A2Q7 {

// Q14 predicate (used as a quest-display/state filter): true if The Seven Tombs is NOT yet started (no quest
// record, or introduced and stateFlag < 2). nStateFlag<2 == still in step 0/1.
inline uint8_t __fastcall IsSevenTombsNotStarted(::SGAMEDATA * pGame) {
    D2QuestDataStrc* pQuestData = GetQuestDataByQuestNoInternal(pGame, QUESTINT_TheSevenTombs);
    if (pQuestData && pQuestData->bIsNotIntroduction != '\0' && pQuestData->nStateFlag < 2) {
      return '\0';
    }

    return '\x01';
}

} // namespace D2Game::Quests::QUESTS::A2Q7
