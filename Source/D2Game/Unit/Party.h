#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitPartyControlSub;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2UnitStat;
#ifndef D2_DEFINED_FN_fpExecuteOnUnitFunction
#define D2_DEFINED_FN_fpExecuteOnUnitFunction
typedef BOOL (__fastcall *fpExecuteOnUnitFunction)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
#endif
#ifndef D2_DEFINED_FN_fpPartyMemberFunction
#define D2_DEFINED_FN_fpPartyMemberFunction
// ExecuteFuncForEveryPartyMember discards the result, and every callback it is given returns void.
typedef void (__fastcall *fpPartyMemberFunction)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
#endif
#ifndef D2_DEFINED_FN_pfnPartyMemberFilter
#define D2_DEFINED_FN_pfnPartyMemberFilter
typedef void (__fastcall *pfnPartyMemberFilter)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pUserData);
#endif

#ifndef D2_DEFINED_D2UnitPartyControlSubSub
#define D2_DEFINED_D2UnitPartyControlSubSub
struct D2UnitPartyControlSubSub {
    int32_t nUnitGUID;
    struct D2UnitPartyControlSubSub * pNext;
};

#endif // D2_DEFINED_D2UnitPartyControlSubSub
namespace D2Game::UNIT::Party {

void __fastcall ChangeGoldForPlayer(struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat, int32_t nGoldDifference);
void __fastcall AllocPartyControl(::SGAMEDATA * pGame);
void __fastcall FreePartyControl(::SGAMEDATA * pGame);
int16_t __fastcall CreateParty(::SGAMEDATA * pGame);
void __fastcall DisbandParty(::SGAMEDATA * pGame, int16_t nPartyId);
int __fastcall AddUnitToParty(::SGAMEDATA * pGame, int16_t nPartyId, struct D2UnitStrc * pUnit);
int32_t __fastcall CountPartyControlSubSize(::SGAMEDATA * pGame, int16_t nPartyId);
BOOL __fastcall CountAliveUnitsLevelSum(int32_t nContext, struct D2UnitStrc * pUnit, int * pLevelSum);
void __fastcall CountLivingUnitsCallback(int32_t * pContext, struct D2UnitStrc * pUnit, int * pCount);
void __fastcall ExecuteFuncForEveryPartyMember(::SGAMEDATA * pGame, uint16_t nPartyId, ::fpPartyMemberFunction fpFunction, void * pArgs);
void __fastcall IteratePartyMembersInSameLevel(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, pfnPartyMemberFilter pfnCallback, void * pArgs);
void __fastcall BroadcastAutomapAllyPartyInfo(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int16_t __fastcall GetPartyIdFromUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall RemoveUnitFromParty(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
uint32_t __fastcall GetPartiedUnitsLevelSum(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
uint32_t __fastcall GetLivingPartyMemberCountInSameLevel(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
DWORD __fastcall SplitGoldToPartyMembers(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nAmount);
// 5 internal functions (defined in .cpp)

} // namespace D2Game::UNIT::Party