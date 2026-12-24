#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

namespace D2Client::_SkillHelpers {

uint16_t * __fastcall InvSkipColorCodeSuffix(uint16_t * wszText);
void __fastcall InvSubstituteFormatToken(uint16_t * wszText, int32_t nTokenIndex, uint16_t * wszReplacement);

} // namespace D2Client::_SkillHelpers