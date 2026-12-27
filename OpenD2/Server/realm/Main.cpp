/*
 *   d2realm [--mpq <folder>] [--listen <ipv4>] [--public-ip <ipv4>] [--data <folder>]
 *           [--bncs-port <n>] [--mcp-port <n>] [--max-per-ip <n>] [--trusted-proxy <ipv4>]
 *           [--idle <seconds>] [--admin <socket>]
 *
 * One process: chat and login (TCP 6112), the realm service (6113) and the game server (4000,
 * the port the client dials). Listens on 127.0.0.1 unless told otherwise. It makes no account
 * by itself.
 */
#include <dirent.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <unistd.h>

#include "Account.h"
#include "Games.h"
#include "Store.h"

namespace {

/* Where the image's health check looks: a realm that waits for its files is well. */
const char* const WAITING = "/tmp/d2realm.waiting";

void Leave(int) {
    unlink(WAITING);
    _exit(0);
}

bool HasArchives(const std::string& sFolder) {
    DIR* pFolder = opendir(sFolder.c_str());
    if (!pFolder) {
        return false;
    }
    int nFound = 0;
    while (const dirent* pEntry = readdir(pFolder)) {
        for (const char* szName : {"d2data.mpq", "d2exp.mpq", "patch_d2.mpq"}) {
            nFound += !strcasecmp(pEntry->d_name, szName);
        }
    }
    closedir(pFolder);
    return nFound >= 3;
}

/* A server may start before its host has added the game files. */
void AwaitArchives(const std::string& sFolder) {
    if (sFolder.empty() || HasArchives(sFolder)) {
        return;
    }
    /* In a container this is the first process, which ignores what it does not catch. */
    signal(SIGINT, Leave);
    signal(SIGTERM, Leave);
    if (FILE* pMark = fopen(WAITING, "w")) {
        fclose(pMark);
    }
    printf("d2realm: waiting for d2data.mpq, d2exp.mpq and patch_d2.mpq in %s\n", sFolder.c_str());
    fflush(stdout);
    while (!HasArchives(sFolder)) {
        sleep(2);
    }
    unlink(WAITING);
    printf("d2realm: the game files are here, starting\n");
    fflush(stdout);
}

}  // namespace

int main(int argc, char** argv) {
    Realm::Config tConfig;
    for (int i = 1; i < argc; i++) {
        const std::string sName = argv[i];
        if (i + 1 >= argc) {
            fprintf(stderr, "d2realm: %s needs a value\n", sName.c_str());
            return 2;
        }
        const char* szValue = argv[++i];
        if (sName == "--reset-password") {
            /* For the host, beside a running realm and nothing else: the code goes to the
               terminal and to no log. --data comes before it. */
            std::string sCode;
            uint8_t aSalt[32], aVerifier[32];
            if (Realm::StoreOpen(tConfig.sData) && Realm::LoadAccount(szValue, aSalt, aVerifier)) {
                sCode = Realm::IssueReset(szValue);
            }
            if (sCode.empty()) {
                fprintf(stderr, "d2realm: no reset: there is no account of that name in %s, or it cannot be written\n",
                    tConfig.sData.c_str());
                return 1;
            }
            printf("Reset code for %s: %s\n"
                   "In the game: Battle.net, Account Settings, Change Password. Give the account's name,\n"
                   "this code as the old password, then a new password. It works once, for 24 hours.\n",
                szValue, sCode.c_str());
            return 0;
        } else if (sName == "--listen") {
            tConfig.sListen = szValue;
        } else if (sName == "--public-ip") {
            tConfig.sPublicIp = szValue;
        } else if (sName == "--data") {
            tConfig.sData = szValue;
        } else if (sName == "--mpq") {
            tConfig.sMpq = szValue;
        } else if (sName == "--bncs-port") {
            tConfig.nBncsPort = (uint16_t)atoi(szValue);
        } else if (sName == "--mcp-port") {
            tConfig.nMcpPort = (uint16_t)atoi(szValue);
        } else if (sName == "--trusted-proxy") {
            tConfig.aTrustedProxies.insert(szValue); /* an IPv4 address; may be given again */
        } else if (sName == "--max-per-ip") {
            tConfig.nMaxPerIp = atoi(szValue);
        } else if (sName == "--admin") {
            tConfig.sAdmin = szValue; /* the host's channel, off without it */
        } else if (sName == "--idle" && atoi(szValue) > 0) {
            tConfig.nIdleSeconds = atoi(szValue);
        } else {
            fprintf(stderr, "d2realm: unknown option %s\n", sName.c_str());
            return 2;
        }
    }
    if (tConfig.sPublicIp.empty()) {
        if (tConfig.sListen == "0.0.0.0") {
            fprintf(stderr, "d2realm: --listen 0.0.0.0 needs --public-ip, the address clients are told\n");
            return 2;
        }
        tConfig.sPublicIp = tConfig.sListen;
    }
    unlink(WAITING); /* left by a run that was killed */
    AwaitArchives(tConfig.sMpq);
    if (!Realm::OpenServices(tConfig)) {
        return 1;
    }
    int nStatus = Realm::RunServer(tConfig);
    Realm::CloseServices();
    return nStatus;
}
