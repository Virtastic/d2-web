#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/D2SeedStrc.h"

// Forward declarations
struct D2MissileDamageDataStrc;
struct D2UnitStrc;
typedef uint32_t eD2Skills;

#ifndef D2_DEFINED_FN_pfnSkillCalcOp
#define D2_DEFINED_FN_pfnSkillCalcOp
typedef int (__fastcall *pfnSkillCalcOp)(int32_t nOperand1, int32_t nOperand2, uint32_t nOperand3, void * pContext);
#endif

#ifndef D2_DEFINED_D2ItemsEventMethodStrc
#define D2_DEFINED_D2ItemsEventMethodStrc
struct D2ItemsEventMethodStrc {
    int (__fastcall *pfnMethod)(int32_t, int32_t, uint32_t, void *);
    int nArgCount; // Number of stack args to pop before call (0=none, 1=one, 2=two, 3=three+return)
};

#endif // D2_DEFINED_D2ItemsEventMethodStrc
#ifndef D2_DEFINED_D2MissileCalcContextStrc
#define D2_DEFINED_D2MissileCalcContextStrc
struct D2MissileCalcContextStrc {
    struct D2UnitStrc * pMissile;
    struct D2UnitStrc * pOwner;
    int nMissileId;
    int nMissileLevel;
};

#endif // D2_DEFINED_D2MissileCalcContextStrc
struct D2MissileRandCalcStrc {
    struct D2UnitStrc * pMissile; // calc VM context: source missile unit (matches D2MissileCalcContextStrc)
    struct D2UnitStrc * pOwner; // calc VM context: owner unit
    int nMissileId; // calc VM context: missile id (missiles.txt row)
    int nMissileLevel; // calc VM context: resolved missile/skill level
    int field4_0x10; // calc VM scratch
    int field5_0x14; // calc VM scratch
    int field6_0x18; // calc VM scratch
    int field7_0x1c; // calc VM scratch
    D2SeedStrc pSeed;
};

#ifndef D2_DEFINED_D2MissileStreamStrc
#define D2_DEFINED_D2MissileStreamStrc
struct D2MissileStreamStrc {
    int * pStream;
    int nStreamSize;
};

#endif // D2_DEFINED_D2MissileStreamStrc
namespace D2Common::Units::Missile {

void __stdcall AllocMissileData(struct D2UnitStrc * pUnit);
void __stdcall FreeMissileData(struct D2UnitStrc * pUnit);
int32_t __stdcall GetFlags(struct D2UnitStrc * pUnit);
void __stdcall SetFlags(struct D2UnitStrc * pUnit, int32_t dwFlags);
void __stdcall SetLevel(struct D2UnitStrc * pUnit, int nLevel);
int32_t __stdcall GetLevel(struct D2UnitStrc * pUnit);
void __stdcall SetSkill(struct D2UnitStrc * pUnit, eD2Skills eSkill);
eD2Skills __stdcall GetSkillId(struct D2UnitStrc * pUnit);
void __stdcall SetTotalFrames(struct D2UnitStrc * pUnit, int32_t nTotalFrames);
int32_t __stdcall GetTotalFrames(struct D2UnitStrc * pUnit);
void __stdcall SetCurrentFrame(struct D2UnitStrc * pUnit, int32_t nCurrentFrame);
int32_t __stdcall GetCurrentFrame(struct D2UnitStrc * pUnit);
int32_t __stdcall GetRemainingFrames(struct D2UnitStrc * pUnit);
int32_t __stdcall GetClassId(struct D2UnitStrc * pUnit);
void __stdcall SetOwner(struct D2UnitStrc * pUnit, struct D2UnitStrc * pOwner);
BOOL __stdcall CheckUnitIfOwner(struct D2UnitStrc * pMissile, struct D2UnitStrc * pUnit);
void __stdcall SetStreamMissile(struct D2UnitStrc * pUnit, int nStreamMissile);
int32_t __stdcall GetStreamMissile(struct D2UnitStrc * pUnit);
void __stdcall SetStreamRange(struct D2UnitStrc * pUnit, int16_t nStreamRange);
int32_t __stdcall GetStreamRange(struct D2UnitStrc * pUnit);
int32_t __stdcall GetHitClass(struct D2UnitStrc * pUnit);
void __stdcall SetActivateFrame(struct D2UnitStrc * pUnit, int32_t nActivateFrame);
int32_t __stdcall GetActivateFrame(struct D2UnitStrc * pUnit);
void __stdcall SetAnimSpeed(struct D2UnitStrc * pUnit, int32_t nAnimSpeed);
void __stdcall SetTargetX(struct D2UnitStrc * pUnit, int32_t nTargetX);
int32_t __stdcall GetTargetX(struct D2UnitStrc * pUnit);
void __stdcall SetTargetY(struct D2UnitStrc * pUnit, int32_t nTargetY);
int32_t __stdcall GetTargetY(struct D2UnitStrc * pUnit);
void __stdcall SetDamageStats(struct D2UnitStrc * pUnit, struct D2UnitStrc * pMissile, struct D2MissileDamageDataStrc * pMissileDamageData, int32_t nLevel);
int32_t __stdcall GetMinDamage(struct D2UnitStrc * pUnit, struct D2UnitStrc * pOwner, int32_t nMissileId, int32_t nLevel);
int32_t __stdcall GetMaxDamage(struct D2UnitStrc * pUnit, struct D2UnitStrc * pOwner, int32_t nMissileId, int32_t nLevel);
uint8_t __stdcall GetElemTypeFromMissileId(int32_t nMissileId);
int32_t __stdcall GetMinElemDamage(struct D2UnitStrc * pUnit, struct D2UnitStrc * pOwner, int32_t nMissileId, int32_t nLevel);
int32_t __stdcall GetMaxElemDamage(struct D2UnitStrc * pUnit, struct D2UnitStrc * pOwner, int32_t nMissileId, int32_t nLevel);
int32_t __stdcall GetElementalLength(struct D2UnitStrc * nUnused, struct D2UnitStrc * pUnit, int32_t nMissileId, int32_t nLevel);
// Evaluates missile calc expression using missile/owner context and resolved missile id/level; dispatches into the calc VM callback path.
int32_t __stdcall EvalMissileCalc(struct D2UnitStrc * pMissile, struct D2UnitStrc * pOwner, uint32_t nCalcExpression, int32_t nMissileId, int32_t nMissileLevel);
void __stdcall EvaluateMissileFormula(struct D2MissileDamageDataStrc * pMissileDamageData, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2UnitStrc * pMissile, int32_t nLevel);
int32_t __stdcall GetAnimSpeed(struct D2UnitStrc * pUnit);
void __fastcall SetStream(struct D2UnitStrc * pUnit, struct D2MissileStreamStrc * pStream);
struct D2MissileStreamStrc * __fastcall GetStream(struct D2UnitStrc * pUnit);
void __stdcall SetHomeType(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
void __stdcall GetHomeType(struct D2UnitStrc * pUnit, int * nHomeType, int * nHomeGUID);
int32_t __stdcall GetSpecialParamValue(struct D2UnitStrc * pUnit, struct D2UnitStrc * pOwner, uint8_t nParamId, int32_t nMissileId, int32_t nLevel);
int __fastcall Min(int nLeft, int nRight, uint32_t nOperand3, void * pContext);
int __fastcall Max(int nLeft, int nRight, uint32_t nOperand3, void * pContext);
int32_t __fastcall GetRandomNumberInRange(int32_t nMin, int32_t nMax, int32_t nUnused, struct D2MissileRandCalcStrc * pCalc);
int32_t __fastcall GetSpecialParamValueForSkillMissile(eD2Skills eSkill, uint8_t nParamId, int32_t nUnused, struct D2MissileCalcContextStrc * pMissileCalc);
// 4 internal functions (defined in .cpp)

} // namespace D2Common::Units::Missile