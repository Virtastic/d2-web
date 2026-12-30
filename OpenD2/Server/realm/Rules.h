/*
 * What the host may set of the realm (the admin page's "Realm" tab). Kept in the file "rules" of
 * the data folder, a line "name value" each; a realm without it is as 1.1.3 was.
 */
#ifndef D2REALM_RULES_H
#define D2REALM_RULES_H

#include <stdlib.h>

#include <string>
#include <utility>

#include "Store.h"

namespace Realm {

struct RealmRules {
    bool bNewAccounts = true;
    int nAccountsPerHour = 10; /* from one address */
    int nMaxGames = 0;         /* at once; 0: as many as the game server takes */
    int nMaxPlayers = 8;       /* in one game */
    bool bLadderCharacters = true, bHardcoreCharacters = true, bClassicCharacters = true;
    bool bLadderGames = true, bHardcoreGames = true, bClassicGames = true;
    bool bStashPages = false; /* more pages in the stash, for expansion characters */
    int nStashOwn = 100, nStashShared = 100;
    bool bAutoGold = false; /* players may pick gold up by walking over it */
    bool bLadderItems = false; /* the ladder's items in the other games too */
    bool bPandemonium = false; /* the Pandemonium Event */
    bool bImmunityCharms = false; /* charms that break monsters' immunities */
    bool bTerrorZones = true; /* half an hour each, areas with monsters of the game's maker's level */
    bool bTallView = false; /* players may have a view higher than 600 lines, and see further */
    /* The client keeps 23 letters of the name and its statstrings end it at a ','. */
    std::string sName = "opend2";
    std::string sDescription; /* empty: the usual one */
};

/* Whether the client can carry it. The names at the end are ones for which it deletes files of
   its own (CharSel.cpp sIsBetaRealm). */
inline bool ValidRealmName(const std::string& s) {
    bool bLetter = false;
    for (char c : s) {
        const bool b = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        bLetter = bLetter || b;
        if (!b && !(c >= '0' && c <= '9') && c != ' ' && c != '-' && c != '_' && c != '.' && c != '\'') {
            return false;
        }
    }
    if (!bLetter || s.size() > 15 || s.front() == ' ' || s.back() == ' ') {
        return false;
    }
    for (const char* szBeta : {"testv104", "fatrealm", "betawest", "betaeurope", "betauswest", "betauseast", "betaasia"}) {
        if (Lower(s) == szBeta) {
            return false;
        }
    }
    return true;
}

/* One setting by its name, as the file and the host's channel have it. */
inline bool SetRule(RealmRules& t, const std::string& sName, const std::string& sValue) {
    auto Number = [&sValue](int& n, int nMin, int nMax) {
        char* pEnd = nullptr;
        const long l = strtol(sValue.c_str(), &pEnd, 10);
        if (sValue.empty() || *pEnd || l < nMin || l > nMax) {
            return false;
        }
        n = (int)l;
        return true;
    };
    if (sName == "accounts") {
        t.bNewAccounts = sValue == "open";
        return sValue == "open" || sValue == "closed";
    }
    if (sName == "accounts-per-hour") {
        return Number(t.nAccountsPerHour, 1, 1000);
    }
    if (sName == "max-games") {
        return Number(t.nMaxGames, 0, 1000);
    }
    if (sName == "max-players") {
        return Number(t.nMaxPlayers, 1, 8);
    }
    /* 500 full pages still fit one file (StashFile::kFileBytesMax). */
    if (sName == "stash-own-pages") {
        return Number(t.nStashOwn, 1, 500);
    }
    if (sName == "stash-shared-pages") {
        return Number(t.nStashShared, 1, 500);
    }
    const std::pair<const char*, bool RealmRules::*> aSwitches[] = {
        {"ladder-characters", &RealmRules::bLadderCharacters}, {"hardcore-characters", &RealmRules::bHardcoreCharacters},
        {"classic-characters", &RealmRules::bClassicCharacters}, {"ladder-games", &RealmRules::bLadderGames},
        {"hardcore-games", &RealmRules::bHardcoreGames}, {"classic-games", &RealmRules::bClassicGames},
        {"stash-pages", &RealmRules::bStashPages}, {"auto-gold", &RealmRules::bAutoGold},
        {"ladder-items", &RealmRules::bLadderItems}, {"pandemonium-event", &RealmRules::bPandemonium},
        {"immunity-charms", &RealmRules::bImmunityCharms}, {"terror-zones", &RealmRules::bTerrorZones},
        {"tall-view", &RealmRules::bTallView}};
    for (const auto& tSwitch : aSwitches) {
        if (sName == tSwitch.first) {
            t.*tSwitch.second = sValue == "1";
            return sValue == "1" || sValue == "0";
        }
    }
    if (sName == "name") {
        t.sName = sValue;
        return ValidRealmName(sValue);
    }
    if (sName == "description") {
        t.sDescription = sValue;
        for (char c : sValue) {
            const uint8_t n = (uint8_t)c;
            if (n < 0x20 || (n >= 0x7f && n < 0xa0)) {
                return false;
            }
        }
        return sValue.size() <= 100;
    }
    return false;
}

inline std::string RulesText(const RealmRules& t) {
    std::string s = "accounts " + std::string(t.bNewAccounts ? "open" : "closed") +
        "\naccounts-per-hour " + std::to_string(t.nAccountsPerHour) + "\nmax-games " + std::to_string(t.nMaxGames) +
        "\nmax-players " + std::to_string(t.nMaxPlayers) + "\nstash-pages " + (t.bStashPages ? "1" : "0") +
        "\nstash-own-pages " + std::to_string(t.nStashOwn) + "\nstash-shared-pages " + std::to_string(t.nStashShared);
    const std::pair<const char*, bool> aSwitches[] = {
        {"ladder-characters", t.bLadderCharacters}, {"hardcore-characters", t.bHardcoreCharacters},
        {"classic-characters", t.bClassicCharacters}, {"ladder-games", t.bLadderGames},
        {"hardcore-games", t.bHardcoreGames}, {"classic-games", t.bClassicGames}, {"auto-gold", t.bAutoGold},
        {"ladder-items", t.bLadderItems}, {"pandemonium-event", t.bPandemonium},
        {"immunity-charms", t.bImmunityCharms}, {"terror-zones", t.bTerrorZones}, {"tall-view", t.bTallView}};
    for (const auto& tSwitch : aSwitches) {
        s += "\n" + std::string(tSwitch.first) + (tSwitch.second ? " 1" : " 0");
    }
    return s + "\nname " + t.sName + "\ndescription " + t.sDescription + "\n";
}

/* The rules in effect; read from the data folder the first time they are asked for, and again
   when a backup has been put back. */
inline RealmRules& LiveRules() {
    static RealmRules tRules;
    static bool bRead = false;
    static uint32_t nData = 0;
    if (!bRead || nData != DataGeneration()) {
        bRead = true;
        nData = DataGeneration();
        tRules = RealmRules();
        const std::string s = ReadHostFile("rules");
        for (size_t nAt = 0, nEnd; (nEnd = s.find('\n', nAt)) != std::string::npos; nAt = nEnd + 1) {
            const std::string sLine = s.substr(nAt, nEnd - nAt);
            const size_t nSpace = sLine.find(' ');
            RealmRules tNext = tRules;
            if (nSpace != std::string::npos && SetRule(tNext, sLine.substr(0, nSpace), sLine.substr(nSpace + 1))) {
                tRules = tNext;
            }
        }
    }
    return tRules;
}

inline const RealmRules& Rules() { return LiveRules(); }

}  // namespace Realm

#endif
