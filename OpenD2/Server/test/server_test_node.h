/* server_test.c's scenario processes where there is no fork (the wasm build under node): each is
 * a new node process of this same program, told which scenario to run by OD2_TEST_SCENARIO_CHILD.
 * They run one after another, their output going straight to ours.
 *
 * NodeFork is called where the native test forks and answers as fork does: 0 in the process that
 * is to run the scenario, a pid in the one that waits for it (NodeWaitPid, as waitpid). A child
 * started for one scenario is told -2 at every other, which it leaves alone. */
#pragma once

#include <emscripten/em_js.h>

/* The wait status of `node <this program>`, or of the signal that ended it. */
EM_JS(int, rdNodeRunScenario, (const char * szName, int nTimeoutMs), {
    const tResult = require('node:child_process').spawnSync(process.execPath, [__filename], {
        stdio: 'inherit',
        env: Object.assign({}, process.env, { OD2_TEST_SCENARIO_CHILD: UTF8ToString(Number(szName)) }),
        timeout: nTimeoutMs,
        killSignal: 'SIGKILL',
    });
    if (tResult.status === null) {
        return require('node:os').constants.signals[tResult.signal] || 9;
    }
    return tResult.status << 8;
});

static int gnNodeScenarioStatus[64];
static int gnNodeScenarios = 0;

static pid_t NodeFork(const char * szName) {
    const char * szChild = getenv("OD2_TEST_SCENARIO_CHILD");
    if (szChild && *szChild) {
        return strcmp(szChild, szName) == 0 ? 0 : -2;
    }
    if (gnNodeScenarios >= 64) {
        errno = EAGAIN;
        return -1;
    }
    /* Under the native test's alarm(300): one that hangs still leaves the rest of the run time
     * inside CTest's limit. The longest passing scenario takes about a minute. */
    gnNodeScenarioStatus[gnNodeScenarios] = rdNodeRunScenario(szName, 150000);
    return ++gnNodeScenarios;
}

static pid_t NodeWaitPid(pid_t nPid, int * pStatus) {
    *pStatus = gnNodeScenarioStatus[nPid - 1];
    return nPid;
}
