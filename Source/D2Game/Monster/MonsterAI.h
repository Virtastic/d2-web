#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2MercForHire;
struct D2MonsterAiStrc;
struct D2UnitStrc;
struct SGAMEDATA;
#ifndef D2_DEFINED_FN_fpAiClear
#define D2_DEFINED_FN_fpAiClear
typedef void (__fastcall *fpAiClear)(struct D2UnitStrc * pUnit);
#endif

#ifndef D2_DEFINED_D2MonsterAiSubStrc
#define D2_DEFINED_D2MonsterAiSubStrc
struct D2MonsterAiSubStrc {
    struct D2UnitStrc * pUnit;
    uint32_t nState;
    struct D2MonsterAiSubStrc * pNext;
};

#endif // D2_DEFINED_D2MonsterAiSubStrc
namespace D2Game::Monster::MonsterAI {

// Queues 0x9E stat-update packets for
// a player's hireable mercenary covering: level, strength, dexterity, maxhp, hitpoints, armorclass,
// experience, nextexp, min/max damage (primary+secondary combined), and all four resistances. No-ops if the
// player has no hireable pet.
void __fastcall SendMercPackets(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, int32_t nUnused);
void __fastcall MercApplyLevelStats(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pMerc, int32_t nLevel);
struct D2MonsterAiStrc * __fastcall AllocMonsterAI(::SGAMEDATA * pGame);
void __fastcall FreeMonsterAi(::SGAMEDATA * pGame, struct D2MonsterAiStrc * pMonster);
int32_t __fastcall CountMonstersByAi(struct D2MonsterAiStrc * pMonsterAi);
BOOL __fastcall HasAiSub(struct D2MonsterAiStrc * pMonsterAi);
BOOL __fastcall HasUnitInSubAi(struct D2MonsterAiStrc * pMonsterAiArg, struct D2UnitStrc * pUnit);
void __fastcall FreeSpecificAiForUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2MonsterAiStrc * pAi);
void __fastcall NpcStateMoveState0To1(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit, struct D2MonsterAiStrc * pMonsterAi);
void __fastcall NpcStateMoveState1To2(struct D2UnitStrc * pNpc, struct D2UnitStrc * pUnit);
uint32_t __fastcall NpcStateIs2(struct D2UnitStrc * pNpc, struct D2UnitStrc * pPlayer);
void __fastcall FreeAndResetAiSub(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pMonster, struct D2MonsterAiStrc * pMonsterAi);
void __fastcall NPCBeginInteractionFromUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pMonster, struct D2MonsterAiStrc * pMonsterAi, uint8_t nQuestActionType);
BOOL __fastcall AiSetSwitchAiTargetParams(struct D2UnitStrc * pUnit, int32_t nSwitchAiMode, uint32_t nTargetGUID);
int32_t __fastcall AiGetSwitchAiParam1(struct D2UnitStrc * pUnit);
uint32_t __fastcall AiGetSwitchAiParam2(struct D2UnitStrc * pUnit);
void __fastcall AiClearSwitchAiTargetParams(struct D2UnitStrc * pUnit);
uint32_t __fastcall NpcStateIsntZero(struct D2UnitStrc * pUnit, struct D2UnitStrc * pPlayer);
void __fastcall ClearAISub(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, fpAiClear fpFunction, bool bClientSide);
void __fastcall MercHireAndReplaceMerc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pMinion, uint16_t nMercLevelOverride, struct D2MercForHire * pHireInfo, BOOL bSkipUnitNodeCreate);
// 2 internal functions (defined in .cpp)

} // namespace D2Game::Monster::MonsterAI