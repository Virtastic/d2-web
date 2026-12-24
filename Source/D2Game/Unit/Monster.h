#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2AiGeneralStrc;
struct D2UnitStrc;

namespace D2Game::UNIT::Monster {

void __fastcall SetComponent(struct D2UnitStrc * pUnit, uint8_t nComponent, uint8_t nValue);
struct D2AiGeneralStrc * __fastcall GetAiGeneral(struct D2UnitStrc * pUnit);

} // namespace D2Game::UNIT::Monster