#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2AiGeneralStrc;
struct D2AiParamStrc;
struct D2MonsterAiCmdStrc;
struct D2MonsterAiParameterStruct;
struct D2SkillStrc;
struct D2UnitStrc;
struct SGAMEDATA;
#ifndef D2_DEFINED_FN_fpAiTargetPredicate
#define D2_DEFINED_FN_fpAiTargetPredicate
typedef BOOL (__fastcall *fpAiTargetPredicate)(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
#endif

#ifndef D2_DEFINED_D2BaalFxSpiritSpawnStrc
#define D2_DEFINED_D2BaalFxSpiritSpawnStrc
struct D2BaalFxSpiritSpawnStrc {
    int nFrameThreshold;
    int nSpawnInterval; // spawn a spirit when frame % nSpawnInterval == 0
    int bSpawnSpirit;
};

#endif // D2_DEFINED_D2BaalFxSpiritSpawnStrc
namespace D2Game::Monster::AI::Baal {

struct D2UnitStrc * __fastcall IsPortalInRange(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * portal, struct D2MonsterAiParameterStruct * pAiParam);
uint32_t __fastcall IsUnitInRange(struct D2UnitStrc * pUnit, int * pCandidate);
void __fastcall CountLivingMinions(struct D2UnitStrc * pMinion, struct D2UnitStrc * * ppSelf, int * pnCount);
// Executes a specific Baal AI action. Handles Baal clone spawning, teleport positioning, and multi-skill attack selection during the boss encounter.
void __fastcall ExecuteAction(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiGeneralStrc * pAiGeneral, struct D2UnitStrc * pTarget, int nAction, struct D2MonsterAiCmdStrc * pClientSideData);
void __fastcall ResetInfernoAndReattach(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkBaalCrab(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall SpawnTentacle(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ThinkUberBaal(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkBaalCrabClone(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
#if D2_TARGET_SERVER
struct D2UnitStrc * SelectTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int * pBestScore, int * pCandidateCount);
BOOL HasPowerfulSkill(struct D2UnitStrc * pUnit);
int32_t SelectWeightedAction(int * pnWeights, int32_t nWeightCount, struct D2UnitStrc * pUnit);
#endif
// 10 internal functions (defined in .cpp)

} // namespace D2Game::Monster::AI::Baal