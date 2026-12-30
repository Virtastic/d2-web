#include "Source/D2Game/Game/TerrorZones.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <map>
#include <unordered_map>
#include <vector>

#include "Source/D2Client/D2ClientStrc.h"
#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/D2MonStatsTxt.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Common/DataTbls/LvlTbls.h"
#include "Source/D2Common/DataTbls/MonsterTbls.h"
#include "Source/D2Common/Dungeon/Dungeon.h"
#include "Source/D2Common/QuestRecord/QuestRecord.h"
#include "Source/D2Common/Stats/StatsEx.h"
#include "Source/D2Game/Game/Clients.h"
#include "Source/D2Game/Game/SCmd.h"
#include "Source/D2Game/Game/TerrorZoneRules.h"
#include "Source/D2Game/Player/PlayerMsg.h"
#include "Source/D2Game/Quests/QUESTS.h"
#include "Source/D2Headers/D2UnitAccess.h"
#include "Source/D2Headers/d2_enums.h"

namespace D2Game::GAME::TerrorZones {

namespace {

constexpr int kFramesBetween = 25;
constexpr int kEventsLevel = 110;  // of Diablo's clone and the Pandemonium Event's bosses

struct Mark {
    int nLevel;  // given
    int nOwn;    // the game's
    bool bBoss;
};

struct State {
    std::vector<D2ClientStrc *> aPlayers;  // in the order they came
    D2ClientStrc * pHost = nullptr;
    bool bHadHost = false;
    bool bMayHave = false;  // the host has beaten Baal
    int nHostLevel = 0;
    int64_t nHostWindow = 0;  // when he left
    int nZone = -1;
    int64_t nWindow = -1;
    std::unordered_map<uint32_t, Mark> aMarks;  // by GUID, which a monster keeps while it is put away
};

bool gbOn = false;
bool gbConfigured = false;
int gnRemaking = 0;
int64_t gnNow = -1;
// The engine runs its games on one thread.
std::map<SGAMEDATA *, State> gaGames;

int64_t Clock() {
    SYSTEMTIME tNow;
    FILETIME t;
    GetSystemTime(&tNow);
    SystemTimeToFileTime(&tNow, &t);
    return (int64_t)(((uint64_t)t.dwHighDateTime << 32 | t.dwLowDateTime) / 10000000u) - 11644473600;
}

State * Find(SGAMEDATA * pGame) {
    const auto it = gaGames.find(pGame);
    return it == gaGames.end() ? nullptr : &it->second;
}

const Mark * MarkOf(SGAMEDATA * pGame, D2UnitStrc * pMonster) {
    const State * pState = pMonster && UnitGetType(pMonster) == UNIT_MONSTER ? Find(pGame) : nullptr;
    if (!pState) {
        return nullptr;
    }
    const auto it = pState->aMarks.find(UnitGetId(pMonster));
    return it == pState->aMarks.end() ? nullptr : &it->second;
}

bool HasBeatenBaal(SGAMEDATA * pGame, D2ClientStrc * pClient) {
    D2UnitStrc * pPlayer = Clients::ClientGetControlUnit(pClient, 0);
    D2BitBufferStrc * pQuests = pPlayer ? Quests::QUESTS::GetQuestBitBuffer(pGame, pPlayer) : nullptr;
    return pQuests && (D2Common::QuestRecord::GetQuestState(pQuests, QUEST_EveOfDestruction, QUESTSTATE_Completed) ||
                       D2Common::QuestRecord::GetQuestState(pQuests, QUEST_EveOfDestruction, QUESTSTATE_FinishedInPreviousGame));
}

void Tell(D2ClientStrc * pClient, const State & state) {
    D2SCmdChatStartStrc t;
    memset(&t, 0, sizeof(t));
    t.nPacketId = 0x26;
    t.nMessageType = 1;
    t.nMsgSubType = 2;  // from nobody
    const int nMinutes = Rules::MinutesLeft(Now());
    snprintf(t.szMessage, sizeof(t.szMessage), "Terror Zone: %s, for %d more minute%s.", Rules::gaZones[state.nZone].szName, nMinutes, nMinutes == 1 ? "" : "s");
    SCmd::SendChatStart(pClient, &t);
}

// Who the host is, and which zone the game has. True when all were told of a new one.
bool Refresh(SGAMEDATA * pGame, State & state) {
    const int64_t nWindow = Rules::WindowAt(Now());
    if (!state.pHost && !state.aPlayers.empty() && (!state.bHadHost || nWindow != state.nHostWindow)) {
        const auto it = !state.bHadHost ? state.aPlayers.begin() : std::find_if(state.aPlayers.begin(), state.aPlayers.end(), [&](D2ClientStrc * p) { return HasBeatenBaal(pGame, p); });
        state.pHost = it == state.aPlayers.end() ? state.aPlayers.front() : *it;
        state.bHadHost = true;
    }
    if (state.pHost) {
        if (D2UnitStrc * pPlayer = Clients::ClientGetControlUnit(state.pHost, 0)) {
            state.bMayHave = HasBeatenBaal(pGame, state.pHost);
            state.nHostLevel = D2Common::Stats::StatsEx::GetUnitStat(pPlayer, UNITSTAT_level, 0);
        }
    } else if (nWindow != state.nHostWindow) {
        state.bMayHave = false;
    }
    const int nZone = On() && pGame->bExpansion && state.bMayHave ? Rules::ZoneInWindow(nWindow) : -1;
    const bool bNew = nZone != -1 && (nZone != state.nZone || nWindow != state.nWindow);
    state.nZone = nZone;
    state.nWindow = nWindow;
    if (bNew) {
        for (D2ClientStrc * pClient : state.aPlayers) {
            Tell(pClient, state);
        }
    }
    return bNew;
}

} // namespace

void Configure(bool bOn) {
    gbConfigured = true;
    gbOn = bOn;
}

bool On() {
    if (!gbConfigured) {
        const char * sz = getenv("D2_TERROR_ZONES");
        Configure(!sz || !*sz || atoi(sz) != 0);
    }
    return gbOn;
}

int64_t Now() {
    if (gnNow >= 0) {
        return gnNow;
    }
    static const int64_t nAhead = [] {
        const char * sz = getenv("D2_TERROR_CLOCK");
        return sz && *sz ? strtoll(sz, nullptr, 10) - Clock() : 0;
    }();
    return Clock() + nAhead;
}

void SetNow(int64_t nUnixSeconds) { gnNow = nUnixSeconds; }

int Active(SGAMEDATA * pGame) {
    const State * pState = Find(pGame);
    return pState && On() ? pState->nZone : -1;
}

bool OnMonster(SGAMEDATA * pGame, D2RoomStrc * pRoom, D2UnitStrc * pUnit, int * pnLevel) {
    State * pState = Find(pGame);
    if (!pState) {
        return false;
    }
    const uint32_t nId = UnitGetId(pUnit);
    if (const auto it = pState->aMarks.find(nId); it != pState->aMarks.end()) {
        *pnLevel = it->second.nLevel;
        return true;
    }
    const D2MonStatsTxt * pMonStats = D2Common::DATATBLS::MonsterTbls::MonStatsGetLine(UnitGetClass(pUnit));
    if (gnRemaking || Active(pGame) < 0 || !pMonStats || pMonStats->Align != 0 || pMonStats->noRatio || *pnLevel >= kEventsLevel ||
        D2Common::Monsters::MONSTERS::GetMercType(pUnit) ||
        Rules::ZoneOf(D2Common::DUNGEON::Dungeon::DrlgRoomGetLevelIdFromRoom(pRoom)) != pState->nZone) {
        return false;
    }
    Mark t = {0, *pnLevel, pMonStats->boss != 0};
    t.nLevel = Rules::LevelFor(pGame->nDifficulty, pState->nHostLevel, 0);
    t.nLevel = std::max(t.nOwn, t.nLevel + (t.bBoss ? Rules::kBossesMore : 0));
    pState->aMarks.emplace(nId, t);
    *pnLevel = t.nLevel;
    return true;
}

bool IsTerrorized(SGAMEDATA * pGame, D2UnitStrc * pMonster) { return MarkOf(pGame, pMonster) != nullptr; }

int UniqueLevel(SGAMEDATA * pGame, D2UnitStrc * pMonster, int nLevel) {
    const Mark * pMark = MarkOf(pGame, pMonster);
    return pMark && pMark->bBoss ? std::max(nLevel, pMark->nOwn + Rules::kBossesMore) : nLevel + Rules::kBossesMore;
}

Remaking::Remaking() { gnRemaking++; }
Remaking::~Remaking() { gnRemaking--; }

int AreaLevel(SGAMEDATA * pGame, uint32_t nArea) {
    const int nLevel = D2Common::DATATBLS::LvlTbls::LevelsGetMonLvlForDifficulty(nArea, pGame->nDifficulty, pGame->bExpansion);
    const int nZone = Active(pGame);
    return nZone >= 0 && Rules::ZoneOf(nArea) == nZone ? Rules::LevelFor(pGame->nDifficulty, Find(pGame)->nHostLevel, nLevel) : nLevel;
}

void OnClientEntered(D2ClientStrc * pClient) {
    SGAMEDATA * pGame = pClient->pGame;
    State & state = gaGames[pGame];
    if (std::find(state.aPlayers.begin(), state.aPlayers.end(), pClient) == state.aPlayers.end()) {
        state.aPlayers.push_back(pClient);
    }
    if (!Refresh(pGame, state) && state.nZone >= 0) {
        Tell(pClient, state);
    }
}

void OnClientRemoved(D2ClientStrc * pClient) {
    State * pState = Find(pClient->pGame);
    if (!pState) {
        return;
    }
    pState->aPlayers.erase(std::remove(pState->aPlayers.begin(), pState->aPlayers.end(), pClient), pState->aPlayers.end());
    if (pState->pHost == pClient) {
        pState->pHost = nullptr;
        pState->nHostWindow = Rules::WindowAt(Now());
    }
}

void Tick(SGAMEDATA * pGame) {
    if (pGame->dwGameFrame % kFramesBetween == 0) {
        if (State * pState = Find(pGame)) {
            Refresh(pGame, *pState);
        }
    }
}

void ForgetGame(SGAMEDATA * pGame) { gaGames.erase(pGame); }

} // namespace D2Game::GAME::TerrorZones
