/*
 *   d2realm [--mpq <folder>] [--listen <ipv4>] [--public-ip <ipv4>] [--data <folder>]
 *           [--bncs-port <n>] [--mcp-port <n>] [--max-per-ip <n>] [--trusted-proxy <ipv4>]
 *           [--idle <seconds>] [--admin <socket>]
 *
 * One process: chat and login (TCP 6112), the realm service (6113) and the game server (4000,
 * the port the client dials). Listens on 127.0.0.1 unless told otherwise. It makes no account
 * by itself.
 */
#include <stdio.h>
#include <stdlib.h>

#include "Account.h"
#include "Games.h"
#include "Store.h"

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
    if (!Realm::OpenServices(tConfig)) {
        return 1;
    }
    int nStatus = Realm::RunServer(tConfig);
    Realm::CloseServices();
    return nStatus;
}
