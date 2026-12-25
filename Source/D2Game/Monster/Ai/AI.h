#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Game/Skills/SkillsServer.h"

// Forward declarations
struct D2AiGeneralStrc;
struct D2AiParamStrc;
struct D2MonStatsTxt;
struct D2PathPosStrc;
struct D2RoomStrc;
struct D2SkillStrc;
struct D2UnitNodeStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2PlayerAnimMode;
typedef uint32_t eD2Skills;
typedef uint32_t eD2States;
struct D2MonsterAiParameterStruct;
#ifndef D2_DEFINED_FN_AI_Main
#define D2_DEFINED_FN_AI_Main
typedef void (__fastcall *AI_Main)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
#endif
#ifndef D2_DEFINED_FN_fpAiTargetPredicate
#define D2_DEFINED_FN_fpAiTargetPredicate
typedef BOOL (__fastcall *fpAiTargetPredicate)(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
#endif
#ifndef D2_DEFINED_FN_fpMonsterAiForEach
#define D2_DEFINED_FN_fpMonsterAiForEach
typedef struct D2UnitStrc * (__fastcall *fpMonsterAiForEach)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOther, struct D2MonsterAiParameterStruct * test);
#endif

struct D2MonsterAiParameterStruct;

union AI_Hireling_ThinkMeleeCombat_Slotm14 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct D2AiGeneralStrc * pAiGeneral;
    struct D2UnitStrc * pBestTarget;
    int32_t nOwnerDist;
};

union AI_Hireling_ThinkRangedCombat_Slotm10 {
    struct D2UnitStrc * pLife0;
    struct D2AiGeneralStrc * pAiGeneral;
    eD2PlayerAnimMode eOwnerMode;
};

union AITHINK_Fn1_DruidBear_Slotmc {
    eD2PlayerAnimMode nLife0;
    struct D2UnitStrc * pTargetUnit;
};

struct D2AdjacentUnitCheckArgStrc {
    struct D2UnitStrc * pSelf;
    struct D2UnitStrc * pAdjacent;
    int32_t nAdjacentCount;
};

struct D2AiAllyHealScanStrc {
    struct D2UnitStrc * pHealTarget;
    int32_t nLowestLifePct;
    int32_t nMaxDistance;
    int32_t nUnused0C; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused10; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused14; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused18; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused1C; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused20; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused24; // not used by this callback; the caller reserves 40 bytes
};

struct D2AiBloodLordScanStrc {
    struct D2UnitStrc * pNearestBloodLord;
    struct D2UnitStrc * pWoundedBloodLord;
    int32_t nMaxDistance;
    int32_t nNearestDist;
    int32_t nWoundedDist;
};

struct D2AiImpScanStrc {
    int32_t nMaxDistSq; // squared range limit read by FindUnassignedImpInRange
    int32_t nUnused04; // not read by the callback
    int32_t nUnused08[8]; // not read by the callback; the caller reserves 40 bytes
};
struct D2AiClassCountScanStrc {
    int32_t nClassId;
    int32_t nMaxScanRadius;
    int32_t nCount;
    int32_t nUnused0C; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused10; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused14; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused18; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused1C; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused20; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused24; // not used by this callback; the caller reserves 40 bytes
};

struct D2AiCorpseScanStrc {
    struct D2UnitStrc * pCorpse;
    int32_t nCorpseCount;
    int32_t nCorpseDistance;
    int32_t nMaxScanRadius;
    int32_t nUnused10; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused14; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused18; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused1C; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused20; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused24; // not used by this callback; the caller reserves 40 bytes
};

#ifndef D2_DEFINED_D2AiListStrc
#define D2_DEFINED_D2AiListStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2AiListStrc {
    D2AITypes eAIType;
    void (__fastcall *fpInit)(::SGAMEDATA *, struct D2UnitStrc *, struct D2AiParamStrc *);
    void (__fastcall *fpMain)(::SGAMEDATA *, struct D2UnitStrc *, struct D2AiParamStrc *);
    void (__fastcall *fpSecondary)(::SGAMEDATA *, struct D2UnitStrc *, struct D2AiParamStrc *);
}; D2_PACKED_END

#endif // D2_DEFINED_D2AiListStrc
struct D2AiLowLifeScanStrc {
    struct D2UnitStrc * pBestUnit;
    int32_t nBestDistance;
    int32_t nLifePctThreshold;
    int32_t nUnused0C; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused10; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused14; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused18; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused1C; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused20; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused24; // not used by this callback; the caller reserves 40 bytes
};

struct D2AiMephistoScanStrc {
    struct D2UnitStrc * pNearestUnit;
    int32_t nNearestDistance;
    int32_t nCloseCount;
    struct D2UnitStrc * pWeakestUnit;
    int32_t nWeakestLife;
    struct D2UnitStrc * pNearestWhenPlayer;
    int32_t nNearestWhenPlayerDistance;
    int32_t nTotalCount;
    int32_t nUnused20;
    int32_t nUnused24;
};

struct D2AiMinionHealScanStrc {
    int32_t nHealRange;
    int32_t nBuffRange;
    int32_t nLifePctThreshold;
    struct D2UnitStrc * pHealTarget;
    struct D2UnitStrc * pBuffTarget;
    int32_t nCandidateCount;
    int32_t nUnused18; // not used by the callback; the callers reserve 40 bytes
    int32_t nUnused1C;
    int32_t nUnused20;
    int32_t nUnused24;
};

struct D2AiNearestUnitScanStrc {
    struct D2UnitStrc * pBestUnit;
    int32_t nBestDistance; // signed: compared with GetDistanceBetween
};
struct D2AiNearbyAllyScanStrc {
    struct D2UnitStrc * pNearestAlly;
    int32_t nNearestDistance;
    int32_t nAllyCount;
    int32_t nMaxScanRadius;
    int32_t nUnused10; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused14; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused18; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused1C; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused20; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused24; // not used by this callback; the caller reserves 40 bytes
};

struct D2AiResurrectScanStrc {
    struct D2UnitStrc * pResurrectTarget;
    struct D2UnitStrc * pDamagedAlly;
    int32_t nMatchCount;
    int32_t nInRangeCount;
    int32_t nMaxScanRadius;
    int32_t bUndeadOnly;
    int32_t bAllowType8;
    int32_t nUnused1C; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused20; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused24; // not used by this callback; the caller reserves 40 bytes
};

struct D2AiShadowMasterScanStrc {
    struct D2UnitStrc * pOwner;
    struct D2UnitStrc * pNearestEnemy;
    int32_t nNearestEnemyDist;
    int32_t nCloseEnemyCount;
    struct D2UnitStrc * pOwnerNearestEnemy;
    int32_t nOwnerNearestEnemyDist;
    int32_t nOwnerCloseEnemyCount;
    int32_t nInRangeCount;
    int32_t nMinionCount;
    struct D2UnitStrc * pResurrectTarget;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2AiSkillCandidateStrc {
    struct D2UnitStrc * pTarget;
    eD2Skills eSkillId;
    int32_t nScore;
    int32_t nUnused0C; // only zeroed
    int32_t nUnused10; // only zeroed
}; D2_PACKED_END

struct D2AiSummonScanStrc {
    struct D2UnitStrc * pNearestCorpse;
    int32_t nNearestCorpseDistance;
    int32_t nMaxScanRadius;
    struct D2UnitStrc * pNearestLiving;
    int32_t nNearestLivingDistance;
    int32_t nLivingCount;
    int32_t nSearchMode;
    int32_t nUnused1C; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused20; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused24; // not used by this callback; the caller reserves 40 bytes
};

struct D2AiThreatScanStrc {
    struct D2UnitStrc * pBestUnit;
    int32_t nBestDistance;
    int32_t bNeedLOS;
    int32_t nMaxScanRadius;
    int32_t nGridIndex;
    struct D2UnitStrc * pLowThreatUnit;
    int32_t nLowThreatDistance;
    int32_t nUnused1C; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused20; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused24; // not used by this callback; the caller reserves 40 bytes
};

struct D2AiWoundedAllyScanStrc {
    struct D2UnitStrc * pWoundedAlly;
    int32_t nWoundedCount;
    int32_t nLifePctThreshold;
    int32_t nMaxScanRadius;
    int32_t nUnused10; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused14; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused18; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused1C; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused20; // not used by this callback; the caller reserves 40 bytes
    int32_t nUnused24; // not used by this callback; the caller reserves 40 bytes
};

struct D2MinionForEachCtx {
    struct D2UnitStrc * (__fastcall *pfnCallback)(::SGAMEDATA *, struct D2UnitStrc *, struct D2UnitStrc *, struct D2MonsterAiParameterStruct *);
    struct SGAMEDATA * pGame;
    struct D2UnitStrc * pUnit;
    struct D2MonsterAiParameterStruct * pParams;
};

#ifndef D2_DEFINED_D2ModeChangeStrc
#define D2_DEFINED_D2ModeChangeStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ModeChangeStrc {
    eD2MonsterAnimMode nUnitMode;
    struct D2UnitStrc * pUnit;
    struct D2UnitStrc * pTargetUnit;
    int nTargetX;
    int nTargetY;
    uint8_t nAnimatedMode1;
    uint8_t nAnimatedMode2;
    uint8_t nUnknown1;
    uint8_t nUnknown2;
    int nMonType1; // value: zeroed by SetCurrentSkill/ReviveCorpse, passed as an int argument
    int nMonType2; // value: zeroed, passed as a byte argument
}; D2_PACKED_END

#endif // D2_DEFINED_D2ModeChangeStrc
#ifndef D2_DEFINED_D2MonsterAiCmdStrc
#define D2_DEFINED_D2MonsterAiCmdStrc
struct D2MonsterAiCmdStrc {
    struct D2MonsterAiCmdStrc * pNext;
    struct D2MonsterAiCmdStrc * pPrev;
    int nCmdArg[5];
};

#endif // D2_DEFINED_D2MonsterAiCmdStrc
#ifndef D2_DEFINED_D2MonsterAiParameterStruct
#define D2_DEFINED_D2MonsterAiParameterStruct
struct D2MonsterAiParameterStruct {
    struct D2UnitStrc * pBestUnit; // Best target found (primary output)
    uint32_t nBestDistance; // Distance to pBestUnit; init 0x7fffffff
    struct D2UnitStrc * pLOSFlagOrSecondary; // LOS flag (0/1) in mode 5; switch target in mode 6
    uint32_t nMaxScanRadius; // Max targeting radius (0x23=35); also secondary distance in mode 6
    uint32_t nGridIndex; // Monster room grid index for same-grid detection
    struct D2UnitStrc * pBestSwitchUnit; // Best switch-AI target (stored as int, cast back to ptr)
    uint32_t nBestSwitchDistance; // Distance to pBestSwitchUnit; init 0x7fffffff
    uint32_t nInRangeCount; // Count of attackable enemies within dist<0x401 of Baal
    uint32_t nMinionCount; // Count of Baal minions (baseId 0x19a-0x1a0) in range
    struct D2UnitStrc * pResurrectTarget; // Best valid resurrection target found by callback
};

#endif // D2_DEFINED_D2MonsterAiParameterStruct
D2_PACKED_BEGIN struct __attribute__((packed)) D2UnitFindArgDataStrc {
    D2UnitFindArgStrc sUnitFindArg;
    D2UnitFindDataStrc sUnitFindData;
}; D2_PACKED_END

union MONSTERAI_FindBestTarget_Slotm28 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct D2UnitNodeStrc * * ppNodeSlot;
    uint32_t nSwitchDist;
};

union MONSTERAI_FindBestTarget_Slotm30 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct SGAMEDATA * pGameSaved;
    int32_t nScanIdx;
    struct D2UnitStrc * pSwitchTarget;
};

union D2WispFindScratchUnion {
    D2UnitFindArgDataStrc s;
    int anStrikeOffsets[25];
};

namespace D2Game::Monster::AI {

int32_t __fastcall GetDistanceBetween(struct D2UnitStrc * pUnit, struct D2UnitStrc * pOther);
void __fastcall ThinkNone(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkIdle(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
struct D2UnitStrc * __fastcall FindClosestAllyOfSameType(int nUnusedCtx, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCandidate, struct D2MonsterAiParameterStruct * ppBestResult);
uint32_t __fastcall ReturnFirstArgument(uint32_t * pdwValue);
void __fastcall SetArgsIfNotNeg0x29a(struct D2AiGeneralStrc * pMonsterAi, int32_t nFirstArg, int32_t nSecondArg, int32_t nThirdArg);
uint32_t __fastcall CanSwitchAi(struct D2UnitStrc * pUnit, struct D2MonStatsTxt * pMonStatsTxtRecord, int32_t nAiSpecialState, int32_t bBlockSuperUnique);
void __fastcall AttachCorrectAiFuncToMonster(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiGeneralStrc * pMonsterAiGeneral, int32_t nFunctionId);
BOOL __fastcall MonsterNeedsToOpenDoor(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
BOOL __fastcall SummonCheckOwnerAlive(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
BOOL __fastcall CheckStunnedOpenDoorAndParent(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
BOOL __fastcall MonsterIsBossHasCloseByPlayerTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
BOOL __fastcall CheckIfBossNeedsToTeleport(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiGeneral);
BOOL __fastcall DistanceAndCollisionChecks(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall HirelingFarWander(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
struct D2AiListStrc * __fastcall GetAiFuncFromTable(struct D2UnitStrc * pUnit, int32_t nFunctionId);
uint32_t __fastcall AiDecideTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ExecuteAiFunc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nUnused, int32_t nUnused2);
int32_t __fastcall GetDistance(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
int32_t __fastcall GetWeightedDistanceToPoint(struct D2UnitStrc * pUnit, int32_t nTargetX, int32_t nTargetY);
int32_t __fastcall GetCollisionDistanceFromXY(struct D2UnitStrc * pUnit, int32_t nTargetX, int32_t nY);
uint32_t __fastcall GetDistanceToCoords(struct D2UnitStrc * pUnit, int32_t nX, int32_t nY);
BOOL __fastcall TestIfMonsterCanHitTarget(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
struct D2UnitStrc * __fastcall FindNearestAllyCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOther, struct D2AiNearbyAllyScanStrc * pScan);
struct D2UnitStrc * __fastcall FindDyingMonsterCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOther, uint32_t * test);
uint32_t __fastcall GetThreatLevel(struct D2UnitStrc * pUnit);
struct D2UnitStrc * __fastcall ScanTargetsByThreatCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOther, struct D2AiThreatScanStrc * pScan);
struct D2UnitStrc * __fastcall NearestTargetByThreatCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOther, struct D2MonsterAiParameterStruct * ppResults);
struct D2UnitStrc * __fastcall AltHighThreatTargetCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOther, struct D2MonsterAiParameterStruct * ppResults);
struct D2UnitStrc * __fastcall AltHittableTargetCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOther, struct D2MonsterAiParameterStruct * ppResults);
struct D2UnitStrc * __fastcall NearestClosedDoorCallback(::SGAMEDATA * pGame, int * pSourceUnit, struct D2UnitStrc * pUnit, struct D2MonsterAiParameterStruct * ppResults);
struct D2UnitStrc * __fastcall FindOwnMinionCorpseCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOther, struct D2AiCorpseScanStrc * pScan);
struct D2UnitStrc * __fastcall CountClassInRangeCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOther, struct D2AiClassCountScanStrc * pScan);
struct D2UnitStrc * __stdcall ForEachCallType1(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2MonsterAiParameterStruct * pAiParam, fpMonsterAiForEach pfnAiForEach);
void __fastcall ForEachMinion(struct D2UnitStrc * nUnitParam, struct D2MinionForEachCtx * ppCallbackCtx, struct D2UnitStrc ** pResult);
struct D2UnitStrc * __fastcall ForEach(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2MonsterAiParameterStruct * pParams, fpMonsterAiForEach pBackupFunc, int32_t nParamValue);
uint32_t __fastcall CountNearbyMinionsByClass(uint32_t nUnused, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOther, int * pCountBuf);
uint32_t __fastcall GetFlagBit(struct D2AiGeneralStrc * pAiGeneral, uint16_t nFlags);
void __fastcall SetUnsetAiFlag(struct D2AiGeneralStrc * pAiGeneral, uint16_t nAiFlag, BOOL bSet);
void __fastcall SetUnsetAiFlags0x20(struct D2UnitStrc * pUnit, BOOL bSet);
// Calls GetCurrentLifePercentage and drops the result.
int32_t __fastcall GetCurrentLifePercentageThunk(struct D2UnitStrc * pUnit);
uint32_t __fastcall CollisionWithWall(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
BOOL __fastcall IsMonsterAttacking(struct D2UnitStrc * pUnit);
BOOL __fastcall HasSkillInSlots(struct D2UnitStrc * pUnit, int32_t nSkillId);
void __fastcall SetOwnerGUIDAndType(struct D2UnitStrc * pUnit, struct D2UnitStrc * pOwner);
struct D2UnitStrc * __fastcall FindUnitAtPositionByBaseId(uint32_t nUnused, struct D2RoomStrc * pRoom, int32_t nTargetX, int32_t nTargetY, int32_t nBaseIdFilter);
BOOL __fastcall CanSwitchAi2(struct D2UnitStrc * pUnit, int32_t nAiSpecialState);
// ADVANCED TARGET SELECTION:
// 1. Check switch AI target (from SwitchAI field in MonStatsEx)
// 2. Scan all players in act, filter by:
//    - not in town
//    - within 55 yard radius
//    - LOS check if AI flag 0x8 set
//    - alive
// 3. Pick closest valid target
// 4. Update last attacker tracking
// 5. Set bEngagedInCombat if in melee range
struct D2UnitStrc * __fastcall FindBestTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiGeneralStrc * pMonsterAiGeneral, int32_t * pnDistanceToTarget, BOOL * bEngagedInCombat);
// Finds the nearest valid target unit and computes distance. Returns the target unit pointer and writes distance and melee-range flag to output parameters.
struct D2UnitStrc * __fastcall FindTargetAndDistance(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t * pDistance, BOOL * pInMelee);
void __fastcall ApplyTerrorToMonster(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetMonster, uint32_t nUnused, uint32_t nUnused2, int32_t nTerrorDurationFrames);
struct D2UnitStrc * __fastcall FindTargetInRange(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiGeneralStrc * pAiGeneral, int * pDistanceOut, BOOL * bResult, int32_t nMaxDistance);
struct D2UnitStrc * __fastcall TargetCallbackFindNearbyPlayer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pPlayerCandidate, struct D2MonsterAiParameterStruct * pSearchData);
struct D2UnitStrc * __fastcall FindNearestUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, BOOL * pbIsClose);
int32_t __fastcall ChangeModeAndTargetUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nAnimMode, struct D2UnitStrc * pTarget);
int __fastcall CommandSkillAtPosition(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nAnimMode, int32_t nX, int32_t nY);
int32_t __fastcall CommandSkillSequence(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, struct D2UnitStrc * pTarget, int32_t nX, int32_t nY);
void __fastcall PlanNextAiMove(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nFrames);
void __fastcall RestartAiThink(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nFrames);
void __fastcall ScheduleAiThink(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nDelayFrames);
void __fastcall SetPathOverrides(struct D2UnitStrc * pUnit, int32_t nPathType, int32_t nVelocity, uint8_t nSteps);
// Tail-calls StartMonsterMove (already fixed to return int32_t) as its final statement and drops the result.
int32_t __fastcall WalkRandomOffset(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t nRadius);
void __fastcall SendNpcMessageOrHoverText(::SGAMEDATA * pGame, struct D2UnitStrc * pNpc, struct D2UnitStrc * pPlayer, uint32_t nMessageId, BOOL bSendPacket);
void __fastcall CommandMoveToPosition(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nTargetX, int32_t nTargetY, int32_t nUnitMode);
void __fastcall CommandSkillInPlace(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nTargetX, int32_t nTargetY, int32_t nUnitMode);
int __fastcall MoveToDistance(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, int32_t nAnimMode, int32_t nMaxStep, int32_t nDistance);
// Thin wrapper: calls MoveAndCastSkill (already fixed to return int) with a fixed distance mode and drops the result as a bare statement.
int __fastcall CommandWalkToDistance(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, int nMaxStep, int nDistance);
int32_t __fastcall WalkPartialTowardTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiGeneralStrc * pAiGeneral, struct D2UnitStrc * pTarget, int32_t nDistanceFromTarget);
struct D2UnitStrc * __fastcall GetAliveKillerUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
// Already documented.
struct D2UnitStrc * __fastcall GetTargetWithWander(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiGeneralStrc * pMonsterAiGeneral, int32_t * pnDistanceToTarget, BOOL * bEngagedInCombat);
struct D2UnitStrc * __fastcall GetTargetHidden(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiGeneralStrc * pMonsterAiGeneral, struct D2AiParamStrc * nDistanceToTarget, BOOL * bEngagedInCombat);
BOOL __fastcall UnitCastSkill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t nSkillMode, eD2Skills eSkill, struct D2UnitStrc * pTarget, int32_t nTargetX, int32_t nTargetY);
int32_t __fastcall StartMonsterMove(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, eD2MonsterAnimMode nAnimMode, int32_t nX, int32_t nY, uint8_t nSteps, uint16_t nFlags);
int32_t __fastcall CommandWalkToUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, uint16_t nFlags);
void __fastcall WalkToUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int __fastcall CommandRunToUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, uint16_t nFlags);
void __fastcall CommandRunToUnitDirect(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
// Sets combat state then calls StartMonsterMove (already fixed to return int32_t), dropping the result.
int32_t __fastcall CommandWalkToUnitPathType13(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, uint16_t nFlags);
// Builds a D2MonsterKillStrc then calls ExecuteLifecycleTransition (already fixed to return int32_t), dropping the result.
int32_t __fastcall WalkToCoords(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nX, int32_t nY);
// Builds a D2MonsterKillStrc then calls ExecuteLifecycleTransition (already fixed to return int32_t), dropping the result.
int32_t __fastcall CommandMoveToCoords(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nX, int32_t nY);
int32_t __fastcall CommandWalkToCoords(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t nX, uint32_t nY);
int32_t __fastcall CommandMoveToCoordsRetry(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nX, int32_t nY);
// Builds a D2MonsterKillStrc then calls ExecuteLifecycleTransition (already fixed to return int32_t), dropping the result.
int32_t __fastcall CommandWalkToCoordsImmediate(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nX, int32_t nY);
int32_t __fastcall CommandWalkToUnitMinStep(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, uint8_t nMinStep);
void __fastcall CommandRunToUnitMinStep(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, uint8_t nMinStep);
int32_t __fastcall WalkTowardsUnitOffset(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, uint8_t nOffset, int32_t bForce);
// Tail-calls StartMonsterMove (already fixed to return int32_t) as its final statement, dropping the result.
int32_t __fastcall CommandRunAwayFromUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pFleeTarget, uint8_t nFleeDistance, int32_t bCancelThinkOnFail);
void __fastcall CommandWalkAwayFromUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pFleeTarget, uint8_t nFleeDistance);
// Tail-calls ExecuteLifecycleTransition (already fixed to return int32_t) as its final statement, dropping the result.
int32_t __fastcall CommandWalkRandomOffset(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCenterUnit, uint8_t nRadius);
// Both branches calls an already-fixed int32_t-returning function (ExecuteLifecycleTransition, or WalkRandomOffset when pOther is null), dropping the result.
int32_t __fastcall WalkRandomOffsetAroundUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOther, uint8_t nRadius);
int __fastcall SetCombatStateAndApproachTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, uint8_t nState, int32_t directionFlags);
void __fastcall CastSkillAtRandomOffset(struct D2UnitStrc * pUnit, int32_t nRange, eD2Skills eSkill, int32_t nSkillMode);
void __fastcall CalcCounterAttackDamage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pVictim, int32_t nDmgType);
void __fastcall QuestFxBloodRavenDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall MephistoSpawnDeathMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall QuestFxAndarielDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall QuestFxRadamentDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall BossLaunchOrbAtObject(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall QuestFxIzualDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall QuestFxShenkDeath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __stdcall QuestFxAncientsDeath();
void __fastcall UberTristramCheckDeathAndDropLoot(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ThinkInvisoSpawner(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkMosquitoNest(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall InitBoneWall(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkBoneWall(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
struct D2UnitStrc * __fastcall FindAlliedMonsterToHeal(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pMonsterCandidate, struct D2AiAllyHealScanStrc * pScan);
void __fastcall ThinkHighPriest(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkDesertTurret(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkMegademon(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkArcaneTower(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkPantherJavelin(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkFetishBlowgun(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkReanimatedHorde(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
struct D2UnitStrc * __fastcall FindUnassignedImpInRange(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCandidate, struct D2AiImpScanStrc * pBestDist);
void __fastcall UpdateClosestTarget(struct D2UnitStrc * pUnit, struct D2UnitStrc * pCandidate);
void __fastcall ThinkSiegeTower(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSiegeBeast(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkMinion(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSuicideMinion(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSuccubus(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSuccubusWitch(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall HirelingRandomMoveCheck(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
struct D2UnitStrc * __fastcall OverseerFindMinionCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCandidate, struct D2AiMinionHealScanStrc * pScan);
void __fastcall ThinkOverseer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
struct D2UnitStrc * __fastcall MinionSpawnerCountMinionsCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pMonsterCandidate, int * pCounter);
// Takes the address of a function whose signature changed in the 1167 issue batch.
void __fastcall ThinkMinionSpawner(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall InitSpecialMounting(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSpecialMounting(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall InitImp(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkImp(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkCatapult(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkFrozenHorror(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkBloodLord(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSpirit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSmith(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall CheckAdjacentUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pOwner, struct D2UnitStrc * pUnit, struct D2UnitStrc * * ppUnit);
int32_t __fastcall HirelingFollowOwnerAction(::SGAMEDATA * pGame, struct D2UnitStrc * pOwner, struct D2UnitStrc * pMerc, int32_t nAction, int32_t bRun, int32_t nVelocity, int32_t nWalkRadius);
// Execute pet AI movement behavior (6 modes). Mode 0: explore around unit. Mode 1: follow nearby NPCs. Mode
// 2: random wander. Mode 3: teleport to random loc. Mode 4: check adjacent units. Mode 5: random walk around
// player. Returns 1 if movement started, 0 if blocked/idle.
int32_t __fastcall PetExecuteMovementBehavior(::SGAMEDATA * pGame, struct D2UnitStrc * pOwner, struct D2UnitStrc * pPet, int32_t nBehaviorMode, int32_t bRun, int32_t nVelocity, int32_t nWalkRadius);
int __fastcall PetEvaluateMovementPriority(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * bHasTeleported, struct D2UnitStrc * pOwner, int32_t bEngaged, struct D2AiParamStrc * pAiParam, int32_t bSkipIdle, int32_t pUnitDataPlayerInteractedNPC);
void __fastcall PetThinkCombatAndFollow(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall PetThinkCastSkillAndFollow(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkNecroPet(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall HirelingSelectAndCastSkill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nMonStatIdx, int nHirelingType, struct D2UnitStrc * pUnit2, struct D2SeedStrc * pSeed);
void __fastcall HirelingCombatThink(::SGAMEDATA * pGame, struct D2UnitStrc * pMerc, int32_t nClassId, struct D2UnitStrc * pOwner, struct D2UnitStrc * pTarget, struct D2SeedStrc * pSeed, struct D2AiParamStrc * pAiParam);
void __fastcall NihlathakMercAiClearInfernoState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkHireable(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall Function0AttachedCasterInit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall Function1SummonMaster(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkGriswold(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
BOOL __fastcall TryCastRateLimitedSkill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSpecialCountess(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
bool __fastcall GetRandomMonsterClassForLevel(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int * pClassId);
void __fastcall InitGenericSpawner(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkGenericSpawner(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall InitBloodRaven(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkBloodRaven(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
bool __fastcall InitHomePosition(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
// Decides whether a monster should abandon its current target and walk back to its home position.
bool __fastcall CheckReturnToHome(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam, uint32_t nReturnThreshold);
bool __fastcall PlayerNpcInteraction(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
bool __fastcall ExecuteAiCommands(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
bool __fastcall WalkToStoredPosition(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam, struct D2PathPosStrc * pPathPos);
bool __fastcall WalkToStoredPositionSlow(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam, struct D2PathPosStrc * pPathPos);
bool __fastcall MapAiHandler3WalkToStoredPosition(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam, struct D2PathPosStrc * pPathPos);
bool __fastcall WalkToPositionAndFace(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam, struct D2PathPosStrc * pPathPos);
bool __fastcall WalkToPositionAndFaceMonStatFlag9(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam, struct D2PathPosStrc * pPathPos);
bool __fastcall ExecuteMapAiBehavior(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkNpc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
BOOL __fastcall TryDefaultIdleIfNoSub(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ThinkNpcStationary(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkTowner(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkJarJar(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
uint32_t __fastcall QuestNpcInitQuestPhase(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkNpcOutOfTown(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkGoodNpcRanged(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSpecialHireNoOwner(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkTownRogue(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSpecialTownRogue(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkNavi(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkBuffy(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkMinionReset(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSpecialDimVision(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall InitSpecialTerror(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSpecialTerror(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSpecialTaunt(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall DiabloAiResetInfernoAndReattach(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
int32_t __fastcall CalcRiskAncientsAndDiablo(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2MonsterAiCmdStrc * pMonsterAi);
int32_t __fastcall DiabloDecideAction(struct D2AiGeneralStrc * pDiabloAiCtx, struct D2UnitStrc * pDiabloUnit, struct D2UnitStrc * pTargetEnemyUnit, uint32_t nTargetDistance, int32_t nChaosArenaRadius, struct D2MonsterAiCmdStrc * pChaosArenaData);
BOOL __fastcall IsTargetWithinBossRange(struct D2UnitStrc * pSource, struct D2UnitStrc * pTarget);
struct D2UnitStrc * __fastcall SelectTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int * pBestRisk, int * pCandidateCount, struct D2MonsterAiCmdStrc * pAi, fpAiTargetPredicate pUnit2);
void __fastcall ThinkDiablo(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
int32_t __fastcall BaalChooseCombatAction(struct D2AiGeneralStrc * nAiContext, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit, uint32_t nDistanceMetric, int32_t nDifficultyContext, struct D2MonsterAiCmdStrc * pAiCommand);
void __thiscall SpawnSpecificMinions(::SGAMEDATA * pThis, struct D2UnitStrc * pUnit);
void __fastcall ThinkUberDiablo(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkVendor(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkHydra(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkTrappedSoul(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall Think7TIllusion(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkDarkWanderer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall InitSentryTimerInit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
BOOL __fastcall SummonCheckSkillCooldownTimer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pSkillCooldownTable, int32_t bDecrement);
void __fastcall ThinkAssassinSentry(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall InitBladeCreeper(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkBladeCreeper(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkInvisoPet(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkDeathSentry(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
BOOL __fastcall CanSummonPetType(::SGAMEDATA * pGame, struct D2UnitStrc * pOwner, struct D2UnitStrc * pTarget, int32_t nSkillId);
int __fastcall CheckSkillConditions(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit, int32_t nSkillId, struct D2AiParamStrc * pAiParam);
BOOL __fastcall ShouldCastSkill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2SkillStrc * pSkill, int32_t nSkillId, uint32_t dwUnused, struct D2AiParamStrc * pAiParam);
int32_t __fastcall CalcSkillAuraRange(struct D2UnitStrc * pUnitStrc, struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2AiParamStrc * pAiStateBlock);
void __fastcall InitShadowWarrior(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkShadowWarrior(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
int32_t __fastcall CalcEffectiveSkillLevel(::SGAMEDATA * pGame, struct D2UnitStrc * pAiUnit, struct D2UnitStrc * pUnit, int32_t nBaseSkillLevel, eD2Skills eSkill);
void __fastcall InitShadowMaster(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall InitShadowMasterNoInit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
uint32_t __fastcall IsValidResurrectionTarget(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
struct D2UnitStrc * __fastcall ShadowMasterScanCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOtherUnit, struct D2AiShadowMasterScanStrc * pScan);
BOOL __fastcall HasConflictingStateInGroup(struct D2UnitStrc * pUnit, eD2States eState);
int __fastcall CastSkillOnTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, eD2Skills eSkill, int32_t bInMeleeRange, struct D2UnitStrc * pSkillTarget, int32_t nTargetX, int32_t nTargetY, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkShadowMaster(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall InitVineInit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkVines(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkCycleOfLife(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall InitRaven(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
// Tail-calls ExecuteLifecycleTransition (already fixed to return int32_t) as its final statement, dropping the result.
int32_t __fastcall CommandWalkToUnitWithCombat(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pWalkTarget, uint8_t nSteps, int32_t nPathType);
void __fastcall ThinkRaven(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkDruidWolfSpiritWolf(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkDruidWolfFenris(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkDruidWolf(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkDruidBear(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkTotem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall InitNpcBarb(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkNpcBarb(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
int32_t __fastcall FindDeadMonsterNearby(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ThinkCatapultSpotter(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkDeathMauler(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkWussie(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall InitNihlathak(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkNihlathak(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkAncientStatue(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
BOOL __fastcall SelectTargetSameLevelFilter(struct D2UnitStrc * pSelf, struct D2UnitStrc * pTarget);
void __fastcall ThinkAncientKoric(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkAncientTalic(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkAncientMadawc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkAncient(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
int __fastcall TestFlags(uint8_t * * ppData, int nMask);
void __fastcall BaalThroneClearFunc(struct D2UnitStrc * pUnit, int32_t nMonsterPresetId, struct D2AiParamStrc * pAiParam);
void __fastcall InitBaalThrone(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkBaalThrone(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkBaalToStairs(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkBaalTaunt(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkBaalTentacle(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkBaalMinion(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
struct D2UnitStrc * __fastcall PutridDefilerFindHostCallback(::SGAMEDATA * dwUnused, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCandidate, uint32_t dwUnused2);
void __fastcall ThinkPutridDefiler(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkBrute(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSkeleton(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkZombie(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkBighead(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkBloodHawk(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkFallen(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
struct D2UnitStrc * __fastcall FindNearestEvilMonster(::SGAMEDATA * dwUnused, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCandidate, struct D2AiNearestUnitScanStrc * pOutResult);
void __fastcall ThinkSandRaider(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
// AI Function1 handler for Wraith monster type. Decides between drain life skill, chase, and random movement based on RNG and MonStats2 thresholds.
void __fastcall ThinkWraith(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkCorruptRogue(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkBaboon(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkQuillRat(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkGoatman(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
struct D2UnitStrc * __fastcall FindFallenForRevival(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCandidate, struct D2AiCorpseScanStrc * pScan);
void __fastcall ThinkFallenShaman(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall SandMaggotAiCastDelayedSkill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSandMaggot(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkClawViper(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkClawViperEx(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSandLeaper(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkPantherWoman(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSwarm(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkScarab(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkMummy(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
struct D2UnitStrc * __fastcall FindMonsterToResurrect(::SGAMEDATA * dwUnused, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCandidate, struct D2AiResurrectScanStrc * pScan);
void __fastcall ThinkGreaterMummy(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ClearCollisionAndResetPath(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall ShrinkCollisionSize(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
struct D2UnitStrc * __fastcall FindLowHpTarget(::SGAMEDATA * dwUnused, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCandidate, struct D2AiLowLifeScanStrc * pScan);
void __fastcall ThinkVulture(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkMosquito(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
uint32_t __fastcall IsSpecificMonsterAlive(struct D2UnitStrc * pUnit, struct D2UnitFindArgStrc * pUnitFindArg);
void __fastcall ThinkWillOWisp(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkArach(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkThornHulk(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkVampire(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall BatDemonAiHandleThrowCompletion(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkBatDemon(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkFetish(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkHellMeteor(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall AndarielAiDecideSkillCast(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkCorruptArcher(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkCorruptLancer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSkeletonBow(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkMaggotLarva(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkPinHead(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkMaggotEgg(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall InitSpawnTimerInit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkFoulCrowNest(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkDuriel(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSarcophagus(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkElementalBeast(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
// AI Function1 handler for Flying Scimitar monster type. Floating weapon AI with charge attack, retreat, and proximity-based skill selection.
void __fastcall ThinkFlyingScimitar(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
int __fastcall CalcPercentOverBaseCapped120(uint8_t * pData);
void __fastcall ThinkZakarumZealot(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
struct D2UnitStrc * __fastcall ZakarumPriestFindWoundedAllyCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCandidate, struct D2AiWoundedAllyScanStrc * pScan);
void __fastcall ThinkZakarumPriest(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
struct D2UnitStrc * __fastcall CollectMephistoTargetInfo(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, struct D2AiMephistoScanStrc * pScan);
struct D2UnitStrc * __fastcall DecideMephistoAlternateTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2MonStatsTxt * nMonStatsOffset, struct D2UnitStrc * fallback);
void __fastcall ThinkMephisto(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall UberBossSpawnMinion(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pSpawnAtUnit);
struct D2UnitStrc * __fastcall BaalFindRandomTargetPlayer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ThinkUberMephisto(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSecondaryFrogDemon(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkFrogDemon(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSummoner(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkIzual(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
// AI Function1 handler for Uber Izual (Pandemonium Event). Enhanced Izual AI with additional skill rotations and aggression for the uber version.
void __fastcall ThinkUberIzual(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkTentacle(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkTentacleHead(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkGargoyleTrap(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSkeletonMage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall FetishShamanAiClearInfernoState(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
struct D2UnitStrc * __fastcall FetishShamanFindFetishCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCandidateUnit, struct D2AiSummonScanStrc * pScan);
void __fastcall ThinkFetishShaman(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkSandMaggotQueen(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
// Explicit GuardStack(1) on the successful-cast path, GuardStack(0) after exhausting all 8 directions.
BOOL __fastcall CastDirectionalSkillAtTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit, struct D2MonStatsTxt * pMonStats);
void __fastcall ThinkVileMother(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkVileDog(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkFingerMage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
struct D2UnitStrc * __fastcall FindCorpseForRaising(int pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCandidate, struct D2MonsterAiParameterStruct * ppSearchParams);
void __fastcall ThinkRegurgitator(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkDoomKnight(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkAbyssKnight(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
struct D2UnitStrc * __fastcall OblivionKnightScanCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pCandidate, struct D2AiBloodLordScanStrc * pScan);
void __fastcall ThinkOblivionKnight(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkQuillMother(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkEvilHole(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkTrapMissile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
int32_t __fastcall GetMonsterRegionBehaviorType(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ThinkTrapRightArrow(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkTrapLeftArrow(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkTrapPoison(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkTrapNova(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
void __fastcall ThinkTrapMelee(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
BOOL __fastcall CanSpawnMonsterAt(int32_t nMonsterClassId, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, int32_t bAllowSpecialCase);
uint32_t __fastcall CheckSkillAtPosition(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nSkillId, struct D2UnitStrc * pTargetUnit, int32_t nCastX, int32_t nCastY);
uint32_t __fastcall GetResurrectMode(struct D2UnitStrc * pUnit, int32_t bUseResurrectConfig);
BOOL __fastcall FindRandomWalkPoint(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills nSkillId, int32_t nSubSkill);
BOOL __fastcall FindAndTargetCorpse(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nRange, int32_t nFlags, eD2UnitType * peUnitType, int * pTargetGUID);
BOOL __fastcall AcquireKillerAsTarget(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t nRange, uint32_t nFlags, eD2UnitType * peUnitType, int * pTargetGUID);
int32_t __fastcall MonsterCastItemEffectSkill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSubSkill, struct D2UnitStrc * pUnit2, int nTargetX, int nTargetY, eD2UnitType * peUnitType, int * pTargetGUID, uint32_t * pOutX, uint32_t * pOutY, int32_t bUseItemEffect);
BOOL __fastcall SkillCastOnTargetUnit(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSubSkill, struct D2UnitStrc * pTarget, int32_t bUseItemEffect);
BOOL __fastcall CastItemEffectSkill(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSubSkill, uint32_t nCoordX, uint32_t nCoordY, int32_t bUseItemEffect);
// 9 internal functions (defined in .cpp)

} // namespace D2Game::Monster::AI