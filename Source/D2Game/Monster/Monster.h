#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2MonPropTxt;
struct D2MonStats2Txt;
struct D2MonsterRegionFieldStrc;
struct D2RoomStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2ItemQuality;
typedef uint32_t eD2LevelId;

struct D2MonEquipEntryStrc {
    D2MonEquipEntryStrc() = default;
    D2MonEquipEntryStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2MonEquipEntryStrc(uint32_t dwCode, uint8_t nLoc, uint8_t nFlagByte, uint8_t nPad6, uint8_t nPad7) : dwItemCode(dwCode), nBodyLoc(nLoc), nFlag(nFlagByte), _pad06(nPad6), _pad07(nPad7) {}

    uint32_t dwItemCode;
    uint8_t nBodyLoc;
    uint8_t nFlag;
    uint8_t _pad06;
    uint8_t _pad07;
};

union D2MonStatsExTxtSlot {
    operator uintptr_t() const { return *reinterpret_cast<const uintptr_t*>(this); }

    struct D2MonPropTxt * pMonPropTxt;
    struct D2MonStats2Txt * pMonStats2Txt;
};

struct D2MonsterLevelDataStrc {
    uint32_t nPlayerMultiplyer;
    uint32_t nPlayerMultiplyer2;
    uint32_t nMonsterSkillBonus;
    uint32_t nDifficulty;
    uint32_t nPlayerMultiplyer3;
};

namespace D2Game::Monster {

int32_t __fastcall PlayerMultiplyer(int32_t nPlayers);
struct D2MonPropTxt * __fastcall GetMonPropTxtRecord(int32_t nClassId);
void __fastcall SetAiState(struct D2UnitStrc * pMonster, int nAiState);
int __fastcall GetAiState(struct D2UnitStrc * pUnit);
void __fastcall SetLevelId(struct D2UnitStrc * pUnit, eD2LevelId eLevel);
eD2LevelId __fastcall GetMonsterArea(struct D2UnitStrc * pUnit);
uint32_t __fastcall GetMonsterFlags(struct D2UnitStrc * pUnit, uint16_t eFlag);
void __fastcall SetUnsetSummonerFlags(struct D2UnitStrc * pUnit, uint16_t nSummonerFlag, BOOL bSetUnset);
void __fastcall SetVelocityAndTransition(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nTargetX, int32_t nTargetY, uint32_t dwUnused);
void __fastcall FreeMonsters(::SGAMEDATA * pGame);
void __fastcall FreeAllResources(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ClearTargetIfMatch(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit);
void __fastcall RescheduleThink(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall RemoveAiAndRegenTimers(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int32_t __fastcall PlayerMultiplyer2(int32_t nPlayerCount);
void __fastcall InitLevelDifficultyScaling(::SGAMEDATA * pGame, struct D2MonsterLevelDataStrc * pMonsterLevelData, struct D2RoomStrc * pRoom, struct D2UnitStrc * pUnit);
void __fastcall RollComponentAppearance(struct D2MonsterRegionFieldStrc * pMonRegionField, struct D2UnitStrc * pUnit);
BOOL __fastcall CheckComponents(struct D2UnitStrc * pUnit);
void __fastcall CreateAndEquipItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2MonEquipEntryStrc * ppItemId, int32_t nItemLevel, eD2ItemQuality eQuality);
void __fastcall FillDataMonster(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, struct D2UnitStrc * pUnit, int32_t dwUnitGUID);
BOOL __fastcall TransformMonsterClass(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nMonStatId, DWORD nUpdateFlags);
// 1 internal function (defined in .cpp)

} // namespace D2Game::Monster