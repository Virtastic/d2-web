#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SkillStrc;
struct D2StatListExStrc;
struct D2UnitStrc;
typedef uint32_t eD2Skills;
typedef uint32_t eD2UnitStat;

namespace D2Client::UNIT::PlrSkills {

void __fastcall CheckSkillWhipAndLeap(struct D2UnitStrc * pUnit, uint32_t nGamma);
void __fastcall DrawChargeTrailIfPrimary(struct D2UnitStrc * pUnit, uint32_t nGamma);
void __fastcall DrawSkillTrailSecondary(struct D2UnitStrc * pUnit, uint32_t nGamma);
void __fastcall DrawChargeTrailIfSecondary(struct D2UnitStrc * pUnit, uint32_t nGamma);
void __fastcall SetFuncProgressiveCharge(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall RemFuncProgressiveCharge(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall SetFuncCloakOfShadows(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall SetFuncBlaze(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall SetFuncSourceUnit(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall RemFuncSourceUnit(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall SetFuncChangeClass(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall RemFuncBoneArmor(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall SetFuncBoneArmor(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall RemFuncCycloneArmor(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall SetFuncCycloneArmor(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall SetFuncHurricane(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall RemFuncHurricane(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall SetFuncShrineSkill(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall RemFuncShrineSkill(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall SetFuncRedeemed(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall RemFuncUninterruptable(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall SetFuncVineBeast(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall SetFuncInvis(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall RemFuncInvis(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall SetFuncAttached(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall RemFuncAttached(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall RemFuncPregnant(struct D2UnitStrc * pUnit);
void __fastcall SetFuncShapeshift(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall SetFuncRevive(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall SetFuncStackOverlay(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall RemFuncStackOverlay(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall SetFuncRestInPeace(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall SetFuncCorpseExp(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall SetAndRemFuncSkillDelay(struct D2UnitStrc * pUnit, eD2States eState);
void __stdcall StatesUpdateColorShiftAndLight(struct D2UnitStrc * pUnit);
void __fastcall StatesAddStateOverlays(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall StatesSetStateOnUnit(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall RemoveStateFromUnit(struct D2UnitStrc * pUnit, eD2States eState);
struct D2StatListExStrc * __fastcall D2GSHandleAddSTatUnit(struct D2UnitStrc * pUnit, struct D2StatListExStrc * pStatList, eD2States eState, eD2UnitStat eUnitStat, eD2Skills eSkill, uint32_t nLayer);
void __fastcall StatesDispatchSetFunc(struct D2UnitStrc * pUnit, eD2States eState);
void __fastcall StatesDispatchRemFunc(struct D2UnitStrc * pUnit, eD2States eState);
int32_t __fastcall CanUseSkillCheck(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill);
// 5 internal functions (defined in .cpp)

} // namespace D2Client::UNIT::PlrSkills