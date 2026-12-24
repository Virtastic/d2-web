#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;
struct SGAMEDATA;

namespace D2Game::Monster::AI::BloodRaven {

// Tail-calls ExecuteLifecycleTransition (already fixed to return int32_t) as its final statement, dropping the result.
int32_t __fastcall MoveRandomNearTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, uint32_t nRadius);

} // namespace D2Game::Monster::AI::BloodRaven