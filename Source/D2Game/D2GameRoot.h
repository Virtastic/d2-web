#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2DrlgActStrc;
struct D2QuestDataStrc;
struct D2RoomStrc;
struct D2StatListExStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2States;
typedef uint32_t eD2UnitType;

namespace D2Game {

// Sets the global DontNoSafeGameBool flag. When true, suppresses game-save on exit; used to mark games that should not persist (e.g. aborted/error states).
void __fastcall PlayerSaveEnableSaveFileWriting(BOOL bEnable);
struct D2UnitStrc * __stdcall QServerFindUnitInFirstActiveGame(eD2UnitType eUnitType, DWORD dwUnitId);
void __fastcall GetSaveCompleteClient(struct D2ClientStrc * pClient, struct D2ClientStrc * * ppClientOut);
void __fastcall GetFirstActiveClient(struct D2ClientStrc * pClient, struct D2ClientStrc * * ppActiveClient);
int __stdcall QServerCountClientsWithStatusFlag0x20Thunk();
struct D2DrlgActStrc * __stdcall QServerGetActFromFirstActiveGame(int32_t nActIndex);
int __stdcall QServerCountMonstersInFirstActiveGame();
struct D2RoomStrc * __stdcall QServerFindRoomInFirstActiveGame(uint8_t byActIndex, int32_t nSubtileX, int32_t nSubtileY);
void __stdcall ClearGlobalFlagThunk();
void __fastcall DebugTraceHitRoll(::SGAMEDATA * pGame, struct D2UnitStrc * pAttacker, struct D2UnitStrc * pDefender, int32_t nChance, int32_t nRoll);
void __fastcall SunitDmgDebugTraceAvoidRoll(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pDefender, uint32_t nChance, uint32_t nRoll, char * szAction);
void __fastcall DebugTraceElementalResist(::SGAMEDATA * pGame, struct D2UnitStrc * pAttacker, struct D2UnitStrc * pUnit, uint32_t nPrevDamage, uint32_t nResist, uint32_t nDamageReduction, uint32_t nDamage, char * szElementName, uint32_t dwUnused);
// One of four empty stubs/c0/d0/e0. The _B suffix is a disambiguator, not a claim about behaviour.
void __fastcall DebugTraceElementalAbsorb(::SGAMEDATA * pGame, struct D2UnitStrc * pAttacker, struct D2UnitStrc * pUnit, uint32_t nAbsorbedDamage, char * szElementName);
int __stdcall QServerCountClientsWithStatusFlag0x20();
void __fastcall QuestsSetDebugPrint(BOOL bResult);
// Clears the global gbQuestReconnectMode flag (sets to 0), disabling quest-reconnect mode. Called during game teardown or after reconnect handling is complete.
void __stdcall ClearGlobalFlag();
void __stdcall TaskInitClock();
void __fastcall SetCompleteForPartyMember(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall AutoCompleteIfHighLevel(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall SetTaintedSunRewardOnPartyMember(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
uint8_t __fastcall OnEndCallback(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData);
void __fastcall SetArcaneCompleteOnPartyMember(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall MonsterScheduleEventOnGetHitOrDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t nUModId, int32_t bUnique);
BOOL __fastcall PartyMemberSetAbleGoToAct4(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall SkillsSorStatExpireCallbackClearStateSetFlag(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
void __fastcall SkillsAssStatExpireCallbackClearState2(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
void __fastcall MonsterAiFlagIfDeadOrNull(struct D2UnitStrc * pUnit, uint32_t * pdwDeadFlag, uint32_t dwArgument);

} // namespace D2Game