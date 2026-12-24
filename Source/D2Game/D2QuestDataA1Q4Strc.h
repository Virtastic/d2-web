#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;

#ifndef D2_DEFINED_D2QuestDataA1Q4SubStrc
#define D2_DEFINED_D2QuestDataA1Q4SubStrc
struct D2QuestDataA1Q4SubStrc {
    int16_t aStones[5];
    uint8_t field_0x0A;
    uint8_t field_0x0B;
    uint16_t nStoneIndex;
    uint8_t field_0x0E;
    uint8_t field_0x0F;
    int32_t nUnitGUID;
    int16_t nNoScrollClickCount;
    uint8_t field_0x16;
    uint8_t field_0x17;
    int32_t nTreeObjectGUID;
    int32_t nCairnStonesObjectGUID;
    int32_t nScrollItemGUID;
    int32_t nPlayerGUID;
    uint32_t nPortalGUID;
    uint16_t nStoneAttemptCount; // Cairn-stone wrong-attempt counter (masked &0x3f, incremented per click); OBJOP_A1Q4_ActivateHoradricMalusSmith
    bool bRogueGuardTimerArmed;
    uint8_t bTreeObjectSaved;
    uint8_t bCairnStonesObjectSaved;
    bool bRescueArmed;
    uint8_t bStoneOrderRolled;
    uint8_t bScrollItemGUIDSet;
    uint8_t bStonesRestorePending;
    uint8_t bStonesSolved;
    uint8_t bScrollDeciphered;
    uint8_t bStoneSequenceComplete;
    uint8_t bQuestObjectsActivated;
    uint8_t bCairnMonsterSaved;
    uint8_t bPendingCairnActivation;
    uint8_t bNpcDialogState2;
    int32_t nCairnAnimState;
    uint32_t nStonesUnitGUID; // Cairn Stones object GUID used for red-portal placement; SpawnTristramPortal FindUnitFromTable(UNIT_OBJECT)
    uint8_t bPortalSpawnPending[5]; // Red Tristram portal spawn pending; cleared by SpawnTristramPortal on spawn/abort
    uint8_t bPortalArmed;
    bool bStonesRolled;
    uint8_t bRewardReady;
    uint8_t bScrollDecipheredTalkPending;
    uint8_t bForceStartDone;
    bool bPortalSpawned;
    uint8_t bAllStonesActivated;
    int nCainMonsterGUID;
    int nCainSpawnObjectGUID;
    uint8_t bCairnObjectSaved;
    uint8_t field_0x59;
    uint8_t field_0x5A;
    uint8_t field_0x5B;
    struct D2UnitStrc * pUnit;
    uint8_t bScrollOfInifussFound;
    uint8_t field_0x61;
    uint8_t field_0x62;
    uint8_t field_0x63;
    int nRewardRetryCount; // Anchor of a 4-byte counter (0x64-0x67). Q04_Callback_11 decrements *(int*)&field_0x64 when ItemRewardItemInInventory fails to grant the Deciphered scroll. Type left as byte; only the anchor is named.
    int32_t nCainPortalUpdateCount; // UpdateCainPortalInTown: updates of the open portal in the Rogue Encampment; past 5 the town side goes to SPECIAL1
    int nCainStartX;
    int nCainStartY;
    int32_t nShieldsRemaining; // 10-20 shields to drop from Griswold
    bool bShieldDropActive; // Shield reward drops have started
    uint8_t bCainTristramPortalClosing;
    uint8_t bCainTownPortalClosing;
    uint8_t bTristramCainDeactivated;
    int32_t dwCainPortalSpawnFlags;
};

#endif // D2_DEFINED_D2QuestDataA1Q4SubStrc