#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2MissileCalcContextStrc;
struct D2RoomExStrc;
struct D2UnitStrc;

namespace D2Common {

int __fastcall ItemTblsCalcExprParseTokenType(char * szKey);
int __fastcall ItemTblsCalcExprGetConstTwo(int nFunctionIndex);
// Callback used by missile calc VM evaluator; maps calc opcode/context to GetSpecialParamValue.
int32_t __fastcall MissileCalcVMCallbackGetSpecialParam(uint32_t nCalcOp, struct D2MissileCalcContextStrc * pCalcCtx);
// 2 internal functions (defined in .cpp)

} // namespace D2Common