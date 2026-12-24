#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;

namespace D2Client::_Utils {

void __fastcall OnUnitModeChange(struct D2UnitStrc * pUnit);
void __fastcall AnimOnSkillCast(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit);
int32_t __fastcall RollRandomNumerUpToArgument(int32_t nNumber);
int32_t __fastcall RollRandomNumber(int32_t nMin, int32_t nMax);
int32_t __fastcall RollRandomNumberTimesTwo(int32_t nRange);
float __stdcall CalcHypotenuse(float a, float b);
float __stdcall CalcHypotenusePowered(float fX, float fY);

} // namespace D2Client::_Utils