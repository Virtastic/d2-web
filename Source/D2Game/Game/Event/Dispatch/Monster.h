#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2TimerTypeDWORD;

namespace D2Game::GAME::Event::Dispatch::Monster {

void __fastcall RemoveStatListFromUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nEventKey, int32_t nEventData);
void __fastcall MonmodeUpdateHoverTextExpiry(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nEventKey, int32_t nEventData);
void __fastcall AiClearSwitchAiTargetParamsCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nEventKey, int32_t nEventData);
void __fastcall DefaultCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2TimerTypeDWORD eTimerType, int32_t nEventKey, int32_t nEventData);
void __fastcall BarbFindItemSkill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pAttacker, uint32_t dwUnused);
// END-OF-FRAME AI DISPATCHER:
// Called from movement mode processors (walk/run/skill cast)
// Special cases for bosses: Baal(0x76,0xe6,0xe7), Diablo(0x6e), Duriel(0xf7), Mephisto(0x88), Baal2(0x193)
// Executes AI at specific animation frames (SplEndGeneric flag)
// Clears uninterruptable state and resets to neutral on completion
void __fastcall EndOfFrameAiDispatch(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall MonmodeEndTrappedSoulAttack(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall MonmodeEndTrappedSoulSkill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall MonmodeProcessWalkWithTrails(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall MonmodeProcessRunMovement(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall MonmodeEndKnockback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall MonmodeUpdateKnockback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall UpdateSkillCastAnimation(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);

} // namespace D2Game::GAME::Event::Dispatch::Monster