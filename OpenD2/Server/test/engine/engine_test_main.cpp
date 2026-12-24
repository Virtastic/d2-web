// opend2_engine_test: starts the server library on the 1.14d MPQs and runs the doctest cases
// from its first tick (engine_test.h). Arguments are doctest's (-tc=<case>, -s, -ltc ...).
//
//   OPEND2_TEST_DATA_DIR=<dir with the MPQs> opend2_engine_test        exit 0: passed
//
// OD2_TEST_EXTRA_ARCHIVES=<path>[:<path>...] (';' between them on Windows) opens more archives above
// the game's, as a host's od2_server_config.extra_archives does (a mod's MPQ). Unset, none.
#include "OpenD2/Server/test/engine/engine_test.h"

#include "Source/globals/globals.h"
#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2Common/Seed.h"
#include "Source/D2Game/D2QuestDataStrc.h"
#include "Source/D2Game/Quests/QUESTS.h"
#include "Source/D2Game/Game/Server.h"
#include "opend2/server.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <vector>

namespace {

od2_server * gpServer = nullptr;
bool gbDataLoaded = false;
bool gbRan = false;
int gnResult = 1;
int gnArgs = 0;
char ** gpArgs = nullptr;

int RunCases() {
    doctest::Context tContext(gnArgs, gpArgs);
    tContext.setOption("no-intro", true);
#ifdef D2_ENGINE_TEST_EXCLUDE
    // Cases this build cannot pass, named where it is defined (cmake/wasm-tests.cmake).
    tContext.addFilter("test-case-exclude", D2_ENGINE_TEST_EXCLUDE);
#endif
    return tContext.run();
}

int32_t OD2_CALL OnTick(void *) {
    if (!gbRan) {
        gbRan = true;
        gnResult = RunCases();
    }
    return 1;
}

void OD2_CALL QuietLog(void *, int32_t, const char *) {
}

}  // namespace

namespace EngineTest {

bool DataLoaded() {
    return gbDataLoaded;
}

const char * SkipReason() {
    return "skipped: set OPEND2_TEST_DATA_DIR or D2_MPQ_DIR to the 1.14d MPQs";
}

std::string HostPath(const char * szPath) {
    std::string s = szPath ? szPath : "";
    return s;
}

::SGAMEDATA * CreateGame(const char * szName, uint32_t nDifficulty, bool bExpansion, int32_t nInitSeed) {
    if (!gbDataLoaded) {
        return nullptr;
    }
    od2_game_params tParams = {};
    tParams.name = szName;
    tParams.difficulty = nDifficulty;
    tParams.expansion = bExpansion ? 1 : 0;
    od2_game_id nGameId = 0;
    const od2_result eCreate = od2_game_create(gpServer, &tParams, &nGameId);
    if (eCreate != OD2_OK) {
        fprintf(stderr, "engine test: od2_game_create(%s): %s\n", szName, od2_result_string(eCreate));
        return nullptr;
    }
    char szToken[OD2_GAME_NAME_MAX];
    snprintf(szToken, sizeof(szToken), "%s", szName);
    ::SGAMEDATA * pGame = D2Game::GAME::Server::QServerFindAndLockGame(D2Game::GAME::Server::QServerFindGameTokenByName(szToken));
    if (!pGame) {
        fprintf(stderr, "engine test: game %s is not in the game table\n", szName);
        return nullptr;
    }
    for (int i = 0; i < 5; i++) {
        if (pGame->pAct[i]) {
            fprintf(stderr, "engine test: game %s loaded act %d before its seed was set\n", szName, i + 1);
            return nullptr;
        }
    }
    D2Common::Seed::InitSeedParam666(&pGame->pInitSeed, nInitSeed);
    return pGame;
}

bool CloseGame(::SGAMEDATA * pGame) {
    const od2_game_id nGameId = pGame->nServerToken;
    D2Game::GAME::Server::Unlock(pGame);
    const od2_result eClose = od2_game_close(gpServer, nGameId);
    if (eClose != OD2_OK) {
        fprintf(stderr, "engine test: od2_game_close: %s\n", od2_result_string(eClose));
        return false;
    }
    return true;
}

namespace {

// The quest set a brand-new character picks as the game's first joiner (OnPlayerJoinGame with
// nExperienceFrame 1): bPickedSet is set, the close pass and event 13 are skipped, and the five act-head
// sequence filters run (Den of Evil, Radament's Lair, The Golden Bird, The Fallen Angel, Siege on Haggorath).
// The rest of that function only sends the joiner its packets.
void PickQuestSet(::SGAMEDATA * pGame) {
    pGame->pQuestControl->bPickedSet = 1;
    static const eD2QuestsInternal aHeads[] = {QUESTINT_DenOfEvil, QUESTINT_RadamentsLair, QUESTINT_TheGoldenBird,
                                               QUESTINT_TheFallenAngel, QUESTINT_SiegeOnHaggorath};
    for (eD2QuestsInternal nQuest : aHeads) {
        D2QuestDataStrc * pQuest = D2Game::Quests::QUESTS::GetQuestDataByQuestNoInternal(pGame, nQuest);
        if (pQuest && pQuest->fpSequenceFilter) {
            pQuest->fpSequenceFilter(pQuest);
        }
    }
}

::SGAMEDATA * CreateSharedGame() {
    ::SGAMEDATA * pGame = CreateGame("shared", 0, true, 1);
    if (pGame) {
        PickQuestSet(pGame);
    }
    return pGame;
}

}  // namespace

::SGAMEDATA * SharedGame() {
    static ::SGAMEDATA * pGame = CreateSharedGame();
    return pGame;
}

}  // namespace EngineTest

int main(int argc, char ** argv) {
    gnArgs = argc;
    gpArgs = argv;
    const char * szData = getenv("OPEND2_TEST_DATA_DIR");
    if (!szData || !*szData) {
        szData = getenv("D2_MPQ_DIR");
    }
    if (!szData || !*szData) {
        printf("opend2_engine_test: %s; the cases without tables run\n", EngineTest::SkipReason());
        return RunCases();
    }
    const std::string sData = EngineTest::HostPath(szData);

    od2_server_config tConfig;
    od2_server_config_init(&tConfig);
    tConfig.data_dir = sData.c_str();
    // the host's archives above the game's, as a mod opens its MPQ
    std::vector<std::string> aExtra;
    std::vector<const char *> aExtraPtrs;
    if (const char * szExtra = getenv("OD2_TEST_EXTRA_ARCHIVES")) {
        const char cSep = ':';
        std::string sAll = szExtra;
        size_t nStart = 0;
        while (nStart <= sAll.size()) {
            size_t nEnd = sAll.find(cSep, nStart);
            if (nEnd == std::string::npos) {
                nEnd = sAll.size();
            }
            if (nEnd > nStart) {
                aExtra.push_back(EngineTest::HostPath(sAll.substr(nStart, nEnd - nStart).c_str()));
            }
            nStart = nEnd + 1;
        }
        for (const std::string & s : aExtra) {
            aExtraPtrs.push_back(s.c_str());
        }
        tConfig.extra_archives = aExtraPtrs.data();
        tConfig.extra_archive_count = (uint32_t)aExtraPtrs.size();
    }
    tConfig.listen_port = 47614;
    tConfig.log = QuietLog;
    od2_realm_callbacks tRealm = {};
    tRealm.on_tick = OnTick;
    if (od2_server_create(&tConfig, &tRealm, &gpServer) != OD2_OK) {
        fprintf(stderr, "FAIL: od2_server_create (data %s)\n", sData.c_str());
        return 1;
    }
    gbDataLoaded = true;
    const od2_result eRun = od2_server_run(gpServer);
    od2_server_destroy(gpServer);
    if (!gbRan) {
        fprintf(stderr, "FAIL: the server never ticked (%s)\n", od2_result_string(eRun));
        return 1;
    }
    return gnResult;
}
