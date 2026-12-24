#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2RosterMercArg;
struct D2RosterPetSeedStrc;
struct D2RosterPetStrc;
struct D2UnitStrc;
typedef uint32_t eD2LevelId;

namespace D2Client::GAME::RosterPets {

void __stdcall FreeRosterPet();
void __fastcall AddRosterPet(int32_t nRosterGUID, int32_t nOwnerGUID, int32_t nSkillId, int32_t nRosterType);
void __fastcall AddRosterPetMerc(DWORD nRosterGUID, int32_t nOwnerGUID, int32_t nSkillID, int32_t nRosterType, struct D2RosterMercArg * pMercArg);
void __fastcall RemoveRosterPet(int32_t nRosterGUID);
int __fastcall GetPetOwnershipRelation(int32_t nRosterGUID);
struct D2RosterPetSeedStrc * __fastcall GetSeed(int32_t nRosterGUID);
uint32_t __fastcall AreUnitsHostile(struct D2UnitStrc * pUnit, struct D2UnitStrc * pRosterUnit);
int32_t __fastcall CountRostersForUnitFilterBySkill(struct D2UnitStrc * pUnit, int32_t nSkillId);
int32_t __fastcall GetRosterPetGUID(struct D2UnitStrc * pUnit, int32_t nSkillId, int32_t bAllowActive);
BOOL __fastcall CheckIfUnitHasRosterPet(struct D2UnitStrc * pUnit);
void __stdcall UpdateHostileColors();
void __fastcall UpdateLifeAndArea(DWORD nRosterGUID, int32_t nHpPercent, uint16_t eLevel);
int32_t __fastcall GetRosterPerHPPercent(int32_t nRosterGUID);
int32_t __fastcall GetRosterClass(int32_t nRosterGUID);
DWORD __fastcall GetRosterOwnerGUID(DWORD nRosterGUID);
int32_t __fastcall GetSkillId(int32_t nRosterGUID);
uint32_t __fastcall IsUnitHostileToPlayer(struct D2UnitStrc * pUnit);
void __fastcall UpdateMercHostileColors(int32_t nOwnerGUID);
// 1 internal function (defined in .cpp)

} // namespace D2Client::GAME::RosterPets