#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ChangedStatArrayStrc;
struct D2ItemCalcContextStrc;
struct D2ItemStatCostTxt;
struct D2PoolManagerStrc;
struct D2StatInfoStrc;
struct D2StatListExStrc;
struct D2StatListStrc;
struct D2StatStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2Skills;
typedef uint32_t eD2States;
typedef uint32_t eD2UnitStat;
typedef uint32_t eD2UnitType;
#ifndef D2_DEFINED_FN_PFN_StatExpireCallback
#define D2_DEFINED_FN_PFN_StatExpireCallback
typedef void (__fastcall *PFN_StatExpireCallback)(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
#endif
#ifndef D2_DEFINED_FN_fpStatListExChangeCb
#define D2_DEFINED_FN_fpStatListExChangeCb
typedef void (__fastcall *fpStatListExChangeCb)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemOwner, eD2Skills eSkill, int32_t nOldValue, int32_t nNewValue);
#endif
#ifndef D2_DEFINED_FN_pfnStatChangedCb
#define D2_DEFINED_FN_pfnStatChangedCb
typedef void (__fastcall *pfnStatChangedCb)(struct D2UnitStrc * pUnit, int nStatId, uint32_t dwValue, struct D2UnitStrc * pOwner);
#endif

#ifndef D2_DEFINED_D2StatKeyStrc
#define D2_DEFINED_D2StatKeyStrc
struct D2StatKeyStrc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint16_t wSubIndex;
    uint16_t wStatIndex;
};

#endif // D2_DEFINED_D2StatKeyStrc
namespace D2Common::Stats::StatsEx {

// Allocates a simple D2StatListStrc (60 bytes). Used for child stat lists (item
// bonuses, buff overlays, aura effects). Does NOT allocate the extended fields (full stats, state flags).
struct D2StatListStrc * __stdcall AllocStatList(struct D2PoolManagerStrc * pMemory, int32_t nFlags, int32_t nFrame, eD2UnitType eUnitType, int32_t dwUnitGUID);
eD2UnitType __stdcall GetOwnerType(struct D2StatListExStrc * pStatList);
int32_t __stdcall GetUnitTotalStats(struct D2UnitStrc * pUnit);
int32_t __stdcall GetOwnerGUID(struct D2StatListExStrc * pStatList);
void __stdcall SetState(struct D2StatListExStrc * pStatsEx, eD2States eState);
eD2States __stdcall GetState(struct D2StatListExStrc * pStatList);
void __stdcall SetTimeoutWithFlag(struct D2StatListExStrc * pStatList, int32_t nTimeout);
int __stdcall GetExpireFrame(struct D2StatListExStrc * pStatList);
int32_t __stdcall GetUnitStat(struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat, uint16_t nLayer);
// Returns unsigned stat value for the given stat ID and layer from the unit's D2StatListExStrc. Uses ItemStatCost.txt minimum/shifted calculation.
int __stdcall StatsGetCurrentStat(struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat, uint16_t nLayer);
int32_t __stdcall UnitGetStatValueUnchecked(struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat, uint32_t nLayer);
int32_t __stdcall GetStatBonusFromLists(struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat, uint32_t nLayer);
struct D2StatListExStrc * __stdcall GetStatsByState(struct D2UnitStrc * pUnit, eD2States eState);
struct D2StatListExStrc * __stdcall FindStatListWithFlags(struct D2StatListExStrc * pStatList, uint32_t nFlags);
struct D2StatListExStrc * __stdcall GetStatsByFlags(struct D2UnitStrc * pUnit, uint32_t nStatListFlags);
struct D2StatListExStrc * __stdcall GetStatListByStateOrFlagsIfNotExists(struct D2UnitStrc * pUnit, eD2States eState, uint32_t nStatListFlags);
struct D2StatListExStrc * __stdcall GetStatList(struct D2UnitStrc * pUnit, eD2States eState, uint32_t eStatListFlags);
struct D2UnitStrc * __stdcall SeverItemGetOwner(struct D2UnitStrc * pUnit, uint32_t * pbStatNotDynamic);
void __stdcall DispatchUnchangedStatToCallback(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, eD2UnitStat eUnitStat, pfnStatChangedCb pfnCallback);
// Only runs if pUnit has a root StatsEx with at least one changed stat.
void __stdcall IterateChangedStats(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, pfnStatChangedCb pfnCallback);
void __stdcall ClearChangedStatFlags(struct D2UnitStrc * pUnit);
int32_t __stdcall StatsGetAlignment(struct D2UnitStrc * pUnit);
uint32_t __stdcall IsOverlayPending(struct D2UnitStrc * pUnit);
int32_t __stdcall GetStatByState(struct D2StatListExStrc * pStatList, eD2UnitStat eUnitStat);
int32_t __stdcall CopyStatsToBuffer(struct D2StatListExStrc * pStatListEx, struct D2StatStrc * pOutput, int32_t nOutputSize);
void __stdcall SetExpireFunc(struct D2StatListExStrc * pStatsEx, PFN_StatExpireCallback pfnExpire);
int __stdcall GetBaseStatValue(struct D2StatListExStrc * pStatList, eD2UnitStat eUnitStat, uint32_t nLayer);
int32_t __stdcall GetMaxLifeFromUnit(struct D2UnitStrc * pUnit);
int32_t __stdcall GetMaxManaFromUnit(struct D2UnitStrc * pUnit);
int32_t __stdcall GetMaxStaminaFromUnit(struct D2UnitStrc * pUnit);
int32_t __stdcall GetMaxDurabilityFromUnit(struct D2UnitStrc * pUnit);
int32_t __stdcall GetMaxDamageFromUnit(struct D2UnitStrc * pUnit, BOOL bCheckSecondaryDamage);
int32_t __stdcall GetMinDamageFromUnit(struct D2UnitStrc * pUnit, BOOL bCheckSecondaryDamage);
int32_t __stdcall GetDefenseFromUnit(struct D2UnitStrc * pUnit);
int32_t __stdcall GetStatForDamageCalc(struct D2UnitStrc * pUnit2, struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat);
int __stdcall GetFullListPtr(struct D2StatListExStrc * pStatList);
void __stdcall SetStatListTimeout(struct D2StatListExStrc * pStatList, int32_t nTimeout);
void __stdcall SetSkillId(struct D2StatListExStrc * pStatsEx, eD2Skills eSkill);
eD2Skills __stdcall GetSkillId(struct D2StatListExStrc * pStatList);
void __stdcall SetSkillLevel(struct D2StatListExStrc * pStatsEx, int32_t nSkillLevel);
int __stdcall GetSkillLevel(struct D2StatListExStrc * pStatListEx);
int32_t __stdcall CopyStatPairsFromStatList(struct D2StatListExStrc * nStatListPtr, uint32_t nStatId, struct D2StatStrc * pOutStatPairs, int32_t nMaxCount);
int32_t __stdcall GetItemStatBonusValues(struct D2UnitStrc * pItem, uint32_t nStatIndex, struct D2StatStrc * pOutStatPairs, int32_t nMaxCount);
void __stdcall FreeStatList(struct D2StatListStrc * pStatList);
struct D2StatListExStrc * __stdcall AllocStatListEx(struct D2UnitStrc * pUnit, uint32_t dwFlags, fpStatListExChangeCb pfnStatChangeCb, ::SGAMEDATA * pGame);
void __stdcall AttachStatListToUnit(struct D2UnitStrc * pOp45Owner, struct D2StatListExStrc * pStatsEx, int32_t bActive);
void __stdcall AddStatValue(struct D2StatListExStrc * pStatsEx, eD2UnitStat eUnitStat, int32_t nValue, uint16_t nSubIndex);
BOOL __stdcall SetStatValue(struct D2StatListExStrc * pStatEx, eD2UnitStat eUnitStat, int32_t nValue, uint16_t low);
void __stdcall D2AddStatToStatsListEx(struct D2StatListExStrc * pStatsEx, eD2UnitStat eUnitStat, int32_t nValue, uint16_t nLayer);
void __stdcall SetStatValueInBaseArraySafe(struct D2StatListExStrc * pStatList, eD2UnitStat eUnitStat, int32_t nValue, uint32_t nLayer, struct D2UnitStrc * pUnit);
void __stdcall SetUnitStat(struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat, int32_t nValue, uint16_t nLayer);
void __stdcall AddUnitStat(struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat, int32_t nValue, int16_t nLayer);
void __stdcall MarkUnitStatsChanged(struct D2UnitStrc * pUnit);
// Iteratively removes all stats from pStatList whose value is non-zero (treating them as child-list references). Loops until no stats remain. No-op on NULL input.
void __stdcall RemoveAllStats(struct D2StatListExStrc * pStatList);
void __stdcall RemoveAllStatsFromOverlay(struct D2UnitStrc * pUnit);
void __stdcall RemoveStatListAfterTimeout(struct D2UnitStrc * pUnit, int32_t nFrameNumber);
void __stdcall MergeBaseStats(struct D2StatListExStrc * pStatListExDest, struct D2StatListExStrc * pStatListExSource);
void __stdcall RecalcAfterRemove(struct D2UnitStrc * pUnit);
void __stdcall UpdateResourceStats(struct D2UnitStrc * pUnit);
void __stdcall ItemUpdateStatsAfterSocketing(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
void __stdcall RemoveAndRecalc(struct D2UnitStrc * pUnit, struct D2StatListExStrc * pStatListEx);
void __stdcall RemoveFromOwnerAndRecalc(struct D2UnitStrc * pOwner, struct D2UnitStrc * pUnit);
void __stdcall SetItemStatActive(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, int32_t bActive);
int32_t __stdcall GetStatCountFromStatList(struct D2StatListExStrc * pStatList);
int32_t __stdcall GetStatFromBaseArray(struct D2StatListExStrc * pStatList, eD2UnitStat eUnitStat, uint16_t nLayer);
int32_t __stdcall GetStatValueByIdAndLayer(struct D2StatListExStrc * pStatsEx, eD2UnitStat eUnitStat, uint16_t nLayer);
int32_t __stdcall GetStatFromBaseArrayThunk(struct D2StatListExStrc * pStatList, eD2UnitStat eUnitStat, uint32_t nLayer);
int32_t __stdcall GetMinimalStatValueShiftedThunk(struct D2StatListExStrc * pStatListEx, eD2UnitStat eUnitStat, uint32_t nLayer);
int __stdcall GetStatBonusFromList(struct D2StatListExStrc * pStatList, eD2UnitStat eUnitStat, uint32_t nLayer);
int32_t __stdcall CalcStatWithPercentBonus(struct D2StatListExStrc * pStatList, eD2UnitStat eUnitStat, eD2UnitStat eStat, int32_t bIncludeBonus);
int32_t __stdcall UnitsCalcUnitStatWithPercentBonus(struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat, eD2UnitStat ePercentStat, int32_t nValue);
int32_t __stdcall GetStatValueByIndex(struct D2StatListExStrc * pStatList, int32_t nIndex);
struct D2StatListExStrc * __stdcall GetStatListByState(struct D2StatListExStrc * pStatsEx, eD2States eState);
struct D2StatListExStrc * __stdcall GetStatListByFlags(struct D2StatListExStrc * pStatsEx, uint32_t nStatListFlags);
void __stdcall SetOverlayPending(struct D2UnitStrc * pUnit);
void __stdcall SetUnitState(struct D2UnitStrc * pUnit, eD2States eState, int32_t bSet);
eD2States __stdcall GetStateBitFlag(struct D2UnitStrc * pUnit, eD2States eState);
int * __stdcall GetStateFlags(struct D2UnitStrc * pUnit);
int * __stdcall GetUnitGfxFlags(struct D2UnitStrc * pUnit);
int32_t __stdcall CopyStatsToBuffer2(struct D2UnitStrc * pUnit, struct D2StatStrc * pStatBuf, int32_t nMaxCount);
int32_t __stdcall GetMaxThrowDamageFromUnit(struct D2UnitStrc * pUnit);
int32_t __stdcall GetMinThrowDamageFromUnit(struct D2UnitStrc * pUnit);
int32_t __fastcall CalcCombinedStatValue(struct D2StatListExStrc * pStatList, int32_t nStatShifted);
int32_t __fastcall ApplyComplexStatFormula(struct D2StatListExStrc * pStatList, int32_t nStatKey, struct D2ItemStatCostTxt * pItemStatCostStat, struct D2UnitStrc * pUnitOwner);
void __fastcall PropagateStatChange(struct D2StatListExStrc * pStatsEx, int32_t nShiftedStat, int32_t nDelta, struct D2UnitStrc * pUnit);
void __stdcall DetachAndRecalc(struct D2StatListExStrc * pStatListEx);
void __fastcall FreeAnyStatList(struct D2StatListExStrc * pPlayerStatsEx);
void __fastcall FreeStatListEx(struct D2StatListExStrc * pStatListEx);
void __stdcall FreeStatListMemory(struct D2UnitStrc * pUnit);
BOOL __stdcall SetStatValueInBaseArray(struct D2StatListExStrc * pStatList, eD2UnitStat eUnitStat, int32_t nValue, uint16_t nLayer, struct D2UnitStrc * pUnit);
void __stdcall SetStatValueThunk(struct D2StatListExStrc * pStatList, eD2UnitStat eUnitStat, int32_t nValue, uint32_t nLayer);
void __stdcall AddStatValueThunk(struct D2StatListExStrc * pStatList, eD2UnitStat eUnitStat, int32_t nValue, uint16_t nSubIndex);
void __stdcall SetStatValueSimple(struct D2StatListExStrc * pStatList, eD2UnitStat eUnitStat, int32_t nValue, int32_t nUnused);
int32_t __stdcall UnitsCalcCombinedStatValue(struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat);
BOOL __stdcall ActivateItemStats(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
BOOL __stdcall ToggleStateDisabled(struct D2UnitStrc * pUnit, eD2States eState, int32_t bDisabled);
BOOL __stdcall DeactivateItemStats(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
BOOL __fastcall SkillsCheckSkillDescIndex(int32_t nSkillId);
// Always-zero stub used as the fnSkillCalcMethod callback where a formula context has no
// stat source.
int __fastcall DebugTraceHitRoll(int32_t nCalcCode, void * pContext);
int32_t __fastcall MathMin(int32_t nLeft, int32_t nRight, uint32_t dwUnused, void * pUnused);
int32_t __fastcall MathMax(int32_t nLeft, int32_t nRight, uint32_t nOperand3, void * pContext);
int __fastcall MathRandomRange(int32_t nMin, int32_t nMax, uint32_t nRangeMax, struct D2ItemCalcContextStrc * pSeed);
int32_t __fastcall UnitsGetStatValueByType(eD2UnitStat eUnitStat, int32_t nQueryMode, uint32_t dwContext, struct D2UnitStrc * * ppUnit);
// 14 internal functions (defined in .cpp)

} // namespace D2Common::Stats::StatsEx