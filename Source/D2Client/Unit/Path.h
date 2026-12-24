#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;
typedef uint32_t eD2UnitType;

namespace D2Client::UNIT::Path {

void __fastcall ConfirmTarget(struct D2UnitStrc * pUnit);
void __fastcall SnapPositionToTileThunk(struct D2UnitStrc * pUnit);
uint32_t __fastcall SetTargetAndCalc(struct D2UnitStrc * pUnit, int nTargetX, int nTargetY);
void __fastcall MoveUnitToPoint(struct D2UnitStrc * pUnit, uint16_t nX, uint16_t nY, uint32_t eMoveType, int32_t nPrevTargetX, int32_t nPrevTargetY);
uint32_t __fastcall SetTargetUnitAndCalc(struct D2UnitStrc * pUnit, eD2UnitType eUnitType, int32_t nTargetUnitId);
uint32_t __fastcall StepAndCreateTrailEffects(struct D2UnitStrc * pUnit);
void __fastcall UpdateUnitFrame(struct D2UnitStrc * pDynamicPath);

} // namespace D2Client::UNIT::Path