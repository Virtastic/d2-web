// A hostile player while the game runs: two players in the shared game, client packets through the
// dispatcher with server frames between them (ServerGameLoop: monsters, missiles, timers, rooms),
// deaths, and players leaving in the middle of what they were doing. Packets are built from what
// the sender can reach in a real game (units near it, its items, the vendor's, the other player)
// and then partly spoiled. Off unless asked for, since it is long:
//   D2_SEC_TICKFUZZ=<packets>    D2_SEC_SEED=<n> (1)    D2_SEC_TRACE=1
// A fault shows as the sanitizer's report or the process ending; run a checked build.
#include "OpenD2/Server/test/engine/security/security_util.h"

#include "OpenD2/Server/test/engine/d2game_items/npc_fixture.h"
#include "OpenD2/Server/test/engine/engine_world.h"
#include "Source/D2Common/Drlg/Drlg.h"
#include "Source/D2Common/Skills/Skills.h"
#include "Source/D2Common/Waypoints.h"
#include "Source/D2Game/Monsters/Spawn.h"
#include "Source/D2Game/Player/PlayerModes.h"
#include "Source/D2Game/Player/PlayerTrade.h"
#include "Source/D2Net/Src/Server.h"

#include <stdio.h>

#include <memory>
#include <random>

using namespace D2Security;

namespace {

namespace Units = D2Common::Units;

struct Fuzzer {
    std::mt19937 tRng;
    ::SGAMEDATA * pGame = nullptr;
    // Once the town is populated: keeps its rooms, which the item fixture drops what it makes into.
    std::unique_ptr<EngineTest::FrameScope> pPin;
    std::unique_ptr<TestPlayer> aPlayer[2];
    uint32_t nJoins = 0;
    bool bTrace = false;
    uint32_t nAt = 0;
    // What happened, so that a run that reached nothing is seen.
    uint32_t nSaid = 0;
    uint32_t nDeaths = 0, nLeaves = 0, nFrames = 0, nMoves = 0, nSpawned = 0, nHandled[0x67] = {}, nAccepted[0x67] = {};
    std::set<int32_t> aLevels;

    uint32_t Roll(uint32_t n) { return n ? (uint32_t)(tRng() % n) : 0; }
    bool Chance(uint32_t n) { return Roll(n) == 0; }

    D2UnitStrc * Unit(int i) { return aPlayer[i] ? aPlayer[i]->pUnit : nullptr; }
    bool Alive(int i) {
        const uint32_t nMode = (uint32_t)UnitGetMode(Unit(i));
        return nMode != 0 && nMode != 0x11;
    }
    int32_t Level(D2UnitStrc * p) { return EngineTest::PlayerLevel(p); }

    static uint32_t ItemRoll(std::mt19937 & r) { return (uint32_t)r(); }

    void Equip(int i) {
        D2UnitStrc * pUnit = Unit(i);
        const int32_t nClass = (int32_t)UnitGetClass(pUnit);
        static const int32_t anFirst[7] = {6, 36, 66, 96, 126, 221, 251};
        for (int32_t n = anFirst[nClass]; n < anFirst[nClass] + 30; n++) {
            D2Common::Skills::AddSkill(pUnit, (eD2Skills)n, 1 + (int32_t)Roll(12), 0, (char *)__FILE__, __LINE__);
        }
        StatsEx::SetUnitStat(pUnit, UNITSTAT_level, 40, 0);
        StatsEx::SetUnitStat(pUnit, UNITSTAT_strength, 300, 0);
        StatsEx::SetUnitStat(pUnit, UNITSTAT_dexterity, 300, 0);
        StatsEx::SetUnitStat(pUnit, UNITSTAT_maxhp, 3000 << 8, 0);
        StatsEx::SetUnitStat(pUnit, UNITSTAT_hitpoints, 3000 << 8, 0);
        StatsEx::SetUnitStat(pUnit, UNITSTAT_maxmana, 3000 << 8, 0);
        StatsEx::SetUnitStat(pUnit, UNITSTAT_mana, 3000 << 8, 0);
        StatsEx::SetUnitStat(pUnit, UNITSTAT_gold, 200000, 0);
        StatsEx::SetUnitStat(pUnit, UNITSTAT_statpts, 50, 0);
        StatsEx::SetUnitStat(pUnit, UNITSTAT_newskills, 50, 0);
        D2WaypointStrc * pWaypoint = Units::GetPlayerData(pUnit)->pWaypoint[pGame->nDifficulty];
        for (int32_t n = 0; n < 39; n++) {
            D2Common::Waypoints::EnableWaypoint(pWaypoint, (uint16_t)n);
        }
        static const char * const aszCodes[] = {"rin", "amu", "hax", "crs", "sbw", "aqv", "jav", "tkf", "gpl", "buc", "cap",
                                                "lbl", "lgl", "hp1", "hp3", "mp1", "rvs", "vps", "yps", "wms", "tbk", "ibk",
                                                "tsc", "isc", "box", "cm1", "jew", "r01", "r02", "gcv", "key", "ear", "lsd"};
        for (int n = 0; n < 26; n++) {
            const char * szCode = aszCodes[Roll((uint32_t)(sizeof(aszCodes) / sizeof(aszCodes[0])))];
            if (strcmp(szCode, "ear") == 0) {
                continue;
            }
            d2game_items::GiveItem(pUnit, szCode, 0, 0, true, Chance(3) ? QUALITY_MAGIC : QUALITY_NORMAL);
        }
        d2game_items::GiveItem(pUnit, "box", 0, 0, true);
        d2game_items::GiveItem(pUnit, "tbk", 0, 0, true);
    }

    void Join(int i) {
        char szName[16];
        snprintf(szName, sizeof(szName), "Tick%c%c%c", 'a' + i, 'a' + (int)(nJoins / 26 % 26), 'a' + (int)(nJoins % 26));
        nJoins++;
        aPlayer[i] = std::make_unique<TestPlayer>((uint8_t)Roll(7), szName);
        REQUIRE(aPlayer[i]->Ok());
        pGame = aPlayer[i]->pGame;
        Step("a join");
        Equip(i);
        Step("the new player's items");
    }

    void Frames(int32_t n) {
        for (int32_t i = 0; i < n; i++) {
            if (pPin) {
                pPin->Run(1);
            } else {
                // As a packet from each client would (CCmd.cpp), so no fixture client times out.
                const uint32_t nNow = (uint32_t)GetTickCount();
                for (D2ClientStrc * p = pGame->pClient; p; p = p->pNext) {
                    p->dwTimeOut = nNow;
                }
                pGame->dwStatsTick = 0x400;
                D2Game::GAME::Server::ServerGameLoop(pGame);
            }
            nFrames++;
            Step("a frame");
        }
    }

    // Puts the player beside a place (it could have walked there).
    bool MoveTo(D2UnitStrc * pUnit, D2RoomStrc * pRoom, int32_t nX, int32_t nY) {
        if (!pRoom || !Units::UnitGetRoom(pUnit)) {
            return false;
        }
        nMoves++;
        return D2Game::UNIT::SUnit::RelocateUnit(pGame, pUnit, pRoom, (uint32_t)nX, (uint32_t)nY, 0, 0) != 0;
    }

    // The units of the type within nRange subtiles of the player.
    std::vector<D2UnitStrc *> Near(D2UnitStrc * pFrom, int32_t nType, int32_t nRange = 40) {
        std::vector<D2UnitStrc *> a;
        POINT tFrom;
        Units::GetCoords(pFrom, &tFrom);
        const int32_t nLevel = Level(pFrom);
        for (uint32_t nGuid : UnitGuids(pGame, nType)) {
            D2UnitStrc * p = D2Game::UNIT::SUnit::FindUnitFromTable(pGame, (eD2UnitType)nType, nGuid);
            if (!p || p == pFrom || !Units::UnitGetRoom(p) || Level(p) != nLevel) {
                continue;
            }
            POINT t;
            Units::GetCoords(p, &t);
            if (abs((int)(t.x - tFrom.x)) <= nRange && abs((int)(t.y - tFrom.y)) <= nRange) {
                a.push_back(p);
            }
        }
        return a;
    }

    D2UnitStrc * Pick(const std::vector<D2UnitStrc *> & a) { return a.empty() ? nullptr : a[Roll((uint32_t)a.size())]; }

    // A field's spoiled value: a unit that exists, a boundary, or anything.
    uint32_t Junk() {
        static const uint32_t anEdges[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 15, 16, 31, 32, 0x7f, 0x80, 0xff, 0x100,
                                           0x3ff, 0x400, 0x7fff, 0x8000, 0xffff, 0x10000, 0x7fffffff, 0x80000000u, 0xfffffffeu, 0xffffffffu};
        switch (Roll(4)) {
            case 0: {
                const std::vector<uint32_t> a = UnitGuids(pGame, (int32_t)Roll(5));
                return a.empty() ? 0 : a[Roll((uint32_t)a.size())];
            }
            case 1:
                return anEdges[Roll((uint32_t)(sizeof(anEdges) / sizeof(anEdges[0])))];
            case 2:
                return Roll(600);
            default:
                return (uint32_t)tRng();
        }
    }

    // A unit the player might name: its type and id.
    void Target(int i, uint32_t * pType, uint32_t * pGuid) {
        D2UnitStrc * pUnit = Unit(i);
        static const int32_t anTypes[] = {UNIT_MONSTER, UNIT_MONSTER, UNIT_MONSTER, UNIT_OBJECT, UNIT_ITEM, UNIT_PLAYER, UNIT_MISSILE, 5};
        const int32_t nType = anTypes[Roll(8)];
        D2UnitStrc * p = nType < 5 ? Pick(Near(pUnit, nType)) : nullptr;
        *pType = p ? (uint32_t)nType : Roll(6);
        *pGuid = p ? UnitGetId(p) : Junk();
    }

    uint32_t OwnItem(int i) {
        std::vector<D2UnitStrc *> a;
        for (D2UnitStrc * p = Inv::GetFirstItem(Unit(i)->pInventory); p; p = Inv::GetNextItem(p)) {
            a.push_back(p);
        }
        D2UnitStrc * pHand = Inv::INVENTORYGetHandItem(Unit(i)->pInventory);
        if (pHand && Chance(2)) {
            return UnitGetId(pHand);
        }
        D2UnitStrc * p = Pick(a);
        return p ? UnitGetId(p) : AnyItem(i);
    }

    // Any item of the game: on the ground, a vendor's, the other player's.
    uint32_t AnyItem(int) {
        const std::vector<uint32_t> a = UnitGuids(pGame, UNIT_ITEM);
        return a.empty() ? 0 : a[Roll((uint32_t)a.size())];
    }

    uint32_t Item(int i) { return Chance(5) ? AnyItem(i) : OwnItem(i); }

    uint32_t Npc(int i) {
        D2UnitStrc * p = Pick(Near(Unit(i), UNIT_MONSTER, 60));
        return p ? UnitGetId(p) : Junk();
    }

    std::vector<uint8_t> Build(int i, uint8_t nOp) {
        D2UnitStrc * pUnit = Unit(i);
        POINT tAt;
        Units::GetCoords(pUnit, &tAt);
        auto X = [&]() { return (uint32_t)(tAt.x + (int)Roll(41) - 20); };
        auto Y = [&]() { return (uint32_t)(tAt.y + (int)Roll(41) - 20); };
        const uint32_t nOther = Unit(1 - i) ? UnitGetId(Unit(1 - i)) : 0;
        uint32_t nType = 0, nGuid = 0;
        Target(i, &nType, &nGuid);
        Pkt p(nOp);
        switch (nOp) {
            case 0x01: case 0x03: case 0x05: case 0x08: case 0x0c: case 0x0f:
                p.U16(X()).U16(Y());
                break;
            case 0x02: case 0x04: case 0x06: case 0x07: case 0x09: case 0x0a: case 0x0d: case 0x0e: case 0x10: case 0x11:
            case 0x13: case 0x30: case 0x4b:
                p.U32(nType).U32(nGuid);
                break;
            case 0x16:
                p.U32(4).U32(AnyItem(i)).U32(Roll(2));
                break;
            case 0x17: case 0x19: case 0x22: case 0x24:
                p.U32(Item(i));
                break;
            case 0x18:
                p.U32(Item(i)).U32(Roll(11)).U32(Roll(9)).U32(Roll(5) ? Roll(5) : Junk());
                break;
            case 0x1a: case 0x1b: case 0x1d: case 0x23:
                p.U32(Item(i)).U32(Roll(17));
                break;
            case 0x1c:
                p.U16(Roll(13));
                break;
            case 0x1f:
                p.U32(Item(i)).U32(Item(i)).U32(Roll(11)).U32(Roll(9));
                break;
            case 0x20: case 0x26:
                p.U32(Item(i)).U32(Chance(2) ? 0 : X()).U32(Chance(2) ? 0 : Y());
                break;
            case 0x21: case 0x25: case 0x27: case 0x28: case 0x29: case 0x2a:
                p.U32(Item(i)).U32(Item(i));
                break;
            case 0x2f:
                p.U32(1).U32(Npc(i));
                break;
            case 0x31:
                p.U32(Npc(i)).U32(Roll(600));
                break;
            case 0x32:
                p.U32(Npc(i)).U32(AnyItem(i)).U16(Roll(2) ? 0 : 0x8000).U16(Roll(6)).U32(Junk());
                break;
            case 0x33:
                p.U32(Npc(i)).U32(Item(i)).U16(Roll(20)).U16(Roll(6)).U32(Junk());
                break;
            case 0x34: case 0x62:
                p.U32(Npc(i));
                break;
            case 0x35:
                p.U32(Npc(i)).U32(Item(i)).U32(Roll(2)).U32(Chance(2) ? 0x80000000u : 0);
                break;
            case 0x36:
                p.U32(Npc(i)).U32(Roll(2) ? Roll(64) : Junk());
                break;
            case 0x37:
                p.U32(Item(i));
                break;
            case 0x38:
                p.U32(Roll(5)).U32(Npc(i)).U32(Junk());
                break;
            case 0x3a: case 0x3b:
                p.U16(nOp == 0x3a ? Roll(5) : Roll(357));
                break;
            case 0x3c:
                p.U16(Roll(4) ? Roll(357) : Junk()).U8(0).U8(Roll(2) ? 0x80 : 0).U32(Chance(4) ? Item(i) : 0xffffffffu);
                break;
            case 0x3d: case 0x42: case 0x43: case 0x45:
                p.U32(nGuid);
                break;
            case 0x3f: case 0x58:
                p.U16(Roll(64));
                break;
            case 0x44:
                p.U32(nType).U32(nGuid).U32(Item(i)).U32(3);
                break;
            case 0x46:
                p.U32(Npc(i)).U32(nType).U32(nGuid);
                break;
            case 0x47:
                p.U32(Npc(i)).U32(X()).U32(Y());
                break;
            case 0x49: {
                const std::vector<D2UnitStrc *> a = Near(pUnit, UNIT_OBJECT, 60);
                D2UnitStrc * pObject = Pick(a);
                p.U32(pObject ? UnitGetId(pObject) : Junk()).U32(Roll(140));
                break;
            }
            case 0x4c:
                p.U32(Item(i));
                break;
            case 0x4d:
                p.U16(Npc(i)).U16(0);
                break;
            case 0x4f:
                p.U16(Roll(4) ? Roll(0x20) : Junk()).U16(0).U16(Roll(3) ? Roll(1000) : Junk());
                break;
            case 0x50:
                p.U32(UnitGetId(pUnit)).U32(Roll(3) ? Roll(5000) : Junk());
                break;
            case 0x51:
                p.U16(Roll(357)).U16(Roll(20)).U32(Chance(2) ? Item(i) : 0xffffffffu);
                break;
            case 0x59:
                p.U32(1).U32(Npc(i)).U32(X()).U32(Y());
                break;
            case 0x5d:
                p.U8(Roll(8)).U8(Roll(2)).U32(Roll(4) ? nOther : Junk());
                break;
            case 0x5e:
                p.U8(Roll(12)).U32(Roll(4) ? nOther : Junk());
                break;
            case 0x5f:
                p.U16(X()).U16(Y());
                break;
            case 0x61:
                p.U16(Roll(13));
                break;
            case 0x63:
                p.U32(Item(i));
                break;
            default:
                break;
        }
        // The size the server's framing gives the opcode (the variable ones: as built below).
        char aProbe[64];
        memset(aProbe, 1, sizeof(aProbe));
        aProbe[0] = (char)nOp;
        int nSize = 0;
        D2Net::Game::Server::GetOutgoingPacketSizeFromTableAndVariableSize(aProbe, sizeof(aProbe), &nSize);
        if (nOp == 0x14 || nOp == 0x15) {
            p.U8(Roll(8)).U8(0);
            std::string sText(Roll(4) ? Roll(40) : 255, 'a');
            if (Chance(3)) {
                sText = "%s%n $$ \xff" "c1";
            }
            p.Str(sText.c_str()).Str(Chance(2) && Unit(1 - i) ? "Tickb" : "").Str("");
            return p.a;
        }
        if (nOp == 0x66 || nSize <= 0) {
            nSize = (int)(3 + Roll(62));
        }
        std::vector<uint8_t> a = p.a;
        const size_t nBuilt = a.size();
        a.resize((size_t)nSize, 0);
        for (size_t n = nBuilt; n < a.size(); n++) {
            a[n] = (uint8_t)tRng();
        }
        // Spoil a field, or a byte.
        if (a.size() > 1 && Chance(6)) {
            const size_t n = 1 + Roll((uint32_t)a.size() - 1);
            const uint32_t v = Junk();
            memcpy(&a[n], &v, a.size() - n < 4 ? a.size() - n : 4);
        }
        return a;
    }

    void Send(int i, const std::vector<uint8_t> & a) {
        if (bTrace) {
            fprintf(stderr, "packet %u player %d:", nAt, i);
            for (uint8_t b : a) {
                fprintf(stderr, " %02x", b);
            }
            fprintf(stderr, "\n");
            fflush(stderr);
        }
        const int32_t nResult = SendExact(*aPlayer[i], a);
        if (bEvery) {
            const std::string s = Check();
            if (!s.empty()) {
                FAIL("after player " << i << "'s packet " << (int)a[0] << " at " << nAt << ": " << s);
            }
        }
        nHandled[a[0]]++;
        if (nResult == kOk) {
            nAccepted[a[0]]++;
        }
    }

    // A level of the player's act, one of its rooms: the player goes there.
    void Travel(int i) {
        static const int32_t anFirst[6] = {1, 40, 75, 103, 109, 133};
        const int32_t nLevel = Level(Unit(i));
        int nAct = 0;
        while (nAct < 4 && nLevel >= anFirst[nAct + 1]) {
            nAct++;
        }
        const int32_t eLevel = anFirst[nAct] + (int32_t)Roll((uint32_t)(anFirst[nAct + 1] - anFirst[nAct]));
        int32_t nX = 0, nY = 0;
        D2RoomStrc * pRoom = EngineTest::SpawnRoom(pGame, Chance(3) ? anFirst[nAct] : eLevel, &nX, &nY);
        if (pRoom) {
            MoveTo(Unit(i), pRoom, nX, nY);
        }
    }

    void Approach(int i, D2UnitStrc * pTarget) {
        if (pTarget && Units::UnitGetRoom(pTarget)) {
            POINT t;
            Units::GetCoords(pTarget, &t);
            MoveTo(Unit(i), Units::UnitGetRoom(pTarget), t.x + 2, t.y + 1);
        }
    }

    // Short plays the random packets would seldom put together.
    void Play(int i) {
        D2UnitStrc * pUnit = Unit(i);
        switch (Roll(5)) {
            case 0: {  // a vendor: walk up, talk, trade
                D2UnitStrc * pNpc = Pick(Near(pUnit, UNIT_MONSTER, 200));
                if (!pNpc) {
                    return;
                }
                Approach(i, pNpc);
                const uint32_t nNpc = UnitGetId(pNpc);
                Send(i, Pkt(0x2f).U32(1).U32(nNpc).a);
                Send(i, Pkt(0x13).U32(1).U32(nNpc).a);
                Frames(2);
                Send(i, Pkt(0x38).U32(1 + Roll(2)).U32(nNpc).U32(0).a);
                Frames(1);
                for (int n = 0; n < 6; n++) {
                    static const uint8_t anOps[] = {0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x31};
                    std::vector<uint8_t> a = Build(i, anOps[Roll(8)]);
                    if (a[0] != 0x37 && a.size() >= 5) {
                        memcpy(&a[a[0] == 0x38 ? 5 : 1], &nNpc, 4);
                    }
                    Send(i, a);
                }
                if (Chance(2)) {
                    Send(i, Pkt(0x30).U32(1).U32(nNpc).a);
                }
                break;
            }
            case 1: {  // an object: waypoint, chest, shrine, portal
                D2UnitStrc * pObject = Pick(Near(pUnit, UNIT_OBJECT, 200));
                if (!pObject) {
                    return;
                }
                Approach(i, pObject);
                const uint32_t nObject = UnitGetId(pObject);
                Send(i, Pkt(0x13).U32(2).U32(nObject).a);
                Frames(1 + (int32_t)Roll(20));
                if (Chance(2)) {
                    static const uint32_t anWaypoint[] = {1, 3, 4, 5, 6, 27, 29, 32, 35, 40, 48, 42, 75, 76, 101, 103, 106, 109, 111, 129};
                    Send(i, Pkt(0x49).U32(nObject).U32(anWaypoint[Roll(20)]).a);
                }
                break;
            }
            case 2: {  // a town portal
                for (D2UnitStrc * p = Inv::GetFirstItem(pUnit->pInventory); p; p = Inv::GetNextItem(p)) {
                    if (ItemCode(p) == D2GamePlayer2Msg::ItemCode("tbk") || ItemCode(p) == D2GamePlayer2Msg::ItemCode("tsc")) {
                        POINT t;
                        Units::GetCoords(pUnit, &t);
                        Send(i, Pkt(0x20).U32(UnitGetId(p)).U32(t.x).U32(t.y).a);
                        Frames(3);
                        break;
                    }
                }
                break;
            }
            case 3: {  // the players trade with each other
                if (!Unit(1 - i) || !Alive(1 - i)) {
                    return;
                }
                D2UnitStrc * pOther = Unit(1 - i);
                Approach(1 - i, pUnit);
                Send(i, Pkt(0x13).U32(0).U32(UnitGetId(pOther)).a);
                Frames(1 + (int32_t)Roll(3));
                for (int n = 0; n < 16; n++) {
                    const int j = (int)Roll(2);
                    static const uint8_t anOps[] = {0x4f, 0x4f, 0x4f, 0x19, 0x18, 0x50, 0x17, 0x1f};
                    std::vector<uint8_t> a = Build(j, anOps[Roll(8)]);
                    if (a[0] == 0x18 && a.size() >= 17 && Chance(2)) {
                        const uint32_t nPage = 2;
                        memcpy(&a[13], &nPage, 4);
                    }
                    Send(j, a);
                    if (Chance(3)) {
                        Frames(1);
                    }
                }
                break;
            }
            default: {  // an item picked up from the ground
                D2UnitStrc * pItem = Pick(Near(pUnit, UNIT_ITEM, 60));
                if (!pItem) {
                    return;
                }
                Approach(i, pItem);
                Send(i, Pkt(0x16).U32(4).U32(UnitGetId(pItem)).U32(Roll(2)).a);
                Frames(1 + (int32_t)Roll(4));
                break;
            }
        }
    }

    uint8_t Opcode() {
        // What a player does most: move, fight, pick up and put down.
        static const uint8_t anCommon[] = {0x01, 0x02, 0x03, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0c, 0x0d, 0x0e, 0x0f, 0x10, 0x11,
                                           0x05, 0x06, 0x0c, 0x0d, 0x3c, 0x3c, 0x3c, 0x13, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1d,
                                           0x20, 0x26, 0x4f, 0x60};
        if (Roll(5) < 3) {
            return anCommon[Roll((uint32_t)sizeof(anCommon))];
        }
        uint8_t n = (uint8_t)(1 + Roll(0x66));
        // Resurrect and waypoint have their own turns.
        return n;
    }

    std::string Check() { return CheckItemLinks(pGame); }

    // With D2_SEC_EVERY, the links are checked after every step, so the first step that breaks them is named.
    bool bEvery = false;
    void Note(const char * szWhat, int i) {
        if (bTrace) {
            fprintf(stderr, "%s, player %d (unit %u) at packet %u frame %u\n", szWhat, i, UnitGetId(Unit(i)), nAt, pGame->dwGameFrame);
            fflush(stderr);
        }
    }

    void Step(const char * szWhat) {
        if (bEvery) {
            const std::string s = Check();
            if (!s.empty()) {
                FAIL("after " << std::string(szWhat) << " at packet " << nAt << ": " << s);
            }
        }
    }
};

}  // namespace

// The frame's update sends "picked up from the ground" for every item picked up since the last frame,
// and writes 0,0 into it. A client that does not wait for the answer has put it away by then: its
// cells stayed behind when it was taken out again.
TEST_CASE("security: an item picked up and put away between two frames keeps its place") {
    ENGINE_TEST_REQUIRE_DATA();
    EngineTest::FrameScope tFrames(EngineTest::SharedGame());
    TestPlayer tPlayer(1, "SecPickPut");
    REQUIRE(tPlayer.Ok());
    ::SGAMEDATA * pGame = tPlayer.pGame;
    tFrames.Run(1);
    D2UnitStrc * pItem = d2game_items::GroundItem("cap");
    REQUIRE(pItem != nullptr);
    const uint32_t nItem = UnitGetId(pItem);
    CHECK(SendExact(tPlayer, Pkt(0x16).U32(UNIT_ITEM).U32(nItem).U32(1).a) == kOk);
    REQUIRE(Inv::INVENTORYGetHandItem(tPlayer.pUnit->pInventory) == pItem);
    CHECK(SendExact(tPlayer, Pkt(0x18).U32(nItem).U32(5).U32(1).U32(0).a) == kOk);
    tFrames.Run(1);
    CHECK(CheckItemLinks(pGame) == "");
    CHECK(D2Common::Units::GetXPosFromDynamicPathUnit(pItem) == 5);
    CHECK(SendExact(tPlayer, Pkt(0x19).U32(nItem).a) == kOk);
    CHECK(CheckItemLinks(pGame) == "");
}

// The client's own cursor never picks a missile. Naming one with a skill packet asked whether it was
// walking, which halts the server.
TEST_CASE("security: a missile named as a target is refused") {
    ENGINE_TEST_REQUIRE_DATA();
    EngineTest::FrameScope tFrames(EngineTest::SharedGame());
    EngineTest::WorldPlayer tCaster(1, "SecMissile");
    REQUIRE(tCaster.Ok());
    ::SGAMEDATA * pGame = tCaster.Game();
    D2UnitStrc * pUnit = tCaster.Unit();
    D2Common::Skills::AddSkill(pUnit, (eD2Skills)36, 1, 0, (char *)__FILE__, __LINE__);
    StatsEx::SetUnitStat(pUnit, UNITSTAT_mana, 200 << 8, 0);
    tFrames.Run(2);
    REQUIRE(SendExact(tCaster.Player(), Pkt(0x3c).U16(36).U8(0).U8(0).U32(0xffffffffu).a) == kOk);
    REQUIRE(SendExact(tCaster.Player(), Pkt(0x0c).U16(tCaster.X() + 10).U16(tCaster.Y()).a) == kOk);
    std::vector<uint32_t> aMissiles;
    for (int i = 0; i < 40 && aMissiles.empty(); i++) {
        tFrames.Run(1);
        aMissiles = UnitGuids(pGame, UNIT_MISSILE);
    }
    REQUIRE(!aMissiles.empty());
    for (uint8_t nOp : {0x02, 0x04, 0x06, 0x07, 0x09, 0x0a, 0x0d, 0x0e, 0x10, 0x11}) {
        CAPTURE((int)nOp);
        CHECK(SendExact(tCaster.Player(), Pkt(nOp).U32(UNIT_MISSILE).U32(aMissiles[0]).a) != kOk);
    }
    CHECK(SendExact(tCaster.Player(), Pkt(0x59).U32(UNIT_MISSILE).U32(aMissiles[0]).U32(tCaster.X()).U32(tCaster.Y()).a) != kOk);
}

// Cancelling a trade empties the inventory to restore its copy: the cursor's item was only
// forgotten, and left for the next frame to delete. A player who leaves gets no next frame, and the
// item went on naming the freed inventory until something freed the item through it.
TEST_CASE("security: leaving a trade with an item on the cursor leaves nothing behind") {
    ENGINE_TEST_REQUIRE_DATA();
    EngineTest::FrameScope tFrames(EngineTest::SharedGame());
    TestPlayer tOther(1, "SecStays");
    REQUIRE(tOther.Ok());
    ::SGAMEDATA * pGame = tOther.pGame;
    {
        TestPlayer tLeaver(2, "SecLeaves", tOther);
        REQUIRE(tLeaver.Ok());
        tFrames.Run(1);
        namespace Trade = D2Game::PLAYER::PlayerTrade;
        Trade::CheckIfCanStartTradeWithPlayer(pGame, tLeaver.pUnit, tOther.pUnit);
        Trade::ClickButton(pGame, tOther.pUnit, 3, 0);
        REQUIRE(D2Common::Units::GetPlayerData(tLeaver.pUnit)->pTradeCopyInventory != nullptr);
        D2UnitStrc * pItem = d2game_items::GroundItem("buc");
        REQUIRE(pItem != nullptr);
        REQUIRE(EngineTest::PickUpDuringTrade(pGame, tLeaver.pUnit, pItem));
        CHECK(CheckItemLinks(pGame) == "");
    }
    CHECK(CheckItemLinks(pGame) == "");
}

// The NPC packets take any NPC the player talks to: one with no price list halted the server on a
// sale, one with nobody to hire read through a null list.
TEST_CASE("security: every town NPC refuses what it does not deal in") {
    ENGINE_TEST_REQUIRE_DATA();
    EngineTest::FrameScope tFrames(EngineTest::SharedGame());
    TestPlayer tPlayer(3, "SecShopper");
    REQUIRE(tPlayer.Ok());
    ::SGAMEDATA * pGame = tPlayer.pGame;
    StatsEx::SetUnitStat(tPlayer.pUnit, UNITSTAT_gold, 100000, 0);
    D2UnitStrc * pItem = d2game_items::GiveItem(tPlayer.pUnit, "cap", 0, 0, true);
    REQUIRE(pItem != nullptr);
    tFrames.Run(30);
    int nNpcs = 0;
    const uint32_t nItem = UnitGetId(pItem);
    // Every town NPC of the five acts (monstats.txt rows), spawned in turn in this town.
    static const int32_t anNpc[] = {146, 147, 148, 150, 154, 155, 175, 176, 177, 178, 198, 199, 201, 202, 210, 244, 245, 251, 252, 253, 254,
                                    255, 257, 264, 265, 266, 297, 405, 511, 512, 513, 514, 515};
    for (int32_t nClass : anNpc) {
        d2game_items::Npc tNpc(nClass);
        if (!tNpc.pNpc) {
            continue;
        }
        const uint32_t nNpc = tNpc.Guid();
        POINT t;
        D2Common::Units::GetCoords(tNpc.pNpc, &t);
        D2Game::UNIT::SUnit::RelocateUnit(pGame, tPlayer.pUnit, D2Common::Units::UnitGetRoom(tNpc.pNpc), t.x + 2, t.y + 1, 0, 0);
        CAPTURE((int)nClass);
        SendExact(tPlayer, Pkt(0x2f).U32(1).U32(nNpc).a);
        SendExact(tPlayer, Pkt(0x13).U32(1).U32(nNpc).a);
        tFrames.Run(2);
        SendExact(tPlayer, Pkt(0x33).U32(nNpc).U32(nItem).U16(0).U16(0).U32(0).a);
        for (uint32_t n = 0; n < 64; n++) {
            SendExact(tPlayer, Pkt(0x36).U32(nNpc).U32(n).a);
        }
        SendExact(tPlayer, Pkt(0x30).U32(1).U32(nNpc).a);
        tFrames.Run(1);
        tNpc.Close(tPlayer.pUnit);
        nNpcs++;
    }
    MESSAGE("NPCs asked: ", nNpcs);
    CHECK(nNpcs > 20);
    CHECK(CheckItemLinks(pGame) == "");
}

TEST_CASE("security: a scroll that is not the book's kind is a bad packet") {
    ENGINE_TEST_REQUIRE_DATA();
    EngineTest::FrameScope tFrames(EngineTest::SharedGame());
    TestPlayer tPlayer(1, "SecScroll");
    REQUIRE(tPlayer.Ok());
    D2UnitStrc * pBook = d2game_items::GiveItem(tPlayer.pUnit, "tbk", 0, 0, true);
    D2UnitStrc * pScroll = d2game_items::GroundItem("isc");
    REQUIRE(pBook != nullptr);
    REQUIRE(pScroll != nullptr);
    tFrames.Run(1);
    CHECK(SendExact(tPlayer, Pkt(0x29).U32(UnitGetId(pScroll)).U32(UnitGetId(pBook)).a) == kBadParams);
}

// A channelled skill restarts its animation where the last one stood: asked again many times within a
// frame, the start fell after the game's frame and the event table was read before its first entry.
TEST_CASE("security: a channelled skill asked for many times in one frame reads its animation in range") {
    ENGINE_TEST_REQUIRE_DATA();
    EngineTest::FrameScope tFrames(EngineTest::SharedGame());
    EngineTest::WorldPlayer tCaster(1, "SecChannel");
    REQUIRE(tCaster.Ok());
    D2UnitStrc * pUnit = tCaster.Unit();
    D2Common::Skills::AddSkill(pUnit, (eD2Skills)41, 1, 0, (char *)__FILE__, __LINE__);
    StatsEx::SetUnitStat(pUnit, UNITSTAT_mana, 2000 << 8, 0);
    StatsEx::SetUnitStat(pUnit, UNITSTAT_maxmana, 2000 << 8, 0);
    tFrames.Run(2);
    REQUIRE(SendExact(tCaster.Player(), Pkt(0x3c).U16(41).U8(0).U8(0).U32(0xffffffffu).a) == kOk);
    for (int nFrame = 0; nFrame < 40; nFrame++) {
        for (int n = 0; n < 60; n++) {
            SendExact(tCaster.Player(), Pkt(n ? 0x0f : 0x0c).U16(tCaster.X() + 8).U16(tCaster.Y()).a);
        }
        tFrames.Run(1);
    }
}

TEST_CASE("security: fuzz of the client packets while the game runs") {
    const char * szCount = getenv("D2_SEC_TICKFUZZ");
    const uint32_t nCount = szCount ? (uint32_t)strtoul(szCount, nullptr, 0) : 0;
    if (!nCount) {
        return;
    }
    ENGINE_TEST_REQUIRE_DATA();
    const char * szSeed = getenv("D2_SEC_SEED");
    Fuzzer f;
    f.tRng.seed(szSeed ? (uint32_t)strtoul(szSeed, nullptr, 0) : 1);
    f.bTrace = getenv("D2_SEC_TRACE") != nullptr;
    f.bEvery = getenv("D2_SEC_EVERY") != nullptr;
    f.Join(0);
    f.Join(1);
    f.Frames(30);
    f.pPin = std::make_unique<EngineTest::FrameScope>(f.pGame);
    uint32_t nNextCheck = 500;
    for (f.nAt = 0; f.nAt < nCount; f.nAt++) {
        const int i = f.Chance(3) ? 1 : 0;
        if (!f.Alive(i)) {
            // Dead: mostly wait and come back; the dead still send.
            if (f.Chance(8)) {
                f.Send(i, Pkt(0x41).a);
                f.Frames(2);
                if (f.Alive(i)) {
                    D2UnitStrc * p = f.Unit(i);
                    StatsEx::SetUnitStat(p, UNITSTAT_hitpoints, 3000 << 8, 0);
                }
            } else {
                f.Send(i, f.Build(i, f.Opcode()));
                if (f.Chance(3)) {
                    f.Frames(2);
                }
            }
        } else if (f.Chance(150)) {
            f.Play(i);
        } else {
            f.Send(i, f.Build(i, f.Opcode()));
        }
        if (f.Chance(6)) {
            f.Frames(1 + (int32_t)f.Roll(3));
        }
        if (f.Chance(3000)) {
            f.Frames(100 + (int32_t)f.Roll(200));
        }
        if (f.Chance(400)) {
            f.Travel(i);
            f.Frames(2);
        }
        // Monsters beside the player, more than the rooms bring.
        if (f.Chance(250) && f.Alive(i)) {
            D2UnitStrc * p = f.Unit(i);
            D2RoomStrc * pRoom = D2Common::Units::UnitGetRoom(p);
            POINT t;
            D2Common::Units::GetCoords(p, &t);
            if (pRoom && !D2Common::DUNGEON::Dungeon::IsTownLevelId(f.Level(p))) {
                // No town NPC among them: a game has one unit of each, and they share the class's stock.
                static const int32_t anClass[] = {0, 1, 5, 10, 15, 19, 24, 29, 38, 58, 63, 81, 100, 107, 160, 170, 180, 305, 400, 440};
                for (int n = 0; n < 4; n++) {
                    f.nSpawned += D2Game::Monsters::Spawn::SpawnMonster(f.pGame, pRoom, anClass[f.Roll(20)], t.x + (int)f.Roll(9) - 4,
                                                                        t.y + (int)f.Roll(9) - 4, 1) != nullptr;
                }
            }
        }
        if (f.Chance(2000) && f.Alive(i)) {
            if (f.Chance(2)) {
                D2Game::PLAYER::PlayerModes::PlrModesDeath(f.pGame, f.Unit(i), 0, nullptr);
            } else {
                StatsEx::SetUnitStat(f.Unit(i), UNITSTAT_hitpoints, 1 << 8, 0);
            }
            f.Note("death", i);
            f.nDeaths++;
        }
        // A player leaves in the middle of what it was doing, and another takes its place.
        if (f.Chance(2500)) {
            const int j = (int)f.Roll(2);
            f.Send(j, f.Build(j, f.Opcode()));
            f.Note("leave", j);
            f.aPlayer[j].reset();
            f.Step("a player left");
            f.nLeaves++;
            f.Frames(1 + (int32_t)f.Roll(5));
            f.Join(j);
            f.Frames(5);
        }
        if (f.nAt % 64 == 0) {
            for (int j = 0; j < 2; j++) {
                // Nothing the server says is refused by the client's check.
                const std::string sRefused = RefusedByClient(f.aPlayer[j]->Drain(), &f.nSaid);
                REQUIRE(sRefused == "");
                f.aLevels.insert(f.Level(f.Unit(j)));
                // Out of mana or gold nothing is tried.
                if (f.Alive(j)) {
                    StatsEx::SetUnitStat(f.Unit(j), UNITSTAT_mana, 3000 << 8, 0);
                    StatsEx::SetUnitStat(f.Unit(j), UNITSTAT_gold, 200000, 0);
                }
            }
        }
        if (f.nAt >= nNextCheck) {
            nNextCheck += 500;
            const std::string sBroken = f.Check();
            if (!sBroken.empty()) {
                FAIL("packet " << f.nAt << ": " << sBroken);
            }
        }
    }
    CHECK(f.Check() == "");
    f.aPlayer[1].reset();
    f.Frames(20);
    CHECK(f.Check() == "");
    f.aPlayer[0].reset();
    f.Frames(400);
    CHECK(f.Check() == "");
    uint32_t nOpsAccepted = 0;
    std::string sNever;
    for (int n = 1; n < 0x67; n++) {
        nOpsAccepted += f.nAccepted[n] != 0;
        if (!f.nAccepted[n]) {
            char sz[8];
            snprintf(sz, sizeof(sz), " %02x", n);
            sNever += sz;
        }
    }
    MESSAGE("packets ", nCount, " frames ", f.nFrames, " deaths forced ", f.nDeaths, " leaves ", f.nLeaves, " moves ", f.nMoves,
            " monsters spawned ", f.nSpawned, " levels seen ", f.aLevels.size(), " opcodes accepted ", nOpsAccepted,
            " never accepted:", sNever, " server messages the client checked: ", f.nSaid);
    // The scope's end frees every unit made under it, the stores' stock among them, which the game
    // still lists. The game is left whole for the server's shutdown.
    (void)f.pPin.release();
}
