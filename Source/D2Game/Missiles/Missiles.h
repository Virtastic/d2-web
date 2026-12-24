#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2SkillArgStrc;
struct D2UnitStrc;
struct SGAMEDATA;

namespace D2Game::MISSILES::Missiles {

void __fastcall ItemsRemoveAll(::SGAMEDATA * pGame);
void __fastcall FillDataMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t dwUnitGUID);
void __fastcall ClearMissileUnitData(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
struct D2UnitStrc * __fastcall CreatingMissile(::SGAMEDATA * pGame, struct D2SkillArgStrc * pArgs);
void __fastcall SendMissilePacket(struct D2ClientStrc * pClient, ::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nVelocity);
// 2 internal functions (defined in .cpp)

} // namespace D2Game::MISSILES::Missiles