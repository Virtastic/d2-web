#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/UI/Automap.h"

// Forward declarations
struct D2AiGeneralStrc;
struct D2InventoryToBeUpdatedStrc;
struct D2MonsterDataMinionList;
struct D2RoomStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2UnitType;

struct D2InactiveItemRecordStrc;
struct D2InactiveUnitRecordStrc;

struct D2InactiveItemRecordBufferStrc {
    struct D2InactiveItemRecordStrc * pNext;
    int32_t nDespawnTimer;
    int32_t nPlayerGUID;
    int16_t nItemDataSize;
    uint8_t itemData[1024];
    uint8_t _pad40E[2];
};

#ifndef D2_DEFINED_D2InactiveItemRecordStrc
#define D2_DEFINED_D2InactiveItemRecordStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2InactiveItemRecordStrc {
    struct D2InactiveItemRecordStrc * pNext;
    int nDespawnTimer;
    int nPlayerGUID;
    short nItemDataSize;
    uint8_t itemData[1];
}; D2_PACKED_END

#endif // D2_DEFINED_D2InactiveItemRecordStrc
#ifndef D2_DEFINED_D2InactiveMonsterRecordStrc
#define D2_DEFINED_D2InactiveMonsterRecordStrc
struct D2InactiveMonsterRecordStrc {
    int nPosX;
    int nPosY;
    int nClassId;
    int nUnitGUID;
    int eUnitFlags;
    int eUnitFlagsEx;
    uint32_t nTypeFlags;
    int nOwnerId; // owner monster id, -1 if none
    struct D2MonsterDataMinionList * pMinionList;
    struct D2MapAIStrc * pMapAi;
    int nAiCmdType;
    int eLevelId;
    uint16_t nNameSeed;
    uint8_t nMonUMods[9];
    uint8_t field_0x3b;
    short nBossNo;
    uint8_t field_0x3e;
    uint8_t field_0x3f;
    int nExperience;
    int nMaxHp;
    int nHitpoints;
    int nAiArgument;
    int nAiArgument2;
    int nGameFrame;
    struct D2InactiveMonsterRecordStrc * pNext;
};

#endif // D2_DEFINED_D2InactiveMonsterRecordStrc
#ifndef D2_DEFINED_D2InactiveUnitListStrc
#define D2_DEFINED_D2InactiveUnitListStrc
struct D2InactiveUnitListStrc {
    int nX;
    int nY;
    struct D2InactiveItemRecordStrc * pInactiveItems;
    struct D2InactiveMonsterRecordStrc * pInactiveMonsters;
    struct D2InactiveUnitRecordStrc * pInactiveUnits;
    struct D2InactiveUnitListStrc * pNext;
};

#endif // D2_DEFINED_D2InactiveUnitListStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2InactiveUnitRecordStrc {
    int nPosX;
    int nPosY;
    int eUnitType;
    int nClassId;
    uD2UnitMode eAnimMode;
    int nGameFrame;
    int eUnitFlags;
    int eUnitFlagsEx;
    int nUnitGUID;
    int nDropItemCode;
    uint8_t nShrineId;
    uint8_t field_0x29;
    uint8_t field_0x2a;
    uint8_t field_0x2b;
    int nLevelId;
    struct D2InactiveUnitRecordStrc * pNext;
}; D2_PACKED_END

union SUNITINACTIVE_RoomInit_Slotm14 {
    struct D2InactiveItemRecordStrc * pInactiveItemList;
    eD2UnitType eUnitType;
    int32_t nGrowInterval;
};

union SUNITINACTIVE_RoomInitMonsters_Slotm18 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    int nClassId;
    uint8_t * pbyUMod;
};

union SUNITINACTIVE_RoomInitMonsters_Slotmc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    int nPosX;
    uint8_t * pbyCurUMod;
};

namespace D2Game::UNIT::SUnitInactive {

// Returns 1 if a monster of class
// nClassId is dead at the given subtile coordinates. First searches live units in the best nearby room for
// mode-0/death state; then searches the inactive monster record list (flag bit 2 = dead) for the coordinate
// bucket. Returns 0 if not found. Halts on null pGame/pRoom or zero coordinates.
BOOL __fastcall CheckDeadMonsterAtCoords(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nPosX, int32_t nPosY, int32_t nClassId);
void __fastcall FreeUnusedItems(::SGAMEDATA * pGame, int32_t nAct);
void __fastcall RoomInit(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom);
void __fastcall FreeAllInactiveLists(::SGAMEDATA * pGame);
void __fastcall RemoveInactiveUnitByTypeAndId(::SGAMEDATA * pGame, uint16_t nUnitType, uint16_t nClassId, uint8_t byActNo);
void __fastcall SaveOrFreeUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
// 15 internal functions (defined in .cpp)

} // namespace D2Game::UNIT::SUnitInactive