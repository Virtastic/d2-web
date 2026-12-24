#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2RoomStrc;
struct D2SkillStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2PlayerAnimMode;
typedef uint32_t eD2Skills;
typedef uint32_t eD2TimerTypeDWORD;
typedef uint32_t eD2UnitType;

namespace D2Game::PLAYER::PlayerModes {

int32_t __fastcall PlrModesModeCallbackDeathDead(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nEventKey, int32_t nEventData);
int32_t __fastcall PlrModesHasAnimEventLastOrComing5Frames(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall PlrModesTryCancelModeAndMoveToLocation(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int nModeIndex, int bCheckInterrupt, struct D2SkillStrc * pSkill);
void __fastcall PlrModesSetIdleMode(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nMode, int32_t nX, int32_t nY);
int32_t __fastcall PlrModesModeCallbackDeathDead2(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nEventKey, int32_t nEventData);
int32_t __fastcall PlrModesModeCallbackNeutral(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nEventKey, int32_t nEventData);
void __fastcall PlrModesSetTargetAndStartPath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nModeIndex, struct D2UnitStrc * pTargetUnit);
void __fastcall PlrModesSetMoveTargetPosition(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2PlayerAnimMode eMode, int32_t nPosX, int32_t nPosY);
void __fastcall ServerUnitGoldAmmountForDeadBody(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pDeadBody, uint32_t nGoldAmmount, uint32_t nGoldPileCount);
struct D2UnitStrc * __fastcall PlrModesCreateDeadBody(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nX, int32_t nY, struct D2RoomStrc * pRoom);
void __fastcall PlrModesPickupCorpse(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCorpseUnit);
void __fastcall PlrModesHandlePlayerDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nModeIndex, int32_t nPosX, int32_t nPosY);
void __fastcall PlrModesStartModeWithTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nAnimMode, int32_t nPosX, int32_t nPosY);
int32_t __fastcall PlrModesModeCallbackGetHitCast(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nEventKey, int32_t nEventData);
void __fastcall PlrModesChangeAnimModeAndResetSkill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nAnimMode, int32_t nPosX, int32_t nPosY);
void __fastcall PlrModesStartCastAtPosition(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nAnimMode, int32_t nPosX, int32_t nPosY);
void __fastcall PlrModesStartCastAtEntity(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nAnimMode, struct D2UnitStrc * pTargetUnit);
void __fastcall PlrModesCheckWeaponQuantityAndDurability(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall PlrModesBreakZeroDurabilityWeapons(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int32_t __fastcall PlrModesModeCallbackAttackSkill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nModeArg, int32_t nSeqFrame);
uint8_t __fastcall PlrModesGetHpPercent128(struct D2UnitStrc * pUnit);
void __fastcall PlrModesRemoveExpiredStatLists(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nEventKey, int32_t nEventData);
void __fastcall PlrModesPeriodicStatRegen(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nEventKey, int32_t nEventData);
void __fastcall PacketUpdateForClient(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient, BOOL bSendItems);
void __fastcall PlrModesMoveToLocation(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, int32_t nIndex, int32_t nX, int32_t nY, int32_t bSkipCancelAttempt);
void __fastcall StartModeID(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, int32_t nModeIndex, eD2UnitType eUnitType, DWORD nUid, int32_t bSkipCancelAttempt);
void __fastcall HoverTextEvent(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nEventKey, int32_t nEventData);
void __fastcall PlrModesBroadcastAllyAndPartyInfo(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nEventKey, int32_t nEventData);
int32_t __fastcall PlrModesModeCallbackWalkRunBlock(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nEventKey, int32_t nEventData);
void __fastcall PlrModesDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nModeIndex, struct D2UnitStrc * pTargetUnit);
void __fastcall PlrModesOnModeComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nEventKey, int32_t nEventData);
void __fastcall PlrModesProcessPlayerMode(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nEventKey, int32_t nEventData);
void __fastcall DefaultCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2TimerTypeDWORD eTimerType, int32_t nEventKey, int32_t nEventData);
// 17 internal functions (defined in .cpp)

// Extern entries (each forwards to the function of its name)
BOOL PLRMODES_CanInterruptCurrentMode_Extern(uint32_t nNewMode, ::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);

} // namespace D2Game::PLAYER::PlayerModes