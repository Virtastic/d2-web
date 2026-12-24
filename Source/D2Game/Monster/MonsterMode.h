#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ModeChangeStrc;
struct D2MonsterPathParamStrc;
struct D2ObjectOperateFnArg;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2MonsterAnimMode;
typedef uint32_t eMissilesId;

#ifndef D2_DEFINED_D2MonModeTableRowStrc
#define D2_DEFINED_D2MonModeTableRowStrc
struct D2MonModeTableRowStrc {
    BOOL (__fastcall *pfnStart)(::SGAMEDATA *, struct D2ModeChangeStrc *);
    BOOL (__fastcall *pfnUpdate)(::SGAMEDATA *, struct D2UnitStrc *);
    void (__fastcall *pfnEnd)(::SGAMEDATA *, struct D2UnitStrc *);
    BOOL bScheduleEvents;
};

#endif // D2_DEFINED_D2MonModeTableRowStrc
namespace D2Game::Monster::MonsterMode {

struct D2MonsterPathParamStrc * __fastcall GetAiParamFromUnit(struct D2UnitStrc * pUnit);
void __fastcall ResetEngagedCombatAndStats(struct D2UnitStrc * pUnit);
void __fastcall GetStoredPosition(struct D2MonsterPathParamStrc * pMonData, int32_t * pOutStoredX, int32_t * pOutStoredY, uint8_t * pOutStoredFlags);
int __fastcall Unknown1(int nValue);
void __fastcall SetPathOverrides(struct D2MonsterPathParamStrc * pPathParam, int32_t nPathType, int32_t nVelocity, uint8_t nSteps);
struct D2MonsterPathParamStrc * __fastcall AllocAiParam(::SGAMEDATA * pGame);
void __fastcall FreeMonsterMode(::SGAMEDATA * pGame, struct D2MonsterPathParamStrc * pPathParam);
void __stdcall ItemDecideDrops(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, BOOL bIsItemFindDrop, struct D2ModeChangeStrc * pUnitKill);
// Drops the dead monster's treasure: validates the victim unit from pUnitKill->sArg.pVictim, skips units with
// flag bit 0x11 set and classId 0x158 (bonewall), checks COLLISION_ITEMS at the victim's position, then calls
// ItemDecideDrops. Called once from OnDeathDispatch.
void __fastcall TryDropTreasure(::SGAMEDATA * pGame, struct D2ModeChangeStrc * pUnitKill, uint32_t dwUnused);
void __fastcall RegenAndPsnDecreaser(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nUnused, int32_t nUnused2);
void __stdcall MissileSpawnFromMaggot(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eMissilesId eMissileId);
BOOL __fastcall FireSpecialMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nSkillLevel);
BOOL __fastcall MonmodeRemoveModeChangeTimer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __stdcall MonmodeOwnerCastOrDie(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
// The live monster-death dispatcher.
BOOL __fastcall OnDeathDispatch(::SGAMEDATA * pGame, struct D2ModeChangeStrc * pMonsterKill);
void __fastcall MonmodeHandleSpecialEndDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall MonmodeUpdateDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall MonmodeStartDead(::SGAMEDATA * pGame, struct D2ModeChangeStrc * pMonsterKill);
BOOL __fastcall MonmodeStartNeutral(::SGAMEDATA * pGame, struct D2ModeChangeStrc * pMonsterKill);
BOOL __fastcall MonmodeStartSkill3(::SGAMEDATA * pGame, struct D2ModeChangeStrc * pMonsterKill);
BOOL __fastcall MonmodeUpdateSkill3(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall Mode10OnEndFrame(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall MonmodeStartSkill4(::SGAMEDATA * pGame, struct D2ModeChangeStrc * pMonsterKill);
BOOL __fastcall MonmodeStartWalking(::SGAMEDATA * pGame, struct D2ModeChangeStrc * pMonsterKill);
BOOL __fastcall MonmodeStartRunning(::SGAMEDATA * pGame, struct D2ModeChangeStrc * pMonsterKill);
BOOL __fastcall MonmodeStartGetHit(::SGAMEDATA * pGame, struct D2ModeChangeStrc * pMonsterKill);
BOOL __fastcall MonmodeStartAttackOrSkill(::SGAMEDATA * pGame, struct D2ModeChangeStrc * pMonsterKill);
BOOL __fastcall MonmodeProcessSkillCast(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall MonmodeStartBlock(::SGAMEDATA * pGame, struct D2ModeChangeStrc * pMonsterKill);
BOOL __fastcall MonmodeStartKnockback(::SGAMEDATA * pGame, struct D2ModeChangeStrc * pMonsterKill);
BOOL __fastcall MonmodeStartSequence(::SGAMEDATA * pGame, struct D2ModeChangeStrc * pMonsterKill);
struct D2MonModeTableRowStrc * __fastcall MonmodeGetModeTableRow(struct D2UnitStrc * pUnit, uint32_t nAnimMode);
void __fastcall MonmodeEventModeUpdate(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nUnused, int32_t nUnused2);
void __fastcall MonmodeEventEndAnimation(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nUnused, int32_t nUnused2);
int32_t __stdcall ExecuteLifecycleTransition(::SGAMEDATA * pGame, struct D2ModeChangeStrc * pMonsterKill, int32_t bResetSkillOnSameMode);
void __stdcall MonmodeInitModeChange(struct D2UnitStrc * pUnit, eD2MonsterAnimMode nUnitMode, struct D2ModeChangeStrc * pModeChange);
// 9 internal functions (defined in .cpp)

} // namespace D2Game::Monster::MonsterMode