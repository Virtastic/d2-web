#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;

namespace D2Client::Units {

void __fastcall IfPlayer(struct D2UnitStrc * pUnit);
BOOL __fastcall IsUnitDistanceLowerThan700(struct D2UnitStrc * pUnit);

} // namespace D2Client::Units