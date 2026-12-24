#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ItemStatCostTxt;
struct D2StatesDataTbls;
struct D2UnitStrc;
typedef uint32_t eD2States;
typedef uint32_t eD2UnitStat;

namespace D2Common::DATATBLS::ItemStats {

__attribute__((noinline)) inline struct D2ItemStatCostTxt * __fastcall ItemStatCostGetLine(eD2UnitStat eUnitStat);
void __stdcall SetState(struct D2UnitStrc * pUnit, eD2States eState, int32_t bSet);
BOOL __stdcall StatsGetState(struct D2UnitStrc * pUnit, eD2States eState);
void __stdcall D2StatesTogglegfx(struct D2UnitStrc * pUnit, int32_t nStateId, int32_t bSet);
void __stdcall StatesClearGfxFlags(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasAnyGfxFlag(struct D2UnitStrc * pUnit);
int * __stdcall StatesAssertGetGfxFlags(struct D2UnitStrc * pUnit);
void __stdcall StatesFilterStatesByContext(struct D2UnitStrc * pUnit, int32_t bIsBoss);
int * __stdcall UnitGetStateListStateFlagsThunk(struct D2UnitStrc * pUnit);
uint32_t __stdcall CheckStateFlagArray1(eD2States eState);
BOOL __stdcall StatesHasAuraFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasPgsvFlagState(struct D2UnitStrc * pUnit);
void __stdcall StatesMovePgsvToGfx(struct D2UnitStrc * pUnit);
int __stdcall StatesHasHideFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasActiveFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasRemHitFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasDamBlueFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasDamRedFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasAttBlueFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasAttRedFlagState(struct D2UnitStrc * pUnit);
// Returns (pUnit->eUnitFlagsEx >> 3) & 1, the UNITFLAGEX_ISSHAPESHIFTED bit; 0 for a NULL unit.
BOOL __stdcall UnitsIsShapeshifted(struct D2UnitStrc * pUnit);
uint32_t __stdcall CheckStateFlagArray11(eD2States eState);
uint32_t __stdcall CheckStateFlagArray12(uint32_t nStateId);
uint32_t __stdcall StatesDoesStateStayOnDeath(struct D2UnitStrc * pUnit, int nStateId);
BOOL __stdcall StatesHasArmBlueFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasRfBlueFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasRcBlueFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasRlBlueFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasRpBlueFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasArmRedFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasRfRedFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasRcRedFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasRlRedFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasRpRedFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasExpFlagState(struct D2UnitStrc * pUnit);
uint32_t __stdcall CheckStateFlagArray30(uint32_t nStateId);
BOOL __stdcall StatesHasShatterFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasLifeFlagState(struct D2UnitStrc * pUnit);
int __stdcall StatesHasUdeadFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasGreenFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall CheckUnitHasStateFlagIndex(struct D2UnitStrc * pUnit, uint32_t nFlagArrayIdx);
uint32_t __stdcall GetStateGfxFlag(struct D2UnitStrc * pUnit, eD2States eState);
void __stdcall StatesMoveToGfxFlags(struct D2UnitStrc * pUnit, uint32_t * pMaskWords);
uint32_t __stdcall CheckStateFlagArray4(eD2States eState);
uint32_t __stdcall CheckStateFlagArray2(eD2States eState);
BOOL __fastcall StatesHasRestrictFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasBlueFlagState(struct D2UnitStrc * pUnit);
uint32_t __stdcall CheckStateFlagArray31(uint32_t nStateId);
// 1 internal function (defined in .cpp)

} // namespace D2Common::DATATBLS::ItemStats