#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2AiGeneralStrc;
struct D2MapAIStrc;
struct D2MonsterAiCmdStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2UnitType;
#ifndef D2_DEFINED_FN_pfnMinionForEachCallback
#define D2_DEFINED_FN_pfnMinionForEachCallback
typedef void (__fastcall *pfnMinionForEachCallback)(struct D2UnitStrc * pMinion, void * pContext, void * pArgument);
#endif

#ifndef D2_DEFINED_D2MonsterDataMinionList
#define D2_DEFINED_D2MonsterDataMinionList
struct D2MonsterDataMinionList {
    int nMinionGUID;
    struct D2MonsterDataMinionList * pNext;
};

#endif // D2_DEFINED_D2MonsterDataMinionList
namespace D2Game::Ai::AiGeneral {

struct D2AiGeneralStrc * __fastcall AllocAiGeneral(::SGAMEDATA * pGame);
void __fastcall SetAiArgument(struct D2UnitStrc * pMonster, int32_t nArgNumber, int32_t nValue);
int __fastcall GetAiArgument(struct D2UnitStrc * pMonster, int32_t nArgNumber);
struct D2MonsterAiCmdStrc * __fastcall CreateAiCmdStrc(::SGAMEDATA * pGame, struct D2UnitStrc * pMonster);
void __fastcall FreeAi(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ResetAiGeneralStrc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
struct D2MonsterAiCmdStrc * __fastcall GetAiCmd(struct D2UnitStrc * pUnit);
void __fastcall SetCurrentAiCommand(struct D2UnitStrc * pUnit, int32_t nStepDelta, struct D2MonsterAiCmdStrc * pAiCmd);
struct D2MonsterAiCmdStrc * __fastcall FindMonsterAiCmd(struct D2UnitStrc * pUnit, int nCmdId, int32_t bSetCurrent);
void __fastcall CreateAiCmdAndFill(::SGAMEDATA * pGame, struct D2UnitStrc * pMonster, struct D2MonsterAiCmdStrc * pArgs);
struct D2MonsterAiCmdStrc * __fastcall CreateCmdIfNotExists(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int nId, int32_t nId2);
struct D2MapAIStrc * * __stdcall GetMonsterMapAi(struct D2UnitStrc * pMonster);
void __fastcall AssignMinionOwner(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nOwnerGUID, eD2UnitType eOwnerType, int32_t bIsLeader, BOOL bTransferBoss);
void __fastcall GetOwnerData(struct D2UnitStrc * pUnit, uint32_t * pnOwnerGUID, int * peOwnerType);
// Returns the owner unit for a monster. Walks pMonsterData->pAiGeneralOrClientFlags.pAiGeneral->pGame to call FindUnitFromTable with the owner's type and GUID.
struct D2UnitStrc * __fastcall GetOwnerUnit(struct D2UnitStrc * pUnit);
void __fastcall AddMinionToList(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pMinion);
void __fastcall FreeAiOfMinions(struct D2UnitStrc * pUnit);
void __fastcall FreeAiOfMinionsLessSafe(struct D2UnitStrc * pUnit);
void __fastcall ClearMinionList(::SGAMEDATA * pGame, struct D2MonsterDataMinionList * pMinionList);
void __fastcall CallForEachMinion(struct D2UnitStrc * pUnit, void * pContext, void * pArgument, pfnMinionForEachCallback pfnProc);
void __fastcall GetAndRemoveMinionList(struct D2UnitStrc * pUnit, int * pOwnerId, eD2UnitType * pType, uint32_t * nFlagBit1, uint32_t * nFlagBit2, struct D2MonsterDataMinionList * * pMinionList);
void __fastcall ReplaceMinionList(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nUnitGUID, eD2UnitType eUnitType, int32_t bIsLeader, BOOL bTransferBoss, struct D2MonsterDataMinionList * pMinionList);
void __fastcall RemoveMinionsFromAiIfFlag1Set2Not(struct D2UnitStrc * pUnit);
int32_t __fastcall GetMinionSpawnClassId(struct D2UnitStrc * pUnit);
void __fastcall CreateMinion(::SGAMEDATA * pGame, struct D2UnitStrc * pOwner, struct D2MonsterAiCmdStrc * pAiArguments);
void __fastcall FreeMonsterAi(::SGAMEDATA * pGame, struct D2AiGeneralStrc * pAiGeneral);
// 2 internal functions (defined in .cpp)

} // namespace D2Game::Ai::AiGeneral