/*
 * testrealm: the smallest host on the server library, for tests on one machine. It creates
 * one game (id 1, the one the client's TCP/IP join asks for); who may join it and where
 * characters are kept is characters.c's. Never run it where anything but this machine can
 * reach it.
 *
 *   testrealm <characters folder> [-exitafter <seconds>] [-classic] [-after <seconds>]
 *
 * -after: make the game that much later. The engine drops a game nobody joined after a
 * minute, and the next one it makes has another id, so a client slow to reach the join
 * needs the game made late.
 *
 * The MPQs come from D2_MPQ_DIR.
 */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "characters.h"

static od2_server * gpServer = NULL;
static time_t gnExitAt = 0;
static int gbClassic = 0;
static int gbGameMade = 0;
static time_t gnGameAt = 0;

static void Say(const char * szText) {
    printf("testrealm: %s\n", szText);
    fflush(stdout);
}

static void OD2_CALL OnLog(void * pUser, int32_t nLevel, const char * szMessage) {
    (void)pUser;
    (void)nLevel;
    Say(szMessage);
}

static void OD2_CALL OnEnter(void * pUser, const od2_player_info * pPlayer) {
    char szLine[128];
    (void)pUser;
    snprintf(szLine, sizeof(szLine), "enter %s level %u game %u", pPlayer->char_name,
        (unsigned)pPlayer->char_level, (unsigned)pPlayer->game_id);
    Say(szLine);
}

static void OD2_CALL OnLeave(void * pUser, const od2_player_info * pPlayer) {
    char szLine[128];
    (void)pUser;
    snprintf(szLine, sizeof(szLine), "leave %s", pPlayer->char_name);
    Say(szLine);
}

static void OD2_CALL OnRefused(void * pUser, const od2_join_refusal * pRefusal) {
    char szLine[128];
    (void)pUser;
    snprintf(szLine, sizeof(szLine), "join refused: %s reason 0x%x", pRefusal->char_name,
        (unsigned)pRefusal->reason);
    Say(szLine);
}

/* The engine drops a game nobody has joined after a minute or so: the next tick makes it
 * again, in the slot it left (id 1). */
static void OD2_CALL OnClose(void * pUser, const od2_game_closed * pGame) {
    (void)pUser;
    (void)pGame;
    gbGameMade = 0;
}

static int32_t OD2_CALL OnTick(void * pUser) {
    (void)pUser;
    if (!gbGameMade && time(NULL) >= gnGameAt) {
        od2_game_params tParams;
        od2_game_id nGame = 0;
        char szLine[128];
        od2_result nResult;
        memset(&tParams, 0, sizeof(tParams));
        tParams.name = "test";
        tParams.expansion = gbClassic ? 0 : 1;
        tParams.seed = 1234;
        nResult = od2_game_create_ex(gpServer, &tParams, sizeof(tParams), &nGame);
        snprintf(szLine, sizeof(szLine), "game %u: %s", (unsigned)nGame, od2_result_string(nResult));
        Say(szLine);
        gbGameMade = 1;
    }
    return gnExitAt && time(NULL) >= gnExitAt;
}

static void OnStopSignal(int nSignal) {
    (void)nSignal;
    od2_server_request_stop(gpServer);
}

int main(int argc, char ** argv) {
    od2_server_config tConfig;
    od2_realm_callbacks tRealm;
    od2_result nResult;
    int i;

    memset(&tRealm, 0, sizeof(tRealm));
    if (!CharactersSetup(&gpServer, argc, argv, &tRealm)) {
        return 2;
    }
    for (i = 2; i < argc; i++) {
        if (!strcmp(argv[i], "-exitafter") && i + 1 < argc) {
            gnExitAt = time(NULL) + atoi(argv[++i]);
        } else if (!strcmp(argv[i], "-classic")) {
            gbClassic = 1;
        } else if (!strcmp(argv[i], "-after") && i + 1 < argc) {
            gnGameAt = time(NULL) + atoi(argv[++i]);
        }
    }

    od2_server_config_init(&tConfig);
    tConfig.log = &OnLog;
    tConfig.connections_per_ip = -1; /* every test client is 127.0.0.1 */
    tConfig.empty_game_idle_ms = 3600000;
    tRealm.on_player_enter = &OnEnter;
    tRealm.on_player_leave = &OnLeave;
    tRealm.on_join_refused = &OnRefused;
    tRealm.on_game_close = &OnClose;
    tRealm.on_tick = &OnTick;

    nResult = od2_server_create(&tConfig, &tRealm, &gpServer);
    if (nResult != OD2_OK) {
        Say(od2_result_string(nResult));
        return 1;
    }
    signal(SIGINT, &OnStopSignal);
    signal(SIGTERM, &OnStopSignal);
    nResult = od2_server_run(gpServer);
    od2_server_destroy(gpServer);
    Say(od2_result_string(nResult));
    return nResult != OD2_OK;
}
