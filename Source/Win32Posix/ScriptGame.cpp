// Win32Posix: the scripted run's state-aware verbs.
//
// The verbs READ the client's state and ACT only through the mouse and keyboard, as a player does:
// nothing here moves a unit, gives anything, or sends a packet. A verb holds the script until it
// is done; the steps after it keep their spacing from its own time. One that fails ends the run's
// script with a "script: FAIL" line and a frame in /shots/fail.bmp.
//
//   <ms> waitfor ingame | ui <n> | noui <n> | level <n> | area <levelid> | dead | alive   (n: eD2UIvars)
//   <ms> corpse                 walk to the player's own body and click it, until it is gone
//   <ms> strike <count>         <count> single clicks on a monster; prints what each one did
//   <ms> timeout <sec>          the limit for the verbs after this one (default 120)
//   <ms> state [label]          area, position, life, level, experience, points, gold, items
//   <ms> look [radius]          the units around: class, position, screen position
//   <ms> items                  inventory, belt, body, cursor, and the NPC's stock in a shop
//   <ms> presets                the level's preset objects and warps (where the waypoint is)
//   <ms> goto <x> <y>           walk to a subtile
//   <ms> npc <name|class>       walk to an NPC and click it, until its menu opens
//   <ms> object <waypoint|portal|class>   walk to an object and click it
//   <ms> travel <levelid>       walk (or take the stairs) to another area
//   <ms> kill <count> [radius]  attack the nearest monster until <count> have died, roaming the area
//   <ms> kill level <n>         the same, until the player has level <n>
//   <ms> kill cold <n>          cast at <n> monsters that are immune to cold in Hell, until each has lost life
//   <ms> kill immune <n>        cast at <n> of those, five times or more each; it fails if one loses life
//   <ms> clear                  kill every monster of the area
//   <ms> hurt                   stand by a monster until life has been lost
//   <ms> mercfight              stand by a monster, the hireling near, until she has attacked
//   <ms> pickup <code|any|gold> [radius]  walk to the nearest such item on the ground and click it
//   <ms> hover <code> yes|no    move the mouse over such an item on the ground: can it be selected?
//   <ms> transmute              click the button of the cube, which is open
//   <ms> use <code> [inv|belt|body|shop|stash|cube] [right|shift|ctrl|shiftright]   click an item where
//                               it is shown; the code may be @unid or @damaged
//   <ms> put <code> <where> <inv|stash|cube|belt|ground> [col row | x y]   pick an item up and put it down
//   <ms> price <code> <where> | price all   remember the price the game shows ("expect ... price")
//   <ms> loot <code|any|gold|gear> [count]   kill until such an item lies near, pick it up
//   <ms> equip <code|gear>      put an item of the inventory where it is worn
//   <ms> trade                  Akara's menu is open: choose "trade"
//   <ms> mark                   remember the numbers below, for "expect ... mark"
//   <ms> expect <field> <==|!=|>=|<=|>|<> <value>
//                               field: area life maxlife mana level exp gold bank statpts skillpts str
//                               vit belt items merc lskill rskill cursor shop unid damaged corpses, or
//                               n:<code>:<where> dur:<code>:<where> maxdur:<code>:<where>, or
//                               word:<code>:<where> (those that are runewords), or
//                               stat:<n> (her stat of that row of itemstatcost.txt), or
//                               labels (names Alt last showed on the ground), lootrules (of the
//                               player's filter), autogold (1: the server picks gold up), terror
//                               (the terror zone the last such line on screen names, -1: no line),
//                               terrornow (the one it is by this machine's clock)
//                               value: a number, a field, mark, price, mark-price or mark+price
//   <ms> expect ui|noui <n> | item|noitem <code> [inv|belt|body|shop|stash|cube]
//   <ms> end                    the script passed: drive.mjs stops the run
//   <ms> pick <label> [step]    move the pointer over a grid; print what each point selects and walks to

#include "Source/Win32Posix/ScriptGame.h"
#include "Source/Win32Posix/WideScreen.h"
#include "Source/Win32Posix/Win32PosixLockstep.h"

#include "Source/D2Client/D2Client.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Client/Game/Game.h"
#include "Source/D2Client/Game/Select.h"
#include "Source/D2Client/Game/Select.data.h"
#include "Source/D2Client/UI/Dialog.h"
#include "Source/D2Client/UI/Inv.h"
#include "Source/D2Client/UI/Path.h"
#include "Source/D2Client/UI/LootFilter.h"
#include "Source/D2Client/UI/ShowItems.h"
#include "Source/D2Client/UI/StashPages.h"
#include "Source/D2Client/UI/npcmenu.h"
#include "Source/D2Client/UI/npcmenu.data.h"
#include "Source/D2Common/Merc.h"
#include "Source/D2Game/D2Game.h"
#include "Source/D2Game/Game/TerrorZoneRules.h"
#include "Source/D2Common/D2SkillStrc.h"
#include "Source/D2Common/DataTbls/TokTbls.h"
#include "Source/D2Client/UI/Text.h"
#include "Source/D2Client/UI/ui.h"
#include "Source/D2Client/Unit/Player.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/D2InventoryStrc.h"
#include "Source/D2Common/D2MonStatsTxt.h"
#include "Source/D2Common/D2RoomExStrc.h"
#include "Source/D2Common/D2RoomStrc.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Common/DataTbls/ItemTbls.h"
#include "Source/D2Common/DataTbls/ObjectTbls.h"
#include "Source/D2Common/Drlg/D2DrlgActStrc.h"
#include "Source/D2Common/Drlg/Transform.h"
#include "Source/D2Common/Dungeon/Dungeon.h"
#include "Source/D2Common/Inventory/Inventory.h"
#include "Source/D2Common/Items/Items.h"
#include "Source/D2Common/DataTbls/ItemStats.h"
#include "Source/D2Common/Stats/StatsEx.h"
#include "Source/D2Common/Unit.h"
#include "Source/D2Common/Units/Units.h"
#include "Source/D2Common/Units/Units.twin.inline.h"
#include "Source/D2gfx/D2gfx.public.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <vector>

namespace Win32PosixScript {

namespace {

using D2Common::Units::UnitGetRoom;

// ---- reading ----

D2UnitStrc* Player() {
    D2UnitStrc* pPlayer = D2Client::UNIT::Player::GetPlayerUnitUI();
    return pPlayer && pPlayer->pPath.pDynamicPath && UnitGetRoom(pPlayer) ? pPlayer : nullptr;
}

bool Ui(int nFlag) {
    return D2Client::UI::ui::GetFlag((eD2UIvars)nFlag) != 0;
}

int Stat(D2UnitStrc* pUnit, eD2UnitStat eStat) {
    return D2Common::Stats::StatsEx::UnitGetStatValueUnchecked(pUnit, eStat, 0);
}

int RoomLevel(D2RoomStrc* pRoom) {
    return pRoom ? (int)D2Common::DUNGEON::Dungeon::DrlgRoomGetLevelIdFromRoom(pRoom) : 0;
}

int Area() {
    D2UnitStrc* pPlayer = Player();
    return pPlayer ? RoomLevel(UnitGetRoom(pPlayer)) : 0;
}

bool IsStatic(D2UnitStrc* pUnit) {
    return pUnit->eUnitType == UNIT_OBJECT || pUnit->eUnitType == UNIT_ITEM || pUnit->eUnitType == UNIT_WARP;
}

struct Point {
    int nX, nY;
};

// The verbs' fixed places are those of the 800x600 screen. A wider or higher one has the panels and
// the middle of the view further right and down, and the belt at its bottom (AtBelt).
Point At(int nX, int nY) {
    return {nX + WideScreen_PanelShift(), nY + WideScreen_PanelShiftY()};
}
Point AtBelt(int nX, int nY) {
    return {nX + WideScreen_PanelShift(), nY + WideScreen_BottomShift()};
}

// Where the body panel shows head, neck, torso, right arm, left arm, right ring, left ring, belt,
// feet and gloves (eD2BodyLoc 1 to 10).
Point BodyPlace(int nLoc) {
    static const Point aBody[11] = {{0, 0},     {562, 93},  {620, 106}, {562, 177}, {448, 165}, {678, 165},
                                    {506, 251}, {620, 251}, {563, 251}, {678, 265}, {447, 265}};
    return At(aBody[nLoc].nX, aBody[nLoc].nY);
}

Point Pos(D2UnitStrc* pUnit) {
    if (IsStatic(pUnit)) {
        return {pUnit->pPath.pStaticPath->nPosX, pUnit->pPath.pStaticPath->nPosY};
    }
    return {D2Common::Units::GetXPosFromDynamicPathUnitInline(pUnit), D2Common::Units::GetYPosFromDynamicPathUnitInline(pUnit)};
}

Point ScreenOfPixel(int nX, int nY) {
    return {nX - D2Client::UI::Path::DrawGetWorldOffsetX(), nY - D2Client::UI::Path::DrawGetWorldOffsetY()};
}

Point ScreenOfUnit(D2UnitStrc* pUnit) {
    return ScreenOfPixel(D2Common::Units::GetScreenX(pUnit), D2Common::Units::GetScreenY(pUnit));
}

Point ScreenOfTile(int nX, int nY) {
    D2Common::Drlg::Transform::CoordsMapToScreen(&nX, &nY);
    return ScreenOfPixel(nX, nY);
}

int Dist(Point a, Point b) {
    double dX = a.nX - b.nX, dY = a.nY - b.nY;
    return (int)sqrt(dX * dX + dY * dY);
}

// The loaded rooms: the player's and every one reachable through the room lists.
constexpr int kMaxRooms = 256;
D2RoomStrc* gaRooms[kMaxRooms];
int gnRooms;

void CollectRooms() {
    gnRooms = 0;
    D2UnitStrc* pPlayer = Player();
    if (!pPlayer) {
        return;
    }
    gaRooms[gnRooms++] = UnitGetRoom(pPlayer);
    for (int i = 0; i < gnRooms; i++) {
        D2RoomStrc* pRoom = gaRooms[i];
        for (uint32_t n = 0; n < pRoom->nRoomListCount; n++) {
            D2RoomStrc* pNear = pRoom->ppRoomList[n];
            bool bKnown = !pNear;
            for (int k = 0; k < gnRooms && !bKnown; k++) {
                bKnown = gaRooms[k] == pNear;
            }
            if (!bKnown && gnRooms < kMaxRooms) {
                gaRooms[gnRooms++] = pNear;
            }
        }
    }
}

// Every unit of the loaded rooms, for the body given.
template <class F>
void ForUnits(F f) {
    CollectRooms();
    for (int i = 0; i < gnRooms; i++) {
        int nGuard = 0;
        for (D2UnitStrc* pUnit = gaRooms[i]->pUnitList; pUnit && nGuard < 512; pUnit = pUnit->pRoomNext, nGuard++) {
            f(pUnit);
        }
    }
}

// The client's own critters (chickens, ambient life) number from the same GUIDs as the server's
// units: the class tells them apart.
D2UnitStrc* FindUnit(int nType, uint32_t nGuid, int nClass) {
    D2UnitStrc* pFound = nullptr;
    ForUnits([&](D2UnitStrc* pUnit) {
        if ((int)pUnit->eUnitType == nType && pUnit->nUnitGUID == nGuid && pUnit->nClassId == nClass) {
            pFound = pUnit;
        }
    });
    return pFound;
}

D2MonStatsTxt* MonStats(D2UnitStrc* pUnit) {
    return pUnit->pUnitData.pUnitDataMonster ? pUnit->pUnitData.pUnitDataMonster->pMonStatsTxt : nullptr;
}

bool IsEnemy(D2UnitStrc* pUnit) {
    if (pUnit->eUnitType != UNIT_MONSTER || (int)pUnit->eAnimMode.eMonsterMode == 0 || (int)pUnit->eAnimMode.eMonsterMode == 12) {
        return false;
    }
    D2MonStatsTxt* pStats = MonStats(pUnit);
    // aFlagBytes[1]: bit 0 npc, bit 1 interact, bit 2 inventory, ... killable (monstats.txt order).
    return pStats && !pStats->npc && pStats->killable && pStats->Align == 0;
}

void ItemCode(D2UnitStrc* pItem, char* szCode) {
    D2ItemsTxt* pTxt = D2Common::DATATBLS::ItemTbls::ItemsGetLine(pItem->nClassId);
    uint32_t nCode = pTxt ? (uint32_t)pTxt->dwCode : 0;
    for (int i = 0; i < 4; i++) {
        char c = (char)(nCode >> (i * 8));
        szCode[i] = c == ' ' ? '\0' : c;
    }
    szCode[4] = '\0';
}

bool Identified(D2UnitStrc* pItem) {
    return D2Common::ITEMS::Items::CheckItemFlag(pItem, ITEMFLAG_IDENTIFIED, 0, (char*)"script");
}

bool Damaged(D2UnitStrc* pItem) {
    int nMax = Stat(pItem, UNITSTAT_maxdurability);
    return nMax > 0 && Stat(pItem, UNITSTAT_durability) < nMax;
}

bool ItemMatches(D2UnitStrc* pItem, const char* szWant) {
    if (!strcmp(szWant, "@unid")) {
        return !Identified(pItem);
    }
    if (!strcmp(szWant, "@damaged")) {
        return Damaged(pItem);
    }
    char szCode[8];
    ItemCode(pItem, szCode);
    if (!strcmp(szWant, "any")) {
        return true;
    }
    if (!strcmp(szWant, "gold")) {
        return !strcmp(szCode, "gld");
    }
    size_t nLen = strlen(szWant);
    if (nLen && szWant[nLen - 1] == '*') {
        return !strncmp(szCode, szWant, nLen - 1);
    }
    return !strcmp(szCode, szWant);
}

int ItemMode(D2UnitStrc* pItem) {
    return (int)pItem->eAnimMode.eItemMode;
}

template <class F>
void ForInventory(D2UnitStrc* pOwner, F f) {
    if (!pOwner || !pOwner->pInventory) {
        return;
    }
    int nGuard = 0;
    for (D2UnitStrc* pItem = D2Common::INVENTORY::Inventory::GetFirstItem(pOwner->pInventory); pItem && nGuard < 512;
         pItem = D2Common::INVENTORY::Inventory::GetNextItem(pItem), nGuard++) {
        f(pItem);
    }
}

// The NPC whose menu or shop is open is the last one clicked.
uint32_t gnLastNpc;
int gnLastNpcClass;

// The grid of the stash or the cube as the game lays it out (inventory.txt, records 12 and 9).
constexpr int kStashGrid = 0xc, kCubeGrid = 9;
Point GridCell(int nGrid, int nCol, int nRow, int nW, int nH) {
    D2GridScreenCoordinates tGrid = {};
    D2Common::DATATBLS::TokTbls::GetGridDimensions(nGrid, D2Client::UI::Inv::nScreenMode, &tGrid);
    return {tGrid.nPixelLeft + nCol * tGrid.nCellWidth + nW * tGrid.nCellWidth / 2,
            tGrid.nTop + nRow * tGrid.nCellHeight + nH * tGrid.nCellHeight / 2};
}

// Whether an item of the player's or a vendor's is in the place named.
bool IsIn(D2UnitStrc* pItem, const char* szWhere) {
    const int nMode = ItemMode(pItem), nPage = (int)pItem->pUnitData.pUnitDataItem->ePage;
    return !strcmp(szWhere, "belt") ? nMode == 2
           : !strcmp(szWhere, "body") ? nMode == 1
           : !strcmp(szWhere, "inv") ? nMode == 0 && nPage == 0
           : !strcmp(szWhere, "stash") ? nMode == 0 && nPage == INVPAGE_STASH
           : !strcmp(szWhere, "cube") ? nMode == 0 && nPage == INVPAGE_CUBE
                                      : true;
}

// Where an item shows on the screen: the inventory, vendor, stash, cube, belt and body panels.
bool ItemScreen(D2UnitStrc* pItem, const char* szWhere, Point* pPoint) {
    D2UnitDataItemStrc* pData = pItem->pUnitData.pUnitDataItem;
    Point tCell = Pos(pItem);
    D2ItemsTxt* pTxt = D2Common::DATATBLS::ItemTbls::ItemsGetLine(pItem->nClassId);
    int nW = pTxt ? pTxt->bInvWidth : 1, nH = pTxt ? pTxt->bInvHeight : 1;
    if (!strcmp(szWhere, "inv")) {
        *pPoint = At(418 + tCell.nX * 29 + nW * 29 / 2, 315 + tCell.nY * 29 + nH * 29 / 2);
    } else if (!strcmp(szWhere, "shop")) {
        *pPoint = At(95 + tCell.nX * 29 + nW * 29 / 2, 124 + tCell.nY * 29 + nH * 29 / 2);
    } else if (!strcmp(szWhere, "stash")) {
        *pPoint = GridCell(kStashGrid, tCell.nX, tCell.nY, nW, nH);  // the game's own grid: already shifted
    } else if (!strcmp(szWhere, "cube")) {
        *pPoint = GridCell(kCubeGrid, tCell.nX, tCell.nY, nW, nH);
    } else if (!strcmp(szWhere, "belt")) {
        *pPoint = AtBelt(436 + (tCell.nX % 4) * 31, 580 - (tCell.nX / 4) * 32);
    } else if (!strcmp(szWhere, "body")) {
        int nLoc = (int)pData->eBodyLoc;
        if (nLoc < 1 || nLoc > 10) {
            return false;
        }
        *pPoint = BodyPlace(nLoc);
    } else {
        return false;
    }
    return true;
}

D2UnitStrc* FindOwnedItem(const char* szCode, const char* szWhere) {
    D2UnitStrc* pFound = nullptr;
    D2UnitStrc* pOwner = !strcmp(szWhere, "shop") ? FindUnit(UNIT_MONSTER, gnLastNpc, gnLastNpcClass) : Player();
    ForInventory(pOwner, [&](D2UnitStrc* pItem) {
        if (!pFound && ItemMatches(pItem, szCode) && IsIn(pItem, szWhere)) {
            pFound = pItem;
        }
    });
    return pFound;
}

// " states=<id>,..." (States.txt's ids) as the client has them on the unit.
void States(D2UnitStrc* pUnit) {
    fprintf(stderr, " states=");
    // Past the table's end the game answers no.
    for (int i = 0, n = 0; i < 256; i++) {
        if (D2Common::DATATBLS::ItemStats::StatsGetState(pUnit, (eD2States)i)) {
            fprintf(stderr, "%s%d", n++ ? "," : "", i);
        }
    }
}

void State(const char* szLabel) {
    D2UnitStrc* pPlayer = Player();
    if (!pPlayer) {
        fprintf(stderr, "script: STATE %s not in game\n", szLabel);
        return;
    }
    Point t = Pos(pPlayer);
    int nItems = 0, nBelt = 0, nBody = 0;
    ForInventory(pPlayer, [&](D2UnitStrc* pItem) {
        int nMode = ItemMode(pItem);
        nMode == 1 ? nBody++ : nMode == 2 ? nBelt++ : nItems++;
    });
    fprintf(stderr,
            "script: STATE %s area=%d pos=%d,%d life=%d/%d mana=%d/%d level=%d exp=%d statpts=%d skillpts=%d "
            "str=%d dex=%d vit=%d ene=%d gold=%d inv=%d belt=%d body=%d\n",
            szLabel, Area(), t.nX, t.nY, Stat(pPlayer, UNITSTAT_hitpoints) >> 8, Stat(pPlayer, UNITSTAT_maxhp) >> 8,
            Stat(pPlayer, UNITSTAT_mana) >> 8, Stat(pPlayer, UNITSTAT_maxmana) >> 8, Stat(pPlayer, UNITSTAT_level),
            Stat(pPlayer, UNITSTAT_experience), Stat(pPlayer, UNITSTAT_statpts), Stat(pPlayer, UNITSTAT_newskills),
            Stat(pPlayer, UNITSTAT_strength), Stat(pPlayer, UNITSTAT_dexterity), Stat(pPlayer, UNITSTAT_vitality),
            Stat(pPlayer, UNITSTAT_energy), Stat(pPlayer, UNITSTAT_gold), nItems, nBelt, nBody);
    fprintf(stderr, "script: UI %s", szLabel);
    for (int i = 0; i < 38; i++) {
        if (Ui(i)) {
            fprintf(stderr, " %d", i);
        }
    }
    fprintf(stderr, "\n");
    fprintf(stderr, "script: STATES %s", szLabel);
    States(pPlayer);
    fputc('\n', stderr);
}

void Items() {
    auto Print = [](const char* szOwner, D2UnitStrc* pItem) {
        char szCode[8];
        ItemCode(pItem, szCode);
        Point t = Pos(pItem);
        D2UnitDataItemStrc* pData = pItem->pUnitData.pUnitDataItem;
        fprintf(stderr, "script: ITEM %s %s guid=%u mode=%d page=%d body=%d cell=%d,%d quality=%d dur=%d/%d id=%d\n",
                szOwner, szCode, pItem->nUnitGUID, ItemMode(pItem), (int)pData->ePage, (int)pData->eBodyLoc, t.nX, t.nY,
                (int)pData->eQuality, Stat(pItem, UNITSTAT_durability), Stat(pItem, UNITSTAT_maxdurability),
                Identified(pItem) ? 1 : 0);
    };
    D2UnitStrc* pPlayer = Player();
    if (!pPlayer) {
        return;
    }
    ForInventory(pPlayer, [&](D2UnitStrc* pItem) { Print("player", pItem); });
    if (pPlayer->pInventory && pPlayer->pInventory->pCursorItem) {
        Print("cursor", pPlayer->pInventory->pCursorItem);
    }
    if (Ui(UI_NPCSHOP)) {
        D2UnitStrc* pNpc = FindUnit(UNIT_MONSTER, gnLastNpc, gnLastNpcClass);
        ForInventory(pNpc,[&](D2UnitStrc* pItem) { Print("shop", pItem); });
    }
}

void Look(int nRadius) {
    D2UnitStrc* pPlayer = Player();
    if (!pPlayer) {
        return;
    }
    Point tMe = Pos(pPlayer);
    ForUnits([&](D2UnitStrc* pUnit) {
        if (pUnit == pPlayer || pUnit->eUnitType == UNIT_MISSILE || !pUnit->pPath.pDynamicPath) {
            return;
        }
        Point t = Pos(pUnit);
        if (Dist(tMe, t) > nRadius) {
            return;
        }
        Point s = ScreenOfUnit(pUnit);
        char szCode[8] = "";
        if (pUnit->eUnitType == UNIT_ITEM) {
            ItemCode(pUnit, szCode);
        }
        const char* szName = "";
        if (pUnit->eUnitType == UNIT_OBJECT) {
            D2ObjectsTxt* pTxt = D2Common::DATATBLS::ObjectTbls::ObjectsGetLine(pUnit->nClassId);
            szName = pTxt ? pTxt->Name : "";
        }
        fprintf(stderr, "script: UNIT type=%d class=%d %s%s guid=%u mode=%d pos=%d,%d screen=%d,%d%s",
                (int)pUnit->eUnitType, pUnit->nClassId, szCode, szName, pUnit->nUnitGUID, (int)pUnit->eAnimMode.eMonsterMode,
                t.nX, t.nY, s.nX, s.nY, IsEnemy(pUnit) ? " enemy" : "");
        if (pUnit->eUnitType == UNIT_MONSTER) {
            fprintf(stderr, " life=%d/%d", Stat(pUnit, UNITSTAT_hitpoints), Stat(pUnit, UNITSTAT_maxhp));
            States(pUnit);
        }
        fputc('\n', stderr);
    });
}

// ---- the level as the client's DRLG has it, loaded or not ----

D2DrlgLevelStrc* LevelStruct(int nLevel) {
    D2UnitStrc* pPlayer = Player();
    if (!pPlayer || !pPlayer->pDrlgAct || !pPlayer->pDrlgAct->pDrlg) {
        return nullptr;
    }
    for (D2DrlgLevelStrc* p = pPlayer->pDrlgAct->pDrlg->pLevel; p; p = p->pLevelNext) {
        if (p->eD2LevelId == nLevel) {
            return p;
        }
    }
    return nullptr;
}

Point Center(D2RoomExStrc* pRoomEx) {
    return {pRoomEx->sCoords.WorldPosition.x * 5 + pRoomEx->sCoords.WorldSize.x * 5 / 2,
            pRoomEx->sCoords.WorldPosition.y * 5 + pRoomEx->sCoords.WorldSize.y * 5 / 2};
}

void Presets() {
    D2DrlgLevelStrc* pLevel = LevelStruct(Area());
    if (!pLevel) {
        return;
    }
    fprintf(stderr, "script: LEVEL %d rooms=%d\n", pLevel->eD2LevelId, pLevel->nRoomExCount);
    for (D2RoomExStrc* pRoomEx = pLevel->pRoomExFirst; pRoomEx; pRoomEx = pRoomEx->pRoomExNext) {
        for (D2PresetUnitStrc* p = pRoomEx->pPresetUnit; p; p = p->pPresetUnitNext) {
            D2ObjectsTxt* pTxt = p->eType == UNIT_OBJECT && p->nClassId < 573 ? D2Common::DATATBLS::ObjectTbls::ObjectsGetLine(p->nClassId) : nullptr;
            if (p->eType == UNIT_OBJECT && (!pTxt || !pTxt->OperateFn)) {
                continue;  // scenery
            }
            fprintf(stderr, "script: PRESET type=%d class=%d %s pos=%d,%d\n", (int)p->eType, p->nClassId,
                    pTxt ? pTxt->Name : "", pRoomEx->sCoords.WorldPosition.x * 5 + p->nPosX,
                    pRoomEx->sCoords.WorldPosition.y * 5 + p->nPosY);
        }
        for (D2DrlgRoomExRoomTileNodeStrc* p = pRoomEx->pRoomTileNodes; p; p = p->pRoomTileNext) {
            if (p->pRoomEx && p->pRoomEx->pLevel) {
                fprintf(stderr, "script: WARP to=%d room=%d,%d\n", p->pRoomEx->pLevel->eD2LevelId, Center(pRoomEx).nX,
                        Center(pRoomEx).nY);
            }
        }
    }
}

// ---- paths ----

// A cave can be longer than 640 subtiles. The arrays grow to the area, and only in a scripted run.
constexpr int kGrid = 1600;
std::vector<uint16_t> gaCollision;
std::vector<int> gaFrom, gaQueue;
constexpr uint16_t kWalkMask = 0x1C09;  // wall, player block, object, closed door, no path
Point gtOrigin;
int gnGridW, gnGridH;

// The rooms walked past, with their collision, as a player remembers the map: the game keeps only
// those near the player loaded, and the way out of a cave leads through others.
struct SeenRoom {
    int nX, nY, nW, nH, nLevel;
    std::vector<uint16_t> aCells;
};
std::vector<SeenRoom> gaSeen;

SeenRoom* FindSeen(int nX, int nY, int nLevel) {
    for (SeenRoom& t : gaSeen) {
        if (t.nX == nX && t.nY == nY && t.nLevel == nLevel) {
            return &t;
        }
    }
    return nullptr;
}

void Remember() {
    for (int i = 0; i < gnRooms; i++) {
        D2RoomCollisionGridStrc* p = gaRooms[i]->pCollisionGrid;
        if (!p) {
            continue;
        }
        const int nX = p->sCoords.dwXStart, nY = p->sCoords.dwYStart, nW = p->sCoords.dwXSize, nH = p->sCoords.dwYSize;
        const int nLevel = RoomLevel(gaRooms[i]);
        SeenRoom* pSeen = FindSeen(nX, nY, nLevel);
        if (!pSeen) {
            gaSeen.push_back({nX, nY, nW, nH, nLevel, {}});
            pSeen = &gaSeen.back();
        }
        pSeen->aCells.assign(p->pMapStart, p->pMapStart + nW * nH);
    }
}

void BuildGrid() {
    CollectRooms();
    Remember();
    // From the player outward, as far as the grid holds: the area's rooms, loaded or remembered, then
    // the loaded ones of others. Beside a cave's mouth the moor outside is loaded too, and lies
    // thousands of subtiles away: a grid that began there did not hold the player.
    const int nArea = Area();
    const Point tMe = Player() ? Pos(Player()) : Point{0, 0};
    int nMinX = tMe.nX, nMinY = tMe.nY, nMaxX = tMe.nX + 1, nMaxY = tMe.nY + 1;
    const auto Hold = [&](int nX, int nY, int nW, int nH) {
        const int nX0 = nX < nMinX ? nX : nMinX, nY0 = nY < nMinY ? nY : nMinY;
        const int nX1 = nX + nW > nMaxX ? nX + nW : nMaxX, nY1 = nY + nH > nMaxY ? nY + nH : nMaxY;
        if (nX1 - nX0 <= kGrid && nY1 - nY0 <= kGrid) {
            nMinX = nX0, nMinY = nY0, nMaxX = nX1, nMaxY = nY1;
        }
    };
    for (const SeenRoom& t : gaSeen) {
        if (t.nLevel == nArea) {
            Hold(t.nX, t.nY, t.nW, t.nH);
        }
    }
    for (int i = 0; i < gnRooms; i++) {
        if (D2RoomCollisionGridStrc* p = gaRooms[i]->pCollisionGrid) {
            Hold(p->sCoords.dwXStart, p->sCoords.dwYStart, p->sCoords.dwXSize, p->sCoords.dwYSize);
        }
    }
    gtOrigin = {nMinX, nMinY};
    gnGridW = nMaxX - nMinX;
    gnGridH = nMaxY - nMinY;
    gaCollision.assign(gnGridW * gnGridH, kWalkMask);
    for (const SeenRoom& t : gaSeen) {
        for (int y = 0; t.nLevel == nArea && y < t.nH; y++) {
            for (int x = 0; x < t.nW; x++) {
                const int gx = t.nX + x - nMinX, gy = t.nY + y - nMinY;
                if (gx >= 0 && gy >= 0 && gx < gnGridW && gy < gnGridH) {
                    gaCollision[gy * gnGridW + gx] = t.aCells[y * t.nW + x];
                }
            }
        }
    }
    for (int i = 0; i < gnRooms; i++) {
        D2RoomCollisionGridStrc* p = gaRooms[i]->pCollisionGrid;
        if (!p) {
            continue;
        }
        for (int y = 0; y < p->sCoords.dwYSize; y++) {
            for (int x = 0; x < p->sCoords.dwXSize; x++) {
                int gx = p->sCoords.dwXStart + x - nMinX, gy = p->sCoords.dwYStart + y - nMinY;
                if (gx >= 0 && gy >= 0 && gx < gnGridW && gy < gnGridH) {
                    gaCollision[gy * gnGridW + gx] = (uint16_t)p->pMapStart[y * p->sCoords.dwXSize + x];
                }
            }
        }
    }
}

bool Free(int x, int y, bool bWide) {
    if (x < 1 || y < 1 || x >= gnGridW - 1 || y >= gnGridH - 1) {
        return false;
    }
    int i = y * gnGridW + x;
    if (gaCollision[i] & kWalkMask) {
        return false;
    }
    return !bWide || !((gaCollision[i - 1] | gaCollision[i + 1] | gaCollision[i - gnGridW] | gaCollision[i + gnGridW]) & kWalkMask);
}

constexpr int kMaxPath = 4096;
Point gaPath[kMaxPath];
int gnPath;

// Breadth first from tFrom; the path to tTo, or to the reached cell nearest to it. Returns how far
// that cell is from tTo, -1 with no start.
int FindPath(Point tFrom, Point tTo, bool bWide) {
    BuildGrid();
    gnPath = 0;
    int sx = tFrom.nX - gtOrigin.nX, sy = tFrom.nY - gtOrigin.nY;
    if (sx < 0 || sy < 0 || sx >= gnGridW || sy >= gnGridH) {
        return -1;
    }
    gaFrom.assign(gnGridW * gnGridH, -1);
    gaQueue.resize(gnGridW * gnGridH);
    int nStart = sy * gnGridW + sx, nHead = 0, nTail = 0, nBest = nStart, nBestDist = Dist(tFrom, tTo);
    gaFrom[nStart] = nStart;
    gaQueue[nTail++] = nStart;
    static const int aStep[8][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
    while (nHead < nTail && nBestDist > 0) {
        int nCell = gaQueue[nHead++], cx = nCell % gnGridW, cy = nCell / gnGridW;
        for (int n = 0; n < 8; n++) {
            int x = cx + aStep[n][0], y = cy + aStep[n][1], nNext = y * gnGridW + x;
            if (!Free(x, y, bWide) || gaFrom[nNext] >= 0) {
                continue;
            }
            gaFrom[nNext] = nCell;
            gaQueue[nTail++] = nNext;
            int nDist = Dist({x + gtOrigin.nX, y + gtOrigin.nY}, tTo);
            if (nDist < nBestDist) {
                nBestDist = nDist;
                nBest = nNext;
            }
        }
    }
    static Point aBack[kMaxPath];
    int nBack = 0;
    for (int i = nBest; i != nStart && nBack < kMaxPath; i = gaFrom[i]) {
        aBack[nBack++] = {i % gnGridW + gtOrigin.nX, i / gnGridW + gtOrigin.nY};
    }
    while (nBack) {
        gaPath[gnPath++] = aBack[--nBack];
    }
    return nBestDist;
}

// A goal outside the loaded rooms: walk the DRLG's room graph and aim at the last loaded room on
// the way there.
Point Waypointed(Point tGoal) {
    D2UnitStrc* pPlayer = Player();
    D2RoomExStrc* pStart = UnitGetRoom(pPlayer)->pRoomEx;
    constexpr int kMax = 2048;
    static D2RoomExStrc* aQueue[kMax];
    static int aFrom[kMax];
    int nHead = 0, nTail = 0, nBest = 0, nBestDist = 1 << 30;
    aQueue[nTail] = pStart;
    aFrom[nTail++] = 0;
    while (nHead < nTail) {
        D2RoomExStrc* p = aQueue[nHead];
        int nDist = Dist(Center(p), tGoal);
        if (nDist < nBestDist) {
            nBestDist = nDist;
            nBest = nHead;
        }
        for (int n = 0; n < p->nDrlgRoomsExNearCount; n++) {
            D2RoomExStrc* pNear = p->ppDrlgRoomsExNear[n];
            bool bKnown = !pNear;
            for (int k = 0; k < nTail && !bKnown; k++) {
                bKnown = aQueue[k] == pNear;
            }
            if (!bKnown && nTail < kMax) {
                aQueue[nTail] = pNear;
                aFrom[nTail++] = nHead;
            }
        }
        nHead++;
    }
    // Back from the best room to the first one that is loaded, or was.
    int i = nBest;
    while (i && !aQueue[i]->pRoom && !FindSeen(aQueue[i]->sCoords.WorldPosition.x * 5, aQueue[i]->sCoords.WorldPosition.y * 5, Area())) {
        i = aFrom[i];
    }
    D2RoomExStrc* pAim = aQueue[i];
    if (i == nBest) {
        return tGoal;
    }
    return Center(pAim);
}

// ---- acting ----

struct Action {
    uint64_t nAt;
    int nKind;  // 0 move, 1 down, 2 up, 3 keydown, 4 keyup
    Point t;
    bool bRight;
    char szKey[24];
};
Action gaActions[16];
int gnActions, gnAction;
uint64_t gnNow;
int gbHolding;  // a mouse button is down
Point gtHeld;
bool gbHeldRight;

void Queue(int nDelay, int nKind, Point t, bool bRight = false, const char* szKey = "") {
    if (gnActions == 16) {
        return;
    }
    Action& a = gaActions[gnActions++];
    a.nAt = (gnActions > 1 ? gaActions[gnActions - 2].nAt : gnNow) + nDelay;
    a.nKind = nKind;
    a.t = t;
    a.bRight = bRight;
    snprintf(a.szKey, sizeof(a.szKey), "%s", szKey);
}

void Click(Point t, bool bRight = false, const char* szModifier = nullptr) {
    Queue(0, 0, t);
    if (szModifier) {
        Queue(60, 3, t, false, szModifier);
    }
    Queue(90, 1, t, bRight);
    Queue(130, 2, t, bRight);
    if (szModifier) {
        Queue(60, 4, t, false, szModifier);
    }
}

void Press(const char* szKey) {
    Queue(0, 3, {0, 0}, false, szKey);
    Queue(90, 4, {0, 0}, false, szKey);
}

bool Pump(const Input& tInput) {
    while (gnAction < gnActions && gaActions[gnAction].nAt <= gnNow) {
        const Action& a = gaActions[gnAction++];
        switch (a.nKind) {
            case 0: tInput.pfnMove(a.t.nX, a.t.nY); break;
            case 1:
            case 2: tInput.pfnButton(a.t.nX, a.t.nY, a.bRight, a.nKind == 1); break;
            default: tInput.pfnKey(a.szKey, a.nKind == 3, a.nKind == 4); break;
        }
        return true;  // one a frame, so the game sees each
    }
    if (gnAction < gnActions) {
        return true;
    }
    gnAction = gnActions = 0;
    return false;
}

// The hireling's portrait, bar and name, top left: a click there opens her panel over the left half.
bool OnPortrait(Point t) {
    return Ui(UI_HIREICONS) && t.nX < 80 && t.nY < 80;
}

bool OnPlayfield(Point t) {
    // A panel covers its half of the middle 800, and the art of a wider view what is beside it.
    int nWidth = WideScreen_Width();
    int nLeft = Ui(UI_NPCSHOP) || Ui(UI_WAYPOINT) || Ui(UI_STATSCREEN) || Ui(UI_QUESTSCREEN) || Ui(UI_STASH) || Ui(UI_MERCINV) ? At(410, 0).nX : 20;
    if (OnPortrait(t)) {
        return false;
    }
    int nRight = Ui(UI_INVENTORY) || Ui(UI_SKILLTREE) ? At(390, 0).nX : nWidth - 20;
    if (Ui(UI_HELPSCREENBTN) && t.nX > nWidth - 85 && t.nY > 385 && t.nY < 445) {
        return false;
    }
    return t.nX >= nLeft && t.nX <= nRight && t.nY >= 30 && t.nY <= 530 + WideScreen_BottomShift();
}

// Closes whatever panel would swallow a click on the ground. Returns false when there is none.
bool ClosePanels() {
    static const int aPanels[] = {UI_INVENTORY, UI_STATSCREEN, UI_SKILLTREE, UI_NPCMENU, UI_NPCSHOP, UI_ESCMENU,
                                  UI_QUESTSCREEN, UI_QUESTSCROLL, UI_WAYPOINT, UI_STASH, UI_CHATBOX, UI_MERCINV};
    // Not UI_QUESTLOG: that is the button a new quest shows. Escape leaves it and opens the menu.
    // The help screen covers everything; a walking click can open it from its button.
    if (Ui(UI_HELPSCREEN)) {
        Press("H");
        Queue(300, 0, At(400, 250));
        return true;
    }
    for (int nPanel : aPanels) {
        if (Ui(nPanel)) {
            Press("Escape");
            Queue(300, 0, At(400, 250));
            return true;
        }
    }
    return false;
}

struct Verb {
    uint64_t nStart, nLimit, nNext, nProgress;
    Point tLast;
    int nStuck;
    uint32_t nTarget;
    int nTargetClass;
    int nTargetLife, nTargetDist;
    int nRounds, nRoundKilled;
    uint32_t nItem;
    int nItemClass, nLoot;
    uint64_t nTargetSince;
    int nHover;
    int nKilled, nWant, nRadius, nLevel;
    int nClicks;
    Point aVisited[512];
    int nVisited;
    uint32_t aSkip[256];
    int nSkip;
    Point tRoam;
    uint64_t nRoamSince;
    int nFromArea;
    Point tSeen;  // "object": where it stood when last in sight
    bool bSeen;
    int nOptional;
    bool bWear;    // "kill damaged"
    bool bImmune;  // "kill immune"
    bool bCold;    // that, or "kill cold"
    int nCastsAtTarget;
    bool bFetch;  // "mercfight": on the way back to her
};
Verb gtVerb;
// Spells the player was seen to begin (player mode 10). Mana does not show one: it is back at once.
int gnCasts;
uint64_t gnLimitMs = 120000;

// One walking click toward a subtile, throttled. Jitters when the player has not moved.
void WalkToward(Point tGoal) {
    D2UnitStrc* pPlayer = Player();
    if (!pPlayer || gnNow < gtVerb.nNext || ClosePanels()) {
        return;
    }
    Point tMe = Pos(pPlayer);
    if (Dist(tMe, gtVerb.tLast) < 2) {
        gtVerb.nStuck++;
    } else {
        gtVerb.nStuck = 0;
        gtVerb.tLast = tMe;
    }
    Point tAim = Waypointed(tGoal);
    int nWide = FindPath(tMe, tAim, true);
    int nLength = gnPath;
    static Point aWide[kMaxPath];
    memcpy(aWide, gaPath, sizeof(Point) * nLength);
    int nThin = FindPath(tMe, tAim, false);
    if (nWide >= 0 && nWide <= nThin + 2 && nLength) {
        memcpy(gaPath, aWide, sizeof(Point) * nLength);
        gnPath = nLength;
    }
    // Where an exit lies past the loaded rooms, aim straight on.
    Point tStep = gnPath ? gaPath[0] : tAim;
    for (int i = 0; i < gnPath && i < 16; i++) {
        if (OnPlayfield(ScreenOfTile(gaPath[i].nX, gaPath[i].nY))) {
            tStep = gaPath[i];
        }
    }
    if (gtVerb.nStuck == 40) {
        // The map as the search saw it, a sign for 8 by 8 subtiles: . reached, o open and not reached, # neither.
        fprintf(stderr, "script: STUCK at %d,%d goal %d,%d aim %d,%d path %d, nearest %d (wide %d); grid %d,%d %dx%d, %d rooms known\n",
                tMe.nX, tMe.nY, tGoal.nX, tGoal.nY, tAim.nX, tAim.nY, gnPath, nThin, nWide, gtOrigin.nX, gtOrigin.nY, gnGridW, gnGridH,
                (int)gaSeen.size());
        for (int y = 0; y < gnGridH; y += 8) {
            char szRow[kGrid / 8 + 1];
            int n = 0;
            for (int x = 0; x < gnGridW; x += 8) {
                char c = '#';
                for (int i = 0; i < 64 && c != '.'; i++) {
                    const int gx = x + i % 8, gy = y + i / 8;
                    if (gx < gnGridW && gy < gnGridH && !(gaCollision[gy * gnGridW + gx] & kWalkMask)) {
                        c = gaFrom[gy * gnGridW + gx] >= 0 ? '.' : 'o';
                    }
                }
                const int nMeX = tMe.nX - gtOrigin.nX, nMeY = tMe.nY - gtOrigin.nY;
                const int nAimX = tAim.nX - gtOrigin.nX, nAimY = tAim.nY - gtOrigin.nY;
                if (nAimX / 8 == x / 8 && nAimY / 8 == y / 8) c = 'G';
                if (nMeX / 8 == x / 8 && nMeY / 8 == y / 8) c = '@';
                szRow[n++] = c;
            }
            szRow[n] = 0;
            fprintf(stderr, "script: MAP %s\n", szRow);
        }
    }
    if (gtVerb.nStuck > 3) {
        // Not rand(): the game's own run must stay the same with the verbs as without.
        tStep.nX += (gtVerb.nStuck * 7) % 17 - 8;
        tStep.nY += (gtVerb.nStuck * 11) % 17 - 8;
    }
    Point s = ScreenOfTile(tStep.nX, tStep.nY);
    if (s.nX < 20) s.nX = 20;
    if (s.nX > WideScreen_Width() - 20) s.nX = WideScreen_Width() - 20;
    if (s.nY < 30) s.nY = 30;
    if (s.nY > 530 + WideScreen_BottomShift()) s.nY = 530 + WideScreen_BottomShift();
    if (OnPortrait(s)) s.nY = 80;
    // A unit under the cursor would be attacked or talked to: nudge off it.
    if (D2Client::GAME::Select::GetSelectedUnit() && gtVerb.nHover < 4) {
        static const Point aNudge[4] = {{40, 0}, {-40, 0}, {0, 40}, {0, -40}};
        s.nX += aNudge[gtVerb.nHover].nX;
        s.nY += aNudge[gtVerb.nHover].nY;
        gtVerb.nHover++;
        Queue(0, 0, s);
        gtVerb.nNext = gnNow + 100;
        return;
    }
    gtVerb.nHover = 0;
    Click(s);
    gtVerb.nNext = gnNow + 350;
}

// An item lies flat: its sprite is around the ground point, not above it.
const int aFlat[9][2] = {{0, 0}, {0, -5}, {0, -10}, {8, -3}, {-8, -3}, {0, 5}, {16, -8}, {-16, -8}, {0, -16}};

// Puts the cursor on a unit and clicks it once the game says it is selected.
bool ClickUnit(D2UnitStrc* pUnit) {
    static const int aOffset[][2] = {{0, -20}, {0, -45}, {0, -5}, {-12, -30}, {12, -30}, {0, -70}, {0, 8}, {25, -15}, {-25, -15}};
    Point s = ScreenOfUnit(pUnit);
    int nTry = gtVerb.nHover % 9;
    const int* pOffset = pUnit->eUnitType == UNIT_ITEM ? aFlat[nTry] : aOffset[nTry];
    Point t = {s.nX + pOffset[0], s.nY + pOffset[1]};
    if (gtVerb.nHover && gtVerb.nHover % 45 == 0) {
        fprintf(stderr, "script: the cursor at %d,%d does not select type %d guid=%u (selected %d, locked %d)\n", t.nX, t.nY,
                (int)pUnit->eUnitType, pUnit->nUnitGUID,
                D2Client::GAME::Select::GetSelectedUnit() ? (int)D2Client::GAME::Select::GetSelectedUnit()->nUnitGUID : -1,
                (int)D2Client::_Selection::bCanSelectUnit);
    }
    if (D2Client::GAME::Select::GetSelectedUnit() == pUnit) {
        Click(t);
        gtVerb.nNext = gnNow + 600;
        return true;
    }
    gtVerb.nHover++;
    // An attack whose target is gone when it starts leaves the game selecting nothing under the cursor
    // until the next press (bCanSelectUnit is that lock, whatever its name says). A player just clicks
    // again: so does this, and only then. Whatever else keeps a unit from being selected still fails.
    if (gtVerb.nHover % 9 == 0 && D2Client::_Selection::bCanSelectUnit && !D2Client::GAME::Select::GetSelectedUnit()) {
        fprintf(stderr, "script: the selection is locked: pressing at %d,%d\n", t.nX, t.nY);
        Click(t);
        gtVerb.nNext = gnNow + 600;
        return false;
    }
    Queue(0, 0, t);
    gtVerb.nNext = gnNow + 80;
    return false;
}

void Release() {
    if (gbHolding) {
        Queue(0, 2, gtHeld, gbHeldRight);
        gbHolding = 0;
    }
}

// Drinks from the belt when life is low.
void Heal() {
    D2UnitStrc* pPlayer = Player();
    static uint64_t nLast;
    if (!pPlayer || gnNow < nLast + 4000) {
        return;
    }
    if ((Stat(pPlayer, UNITSTAT_hitpoints) >> 8) * 100 > (Stat(pPlayer, UNITSTAT_maxhp) >> 8) * 55) {
        return;
    }
    ForInventory(pPlayer, [&](D2UnitStrc* pItem) {
        if (nLast + 4000 > gnNow || ItemMode(pItem) != 2 || !ItemMatches(pItem, "hp*") || Pos(pItem).nX > 3) {
            return;
        }
        char szKey[2] = {(char)('1' + Pos(pItem).nX), 0};
        fprintf(stderr, "script: drinking the potion in belt slot %s\n", szKey);
        Press(szKey);
        nLast = gnNow;
    });
}

// Whether the verb is after such a monster: "kill cold" and "kill immune" want those immune to cold in Hell.
bool Wanted(D2UnitStrc* pMonster) {
    return !gtVerb.bCold || MonStats(pMonster)->aResCo[2] >= 100;
}

bool Skipped(uint32_t nGuid) {
    for (int i = 0; i < gtVerb.nSkip; i++) {
        if (gtVerb.aSkip[i] == nGuid) {
            return true;
        }
    }
    return false;
}

// The next room of the area not yet visited, nearest first.
bool NextRoom(Point* pGoal) {
    D2DrlgLevelStrc* pLevel = LevelStruct(Area());
    if (!pLevel) {
        return false;
    }
    Point tMe = Pos(Player());
    int nBest = 1 << 30;
    for (D2RoomExStrc* p = pLevel->pRoomExFirst; p; p = p->pRoomExNext) {
        Point c = Center(p);
        bool bSeen = false;
        for (int i = 0; i < gtVerb.nVisited && !bSeen; i++) {
            bSeen = Dist(gtVerb.aVisited[i], c) < 3;
        }
        if (!bSeen && Dist(tMe, c) < nBest) {
            nBest = Dist(tMe, c);
            *pGoal = c;
        }
    }
    return nBest != 1 << 30;
}

void Visit(Point t) {
    if (gtVerb.nVisited < 512) {
        gtVerb.aVisited[gtVerb.nVisited++] = t;
    }
}

bool IsDead(D2UnitStrc* pPlayer) {
    int nMode = (int)pPlayer->eAnimMode.ePlayerMode;
    return nMode == 0 || nMode == 17;
}

// Whether Fight would find a monster to attack so near.
bool EnemyWithin(int nRadius) {
    const Point tMe = Pos(Player());
    bool bNear = false;
    ForUnits([&](D2UnitStrc* pUnit) {
        bNear = bNear || (IsEnemy(pUnit) && RoomLevel(UnitGetRoom(pUnit)) == Area() && !Skipped(pUnit->nUnitGUID) && Dist(tMe, Pos(pUnit)) < nRadius);
    });
    return bNear;
}

// Attacks monsters; nWant 0 means every one of the area.
Status Fight() {
    D2UnitStrc* pPlayer = Player();
    if (!pPlayer) {
        return kRunning;
    }
    if (IsDead(pPlayer)) {
        fprintf(stderr, "script: the player died\n");
        Release();
        return kFailed;
    }
    Heal();
    Point tMe = Pos(pPlayer);
    D2UnitStrc* pTarget = gtVerb.nTarget ? FindUnit(UNIT_MONSTER, gtVerb.nTarget, gtVerb.nTargetClass) : nullptr;
    if (gtVerb.nTarget && (!pTarget || !IsEnemy(pTarget))) {
        if (pTarget) {
            gtVerb.nKilled++;
            fprintf(stderr, "script: killed monster class=%d guid=%u (%d)\n", pTarget->nClassId, pTarget->nUnitGUID, gtVerb.nKilled);
        }
        gtVerb.nTarget = 0;
        Release();
        return kRunning;
    }
    bool bWorn = false;
    if (gtVerb.bWear) {
        ForInventory(pPlayer, [&](D2UnitStrc* pItem) { bWorn = bWorn || (ItemMode(pItem) == 1 && Damaged(pItem)); });
    }
    if (bWorn || (gtVerb.nWant && gtVerb.nKilled >= gtVerb.nWant) || (gtVerb.nLevel && Stat(pPlayer, UNITSTAT_level) >= gtVerb.nLevel)) {
        Release();
        return kDone;
    }
    // A monster that loses life is being fought and one that comes nearer is being reached, however long it takes.
    if (pTarget && Stat(pTarget, UNITSTAT_hitpoints) < gtVerb.nTargetLife) {
        if (gtVerb.bImmune) {
            fprintf(stderr, "script: class=%d is not immune\n", pTarget->nClassId);
            Release();
            return kFailed;
        }
        if (gtVerb.bCold) {
            gtVerb.nKilled++;
            fprintf(stderr, "script: class=%d lost life: %d of %d\n", pTarget->nClassId, (int)Stat(pTarget, UNITSTAT_hitpoints),
                    (int)Stat(pTarget, UNITSTAT_maxhp));
            if (gtVerb.nSkip < 256) gtVerb.aSkip[gtVerb.nSkip++] = gtVerb.nTarget;
            gtVerb.nTarget = 0;
            Release();
            return kRunning;
        }
        gtVerb.nTargetLife = Stat(pTarget, UNITSTAT_hitpoints);
        gtVerb.nTargetSince = gnNow;
    }
    if (pTarget && Dist(tMe, Pos(pTarget)) < gtVerb.nTargetDist) {
        gtVerb.nTargetDist = Dist(tMe, Pos(pTarget));
        gtVerb.nTargetSince = gnNow;
    }
    if (pTarget && gtVerb.bImmune && gnCasts >= gtVerb.nCastsAtTarget + 5 && gnNow > gtVerb.nTargetSince + 6000) {
        gtVerb.nKilled++;
        fprintf(stderr, "script: class=%d is immune: life=%d of %d after %d casts\n", pTarget->nClassId,
                (int)Stat(pTarget, UNITSTAT_hitpoints), (int)Stat(pTarget, UNITSTAT_maxhp), gnCasts - gtVerb.nCastsAtTarget);
        if (gtVerb.nSkip < 256) gtVerb.aSkip[gtVerb.nSkip++] = gtVerb.nTarget;
        gtVerb.nTarget = 0;
        Release();
        return kRunning;
    }
    if (pTarget && gnNow > gtVerb.nTargetSince + 20000) {
        fprintf(stderr, "script: giving up on guid=%u class=%d life=%d of %d at distance %d\n", gtVerb.nTarget, pTarget->nClassId,
                (int)Stat(pTarget, UNITSTAT_hitpoints), (int)Stat(pTarget, UNITSTAT_maxhp), Dist(tMe, Pos(pTarget)));
        if (gtVerb.nSkip < 256) gtVerb.aSkip[gtVerb.nSkip++] = gtVerb.nTarget;
        gtVerb.nTarget = 0;
        Release();
        return kRunning;
    }
    if (!pTarget) {
        int nBest = gtVerb.nRadius;
        ForUnits([&](D2UnitStrc* pUnit) {
            if (!IsEnemy(pUnit) || RoomLevel(UnitGetRoom(pUnit)) != Area() || Skipped(pUnit->nUnitGUID) || !Wanted(pUnit)) {
                return;
            }
            // Fallen shamans (monstats 58 to 62) first: they raise the others again and again.
            const bool bShaman = pUnit->nClassId >= 58 && pUnit->nClassId <= 62;
            const int nDist = Dist(tMe, Pos(pUnit)) / (bShaman ? 3 : 1);
            if (nDist < nBest) {
                nBest = nDist;
                pTarget = pUnit;
            }
        });
        if (pTarget) {
            gtVerb.nTarget = pTarget->nUnitGUID;
            gtVerb.nTargetClass = pTarget->nClassId;
            gtVerb.nTargetSince = gnNow;
            gtVerb.nTargetLife = Stat(pTarget, UNITSTAT_hitpoints);
            gtVerb.nTargetDist = Dist(tMe, Pos(pTarget));
            gtVerb.nCastsAtTarget = gnCasts;
            gtVerb.nHover = 0;
        }
    }
    if (!pTarget) {
        Release();
        // Roam: the rooms of the area, nearest unvisited first.
        if (gtVerb.tRoam.nX && (Dist(tMe, gtVerb.tRoam) < 12 || gnNow > gtVerb.nRoamSince + 25000)) {
            Visit(gtVerb.tRoam);
            gtVerb.tRoam = {0, 0};
        }
        if (!gtVerb.tRoam.nX) {
            if (!NextRoom(&gtVerb.tRoam)) {
                fprintf(stderr, "script: every room visited, %d killed, %d passed over\n", gtVerb.nKilled, gtVerb.nSkip);
                // Again, for the ones passed over and those that moved between rooms, until a round finds none.
                if (!gtVerb.nWant && gtVerb.nRounds < 4 && (gtVerb.nSkip || gtVerb.nKilled > gtVerb.nRoundKilled)) {
                    gtVerb.nRounds++;
                    gtVerb.nRoundKilled = gtVerb.nKilled;
                    gtVerb.nSkip = 0;
                    gtVerb.nVisited = 0;
                    return kRunning;
                }
                return gtVerb.nWant ? kFailed : kDone;
            }
            gtVerb.nRoamSince = gnNow;
        }
        WalkToward(gtVerb.tRoam);
        return kRunning;
    }
    Point s = ScreenOfUnit(pTarget);
    if (!OnPlayfield({s.nX, s.nY - 20}) || Dist(tMe, Pos(pTarget)) > 30) {
        Release();
        WalkToward(Pos(pTarget));
        return kRunning;
    }
    if (gnNow < gtVerb.nNext || ClosePanels()) {
        return kRunning;
    }
    D2UnitStrc* pSelected = D2Client::GAME::Select::GetSelectedUnit();
    if (gbHolding) {
        // Held down: the character keeps swinging at it. Let go now and then so a new press lands.
        Release();
        gtVerb.nNext = gnNow + 100;
        return kRunning;
    }
    static const int aOffset[][2] = {{0, -20}, {0, -40}, {0, -5}, {-15, -30}, {15, -30}, {0, -65}};
    const bool bSelected = pSelected && IsEnemy(pSelected) && Wanted(pSelected);
    // Press where the cursor found it, not at the next place to look.
    int nTry = (bSelected && gtVerb.nHover ? gtVerb.nHover - 1 : gtVerb.nHover) % 6;
    Point t = {s.nX + aOffset[nTry][0], s.nY + aOffset[nTry][1]};
    if (bSelected) {
        // In a crowd another one stands in front: that one takes the blows, so it is the target until it is dead.
        if (pSelected != pTarget) {
            gtVerb.nTarget = pSelected->nUnitGUID;
            gtVerb.nTargetClass = pSelected->nClassId;
            gtVerb.nTargetSince = gnNow;
            gtVerb.nTargetLife = Stat(pSelected, UNITSTAT_hitpoints);
            gtVerb.nTargetDist = Dist(tMe, Pos(pSelected));
        }
        Queue(0, 0, t);
        Queue(40, 1, t);
        gbHolding = 1;
        gbHeldRight = false;
        gtHeld = t;
        gtVerb.nNext = gnNow + 1200;
        return kRunning;
    }
    gtVerb.nHover++;
    Queue(0, 0, t);
    gtVerb.nNext = gnNow + 80;
    if (gtVerb.nHover % 30 == 29) {
        WalkToward(Pos(pTarget));
    }
    return kRunning;
}

int NpcClass(const char* szName) {
    static const struct { const char* szName; int nClass; } aNames[] = {
        {"akara", 148}, {"gheed", 147}, {"charsi", 154}, {"warriv", 155}, {"kashya", 150}, {"cain", 265}};
    for (const auto& t : aNames) {
        if (!strcmp(t.szName, szName)) {
            return t.nClass;
        }
    }
    return atoi(szName);
}

// The object to go to: loaded, or else where the level's presets put it.
bool FindObject(const char* szWhat, D2UnitStrc** ppUnit, Point* pPos) {
    auto Matches = [&](int nClass) {
        D2ObjectsTxt* pTxt = D2Common::DATATBLS::ObjectTbls::ObjectsGetLine(nClass);
        if (!strcmp(szWhat, "waypoint")) return pTxt && pTxt->OperateFn == 23;
        if (!strcmp(szWhat, "portal")) return nClass == 59 || nClass == 60;
        return nClass == atoi(szWhat);
    };
    D2UnitStrc* pFound = nullptr;
    Point tMe = Pos(Player());
    ForUnits([&](D2UnitStrc* pUnit) {
        if (pUnit->eUnitType == UNIT_OBJECT && Matches(pUnit->nClassId) && (!pFound || Dist(tMe, Pos(pUnit)) < Dist(tMe, Pos(pFound)))) {
            pFound = pUnit;
        }
    });
    if (pFound) {
        *ppUnit = pFound;
        *pPos = Pos(pFound);
        return true;
    }
    D2DrlgLevelStrc* pLevel = LevelStruct(Area());
    for (D2RoomExStrc* pRoomEx = pLevel ? pLevel->pRoomExFirst : nullptr; pRoomEx; pRoomEx = pRoomEx->pRoomExNext) {
        for (D2PresetUnitStrc* p = pRoomEx->pPresetUnit; p; p = p->pPresetUnitNext) {
            if (p->eType == UNIT_OBJECT && p->nClassId < 573 && Matches(p->nClassId)) {
                *ppUnit = nullptr;
                *pPos = {pRoomEx->sCoords.WorldPosition.x * 5 + p->nPosX, pRoomEx->sCoords.WorldPosition.y * 5 + p->nPosY};
                return true;
            }
        }
    }
    return false;
}

// Where the character has walked, one point every few subtiles: the way back to an area it came
// from, where the nearest of that area's rooms may lie behind a wall.
struct Crumb {
    Point t;
    int nArea;
};
constexpr int kTrail = 4096;
Crumb gaTrail[kTrail];
int gnTrail;

// Act 1's hireling is monstats.txt's "roguehire".
D2UnitStrc* Merc() {
    D2UnitStrc* pFound = nullptr;
    ForUnits([&](D2UnitStrc* pUnit) {
        int nMode = (int)pUnit->eAnimMode.eMonsterMode;
        if (pUnit->eUnitType == UNIT_MONSTER && pUnit->nClassId == 271 && nMode != 0 && nMode != 12) {
            pFound = pUnit;
        }
    });
    return pFound;
}

// Attacks the hireling was seen to begin (monster modes 4, 5 and 7: the two attacks and a cast).
int gnMercAttacks;
// Where she was last seen.
Point gtMercAt;
// Attacks the player was seen to begin (player modes 7 and 8).
int gnSwings;

// The player's own body, lying where she died: a dead player unit that is not the player.
D2UnitStrc* Corpse() {
    D2UnitStrc* pFound = nullptr;
    ForUnits([&](D2UnitStrc* pUnit) {
        if (pUnit->eUnitType == UNIT_PLAYER && pUnit != Player() && IsDead(pUnit)) {
            pFound = pUnit;
        }
    });
    return pFound;
}

void Track() {
    static bool bAttacking, bCasting, bSwinging;
    const int nPlayerMode = Player() ? (int)Player()->eAnimMode.ePlayerMode : 0;
    const bool bSwing = nPlayerMode == 7 || nPlayerMode == 8;
    gnSwings += bSwing && !bSwinging;
    bSwinging = bSwing;
    bool bCast = Player() && (int)Player()->eAnimMode.ePlayerMode == 10;
    gnCasts += bCast && !bCasting;
    bCasting = bCast;
    D2UnitStrc* pMerc = Player() ? Merc() : nullptr;
    gtMercAt = pMerc ? Pos(pMerc) : gtMercAt;
    int nMode = pMerc ? (int)pMerc->eAnimMode.eMonsterMode : 1;
    bool bNow = nMode == 4 || nMode == 5 || nMode == 7;
    gnMercAttacks += bNow && !bAttacking;
    bAttacking = bNow;
    D2UnitStrc* pPlayer = Player();
    if (!pPlayer || gnTrail == kTrail) {
        return;
    }
    Point t = Pos(pPlayer);
    if (!gnTrail || Dist(t, gaTrail[gnTrail - 1].t) >= 6 || gaTrail[gnTrail - 1].nArea != Area()) {
        gaTrail[gnTrail++] = {t, Area()};
    }
}

// The next point back along the trail toward the last time the character was in nTo.
bool Retrace(Point tMe, int nTo, Point* pAim) {
    int nLast = gnTrail - 1;
    while (nLast >= 0 && gaTrail[nLast].nArea != nTo) {
        nLast--;
    }
    if (nLast < 0) {
        return false;
    }
    // A portal or a waypoint since then: the trail does not lead back across it. Followed anyway,
    // it turns the walker round to the town crumbs behind, over and over.
    for (int i = nLast + 1; i < gnTrail; i++) {
        if (Dist(gaTrail[i].t, gaTrail[i - 1].t) > 40) {
            return false;
        }
    }
    // The oldest point of the trail within reach, past nLast, cuts out the loops walked since.
    int nNear = nLast + 1;
    while (nNear < gnTrail && Dist(tMe, gaTrail[nNear].t) > 14) {
        nNear++;
    }
    if (nNear == gnTrail) {
        return false;
    }
    int nAim = nNear - 3 > nLast ? nNear - 3 : nLast;
    *pAim = gaTrail[nAim].t;
    return true;
}

Status Travel(int nTo) {
    D2UnitStrc* pPlayer = Player();
    if (!pPlayer) {
        return kRunning;
    }
    if (Area() == nTo) {
        // A few more steps in, off the border.
        return kDone;
    }
    Heal();
    Point tMe = Pos(pPlayer);
    Point tBack;
    // Not for a warp: stairs do not join the two sides of the trail.
    bool bRetrace = Retrace(tMe, nTo, &tBack) && Dist(tMe, tBack) < 60;
    if (bRetrace) {
        WalkToward(tBack);
        return kRunning;
    }
    D2DrlgLevelStrc* pHere = LevelStruct(Area());
    // A warp (stairs, a cave mouth) leading there.
    for (D2RoomExStrc* pRoomEx = pHere ? pHere->pRoomExFirst : nullptr; pRoomEx; pRoomEx = pRoomEx->pRoomExNext) {
        for (D2DrlgRoomExRoomTileNodeStrc* p = pRoomEx->pRoomTileNodes; p; p = p->pRoomTileNext) {
            if (!p->pRoomEx || !p->pRoomEx->pLevel || p->pRoomEx->pLevel->eD2LevelId != nTo) {
                continue;
            }
            D2UnitStrc* pWarp = nullptr;
            ForUnits([&](D2UnitStrc* pUnit) {
                if (pUnit->eUnitType == UNIT_WARP && UnitGetRoom(pUnit)->pRoomEx == pRoomEx) {
                    pWarp = pUnit;
                }
            });
            if (pWarp && Dist(tMe, Pos(pWarp)) < 14) {
                if (gnNow >= gtVerb.nNext && !ClosePanels()) {
                    ClickUnit(pWarp);
                }
                return kRunning;
            }
            WalkToward(pWarp ? Pos(pWarp) : Center(pRoomEx));
            return kRunning;
        }
    }
    // Outdoors: the nearest room of the other level.
    D2DrlgLevelStrc* pThere = LevelStruct(nTo);
    Point tGoal = {0, 0};
    int nBest = 1 << 30;
    for (D2RoomExStrc* p = pThere ? pThere->pRoomExFirst : nullptr; p; p = p->pRoomExNext) {
        if (Dist(tMe, Center(p)) < nBest) {
            nBest = Dist(tMe, Center(p));
            tGoal = Center(p);
        }
    }
    if (nBest == 1 << 30) {
        // An exit not come near yet (a cave mouth) names no level: look through this one's rooms.
        if (gtVerb.tRoam.nX && (Dist(tMe, gtVerb.tRoam) < 12 || gnNow > gtVerb.nRoamSince + 25000)) {
            Visit(gtVerb.tRoam);
            gtVerb.tRoam = {0, 0};
        }
        if (!gtVerb.tRoam.nX) {
            if (!NextRoom(&gtVerb.tRoam)) {
                fprintf(stderr, "script: the client knows no rooms of level %d from level %d\n", nTo, Area());
                return kFailed;
            }
            gtVerb.nRoamSince = gnNow;
        }
        tGoal = gtVerb.tRoam;
    }
    WalkToward(tGoal);
    return kRunning;
}

// Stands by the nearest monster without attacking it, going from room to room to find one.
Status StandByMonster() {
    D2UnitStrc* pNear = nullptr;
    Point tMe = Pos(Player());
    ForUnits([&](D2UnitStrc* pUnit) {
        if (IsEnemy(pUnit) && !Skipped(pUnit->nUnitGUID) && RoomLevel(UnitGetRoom(pUnit)) == Area() &&
            (!pNear || Dist(tMe, Pos(pUnit)) < Dist(tMe, Pos(pNear)))) {
            pNear = pUnit;
        }
    });
    // One that nothing has come of in 20 s (out of reach, or a poor aim) is passed over.
    if (pNear && pNear->nUnitGUID != gtVerb.nTarget) {
        gtVerb.nTarget = pNear->nUnitGUID;
        gtVerb.nTargetSince = gnNow;
    } else if (pNear && gnNow > gtVerb.nTargetSince + 20000 && gtVerb.nSkip < 256) {
        gtVerb.aSkip[gtVerb.nSkip++] = gtVerb.nTarget;
    }
    if (pNear) {
        if (Dist(tMe, Pos(pNear)) > 3) {
            WalkToward(Pos(pNear));
        }
    } else if (!gtVerb.tRoam.nX || Dist(tMe, gtVerb.tRoam) < 12 || gnNow > gtVerb.nRoamSince + 25000) {
        if (gtVerb.tRoam.nX) {
            Visit(gtVerb.tRoam);
        }
        gtVerb.nRoamSince = gnNow;
        if (!NextRoom(&gtVerb.tRoam)) {
            fprintf(stderr, "script: no monster left to stand by\n");
            return kFailed;
        }
    } else {
        WalkToward(gtVerb.tRoam);
    }
    return kRunning;
}

// Weapons and armour: what can be worn.
bool IsGear(D2UnitStrc* pItem) {
    char szCode[8];
    ItemCode(pItem, szCode);
    static const char* const aNot[] = {"gld", "tsc", "isc", "tbk", "ibk", "key", "aqv", "cqv"};
    for (const char* sz : aNot) {
        if (!strcmp(sz, szCode)) {
            return false;
        }
    }
    eD2BodyLoc eFirst = {}, eSecond = {};
    D2Common::ITEMS::Items::GetTxtItemTypesBodyLoc1andBodyLoc2(pItem, &eFirst, &eSecond);
    return (int)eFirst > 0;
}

D2UnitStrc* GroundItem(const char* szWhat, int nRadius) {
    D2UnitStrc* pItem = nullptr;
    Point tMe = Pos(Player());
    int nBest = nRadius;
    ForUnits([&](D2UnitStrc* pUnit) {
        if (pUnit->eUnitType == UNIT_ITEM && (ItemMode(pUnit) == 3 || ItemMode(pUnit) == 5) &&
            (!strcmp(szWhat, "gear") ? IsGear(pUnit) : ItemMatches(pUnit, szWhat)) && !Skipped(pUnit->nUnitGUID) &&
            Dist(tMe, Pos(pUnit)) < nBest) {
            nBest = Dist(tMe, Pos(pUnit));
            pItem = pUnit;
        }
    });
    return pItem;
}

Status Pickup(const char* szWhat) {
    D2UnitStrc* pPlayer = Player();
    if (!pPlayer) {
        return kRunning;
    }
    Point tMe = Pos(pPlayer);
    D2UnitStrc* pItem = gtVerb.nItem ? FindUnit(UNIT_ITEM, gtVerb.nItem, gtVerb.nItemClass) : nullptr;
    if (gtVerb.nItem && (!pItem || (ItemMode(pItem) != 3 && ItemMode(pItem) != 5))) {
        fprintf(stderr, "script: picked up %s guid=%u\n", szWhat, gtVerb.nItem);
        gtVerb.nItem = 0;
        return kDone;
    }
    if (!pItem) {
        pItem = GroundItem(szWhat, gtVerb.nRadius);
        if (!pItem) {
            fprintf(stderr, "script: no %s on the ground\n", szWhat);
            return kFailed;
        }
        gtVerb.nItem = pItem->nUnitGUID;
        gtVerb.nItemClass = pItem->nClassId;
        char szCode[8];
        ItemCode(pItem, szCode);
        fprintf(stderr, "script: going for %s guid=%u\n", szCode, pItem->nUnitGUID);
    }
    Point s = ScreenOfUnit(pItem);
    if (gtVerb.nHover > 90) {
        fprintf(stderr, "script: cannot pick up guid=%u, leaving it\n", gtVerb.nItem);
        if (gtVerb.nSkip < 256) gtVerb.aSkip[gtVerb.nSkip++] = gtVerb.nItem;
        gtVerb.nItem = 0;
        gtVerb.nHover = 0;
        return kRunning;
    }
    if (!OnPlayfield(s) || Dist(tMe, Pos(pItem)) > 25) {
        WalkToward(Pos(pItem));
        return kRunning;
    }
    if (gnNow >= gtVerb.nNext && !ClosePanels()) {
        ClickUnit(pItem);
    }
    return kRunning;
}

int gnPrice = INT32_MIN;  // as "price" read it

int SkillId(D2SkillStrc* pSkill) {
    return pSkill && pSkill->pRecord ? (int)pSkill->pRecord->skill : -1;
}

// "n:<code>:<where>", "word:<code>:<where>", "dur:<code>:<where>", "maxdur:<code>:<where>".
int ItemField(const char* szField) {
    char szKind[8] = "", szCode[12] = "", szWhere[8] = "";  // "@damaged" is eight long
    if (sscanf(szField, "%7[^:]:%11[^:]:%7s", szKind, szCode, szWhere) != 3) {
        return INT32_MIN;
    }
    const bool bWord = !strcmp(szKind, "word");
    if (bWord || !strcmp(szKind, "n")) {
        D2UnitStrc* pOwner = !strcmp(szWhere, "shop") ? FindUnit(UNIT_MONSTER, gnLastNpc, gnLastNpcClass) : Player();
        int nCount = 0;
        ForInventory(pOwner, [&](D2UnitStrc* pItem) {
            nCount += ItemMatches(pItem, szCode) && IsIn(pItem, szWhere) &&
                      (!bWord || D2Common::ITEMS::Items::CheckItemFlag(pItem, ITEMFLAG_RUNEWORD, 0, (char*)"script"));
        });
        return nCount;
    }
    D2UnitStrc* pItem = FindOwnedItem(szCode, szWhere);
    if (!pItem) {
        return INT32_MIN;
    }
    return Stat(pItem, !strcmp(szKind, "maxdur") ? UNITSTAT_maxdurability : UNITSTAT_durability);
}

namespace Terror = D2Game::GAME::TerrorZones::Rules;

// The zone named by the newest "Terror Zone: " line on screen, its place in Terror::gaZones.
int TerrorZoneSaid() {
    int nZone = -1;
    for (const ScreenMessage_t* p = D2Client::UI::Text::ScreenMessages(); p; p = p->pNext) {
        char sz[256];
        size_t n = 0;
        for (const uint16_t* w = p->nLineCount ? p->apwszLines[0] : nullptr; w && *w && n < sizeof(sz) - 1; w++) {
            sz[n++] = (char)*w;
        }
        sz[n] = 0;
        for (int i = 0; i < Terror::kZones; i++) {
            char szBegin[128];
            snprintf(szBegin, sizeof(szBegin), "Terror Zone: %s, for ", Terror::gaZones[i].szName);
            if (!strncmp(sz, szBegin, strlen(szBegin))) nZone = i;
        }
    }
    return nZone;
}

int Field(D2UnitStrc* pPlayer, const char* szField) {
    if (!strncmp(szField, "units:", 6)) {
        // Units of a class within the loaded rooms: whether an NPC is there at all.
        int nCount = 0;
        ForUnits([&](D2UnitStrc* pUnit) {
            nCount += pUnit->eUnitType == UNIT_MONSTER && pUnit->nClassId == atoi(szField + 6);
        });
        return nCount;
    }
    if (!strncmp(szField, "stat:", 5)) return Stat(pPlayer, (eD2UnitStat)atoi(szField + 5));
    if (strchr(szField, ':')) return ItemField(szField);
    if (!strncmp(szField, "stash", 5)) {
        const auto tShown = D2Client::UI::StashPages::GetShown();
        return !D2Client::UI::StashPages::Active() ? INT32_MIN
               : !strcmp(szField, "stashpage")     ? tShown.nPage + 1
               : !strcmp(szField, "stashpages")    ? tShown.nPages
               : !strcmp(szField, "stashshared")   ? (tShown.bSharedClosed ? 2 : tShown.bShared)
                                                   : INT32_MIN;
    }
    if (!strcmp(szField, "labels")) return D2Client::UI::ShowItems::LabelCount();
    if (!strcmp(szField, "lootrules")) return D2Client::UI::LootFilter::RuleCount();
    if (!strcmp(szField, "autogold")) return D2Client::UI::LootFilter::GoldOffered();
    if (!strcmp(szField, "terror")) return TerrorZoneSaid();
    if (!strcmp(szField, "terrornow")) return Terror::ZoneInWindow(Terror::WindowAt(time(nullptr)));
    if (!strcmp(szField, "mercattacks")) return gnMercAttacks;
    if (!strcmp(szField, "casts")) return gnCasts;
    if (!strcmp(szField, "swings")) return gnSwings;
    if (!strcmp(szField, "corpses")) return Corpse() ? 1 : 0;
    if (!strcmp(szField, "mercdist")) {
        D2UnitStrc* pMerc = Merc();
        return pMerc ? Dist(Pos(pPlayer), Pos(pMerc)) : INT32_MIN;
    }
    if (!strcmp(szField, "maxlife")) return Stat(pPlayer, UNITSTAT_maxhp) >> 8;
    if (!strcmp(szField, "mana")) return Stat(pPlayer, UNITSTAT_mana) >> 8;
    if (!strcmp(szField, "bank")) return Stat(pPlayer, UNITSTAT_goldbank);
    if (!strcmp(szField, "lskill")) return SkillId(pPlayer->pSkillsList ? pPlayer->pSkillsList->pLeftSkill : nullptr);
    if (!strcmp(szField, "rskill")) return SkillId(pPlayer->pSkillsList ? pPlayer->pSkillsList->pRightSkill : nullptr);
    if (!strcmp(szField, "cursor")) return pPlayer->pInventory && pPlayer->pInventory->pCursorItem ? 1 : 0;
    if (!strcmp(szField, "merc")) return Merc() ? 1 : 0;
    if (!strcmp(szField, "shop")) {
        int nItems = 0;
        ForInventory(FindUnit(UNIT_MONSTER, gnLastNpc, gnLastNpcClass), [&](D2UnitStrc*) { nItems++; });
        return nItems;
    }
    if (!strcmp(szField, "unid") || !strcmp(szField, "damaged")) {
        int nItems = 0;
        const bool bUnid = *szField == 'u';
        ForInventory(pPlayer, [&](D2UnitStrc* pItem) { nItems += bUnid ? !Identified(pItem) : Damaged(pItem); });
        return nItems;
    }
    if (!strcmp(szField, "area")) return Area();
    if (!strcmp(szField, "life")) return Stat(pPlayer, UNITSTAT_hitpoints) >> 8;
    if (!strcmp(szField, "level")) return Stat(pPlayer, UNITSTAT_level);
    if (!strcmp(szField, "exp")) return Stat(pPlayer, UNITSTAT_experience);
    if (!strcmp(szField, "gold")) return Stat(pPlayer, UNITSTAT_gold);
    if (!strcmp(szField, "statpts")) return Stat(pPlayer, UNITSTAT_statpts);
    if (!strcmp(szField, "skillpts")) return Stat(pPlayer, UNITSTAT_newskills);
    if (!strcmp(szField, "str")) return Stat(pPlayer, UNITSTAT_strength);
    if (!strcmp(szField, "vit")) return Stat(pPlayer, UNITSTAT_vitality);
    if (!strcmp(szField, "belt")) {
        int nBelt = 0;
        ForInventory(pPlayer, [&](D2UnitStrc* pItem) { nBelt += ItemMode(pItem) == 2; });
        return nBelt;
    }
    if (!strcmp(szField, "items")) {
        // Carried and worn.
        int nItems = 0;
        ForInventory(pPlayer, [&](D2UnitStrc* pItem) { nItems += ItemMode(pItem) != 2; });
        return nItems;
    }
    return INT32_MIN;
}

constexpr int kFields = 18;
const char* const gaFields[kFields] = {"area",  "life",  "level", "exp",  "gold", "statpts", "skillpts", "str",     "vit",
                                       "belt",  "items", "bank",  "mana", "merc", "shop",    "unid",     "damaged", "casts"};
int gaMark[kFields];

// The right side of an "expect": a number, a field, "mark", "price", "mark-price" or "mark+price".
int Value(D2UnitStrc* pPlayer, const char* szField, const char* sz) {
    int nMark = INT32_MIN;
    for (int i = 0; i < kFields; i++) {
        if (!strcmp(gaFields[i], szField)) {
            nMark = gaMark[i];
        }
    }
    if (!strcmp(sz, "mark")) return nMark;
    if (!strcmp(sz, "price")) return gnPrice;
    if (!strcmp(sz, "mark-price")) return nMark - gnPrice;
    if (!strcmp(sz, "mark+price")) return nMark + gnPrice;
    int nTimes;
    if (sscanf(sz, "mark-price*%d", &nTimes) == 1) return nMark - gnPrice * nTimes;
    if ((*sz >= '0' && *sz <= '9') || *sz == '-') return atoi(sz);
    return Field(pPlayer, sz);
}

// "expect <field> <op> <value>", "expect ui|noui <n>", "expect item|noitem <code> <where>".
bool Expect(D2UnitStrc* pPlayer, const char* szA, const char* szB, const char* szC) {
    if (!strcmp(szA, "ui") || !strcmp(szA, "noui")) {
        return Ui(atoi(szB)) == !strcmp(szA, "ui");
    }
    if (!strcmp(szA, "item") || !strcmp(szA, "noitem")) {
        return (FindOwnedItem(szB, *szC ? szC : "inv") != nullptr) == !strcmp(szA, "item");
    }
    int n = Field(pPlayer, szA), nWant = Value(pPlayer, szA, szC);
    bool bMet = !strcmp(szB, "==") ? n == nWant
                : !strcmp(szB, "!=") ? n != nWant
                : !strcmp(szB, ">=") ? n >= nWant
                : !strcmp(szB, "<=") ? n <= nWant
                : !strcmp(szB, ">") ? n > nWant
                                    : !strcmp(szB, "<") && n < nWant;
    fprintf(stderr, "script: expect %s %s %d: it is %d\n", szA, szB, nWant, n);
    return n != INT32_MIN && nWant != INT32_MIN && bMet;
}

// The price the game shows for the item (its tooltip's and its confirmation's), or what the
// repair-all button's tooltip says.
Status Price(D2UnitStrc* pPlayer, const char* szCode, const char* szWhere) {
    gnPrice = INT32_MIN;
    D2UnitStrc* pNpc = FindUnit(UNIT_MONSTER, gnLastNpc, gnLastNpcClass);
    if (!strcmp(szCode, "all")) {
        if (pNpc) {
            gnPrice = D2Common::ITEMS::Items::CalcRepairAllCost(nullptr, pPlayer, pNpc->nClassId,
                                                                D2Client::GAME::Game::GetDificulity(),
                                                                D2Client::UI::npcmenu::GetQuestInfo(), nullptr);
        }
    } else if (!strcmp(szCode, "merc")) {
        // The n-th row of Kashya's list, rolled from its seed as the list's own drawing does.
        int nAt = 0;
        for (const D2MercForHire& tMerc : D2Client::UI::npcmenu::gNpcMenuState.aMercForHire) {
            if (!tMerc.bActive || nAt++ != atoi(szWhere)) {
                continue;
            }
            const BOOL bExpansion = D2Client::GAME::Game::CheckExpansion();
            const int32_t nAct = D2Common::Merc::GetMercAct(bExpansion, 0, tMerc.nNameStringId);
            D2HirelingHireData tData = {};
            if (D2Common::Merc::RollMercStats(bExpansion, pPlayer, tMerc.nSeed, nAct, D2Client::GAME::Game::GetDificulity(), &tData)) {
                gnPrice = tData.nCost;
            }
            break;
        }
    } else {
        const char* szFrom = *szWhere ? szWhere : "inv";
        D2UnitStrc* pItem = FindOwnedItem(szCode, szFrom);
        uint16_t wszText[64] = {};
        int nCost = 0;
        if (pItem && D2Client::UI::npcmenu::CalcItemTransactionCost(pItem, strcmp(szFrom, "shop") ? 1 : 0, &nCost, wszText, 64)) {
            gnPrice = nCost;
        }
    }
    fprintf(stderr, "script: price %s %s: %d\n", szCode, szWhere, gnPrice == INT32_MIN ? -1 : gnPrice);
    return gnPrice == INT32_MIN ? kFailed : kDone;
}

// Takes an item up with a click and puts it down where it is asked.
Status Move(D2UnitStrc* pPlayer, const char* szCode, const char* szFrom, const char* szTo, const char* szArgs) {
    D2UnitStrc* pCursor = pPlayer->pInventory ? pPlayer->pInventory->pCursorItem : nullptr;
    // "put <code> <from> hand" takes it up only, "put <code> hand <to>" puts it down.
    if (gtVerb.nClicks == 0 && !strcmp(szFrom, "hand")) {
        if (!pCursor || !ItemMatches(pCursor, szCode)) {
            fprintf(stderr, "script: %s is not on the cursor\n", szCode);
            return kFailed;
        }
        gtVerb.nItem = pCursor->nUnitGUID;
        gtVerb.nClicks = 1;
    }
    if (gtVerb.nClicks == 1 && pCursor && !strcmp(szTo, "hand")) {
        return kDone;
    }
    if (gtVerb.nClicks == 0) {
        D2UnitStrc* pItem = FindOwnedItem(szCode, szFrom);
        Point t;
        if (pCursor || !pItem || !ItemScreen(pItem, szFrom, &t)) {
            fprintf(stderr, "script: no %s in %s to move, or the cursor is taken\n", szCode, szFrom);
            return kFailed;
        }
        gtVerb.nItem = pItem->nUnitGUID;
        gtVerb.nItemClass = pItem->nClassId;
        Click(t);
        gtVerb.nClicks = 1;
        gtVerb.nNext = gnNow + 3000;
        return kRunning;
    }
    if (gtVerb.nClicks == 1) {
        if (!pCursor) {
            if (gnNow < gtVerb.nNext) {
                return kRunning;
            }
            fprintf(stderr, "script: %s did not come to the cursor\n", szCode);
            return kFailed;
        }
        int nA = 0, nB = 0;
        const bool bPlace = sscanf(szArgs, "%*s %*s %*s %d %d", &nA, &nB) == 2;
        D2ItemsTxt* pTxt = D2Common::DATATBLS::ItemTbls::ItemsGetLine(pCursor->nClassId);
        int nW = pTxt ? pTxt->bInvWidth : 1, nH = pTxt ? pTxt->bInvHeight : 1;
        Point t;
        if (!strcmp(szTo, "inv") && bPlace) {
            t = At(418 + nA * 29 + nW * 29 / 2, 315 + nB * 29 + nH * 29 / 2);
        } else if (!strcmp(szTo, "stash") && bPlace) {
            t = GridCell(kStashGrid, nA, nB, nW, nH);
        } else if (!strcmp(szTo, "cube") && bPlace) {
            t = GridCell(kCubeGrid, nA, nB, nW, nH);
        } else if (!strcmp(szTo, "belt") && bPlace) {
            t = AtBelt(436 + nA * 31, 580 - nB * 32);
        } else if (!strcmp(szTo, "shop")) {
            t = At(240, 250);  // anywhere on the trader's grid sells what the cursor holds
        } else if (!strcmp(szTo, "ground")) {
            t = bPlace ? At(nA, nB) : At(220, 300);
        } else {
            fprintf(stderr, "script: move knows inv, stash, cube, belt <col> <row> and ground, not %s\n", szTo);
            return kFailed;
        }
        Queue(0, 0, t);
        Queue(200, 1, t);
        Queue(130, 2, t);
        gtVerb.nClicks = 2;
        gtVerb.nNext = gnNow + 5000;
        return kRunning;
    }
    if (!pCursor) {
        fprintf(stderr, "script: moved %s guid=%u from %s to %s\n", szCode, gtVerb.nItem, szFrom, szTo);
        return kDone;
    }
    if (gnNow < gtVerb.nNext) {
        return kRunning;
    }
    fprintf(stderr, "script: %s stayed on the cursor\n", szCode);
    return kFailed;
}

// Opens the inventory, takes the item up and puts it where its type is worn.
Status Equip(const char* szCode) {
    if (!Ui(UI_INVENTORY)) {
        Press("I");
        Queue(700, 0, At(400, 250));
        return kRunning;
    }
    D2UnitStrc* pPlayer = Player();
    if (!gtVerb.nItem) {
        D2UnitStrc* pItem = nullptr;
        ForInventory(pPlayer, [&](D2UnitStrc* p) {
            // One not identified cannot be worn: it stays on the cursor.
            if (!pItem && ItemMode(p) == 0 && Identified(p) && (!strcmp(szCode, "gear") ? IsGear(p) : ItemMatches(p, szCode))) {
                pItem = p;
            }
        });
        Point t;
        if (!pItem || !ItemScreen(pItem, "inv", &t)) {
            fprintf(stderr, "script: no %s to equip\n", szCode);
            return kFailed;
        }
        eD2BodyLoc eFirst = {}, eSecond = {};
        D2Common::ITEMS::Items::GetTxtItemTypesBodyLoc1andBodyLoc2(pItem, &eFirst, &eSecond);
        gtVerb.nItem = pItem->nUnitGUID;
        gtVerb.nItemClass = pItem->nClassId;
        char szGot[8];
        ItemCode(pItem, szGot);
        Point s = {0, 0};
        // Of two places the empty one: a shield put where the weapon is leaves the weapon on the
        // cursor, and no potion is drunk while it is there.
        bool bFirstTaken = false, bSecondTaken = false;
        ForInventory(pPlayer, [&](D2UnitStrc* p) {
            if (ItemMode(p) == 1) {
                const eD2BodyLoc eWorn = (eD2BodyLoc)p->pUnitData.pUnitDataItem->eBodyLoc;
                bFirstTaken = bFirstTaken || eWorn == eFirst;
                bSecondTaken = bSecondTaken || eWorn == eSecond;
            }
        });
        const int nSlot = bFirstTaken && !bSecondTaken && (int)eSecond > 0 ? (int)eSecond : (int)eFirst;
        if (nSlot > 0 && nSlot <= 10) {
            s = BodyPlace(nSlot);
        }
        fprintf(stderr, "script: equipping %s guid=%u in slot %d, from %d,%d to %d,%d\n", szGot, pItem->nUnitGUID, nSlot, t.nX, t.nY, s.nX, s.nY);
        Items();
        Click(t);
        Queue(500, 0, s);
        Queue(100, 1, s);
        Queue(130, 2, s);
        gtVerb.nNext = gnNow + 4000;
        return kRunning;
    }
    D2UnitStrc* pWorn = nullptr;
    ForInventory(pPlayer, [&](D2UnitStrc* p) {
        if (p->nUnitGUID == gtVerb.nItem && ItemMode(p) == 1) {
            pWorn = p;
        }
    });
    if (pWorn) {
        fprintf(stderr, "script: equipped guid=%u body=%d\n", gtVerb.nItem, (int)pWorn->pUnitData.pUnitDataItem->eBodyLoc);
        return kDone;
    }
    if (gnNow > gtVerb.nNext) {
        fprintf(stderr, "script: the item was not equipped\n");
        Items();
        return kFailed;
    }
    return kRunning;
}

// "pick <label> [step]": the pointer rests on each point of a grid over the screen, and
// the unit the game selects there and the subtile a click there would walk to are printed, one
// line a point. Two runs of one script on the lockstep clock are compared line by line.
bool Pick(const char* szLabel, int nStep, const Input& tInput) {
    const int nColumns = (WideScreen_Width() - 8) / nStep + 1;
    const int nRows = (540 + WideScreen_BottomShift()) / nStep + 1;
    auto PointAt = [&](int n) { return Point{4 + n % nColumns * nStep, 8 + n / nColumns * nStep}; };
    if (gtVerb.nClicks) {
        if (gnNow < gtVerb.nNext) {
            return false;
        }
        Point t = PointAt(gtVerb.nClicks - 1);
        Point tWalk = t;
        D2Client::UI::Path::ConvertCoordToPerspectiveView(&tWalk.nX, &tWalk.nY);
        D2UnitStrc* pUnit = D2Client::GAME::Select::GetSelectedUnit();
        Point tUnit = pUnit ? Pos(pUnit) : Point{0, 0};
        Point tMe = Pos(Player());
        fprintf(stderr, "script: PICK %s persp=%d me=%d,%d at=%d,%d walk=%d,%d sel=%d/%d/%u@%d,%d\n", szLabel,
                (int)D2gfx::D2GFX::IsPerspectiveActive(), tMe.nX, tMe.nY, t.nX, t.nY, tWalk.nX, tWalk.nY,
                pUnit ? (int)pUnit->eUnitType : -1, pUnit ? (int)pUnit->nClassId : -1, pUnit ? pUnit->nUnitGUID : 0,
                tUnit.nX, tUnit.nY);
    }
    if (gtVerb.nClicks == nColumns * nRows) {
        return true;
    }
    tInput.pfnMove(PointAt(gtVerb.nClicks).nX, PointAt(gtVerb.nClicks).nY);
    gtVerb.nClicks++;
    gtVerb.nNext = gnNow + 120;
    return false;
}

}  // namespace

Status GameStep(const char* szVerb, const char* szArgs, const Input& tInput, bool bFirst, uint64_t nNowMs) {
    static const char* const aVerbs[] = {"waitfor", "timeout", "state", "look", "items", "presets", "goto",
                                         "npc", "object", "travel", "kill", "clear", "pickup", "use", "end",
                                         "mark", "expect", "equip", "loot", "trade", "pick", "price", "put",
                                         "menu", "hurt", "mercfight", "corpse", "strike", "stashpage", "quick",
                                         "hover", "transmute"};
    bool bOurs = false;
    for (const char* sz : aVerbs) {
        bOurs = bOurs || !strcmp(sz, szVerb);
    }
    if (!bOurs) {
        return kUnknown;
    }
    gnNow = nNowMs;
    char szA[64] = "", szB[64] = "", szC[64] = "";
    sscanf(szArgs, "%63s %63s %63s", szA, szB, szC);
    if (bFirst) {
        memset(&gtVerb, 0, sizeof(gtVerb));
        gnAction = gnActions = 0;
        gtVerb.nStart = nNowMs;
        gtVerb.nLimit = nNowMs + gnLimitMs;
    }
    if (!strcmp(szVerb, "end")) {
        fprintf(stderr, "script: END\n");
        return kDone;
    }
    if (!strcmp(szVerb, "timeout")) {
        gnLimitMs = strtoull(szA, nullptr, 10) * 1000;
        return kDone;
    }
    if (!strcmp(szVerb, "state")) {
        State(szA);
        return kDone;
    }
    Track();
    if (!strcmp(szVerb, "items")) {
        Items();
        return kDone;
    }
    if (!strcmp(szVerb, "look")) {
        Look(*szA ? atoi(szA) : 60);
        return kDone;
    }
    if (!strcmp(szVerb, "presets")) {
        Presets();
        return kDone;
    }
    if (Pump(tInput)) {
        return kRunning;
    }
    if (!strcmp(szVerb, "pick")) {
        return Pick(szA, *szB ? atoi(szB) : 20, tInput) ? kDone : kRunning;
    }
    Status eStatus = kRunning;
    D2UnitStrc* pPlayer = Player();
    if (!pPlayer) {
        gaSeen.clear();  // another game has another map
    }
    if (!strcmp(szVerb, "waitfor")) {
        int n = atoi(szB);
        bool bMet = !strcmp(szA, "ingame") ? pPlayer != nullptr
                    : !strcmp(szA, "ui") ? Ui(n)
                    : !strcmp(szA, "noui") ? !Ui(n)
                    : !strcmp(szA, "level") ? pPlayer && Stat(pPlayer, UNITSTAT_level) >= n
                    : !strcmp(szA, "area") ? Area() == n
                    : !strcmp(szA, "dead") ? pPlayer && IsDead(pPlayer)
                    : !strcmp(szA, "alive") ? pPlayer && !IsDead(pPlayer)
                                           : false;
        eStatus = bMet ? kDone : kRunning;
    } else if (!pPlayer) {
        eStatus = kRunning;
    } else if (IsDead(pPlayer) && (!strcmp(szVerb, "goto") || !strcmp(szVerb, "travel") || !strcmp(szVerb, "object") || !strcmp(szVerb, "pickup") || !strcmp(szVerb, "loot") || !strcmp(szVerb, "kill") || !strcmp(szVerb, "clear"))) {
        fprintf(stderr, "script: the player died\n");
        Release();
        eStatus = kFailed;
    } else if (!strcmp(szVerb, "goto")) {
        Point tGoal = {atoi(szA), atoi(szB)};
        if (Dist(Pos(pPlayer), tGoal) <= (*szC ? atoi(szC) : 4)) {
            eStatus = kDone;
        } else {
            WalkToward(tGoal);
        }
    } else if (!strcmp(szVerb, "travel")) {
        eStatus = Travel(atoi(szA));
    } else if (!strcmp(szVerb, "kill") || !strcmp(szVerb, "clear")) {
        if (bFirst) {
            // "kill level <n>": until the player has that level.
            bool bLevel = !strcmp(szA, "level");
            gtVerb.nLevel = bLevel ? atoi(szB) : 0;
            gtVerb.bWear = !strcmp(szA, "damaged");
            gtVerb.bImmune = !strcmp(szA, "immune");
            gtVerb.bCold = gtVerb.bImmune || !strcmp(szA, "cold");
            gtVerb.nWant = !strcmp(szVerb, "kill") ? (bLevel || gtVerb.bWear ? 100000 : atoi(gtVerb.bCold ? szB : szA)) : 0;
            if (bLevel || gtVerb.bCold) {
                *szB = 0;
            }
            gtVerb.nRadius = *szB ? atoi(szB) : 45;
        }
        // Healing potions lying near go to the belt while it has room, as a player refills it.
        if (!gtVerb.nTarget && !EnemyWithin(10) && (gtVerb.nItem || (Field(pPlayer, "belt") < 4 && GroundItem("hp*", 20)))) {
            Release();
            eStatus = Pickup("hp*") == kFailed ? kFailed : kRunning;
        } else {
            eStatus = Fight();
        }
    } else if (!strcmp(szVerb, "hurt")) {
        // Stand by the nearest monster, without attacking it, until life has been lost.
        if (Stat(pPlayer, UNITSTAT_hitpoints) < Stat(pPlayer, UNITSTAT_maxhp)) {
            eStatus = kDone;
        } else {
            eStatus = StandByMonster();
        }
    } else if (!strcmp(szVerb, "mercfight")) {
        if (bFirst) {
            gtVerb.nLevel = gnMercAttacks;
            gtVerb.nFromArea = Area();
            gtVerb.nProgress = gnNow;
        }
        Point tMe = Pos(pPlayer);
        const int nAway = Dist(tMe, gtMercAt);
        // She follows from 24 subtiles on. Farther behind, she is fetched, all the way.
        gtVerb.bFetch = gtMercAt.nX && nAway > (gtVerb.bFetch ? 4 : 28);
        if (Merc() || nAway > 6) {
            gtVerb.nProgress = gnNow;
        }
        if (gnMercAttacks > gtVerb.nLevel) {
            eStatus = kDone;
        } else if (gnNow > gtVerb.nProgress + 10000) {
            fprintf(stderr, "script: the hireling is not where she was last seen\n");
            eStatus = kFailed;
        } else if (gtVerb.bFetch) {
            WalkToward(gtMercAt);
        } else if (Area() != gtVerb.nFromArea) {
            eStatus = Travel(gtVerb.nFromArea) == kFailed ? kFailed : kRunning;
        } else {
            eStatus = StandByMonster();
        }
    } else if (!strcmp(szVerb, "corpse")) {
        D2UnitStrc* pBody = Corpse();
        if (!pBody) {
            // Gone after a click: taken. Not there at the start: nothing to take.
            eStatus = gtVerb.nClicks ? kDone : kFailed;
        } else {
            Point s = ScreenOfUnit(pBody);
            if (!OnPlayfield(s) || Dist(Pos(pPlayer), Pos(pBody)) > 15) {
                WalkToward(Pos(pBody));
            } else if (gnNow >= gtVerb.nNext && !ClosePanels()) {
                // A body lies flat, as an item does.
                static const int aOffset[][2] = {{0, 0}, {0, -10}, {10, -5}, {-10, -5}, {0, 8}, {20, -10}, {-20, -10}, {0, -20}};
                Point t = {s.nX + aOffset[gtVerb.nHover % 8][0], s.nY + aOffset[gtVerb.nHover % 8][1]};
                if (D2Client::GAME::Select::GetSelectedUnit() == pBody) {
                    fprintf(stderr, "script: corpse selected at %d,%d, body at %d,%d\n", t.nX, t.nY, Pos(pBody).nX, Pos(pBody).nY);
                    Click(t);
                    gtVerb.nClicks++;
                    gtVerb.nNext = gnNow + 2000;
                } else {
                    gtVerb.nHover++;
                    Queue(0, 0, t);
                    gtVerb.nNext = gnNow + 80;
                }
            }
        }
    } else if (!strcmp(szVerb, "strike")) {
        // nRounds: 0 looking for a monster and the pointer onto it, 1 clicked and watching.
        if (bFirst) {
            gtVerb.nWant = atoi(szA);
        }
        Heal();
        const Point tMe = Pos(pPlayer);
        D2UnitStrc* pTarget = gtVerb.nTarget ? FindUnit(UNIT_MONSTER, gtVerb.nTarget, gtVerb.nTargetClass) : nullptr;
        if (IsDead(pPlayer)) {
            fprintf(stderr, "script: the player died\n");
            eStatus = kFailed;
        } else if (gtVerb.nRounds == 1) {
            if (gnNow >= gtVerb.nNext) {
                const bool bGone = !pTarget || !IsEnemy(pTarget);
                const int nLife = bGone ? 0 : Stat(pTarget, UNITSTAT_hitpoints);
                gtVerb.nKilled++;
                fprintf(stderr, "script: STRIKE %d target=%u dist=%d..%d swings=%d life=%d..%d pmode=%d tmode=%d me=%d,%d %s\n",
                        gtVerb.nKilled, gtVerb.nTarget, gtVerb.nTargetDist, pTarget ? Dist(tMe, Pos(pTarget)) : -1,
                        gnSwings - gtVerb.nLevel, gtVerb.nTargetLife, nLife, (int)pPlayer->eAnimMode.ePlayerMode,
                        pTarget ? (int)pTarget->eAnimMode.eMonsterMode : -1, tMe.nX, tMe.nY,
                        gnSwings == gtVerb.nLevel ? "NOSWING" : nLife < gtVerb.nTargetLife ? "hit" : "miss");
                if (gnSwings == gtVerb.nLevel && pTarget) {
                    // What stands between: how near a full search gets, and the blocked subtiles of the straight line.
                    const Point tAt = Pos(pTarget);
                    const int nNearest = FindPath(tMe, tAt, false);
                    int nBlocked = 0;
                    const int nLine = Dist(tMe, tAt);
                    for (int i = 1; i < nLine; i++) {
                        nBlocked += !Free(tMe.nX + (tAt.nX - tMe.nX) * i / nLine - gtOrigin.nX,
                                          tMe.nY + (tAt.nY - tMe.nY) * i / nLine - gtOrigin.nY, false);
                    }
                    fprintf(stderr, "script: NOSWING at %d,%d: a search gets within %d (path %d); straight line %d blocked of %d\n",
                            tAt.nX, tAt.nY, nNearest, gnPath, nBlocked, nLine);
                }
                gtVerb.nRounds = 0;
                gtVerb.nTarget = 0;
                gtVerb.nHover = 0;
                if (gtVerb.nKilled >= gtVerb.nWant) {
                    eStatus = kDone;
                }
            }
        } else if (!pTarget || !IsEnemy(pTarget) || Skipped(gtVerb.nTarget)) {
            gtVerb.nTarget = 0;
            int nBest = 45;
            ForUnits([&](D2UnitStrc* pUnit) {
                if (IsEnemy(pUnit) && !Skipped(pUnit->nUnitGUID) && RoomLevel(UnitGetRoom(pUnit)) == Area() && Dist(tMe, Pos(pUnit)) < nBest) {
                    nBest = Dist(tMe, Pos(pUnit));
                    gtVerb.nTarget = pUnit->nUnitGUID;
                    gtVerb.nTargetClass = pUnit->nClassId;
                    gtVerb.nTargetSince = gnNow;
                }
            });
            if (!gtVerb.nTarget) {
                if (!gtVerb.tRoam.nX || Dist(tMe, gtVerb.tRoam) < 12 || gnNow > gtVerb.nRoamSince + 25000) {
                    if (gtVerb.tRoam.nX) {
                        Visit(gtVerb.tRoam);
                    }
                    gtVerb.nRoamSince = gnNow;
                    if (!NextRoom(&gtVerb.tRoam)) {
                        eStatus = kFailed;
                    }
                } else {
                    WalkToward(gtVerb.tRoam);
                }
            }
        } else if (gnNow > gtVerb.nTargetSince + 15000) {
            if (gtVerb.nSkip < 256) gtVerb.aSkip[gtVerb.nSkip++] = gtVerb.nTarget;
        } else {
            const Point s = ScreenOfUnit(pTarget);
            if (!OnPlayfield({s.nX, s.nY - 20}) || Dist(tMe, Pos(pTarget)) > 20) {
                WalkToward(Pos(pTarget));
            } else if (gnNow >= gtVerb.nNext && !ClosePanels()) {
                static const int aOffset[][2] = {{0, -20}, {0, -40}, {0, -5}, {-15, -30}, {15, -30}, {0, -65}};
                D2UnitStrc* pSelected = D2Client::GAME::Select::GetSelectedUnit();
                const bool bSelected = pSelected && IsEnemy(pSelected);
                const int nTry = (bSelected && gtVerb.nHover ? gtVerb.nHover - 1 : gtVerb.nHover) % 6;
                const Point t = {s.nX + aOffset[nTry][0], s.nY + aOffset[nTry][1]};
                if (bSelected) {
                    gtVerb.nTarget = pSelected->nUnitGUID;
                    gtVerb.nTargetClass = pSelected->nClassId;
                    gtVerb.nTargetLife = Stat(pSelected, UNITSTAT_hitpoints);
                    gtVerb.nTargetDist = Dist(tMe, Pos(pSelected));
                    gtVerb.nLevel = gnSwings;
                    // Pressed where the pointer already rests: a move first would give the monster time to leave it.
                    Queue(0, 1, t);
                    Queue(130, 2, t);
                    gtVerb.nRounds = 1;
                    gtVerb.nNext = gnNow + 4000;
                } else {
                    gtVerb.nHover++;
                    Queue(0, 0, t);
                    gtVerb.nNext = gnNow + 80;
                }
            }
        }
    } else if (!strcmp(szVerb, "pickup")) {
        if (bFirst) {
            gtVerb.nRadius = *szB ? atoi(szB) : 60;
        }
        eStatus = Pickup(szA);
    } else if (!strcmp(szVerb, "loot")) {
        // Fight until such an item lies near, pick it up; <count> times.
        if (bFirst) {
            gtVerb.nWant = 100000;
            gtVerb.nRadius = 45;
            gtVerb.nLoot = *szB ? atoi(szB) : 1;
        }
        // Not with a monster at hand: it kills a player who only reaches for the item.
        if (!gtVerb.nTarget && !EnemyWithin(10) && (gtVerb.nItem || GroundItem(szA, 45))) {
            Heal();
            gtVerb.tRoam = {0, 0};
            Release();
            Status e = Pickup(szA);
            eStatus = e == kDone && --gtVerb.nLoot <= 0 ? kDone : e == kFailed ? kFailed : kRunning;
        } else {
            eStatus = Fight();
        }
    } else if (!strcmp(szVerb, "trade")) {
        // Akara's menu is open: its "trade" row, which the menu draws above her. Another
        // trader's is at another height: "trade <pixels above the NPC>".
        D2UnitStrc* pNpc = FindUnit(UNIT_MONSTER, gnLastNpc, gnLastNpcClass);
        const int nRise = atoi(szA);
        if (Ui(UI_NPCSHOP)) {
            eStatus = kDone;
        } else if (!pNpc || (!nRise && gnLastNpcClass != 148)) {
            fprintf(stderr, "script: trade knows Akara's menu only\n");
            eStatus = kFailed;
        } else if (nNowMs >= gtVerb.nNext) {
            Point s = ScreenOfUnit(pNpc);
            Click({s.nX + 1, s.nY - (nRise ? nRise : 143)});
            gtVerb.nNext = nNowMs + 3000;
        }
    } else if (!strcmp(szVerb, "menu")) {
        // The n-th line that can be clicked of the dialog that is up, where the game hit-tests it.
        // It is built when the server answers: until then, wait.
        D2DialogStrc* pDialog = D2Client::UI::Dialog::GetActualDialog();
        int nWant = atoi(szA), nAt = 0, nOffset = 0;
        if (bFirst) {
            gtVerb.nLimit = nNowMs + 15000;
        }
        eStatus = gtVerb.nClicks ? kDone : kRunning;
        for (int i = 0; !gtVerb.nClicks && pDialog && i < pDialog->nSubCounter && i < 10; i++) {
            const D2DialogStringData& tLine = pDialog->aStringData[i];
            if (tLine.nCallbackParam == 1 && nAt++ == nWant) {
                Click({pDialog->pCoords2.x + pDialog->nBackgroundWidth / 2,
                       pDialog->pCoords2.y + tLine.nYPos + nOffset - 4});
                Queue(400, 0, At(400, 250));
                gtVerb.nClicks = 1;
                break;
            }
            nOffset += tLine.nYPos;
        }
    } else if (!strcmp(szVerb, "equip")) {
        eStatus = Equip(szA);
    } else if (!strcmp(szVerb, "price")) {
        eStatus = Price(pPlayer, szA, szB);
    } else if (!strcmp(szVerb, "stashpage")) {
        // "stashpage personal|shared|previous|next [shift]": a click on the button.
        Point t;
        if (gtVerb.nClicks++) {
            eStatus = kDone;
        } else if (D2Client::UI::StashPages::FindButton(szA, &t.nX, &t.nY)) {
            Click(t, false, *szB ? "Left Shift" : nullptr);
        } else {
            fprintf(stderr, "script: there is no stash button %s\n", szA);
            eStatus = kFailed;
        }
    } else if (!strcmp(szVerb, "transmute")) {
        // The open cube's button, the middle of the box the game tests (Inv.cpp's sCheckSomeCoords).
        namespace Inv = D2Client::UI::Inv;
        if (gtVerb.nClicks++) {
            eStatus = kDone;
        } else if (Ui(UI_CUBE)) {
            const Point t = {Inv::gnPanelOffsetX + 0xa4, Inv::gnPanelOffsetY - 0xcb + Inv::ScreenSizeY};
            fprintf(stderr, "script: transmute at %d,%d\n", t.nX, t.nY);
            Click(t);
        } else {
            fprintf(stderr, "script: the cube is not open\n");
            eStatus = kFailed;
        }
    } else if (!strcmp(szVerb, "hover")) {
        // "hover <code> yes|no": the mouse all over the item on the ground; does the game select it?
        D2UnitStrc* pItem = GroundItem(szA, 40);
        const bool bWant = !strcmp(szB, "yes");
        const bool bSelected = pItem && D2Client::GAME::Select::GetSelectedUnit() == pItem;
        if (!pItem || bSelected || (gtVerb.nHover == 9 && gnNow >= gtVerb.nNext)) {
            fprintf(stderr, "script: hover %s: %s\n", szA, !pItem ? "none lies near" : bSelected ? "selected" : "not selected");
            eStatus = pItem && bSelected == bWant ? kDone : kFailed;
        } else if (gnNow >= gtVerb.nNext) {
            const Point s = ScreenOfUnit(pItem);
            Queue(0, 0, {s.nX + aFlat[gtVerb.nHover][0], s.nY + aFlat[gtVerb.nHover][1]});
            gtVerb.nHover++;
            gtVerb.nNext = gnNow + 200;
        }
    } else if (!strcmp(szVerb, "quick")) {
        // "quick <code> inv|stash": Ctrl and a click on the item.
        D2UnitStrc* pItem = FindOwnedItem(szA, szB);
        Point t;
        if (gtVerb.nClicks++) {
            eStatus = kDone;
        } else if (pItem && ItemScreen(pItem, szB, &t)) {
            Click(t, false, "Left Ctrl");
        } else {
            fprintf(stderr, "script: no %s in %s\n", szA, szB);
            eStatus = kFailed;
        }
    } else if (!strcmp(szVerb, "put")) {
        eStatus = Move(pPlayer, szA, szB, szC, szArgs);
    } else if (!strcmp(szVerb, "mark")) {
        for (int i = 0; i < kFields; i++) {
            gaMark[i] = Field(pPlayer, gaFields[i]);
        }
        eStatus = kDone;
    } else if (!strcmp(szVerb, "expect")) {
        // A few seconds for the server's word to arrive, then it is a failure.
        if (bFirst) {
            gtVerb.nLimit = nNowMs + 5000;
        }
        if (nNowMs >= gtVerb.nNext) {
            gtVerb.nNext = nNowMs + 1000;
            eStatus = Expect(pPlayer, szA, szB, szC) ? kDone : kRunning;
        }
    } else if (!strcmp(szVerb, "npc")) {
        if (D2Client::UI::Text::IsScrollingTextActive()) {
            // A speech scrolls before the menu, on a first talk or a quest's end: read past it.
            if (nNowMs >= gtVerb.nNext) {
                Press("Escape");
                gtVerb.nNext = nNowMs + 1500;
            }
        } else if (gtVerb.nClicks && (Ui(UI_NPCMENU) || Ui(UI_NPCSHOP))) {
            eStatus = kDone;
        } else {
            D2UnitStrc* pNpc = nullptr;
            int nClass = NpcClass(szA);
            ForUnits([&](D2UnitStrc* pUnit) {
                if (pUnit->eUnitType == UNIT_MONSTER && pUnit->nClassId == nClass) {
                    pNpc = pUnit;
                }
            });
            if (!pNpc) {
                // Its preset place (monster presets hold the class id the same way).
                D2DrlgLevelStrc* pLevel = LevelStruct(Area());
                for (D2RoomExStrc* pRoomEx = pLevel ? pLevel->pRoomExFirst : nullptr; pRoomEx; pRoomEx = pRoomEx->pRoomExNext) {
                    for (D2PresetUnitStrc* p = pRoomEx->pPresetUnit; p; p = p->pPresetUnitNext) {
                        if (p->eType == UNIT_MONSTER && p->nClassId == nClass) {
                            WalkToward({pRoomEx->sCoords.WorldPosition.x * 5 + p->nPosX, pRoomEx->sCoords.WorldPosition.y * 5 + p->nPosY});
                        }
                    }
                }
            } else {
                gnLastNpc = pNpc->nUnitGUID;
                gnLastNpcClass = pNpc->nClassId;
                Point s = ScreenOfUnit(pNpc);
                // The game walks to a clicked trader straight, and stands at a wall between: after two
                // clicks that opened nothing, round it first.
                const int nReach = gtVerb.nClicks < 2 ? 20 : 6;
                if (!OnPlayfield({s.nX, s.nY - 30}) || Dist(Pos(pPlayer), Pos(pNpc)) > nReach) {
                    WalkToward(Pos(pNpc));
                } else if (gnNow >= gtVerb.nNext && !ClosePanels()) {
                    gtVerb.nClicks += ClickUnit(pNpc);
                    if (gtVerb.nClicks) {
                        gtVerb.nNext = gnNow + 1500;
                    }
                }
            }
        }
    } else if (!strcmp(szVerb, "object")) {
        D2UnitStrc* pObject = nullptr;
        Point tPos;
        if (bFirst) {
            gtVerb.nFromArea = Area();
            gtVerb.nRadius = 12;
        }
        // A fight may lead out of sight of it, and what is no preset, as a town portal, is known only
        // while in sight.
        if (Area() == gtVerb.nFromArea && FindObject(szA, &pObject, &tPos)) {
            gtVerb.tSeen = tPos;
            gtVerb.bSeen = true;
        }
        Heal();
        if (gtVerb.nClicks && ((!strcmp(szA, "waypoint") && Ui(UI_WAYPOINT)) || (!strcmp(szA, "portal") && Area() != gtVerb.nFromArea))) {
            eStatus = kDone;
        } else if (gtVerb.nClicks && !strcmp(szA, "267") && Ui(UI_STASH)) {
            eStatus = kDone;  // the stash counts as reached when it is open; else click again
        } else if (gtVerb.nClicks && strcmp(szA, "waypoint") && strcmp(szA, "portal") && strcmp(szA, "267") && gnNow >= gtVerb.nNext) {
            eStatus = kDone;
        } else if (gtVerb.nTarget || EnemyWithin(gtVerb.nRadius)) {
            // Monsters around the object stand over it and kill a player who only tries to click it.
            eStatus = Fight();
        } else if (Area() != gtVerb.nFromArea) {
            // A fight near a border can end on its other side.
            eStatus = Travel(gtVerb.nFromArea) == kFailed ? kFailed : kRunning;
        } else if (!FindObject(szA, &pObject, &tPos) && gtVerb.bSeen && Dist(Pos(pPlayer), gtVerb.tSeen) > 5) {
            WalkToward(gtVerb.tSeen);
        } else if (!FindObject(szA, &pObject, &tPos)) {
            fprintf(stderr, "script: no object \"%s\" in level %d\n", szA, Area());
            eStatus = kFailed;
        } else if (!pObject || !OnPlayfield(ScreenOfUnit(pObject)) || Dist(Pos(pPlayer), tPos) > 20) {
            WalkToward(tPos);
        } else if (gnNow >= gtVerb.nNext && !ClosePanels()) {
            gtVerb.nClicks += ClickUnit(pObject);
            if (gtVerb.nClicks) {
                gtVerb.nNext = gnNow + 2500;
            }
        }
    } else if (!strcmp(szVerb, "use")) {
        const char* szWhere = *szB ? szB : "inv";
        if (gtVerb.nClicks) {
            eStatus = kDone;
        } else {
            D2UnitStrc* pItem = FindOwnedItem(szA, szWhere);
            Point t;
            if (!pItem || !ItemScreen(pItem, szWhere, &t)) {
                fprintf(stderr, "script: no item %s in %s\n", szA, szWhere);
                eStatus = kFailed;
            } else {
                fprintf(stderr, "script: using %s at %d,%d\n", szA, t.nX, t.nY);
                Click(t, !strcmp(szC, "right") || !strcmp(szC, "shiftright"),
                      !strncmp(szC, "shift", 5) ? "Left Shift" : !strcmp(szC, "ctrl") ? "Left Ctrl" : nullptr);
                Queue(400, 0, t);
                gtVerb.nClicks = 1;
            }
        }
    }
    if (eStatus == kRunning && nNowMs > gtVerb.nLimit) {
        fprintf(stderr, "script: %s %s timed out\n", szVerb, szArgs);
        State("timeout");
        eStatus = kFailed;
    }
    if (eStatus != kRunning) {
        Release();
    }
    // What is queued (a release, the end of a click) still goes out.
    if (eStatus == kDone && gnAction < gnActions) {
        return kRunning;
    }
    return eStatus;
}

int PlayerArea() {
    return Area();
}

}  // namespace Win32PosixScript

namespace {

// The client's seed at each frame a lockstep run presents, and how many rolls it took since the
// frame before (-1: not reached by rolling, the seed was set). The server's records do not hold it,
// and the client's weather and sound both roll it.
void ClientState(char * sz, size_t nSize) {
    static D2SeedStrc sLast{};
    static bool bLast = false;
    ::D2UnitStrc * pPlayer = D2Client::UNIT::Player::GetPlayerUnitUI();
    if (!pPlayer) {
        bLast = false;
        return;
    }
    const D2SeedStrc sNow = pPlayer->sSeed;
    int nRolls = -1;
    if (bLast) {
        D2SeedStrc s = sLast;
        for (int i = 0; i < 65536; i++) {
            if (s.nSeedLow == sNow.nSeedLow && s.nSeedHigh == sNow.nSeedHigh) {
                nRolls = i;
                break;
            }
            D2_SeedRoll(&s);
        }
    }
    sLast = sNow;
    bLast = true;
    snprintf(sz, nSize, " seed %08x:%08x rolls %d", (unsigned)sNow.nSeedHigh, (unsigned)sNow.nSeedLow, nRolls);
}

[[maybe_unused]] const bool gbInstalled = (Win32Posix::Lockstep::gpfnFrameState = ClientState, true);

}  // namespace

