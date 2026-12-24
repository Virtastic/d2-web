/*
 * d2host: the dedicated server as a program. A thin host on the server library
 * (opend2/server.h) with no realm: it logs every realm question and answers none, so no
 * join token is valid and no client gets into a game. A host that serves players (a realm)
 * links the library the same way and fills in the callbacks.
 *
 * What it adds to the library is what a console program needs: the command line handed to
 * the engine as it is, Ctrl-C and the stop signals, and -exitafter <seconds>.
 *
 * Written in C on purpose: it uses nothing but the public header.
 */
#include <signal.h>
#include <string.h>
#include <sys/time.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "opend2/server.h"

static od2_server * gpServer = NULL;
static double gdExitAt = 0.0; /* seconds on the monotonic-enough clock below, 0: never */

static double NowSeconds(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (double)tv.tv_sec + (double)tv.tv_usec / 1e6;
}

/* One timestamped line per message on stdout, flushed at once so a supervisor or a pipe
 * sees it as it happens. */
static void HostLogLine(const char * szMessage) {
    char szTime[32];
    const time_t tNow = time(NULL);
    const struct tm * pNow = localtime(&tNow);
    if (!pNow || !strftime(szTime, sizeof(szTime), "%Y-%m-%d %H:%M:%S", pNow)) {
        szTime[0] = '\0';
    }
    printf("%s d2host: %s\n", szTime, szMessage);
    fflush(stdout);
}

static void OD2_CALL OnLog(void * pUser, int32_t nLevel, const char * szMessage) {
    (void)pUser;
    (void)nLevel;
    HostLogLine(szMessage);
}

/* The realm d2host does not have. validate_join refuses (the library logs the refusal);
 * the rest would only be reached after an admitted join. */
static int32_t OD2_CALL NoRealmValidateJoin(void * pUser, const od2_join_request * pRequest, od2_join_grant * pGrant) {
    char szLine[128];
    (void)pUser;
    (void)pGrant;
    snprintf(szLine, sizeof(szLine), "realm: join token of %s refused, no realm issued it",
        pRequest->char_name ? pRequest->char_name : "?");
    HostLogLine(szLine);
    return 0;
}

static int32_t OD2_CALL OnTick(void * pUser) {
    (void)pUser;
    if (gdExitAt > 0.0 && NowSeconds() >= gdExitAt) {
        HostLogLine("-exitafter reached");
        return 1;
    }
    return 0;
}

/* SIGINT, SIGTERM and SIGHUP ask the same, as the console's events do on Windows. */
static void OnStopSignal(int nSignal) {
    (void)nSignal;
    od2_server_request_stop(gpServer);
}

static void SetStopSignals(int bOn) {
    static const int kSignals[] = {SIGINT, SIGTERM, SIGHUP};
    struct sigaction tAction;
    size_t i;
    memset(&tAction, 0, sizeof(tAction));
    tAction.sa_handler = bOn ? &OnStopSignal : SIG_DFL;
    sigemptyset(&tAction.sa_mask);
    for (i = 0; i < sizeof(kSignals) / sizeof(kSignals[0]); i++) {
        sigaction(kSignals[i], &tAction, NULL);
    }
}

int main(int argc, char ** argv) {
    od2_server_config tConfig;
    od2_realm_callbacks tRealm;
    od2_result nResult;
    char * szArgs;
    size_t nArgsSize = 1;
    const char * pExit;
    int i;

    for (i = 1; i < argc; i++) {
        nArgsSize += strlen(argv[i]) + 1;
    }
    szArgs = (char *)malloc(nArgsSize);
    if (!szArgs) {
        return 1;
    }
    szArgs[0] = '\0';
    for (i = 1; i < argc; i++) {
        strcat(szArgs, " ");
        strcat(szArgs, argv[i]);
    }
    (void)i;

    {
        char szLine[1100];
        snprintf(szLine, sizeof(szLine), "OpenD2 dedicated server, command line:%s -server", szArgs);
        HostLogLine(szLine);
    }

    /* -exitafter <seconds>: stop on a timer (the tests use it). */
    pExit = strstr(szArgs, "-exitafter");
    if (pExit) {
        const long nSeconds = strtol(pExit + strlen("-exitafter"), NULL, 10);
        if (nSeconds > 0) {
            gdExitAt = NowSeconds() + (double)nSeconds;
        }
    }

    od2_server_config_init(&tConfig);
    tConfig.engine_args = szArgs;
    tConfig.log = &OnLog;
    memset(&tRealm, 0, sizeof(tRealm));
    tRealm.validate_join = &NoRealmValidateJoin;
    tRealm.on_tick = &OnTick;

    nResult = od2_server_create(&tConfig, &tRealm, &gpServer);
    if (nResult != OD2_OK) {
        fprintf(stderr, "d2host: %s\n", od2_result_string(nResult));
        free(szArgs);
        return 1;
    }
    SetStopSignals(1);
    nResult = od2_server_run(gpServer);
    SetStopSignals(0);
    od2_server_destroy(gpServer);
    free(szArgs);
    if (nResult != OD2_OK) {
        char szLine[128];
        snprintf(szLine, sizeof(szLine), "stopped: %s", od2_result_string(nResult));
        HostLogLine(szLine);
        return 1;
    }
    HostLogLine("stopped");
    return 0;
}
