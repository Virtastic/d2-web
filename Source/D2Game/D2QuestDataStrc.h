#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Game/D2QuestDataA1Q4Strc.h"
#include "Source/D2Game/D2QuestGUIDStrc.h"
#include "Source/D2Game/Quests/QUESTS.h"
#include "Source/D2Headers/D2MaxPlayers.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2MapAIStrc;
struct D2RoomStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2Quests;
struct D2QuestDataStrc;
#ifndef D2_DEFINED_FN_QUESTACTIVE
#define D2_DEFINED_FN_QUESTACTIVE
typedef bool (__fastcall *QUESTACTIVE)(struct D2QuestDataStrc * pQuestData, int32_t nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
#endif

struct D2QuestDataStrc;

#ifndef D2_DEFINED_D2NPCMessageTableStrc
#define D2_DEFINED_D2NPCMessageTableStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2NPCMessageTableStrc {
    D2NPCMessageStrc pMessages[16];
    int nMessagesCount;
}; D2_PACKED_END

#endif // D2_DEFINED_D2NPCMessageTableStrc
#ifndef D2_DEFINED_D2QuestDataA1Q1Strc
#define D2_DEFINED_D2QuestDataA1Q1Strc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestDataA1Q1Strc {
    D2QuestGUIDStrc sQuestGUID; // Player tracking for den area
    bool bQuestCompleted; // Set when all den monsters killed
    bool bEnteredDen; // Set when player enters den area
    uint8_t bAcceptedQuest; // Set when Akara gives quest (msg 0x40)
    bool bNotifiedCompletion; // Set when timer notification sent
    int32_t nDenMonstersLeftToKillCount; // Remaining monsters = spawn - kill count
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestDataA1Q1Strc
#ifndef D2_DEFINED_D2QuestDataA1Q2Strc
#define D2_DEFINED_D2QuestDataA1Q2Strc
struct D2QuestDataA1Q2Strc {
    bool bBloodRavenKilled; // Set when Blood Raven is killed
    bool bQuestCompleted; // Quest completion flag
    bool bRewardGiven; // Reward distribution flag
    uint8_t bAcceptedQuest; // Set when Kashya gives quest (msg 0x51)
    int32_t bNotifiedCompletion; // Completion notification sent
    int32_t nBloodRavenGUID; // GUID of Blood Raven unit
};

#endif // D2_DEFINED_D2QuestDataA1Q2Strc
#ifndef D2_DEFINED_D2QuestDataA1Q3Strc
#define D2_DEFINED_D2QuestDataA1Q3Strc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestDataA1Q3Strc {
    uint8_t field_0x00;
    uint8_t bMalusTaken; // Set when Horadric Malus has been picked up
    uint8_t bCharsiNotified; // Set in Callback_02 when Charsi interacted
    uint8_t bQuestAccepted; // Set in Callback_11 when quest accepted (msg 0x92)
    int32_t nMalusGUID; // GUID of the Horadric Malus object
    uint8_t field_0x08;
    uint8_t field_0x9;
    uint8_t field_0xa;
    uint8_t field_0xb;
    int32_t field_0x0C;
    uint8_t field_0x10;
    uint8_t field_0x11;
    int16_t field_0x12;
    D2QuestGUIDStrc sQuestGUID; // Player tracking for quest item holders
    int32_t nMalusMode; // Malus object mode/state
    int32_t nQuestItemCount; // Counter for quest item tracking
    bool bPartyHasMalus; // Set by CheckPlayerHasMalus when a party member carries the Horadric Malus; cleared+read by sCheckPartyHasMalus
    uint8_t bSequenceReady; // Checked to trigger sequence filter for next quest
    uint8_t field_0xA2;
    uint8_t field_0xA3;
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestDataA1Q3Strc
#ifndef D2_DEFINED_D2QuestDataA1Q4Strc
#define D2_DEFINED_D2QuestDataA1Q4Strc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestDataA1Q4Strc {
    uint32_t nQuestStep; // Current quest progression step
    int32_t field_0x04; // stone order [2..3], not a pointer (RollStonesOrder takes the quest, not this block)
    uint8_t field_0x08;
    bool bCainSaved; // Cain has been rescued
    uint8_t field_0x0A;
    uint8_t field_0x0B;
    int16_t nScrollActivationStep;
    int16_t field_0x0E;
    int32_t field_0x10;
    int32_t field_0x14;
    D2QuestDataA1Q4SubStrc sSub; // Cairn stones, tree, portal state
    int32_t nCainPortalGUID;
    POINT ptCainPos;
    int32_t nCainTownPortalGUID;
    int32_t nPortalX;
    int32_t nPortalY;
    int32_t nCainUnitGUID;
    D2QuestGUIDStrc sQuestGUID1; // Player tracking - quest completion
    D2QuestGUIDStrc sQuestGUID2; // Player tracking - Cain interaction
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestDataA1Q4Strc
#ifndef D2_DEFINED_D2QuestDataA1Q5Strc
#define D2_DEFINED_D2QuestDataA1Q5Strc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestDataA1Q5Strc {
    int32_t aPlayersInTowerGUIDs[D2_A1Q5_PLAYER_LIST]; // Player GUIDs in tower (secondary tracking list); twelve, more in a game of more players (D2MaxPlayers.h), which moves the offsets after it
    uint16_t nPlayersInTowerCount; // Number of players in tower
    int16_t field_0x32;
    int32_t aPlayersForRewardGUIDs[D2_A1Q5_PLAYER_LIST]; // Player GUIDs eligible for reward (primary list)
    uint16_t nPlayersForRewardCount; // Number of players for reward
    int16_t field_0x66;
    int32_t nCountessChestGUID_0[8]; // Countess chest object GUID [0]; the array is walked by SpawnCountessDeathEffect
    uint16_t nCountessChestCount; // Count of valid chest GUIDs; checked as ushort gate in SpawnCountessDeathEffect
    uint8_t field_0x8a;
    uint8_t field_0x8b;
    D2QuestGUIDStrc sQuestGUID; // Main quest player tracking
    POINT ptCountessDeath; // X coordinate of Countess death location
    bool bRewardDistributed; // Set after rewards given to players
    bool bDeathEffectPlayed; // Countess death visual effect played
    bool bQuestCompleted; // Quest completion flag
    uint8_t bTalkedToNPC; // NPC conversation triggered
    uint8_t field_0x11c;
    uint8_t pad_0x11d[3];
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestDataA1Q5Strc
#ifndef D2_DEFINED_D2QuestDataA1Q6Strc
#define D2_DEFINED_D2QuestDataA1Q6Strc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestDataA1Q6Strc {
    D2QuestGUIDStrc sQuestGUIDCain; // Player tracking for Deckard Cain (NPC 0x109) interactions
    D2QuestGUIDStrc sQuestGUIDAkara; // Player tracking for Akara (NPC 0x94) interactions
    D2QuestGUIDStrc sQuestGUIDKashya; // Player tracking for Kashya (NPC 0x96) interactions
    int32_t nAndarielGUID; // GUID of Andariel unit
    int16_t nPortalTimer; // Incremented by timer, portal spawns at 10, notify at 12
    int16_t nDeathEventCounter; // Post-death event counter
    bool bAndarielKilled; // Set when Andariel is killed
    uint8_t bQuestAccepted; // Set when quest accepted via Cain (msg 0xA6)
    uint8_t field_0x196;
    uint8_t field_0x197;
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestDataA1Q6Strc
#ifndef D2_DEFINED_D2QuestDataA2Q0Strc
#define D2_DEFINED_D2QuestDataA2Q0Strc
struct D2QuestDataA2Q0Strc {
    D2QuestGUIDStrc sQuestGUID;
};

#endif // D2_DEFINED_D2QuestDataA2Q0Strc
#ifndef D2_DEFINED_D2QuestDataA2Q1Strc
#define D2_DEFINED_D2QuestDataA2Q1Strc
struct D2QuestDataA2Q1Strc {
    bool bRadamentKilled; // Set to 1 when Radament is killed. First byte of the dword also used for other flags
    uint8_t field_0x1;
    uint8_t field_0x2;
    uint8_t field_0x3;
    struct D2RoomStrc * pRadamentRoom; // struct D2RoomStrc* where Radament was killed
    uint8_t bSpokeToAtma; // Set when player talked to Atma after killing Radament
    uint8_t bRadamentCompleteNotified;
    bool bEndCallbackScheduled; // Set when OnEndCallback timer is scheduled
    uint8_t field_0xB;
    int32_t nBookOfSkillDropCount; // Number of Book of Skill items to drop for party members
    bool bRewardPending; // Set when quest reward is still awaiting from a previous game
    uint8_t field_0x11;
    uint8_t field_0x12;
    uint8_t field_0x13;
};

#endif // D2_DEFINED_D2QuestDataA2Q1Strc
#ifndef D2_DEFINED_D2QuestDataA2Q2Strc
#define D2_DEFINED_D2QuestDataA2Q2Strc
struct D2QuestDataA2Q2Strc {
    int32_t field_0x00;
    int32_t field_0x04;
    int32_t field_0x08;
    int32_t field_0x0C;
    int32_t field_0x10;
    int32_t nItemDropCount; // Incremented on scroll/viper/cube pickup when quest not started
    int32_t nMsfCount; // Count of Horadric Staff components (msf) held by players
    int32_t nHstCount; // Count of complete Horadric Staffs (hst) held by players
    int32_t nBoxCount; // Count of Horadric Cubes (box) held by players
    int32_t nVipCount; // Count of Amulets of the Viper (vip) held by players
    bool bHasViperAmulet; // Set when viper amulet conditions met
    bool bHasCube; // Set when cube conditions met
    bool bStaffAssembled; // Set when Horadric Staff assembled via Cube
    bool bAllItemsAccountedFor; // Set when all quest items are accounted for across players
    int32_t nAssembledByPlayerGUID; // GUID of the player who assembled the staff
};

#endif // D2_DEFINED_D2QuestDataA2Q2Strc
#ifndef D2_DEFINED_D2QuestDataA2Q3Strc
#define D2_DEFINED_D2QuestDataA2Q3Strc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestDataA2Q3Strc {
    uint8_t field_0x00;
    uint8_t bDarknessTimerArmed;
    bool bSunDarkened; // Set when sun goes dark, cleared when sun restored
    uint8_t bViperAmuletInitPending; // Set when viper amulet chest initialized but not yet triggered
    bool bTaintedSunStartedFailed; // Set when BeginTaintedSun returns false (no act2 DRLG)
    bool bViperAmuletInitialized; // Set when viper amulet object is initialized
    uint8_t field_0x06;
    uint8_t field_0x07;
    int32_t nViperAmuletUpdateFlag; // Used with SetupUpdateFlag for viper amulet object
    int32_t nViperAmuletUnitGUID; // GUID of the viper amulet chest object
    struct D2RoomStrc * pAltarRoom; // room stored by OBJOP_A2Q3_ActivateHoradricStaffAltar, later passed to DrlgRoomGetLevelIdFromRoom
    D2QuestGUIDStrc sPlayerGUID; // Player GUID tracking for quest completion
    int32_t nAltarLevelId;
    int32_t nViperAmuletDropCount;
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestDataA2Q3Strc
#ifndef D2_DEFINED_D2CoordStrc
#define D2_DEFINED_D2CoordStrc
struct D2CoordStrc {
    D2CoordStrc() = default;
    D2CoordStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2CoordStrc(int nInitX, int nInitY) : nX(nInitX), nY(nInitY) {}

    int nX;
    int nY;
};
#endif // D2_DEFINED_D2CoordStrc
#ifndef D2_DEFINED_D2QuestDataA2Q4Strc
#define D2_DEFINED_D2QuestDataA2Q4Strc
struct D2QuestDataA2Q4Strc {
    uint8_t field_0x00;
    uint8_t field_0x01;
    uint8_t field_0x02;
    uint8_t field_0x03;
    uint8_t bAtmaSpokeToJerhyn; // Set when Atma dialogue triggers Jerhyn gate opening
    uint8_t field_0x05;
    uint8_t field_0x06;
    uint8_t field_0x07;
    struct D2RoomStrc * pPortalSpawnRoom; // struct D2RoomStrc* for portal spawning location
    uint8_t bJerhynAiActive; // Set when Jerhyn AI sub is active
    uint8_t bShouldSpawnJerhyn; // Flag for Jerhyn spawning logic
    uint8_t bDrognanSummonerHint; // Drognan Summoner-location hint flag: when set, Q12_Callback_00 gives Drognan one of 3 random Summoner-hint gossip lines (8..10) instead of line 7
    uint8_t bJerhynInitial; // Jerhyn initial state flag (checked in CheckJerhynGateOpen)
    bool bJerhynGateOpened; // Set when Jerhyn palace gate is opened
    uint8_t bPortalJerhynSpawned; // Set when Jerhyn should be spawned at portal location
    uint8_t bJerhynWalkPending;
    uint8_t bJerhynWalkIssued;
    uint8_t bJerhynRelocated;
    uint8_t bJerhynCoordsStored;
    bool bPortalSpawned; // Set after Canyon of the Magi portal is spawned
    uint8_t field_0x17;
    bool bSummonerKilled; // Set when Summoner is killed (used for coords lookup)
    bool bSummonerCoordsFallback; // Fallback flag for Summoner coordinate lookup
    uint8_t bPlayerNearHaremBlocker; // set=1 in Q14_CheckDurielProximity when player is within ~31 units of Duriel coords
    uint8_t field_0x1B;
    int32_t nPlayerNearHaremBlockerGUID; // GUID of the player near Duriel (-1 if no unit); set in Q14_CheckDurielProximity
    int32_t nHaremBlockerX;
    int32_t nHaremBlockerY;
    int32_t nJerhynX;
    int32_t nJerhynY;
    D2CoordStrc sSummonerCoords; // Summoner position, copied out whole by GetSummonerCoords
    int32_t nJerhynObjectGUID; // GUID of the Jerhyn object unit
    int32_t nJerhynMonsterGUID; // GUID of the Jerhyn monster unit used for AI control
    uint16_t nPortalPlacedState; // Sanctuary entrance portal-placement state, always accessed as a word; 2 = placed (IsSanctuaryComplete)
    short nObjectOperateState1; // Object operate state for Harem entrance
    short nObjectOperateState2; // Object operate state for Palace Cellar entrance
    uint8_t bHaremBlockerNeutral;
    uint8_t field_0x47;
};

#endif // D2_DEFINED_D2QuestDataA2Q4Strc
#ifndef D2_DEFINED_D2QuestDataA2Q5Strc
#define D2_DEFINED_D2QuestDataA2Q5Strc
struct D2QuestDataA2Q5Strc {
    uint8_t bSummonerKilled;
    uint8_t bSummonerAiActivated;
    uint8_t field_0x2;
    uint8_t field_0x3;
    struct D2RoomStrc * pSummonerRoom; // struct D2RoomStrc*
    uint8_t bEndCallbackScheduled;
    uint8_t bCompletionSoundPlayed;
    uint8_t field_0xA;
    uint8_t field_0xB;
};

#endif // D2_DEFINED_D2QuestDataA2Q5Strc
#ifndef D2_DEFINED_D2QuestDataA2Q6Strc
#define D2_DEFINED_D2QuestDataA2Q6Strc
struct D2QuestDataA2Q6Strc {
    uint8_t field_0x0; // cleared in OnEndCallback
    uint8_t bTombEntered; // set=1 in Callback_08 when player enters Duriel's chamber; gating Cain ActiveFilter
    uint8_t field_0x2;
    uint8_t bPortalTimerArmed; // set=1 in OnStaffUsedInOrifice to prevent duplicate TimerCreatePortal
    uint8_t bOrificeObjectPresent;
    uint8_t bTyraelObjectPresent; // checked in Callback_08 for Tyrael anim
    uint8_t bChamberObjectPresent; // set=1 in InitFuncTombChamberObject when the Tal Rasha chamber quest object spawns
    uint8_t field_0x7;
    uint8_t bJerhynSpokeFlag; // set/cleared in Callback_02 for Jerhyn dialog
    uint8_t bTyraelPortalFlag; // set in Callback_11 Tyrael portal spawn
    uint8_t bDragoneyeSpokenFlag; // set in Callback_11 Drognan msg 0x1ba
    uint8_t bPortalCreated; // returned directly by GetPortalCreatedFlag / IsPortalNotCreated
    uint8_t nStateResumeFlag; // set in Callback_13, checked in ActiveFilter
    uint8_t bPortalCreatePending; // set in Callback_13
    uint8_t bStaffInserted; // set=1 in OnStaffUsedInOrifice; blocks Izual placement when set
    uint8_t bTyraelPortalSpawnLock; // lock flag for portal spawn in Callback_11
    uint8_t bIzualLocationSet; // set/cleared in SetTyraelState (aliased as A4Q1.bIzualLocationSet); Izual/Tyrael placement located
    uint8_t field_0x11;
    uint8_t field_0x12;
    uint8_t field_0x13;
    int nStatusCode;
    int nDurielState; // 0=alive, 2=killed; checked in Callback_00 for Tyrael
    int field_0x1C;
    int nOrificeObjectGUID;
    int field_0x24;
    int nChamberObjectGUID; // GUID of the Tal Rasha chamber quest object; set in InitFuncTombChamberObject
    int nTyraelObjectGUID; // FindUnitFromTable(OBJECT, guid) in Callback_08
    int field_0x30;
    int nHoradricStaffTombLevelId; // correct tomb levelId from GetHoradricStaffTombLevelId
    uint8_t bFalseTombRingInit;
    uint8_t field_0x39;
    uint16_t nFalseTombRingIndex;
    uint8_t bPortalSpawnInProgress; // Tyrael portal spawn lock in Callback_11
    uint8_t bCompletedPlayerJoined; // set in Callback_13 for rejoining players
    uint8_t field_0x3E;
    uint8_t field_0x3F;
    struct D2UnitStrc * pTyraelSpawnAnchor; // candidate Tyrael spawn anchor unit; set in IsNpcStationary, distance-tested in CheckUnitDistanceToTyrael
    bool bTyraelSpawnSpotOccupied; // Set to 1 by CheckUnitDistanceToTyrael when a player is within distance 0xC of pTyraelSpawnAnchor; cleared and tested by IsNpcStationary. Only ever accessed as a byte.
    uint8_t field_0x45;
    uint8_t field_0x46;
    uint8_t field_0x47;
    int32_t anFalseTombPortalClassId[6];
    struct D2RoomStrc * pDurielKillRoom; // struct D2RoomStrc* - room where Duriel was killed
    int field_0x64;
};

#endif // D2_DEFINED_D2QuestDataA2Q6Strc
#ifndef D2_DEFINED_D2QuestDataA2Q7Strc
#define D2_DEFINED_D2QuestDataA2Q7Strc
struct D2QuestDataA2Q7Strc {
    operator uint8_t() const { return *reinterpret_cast<const uint8_t*>(this); }

    uint8_t bGossipAwaits;
};

#endif // D2_DEFINED_D2QuestDataA2Q7Strc
#ifndef D2_DEFINED_D2QuestDataA2Q8Strc
#define D2_DEFINED_D2QuestDataA2Q8Strc
struct D2QuestDataA2Q8Strc {
    operator uint16_t() const { return *reinterpret_cast<const uint16_t*>(this); }

    uint8_t field_0x0; // initialized to 0, unused in known callbacks
    uint8_t field_0x1; // initialized to 0, unused in known callbacks
};

#endif // D2_DEFINED_D2QuestDataA2Q8Strc
#ifndef D2_DEFINED_D2QuestDataA3Q0Strc
#define D2_DEFINED_D2QuestDataA3Q0Strc
struct D2QuestDataA3Q0Strc {
    bool bHratliSpawned; // Set when Hratli is spawned
    bool bHratliMapAiSet; // Set when Hratli map AI has been configured
    uint8_t bHratliCoordsValid; // Set to 1 when Hratli coords are valid
    bool bHasHratliCoords; // Set when coords have been populated
    int32_t nHratliX; // Hratli X coordinate
    int32_t nHratliY; // Hratli Y coordinate
    int32_t nHratliGUID; // GUID of Hratli monster unit
    bool bDrlgMapTaken; // Set after DRLGPRESET_TakeFileFromDrlgMap
    uint8_t field_0x11;
    uint8_t field_0x12;
    uint8_t field_0x13;
    int32_t field_0x14;
    struct D2MapAIStrc * pDrlgMap; // Pointer to DrlgMap for Hratli AI map AI moved via TransferMapAI
};

#endif // D2_DEFINED_D2QuestDataA3Q0Strc
#ifndef D2_DEFINED_D2QuestDataA3Q1Strc
#define D2_DEFINED_D2QuestDataA3Q1Strc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestDataA3Q1Strc {
    uint8_t bCanComplete; // Set to true in InitData, cleared when tome turned in
    bool bCheckPartyForTome; // Party check flag for tome ownership
    uint8_t bNotifiedPlayers; // Set when players notified
    uint8_t field_0x3;
    bool nPlayersWithTome; // Players with tome flag
    bool bAllPlayersLeft; // Set in Callback_09 when all players left area
    uint8_t field_0x6;
    uint8_t field_0x7;
    int32_t nPlayersInArea; // Decremented when player leaves, triggers notification at 0
    uint8_t bTomePickedUp; // Set when tome is picked up from altar
    uint8_t field_0xD;
    uint8_t field_0xE;
    uint8_t field_0xF;
    int32_t nTomePickerGUID; // GUID of player who picked up tome
    int32_t nTomeObjectGUID;
    int32_t nTomeObjectMode;
    D2QuestGUIDStrc sQuestGUID; // Player tracking for tome quest completion
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestDataA3Q1Strc
#ifndef D2_DEFINED_D2QuestDataA3Q2Strc
#define D2_DEFINED_D2QuestDataA3Q2Strc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestDataA3Q2Strc {
    uint8_t bSewerStairsInitialized; // Set to 1 by InitFuncSewerStairs
    uint8_t bQuestCompleted; // Set true in Q19_Callback_11 (dialog 0x21f) via pA1Q2 cast; checked in Q19_Callback_02 to trigger RewardAwaits broadcast
    uint8_t field_0x2;
    uint8_t field_0x3;
    int32_t nSewerStairsGUID; // GUID of the Kurast sewer stairs object (InitFuncSewerStairs)
    int32_t nSewerStairsUpdateMode; // Update flag for the sewer stairs; set to 2 once the lever (OperateFn 45) opens them
    int32_t nKhalimsEyeCount; // Incremented when player finds eye
    int32_t nKhalimsFlailCount; // Khalim's Flail tracking
    int32_t nKhalimsHeartCount; // Khalim's Heart tracking
    int32_t nKhalimsBrainCount; // Khalim's Brain tracking
    int32_t nKhalimsWillCount; // Khalim's Will (cubed item) tracking
    int32_t nCubedWillCount; // Times Khalim's Will cubed
    uint8_t bKhalimsFlailDropped; // Set when Khalim's Flail item successfully dropped (OBJOP Drop2)
    uint8_t bKhalimsHeartDropped; // Set when Khalim's Heart item successfully dropped (OBJOP Drop3)
    uint8_t bKhalimsBrainDropped; // Set when Khalim's Brain item successfully dropped (OBJOP Drop1)
    bool bOrbCountUpdated; // Set in UpdateOrbCount
    int32_t field_0x28;
    D2QuestGUIDStrc sQuestGUID; // Player tracking for Khalim's Will completion
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestDataA3Q2Strc
#ifndef D2_DEFINED_D2QuestDataA3Q3Strc
#define D2_DEFINED_D2QuestDataA3Q3Strc
struct D2QuestDataA3Q3Strc {
    uint8_t bSerpentItemDropped; // Set when serpent drops Gidbinn
    bool bAcceptedQuest; // Set when Hratli gives quest (msg 0x23B)
    bool bCanDropBlade; // Enables serpent boss drop check in Callback_08
    bool bSerpentArrived; // Set when serpent spawns near player
    uint8_t nBladeGivenFlag; // Blade given flag (byte at +4 used as bool in GetBladeHasBeenGiven)
    uint8_t bSpawnTimerStarted;
    uint8_t bAltarCanBeActivated;
    uint8_t bGidbinnBroughtToOrmus;
    int32_t nGidbinnX; // X of the Gidbinn object (objects.txt InitFn 25, InitFuncGidbinn); QuestUpdate passes it as the X of FindRoomBySubtileCoordinates
    int32_t nGidbinnY; // Y of the Gidbinn object (InitFn 25); the Y of FindRoomBySubtileCoordinates in QuestUpdate
    int32_t nAltarX; // X of the Gidbinn altar object (InitFn 39, InitFuncGidbinnAltar); GetSerpentLocation returns it as X
    int32_t nAltarY; // Y of the Gidbinn altar object (InitFn 39); GetSerpentLocation returns it as Y
    bool bSerpentLocationValid; // Checked in GetSerpentLocation and QuestUpdate
    uint8_t field_0x19;
    uint8_t field_0x1A;
    uint8_t field_0x1B;
    int32_t nBladeItemCount; // Gidbinn item tracking (decremented on give, incremented on pickup)
    uint8_t bQuestItemLost;
    uint8_t field_0x21;
    uint8_t field_0x22;
    uint8_t field_0x23;
    int32_t nSerpentUnitGUID; // sSpawnUniqueSerpent writes pSerpentUnit->nUnitGUID here after spawning the unique serpent pack (monClass 0x197). Distinct from nSerpentObjectGUID
    int32_t nSerpentObjectGUID; // GUID of serpent altar object (ActivateSerpentObject)
    int32_t nQuestStage; // Quest progress stage (2=complete, used in Callback_13)
};

#endif // D2_DEFINED_D2QuestDataA3Q3Strc
#ifndef D2_DEFINED_D2QuestDataA3Q4Strc
#define D2_DEFINED_D2QuestDataA3Q4Strc
struct D2QuestDataA3Q4Strc {
    uint8_t bBirdDropped; // Set when golden bird has been dropped; checked by IsGoldenBirdQuestActive
    uint8_t bCanDropBird; // Init to 1; enables bird drop in CheckGoldenBirdDropConditions
    bool bBossKillTracking; // Boss kill tracking flag for Callback_08
    uint8_t field_0x3;
    int32_t nBirdKillerGUID; // GUID of monster that dropped the bird
    uint8_t bRewardGivenToAlchemist; // Set when golden bird given to Alchemist
    uint8_t bCainToldAboutTome; // Set when Cain talks about jade figurine (msg 0x20F)
    uint8_t bAlchemistTradedBird; // Set when Alchemist takes jade figurine (msg 0x213)
    uint8_t bJadeGivenToMeshif; // Set when jade figurine traded for golden bird
    bool bBirdDropEnabled; // Init to 1; master enable for bird drop logic
    uint8_t field_0xD;
    uint8_t field_0xE;
    uint8_t field_0xF;
    int32_t nBirdItemCount; // Golden bird/jade figurine item count tracking
    bool bBirdItemGiven; // Set to 1 when bird item successfully dropped
    uint8_t bReShowPending; // Re-show guard: set in Callback_09 when bird item lost (count->0), cleared in Callback_14 when re-acquired
    uint8_t field_0x16;
    uint8_t field_0x17;
    int32_t nGoldenBirdState; // Quest progress state (1=Cain told, 2=bird acquired, 4=bird traded)
};

#endif // D2_DEFINED_D2QuestDataA3Q4Strc
#ifndef D2_DEFINED_D2QuestDataA3Q5Strc
#define D2_DEFINED_D2QuestDataA3Q5Strc
struct D2QuestDataA3Q5Strc {
    int32_t nLastKilledCouncilGUID; // GUID of the council member whose kill emptied the count; written by MonsterKilledCallback, read by PlayerCheckNearTravincal
    uint8_t nTrackedCouncilByte0; // Byte 0 of tracked council GUID / notify flag from Callback_11
    bool bCouncilTrackingActive; // Council-kill / Compelling-Orb sequence active. Set in TrackCouncilKill; read (as bViperAmuletInitialized) by PlayerUpdateBlackenedTempleState to advance log to Step0x03
    uint8_t field_0x6;
    uint8_t field_0x7;
    int32_t bLamEsenComplete; // Set from Lam Esen quest state
    bool bOrbSmashed; // Set when the Compelling Orb is smashed (altar operate) or Khalim's Will was already completed; InitFn53/InitFn60 then show the altar/orb in mode 2
    bool bFirstFlailDropped; // First Khalim's Flail dropped
    bool bBoxDropped; // Box dropped from council
    uint8_t field_0x0F;
    int32_t anCouncilKillerGUIDs[6]; // Council killer GUID 0
    int32_t bCompellingOrbSpawned;
    int32_t nCompellingOrbGUID;
    int32_t nCouncilKillCount; // Council members killed (max 6)
    int32_t nCouncilKillsRemaining; // Council kills remaining
    int32_t nCompellingOrbUseCount; // Compelling Orb altar use counter (OBJOP_A3Q5_NihlathakAltarLaunchOrb); requires 2 uses with Khalim's Will equipped before the orb launches
    int32_t nFlailDropPlayerCount; // Players needing flail
    int32_t nBoxDropPlayerCount; // Players needing box
    int32_t field_0x44;
    int32_t field_0x48;
    int32_t field_0x4C;
};

#endif // D2_DEFINED_D2QuestDataA3Q5Strc
#ifndef D2_DEFINED_D2QuestDataA3Q6Strc
#define D2_DEFINED_D2QuestDataA3Q6Strc
struct D2QuestDataA3Q6Strc {
    bool bQuestTimerActive; // Set in Callback_08 when quest timer started, cleared in QuestUpdate
    bool bBridgeObjectValid; // Bridge/orb object 1 is valid (HandleKhalimsWillCompletion)
    bool bBridge2Valid; // Bridge/orb object 2 is valid (HandleKhalimsWillCompletion)
    uint8_t bAcceptedQuest; // Set when Ormus gives quest (msg 0x274 in Callback_11)
    uint32_t nBridgeObjectGUID; // GUID of bridge/compelling orb object 1
    int32_t nBridge2ObjectGUID; // GUID of bridge/compelling orb object 2
    int32_t nMephistoApproachMode; // Mephisto approach state (2=approaching, checked in TimerCallback)
    int32_t nMephistoAnimMode; // Mephisto animation mode set in TimerCallback
    int32_t nMephistoSoulstoneCount; // Mephisto's Soulstone drop count
    bool bMephistoSoulstoneDropped; // Set to 1 when soulstone successfully dropped
    uint8_t field_0x19;
    uint8_t field_0x1A;
    uint8_t field_0x1B;
    int32_t nPlayerCount; // Number of players for soulstone drop loop
    uint8_t nDarkWandererMapAiState; // Dark Wanderer map AI state byte (SetupDarkWandererMapAi)
    uint8_t field_0x21;
    uint8_t field_0x22;
    uint8_t field_0x23;
    struct D2MapAIStrc * pDrlgMap; // Pointer to DrlgMap for Dark Wanderer map AI moved via TransferMapAI
    int32_t nPrevStateFlagPrev; // Stored nStateFlagPrev for NotifyGuardianStateToPlayers
    int32_t nDarkWandererGUID; // GUID of Dark Wanderer monster unit
    bool bDrlgMapTaken; // Set after DRLGPRESET_TakeFileFromDrlgMap for Dark Wanderer
    uint8_t field_0x31;
    uint8_t field_0x32;
    uint8_t field_0x33;
};

#endif // D2_DEFINED_D2QuestDataA3Q6Strc
#ifndef D2_DEFINED_D2QuestDataA3Q7Strc
#define D2_DEFINED_D2QuestDataA3Q7Strc
struct D2QuestDataA3Q7Strc {
    bool bHasSpawnCoords; // Set when Dark Wanderer spawn coords are valid
    bool bQuestCompleted; // Initialized true in InitData via pA1Q2 cast (A1Q2::bQuestCompleted offset 1); tracks transition-actor quest completion latch
    bool bCoordsAdjusted; // Set after coords adjusted in GetDarkWandererSpawnCoords
    uint8_t field_0x3;
    D2CoordStrc tDarkWandererCoords; // Dark Wanderer spawn coordinates, copied to and from GetDarkWandererSpawnCoords's coord record
    bool bPortalsSpawned; // Set after portals spawned in TimerCallback
    bool bTimerStarted; // Set when portal timer started
    uint8_t field_0x0E;
    uint8_t field_0x0F;
    int32_t nDarkWandererGUID; // GUID of Dark Wanderer monster unit for portal spawning
};

#endif // D2_DEFINED_D2QuestDataA3Q7Strc
#ifndef D2_DEFINED_D2QuestDataA4Q1Strc
#define D2_DEFINED_D2QuestDataA4Q1Strc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestDataA4Q1Strc {
    int field_0x00; // unused/reserved
    POINT ptIzualDeath; // Izual death X coord (POINT.x)
    uint8_t bHasStep4; // Set when QUESTSTATE_Step0x04
    uint8_t bSpawnTimerAdded; // Guard against duplicate spawn timer
    uint8_t field_0x0E; // padding
    uint8_t bIzualTalked; // Set when talked to Izual NPC 0x196
    uint8_t bIzualLocationSet; // Set when Izual death coords recorded
    uint8_t bTalkedToTyrael; // Set on Tyrael msg 0x29E
    uint8_t bTalkedToIzualNpc; // Set on Izual NPC 0x196 msg 0x2A3
    uint8_t field_0x13; // padding
    struct D2UnitStrc * pIzualUnit; // struct D2UnitStrc* killed Izual unit
    int bCloseToIzual; // byte-accessed: a unit within distance 5 of pIzualUnit
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestDataA4Q1Strc
#ifndef D2_DEFINED_D2QuestDataA4Q2Strc
#define D2_DEFINED_D2QuestDataA4Q2Strc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestDataA4Q2Strc {
    uint8_t bTyraelTalked; // Set to 1 when Tyrael talked
    uint8_t bDiabloSpawnStarted; // Diablo spawn process started
    uint8_t bWaitingForDiabloSpawn; // Waiting for Diablo to appear
    uint8_t bDiabloKilled; // Diablo has been killed
    uint8_t bNeedLeaveServer; // Need to leave server
    uint8_t bDiabloDeathNotified; // Diablo death events fired
    uint8_t bWaitingForSealSpawn; // Waiting for seal spawn frame
    uint8_t field_0x07; // padding
    int nSealObjectGUID; // Object GUID for spawn position seal
    uint8_t abSealActivated[5]; // 5 seal activation flags
    uint8_t bDiabloSpawned; // Diablo monster has spawned
    uint8_t field_0x12; // padding
    uint8_t bAllSealsActivated; // All 5 seals activated - kills Chaos
    uint8_t bDiabloKilledBroadcast; // Kill broadcast done
    uint8_t bSaveFileSent; // Save file sent to client
    uint8_t field_0x16; // padding
    uint8_t field_0x17; // padding
    int nDiabloKillTick; // GetTickCount at Diablo death / frame counter
    int nPlayerCompletionCount; // Count of players who completed
    struct D2UnitStrc * pPlayerUnit; // Player unit for game end sequence
    POINT sInfectorCoords; // Infector seal boss spawn coords
    POINT sSeisCoords; // Grand Vizier/Seis seal boss spawn coords
    POINT sVisierCoords; // Lord de Seis/Visier seal boss spawn coords
    uint8_t * pDiabloRoom; // struct D2RoomStrc* room where Diablo died
    int nLastPortalObjectMode; // unused
    uint8_t bExpansionPortalCheck; // Expansion portal state check
    uint8_t bPortalSpawned; // Act 5 portal spawned
    uint8_t field_0x46; // padding
    uint8_t field_0x47; // padding
    int nSealBossKillCount; // Count of seal bosses killed (3 triggers chaos kill)
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestDataA4Q2Strc
#ifndef D2_DEFINED_D2QuestDataA4Q3Strc
#define D2_DEFINED_D2QuestDataA4Q3Strc
struct D2QuestDataA4Q3Strc {
    uint16_t nForgeStage; // Hellforge object stage: 0 untouched, 2 when the soulstone is placed, 3 when the 3rd hammer strike smashes it (OperateFuncHellforgeSmash)
    uint8_t bForgeQuestAccepted; // Cain talked - quest accepted
    uint8_t bDropActive; // Forge rune drop sequence active
    uint8_t bSetupUpdateFlag; // Unit setup update flag set
    uint8_t field_0x05; // padding
    uint8_t field_0x06; // padding
    uint8_t field_0x07; // padding
    int nGemQuality; // Gem quality level for drops (4->1)
    int nHammerStrikeCount; // Number of Hellforge Hammer strikes on the anvil; smash only fires on the 3rd (OperateFuncHellforgeSmash)
    int nHammerDropCount; // Count of Hfh items dropped/held
    int nItemsToDrop; // Items to drop per quality iteration
    int field_0x18; // reserved
    uint8_t bGotHammer; // Player has Mephisto soulstone
    uint8_t field_0x1D; // padding
    uint8_t field_0x1E; // padding
    uint8_t field_0x1F; // padding
};

#endif // D2_DEFINED_D2QuestDataA4Q3Strc
#ifndef D2_DEFINED_D2QuestDataA5Q1Strc
#define D2_DEFINED_D2QuestDataA5Q1Strc
struct D2QuestDataA5Q1Strc {
    struct D2MapAIStrc * pPresetDrlgFile; // Copied preset-object DRLG file (DRLGPRESET_CopyPresetObjects); see OnPresetObjectLoad map AI moved via TransferMapAI
    struct D2RoomStrc * pShenkRoom; // struct D2RoomStrc* room where Shenk died (read in CheckNearShenk, written via Callback_08)
    uint8_t bLarzukTalked; // Talked to Larzuk NPC 0x1FF msg 0x4E6D
    uint8_t field_0x09; // padding
    uint8_t field_0x0A; // padding
    uint8_t field_0x0B; // padding
    int field_0x0C; // reserved
    int nShenkMonsterGUID; // Shenk monster UnitGUID; FindUnitFromTable(UNIT_MONSTER) in OnPresetObjectLoad
    uint8_t field_0x14; // reserved
    uint8_t bShenkSpawned; // Set when Shenk preset/monster spawned (gates DRLG-map re-attach in OnPresetObjectLoad)
    uint8_t bRewardAccepted; // Larzuk reward accepted (msg 0x4E7A)
    uint8_t bDrlgMapTaken; // Guard: DRLG map already taken/attached to Shenk AI (OnPresetObjectLoad)
};

#endif // D2_DEFINED_D2QuestDataA5Q1Strc
#ifndef D2_DEFINED_D2QuestDataA5Q2Strc
#define D2_DEFINED_D2QuestDataA5Q2Strc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestDataA5Q2Strc {
    D2QuestGUIDStrc sQuestGUID;
    uint8_t bQualKehkActivated; // Set when quest accepted (gossip line 0x4e80 in Q32_Callback_11); cleared after reward claimed
    uint8_t field_0x85;
    uint8_t abGroupAllFreed[3]; // one per barricade group; GetRemainingPrisonersCount tests them
    uint8_t field_0x89;
    uint8_t field_0x8A;
    uint8_t field_0x8B;
    POINT aBarricadePos[3];
    int32_t nTotalPrisonersToFree; // Total prisoners across all groups
    int32_t nPrisonersKilledByMonsters; // Prisoners killed before rescue
    int32_t nPrisonersFreed; // Successfully freed prisoners
    int32_t anBarricadeGUIDs[15]; // 5 barricade GUIDs per group; FindBarricadeGroup walks it
    int32_t anBarricadePortalGUID[3]; // portal GUID per group; written by OnBarricadeDestroyed, returned by FindBarricadePortal when the group's flag is set
    uint8_t abBarricadePortalSpawned[3];
    uint8_t field_0xfb;
    int32_t anPrisonerTimerCount[3]; // per group; PrisonerTimerCallback increments it and at 5 sets the group's flag
    uint8_t abGroupWussiesKilled[3]; // set once the group's kill count reaches 5
    uint8_t abPrisonerArrivedAtPortal[3]; // set by PrisonerTimerCallback
    uint8_t abBarricadeGroupComplete[3]; // cleared by Objects_InitFn62, tested by OnBarricadeDestroyed
    uint8_t field_0x111;
    uint8_t field_0x112;
    uint8_t field_0x113;
    int32_t anWussieKillCount[3];
    int32_t anWussieMonsterGUIDs[15];
    int32_t nWussieMonsterCount; // Count of wussie monsters tracked
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestDataA5Q2Strc
#ifndef D2_DEFINED_D2QuestDataA5Q3Strc
#define D2_DEFINED_D2QuestDataA5Q3Strc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestDataA5Q3Strc {
    D2QuestGUIDStrc sQuestGUID;
    int32_t nAnyaState; // 0=not started, 1=found, 2=complete
    int32_t nAnyaStateExtra; // Set to 1 on cleanup if 0
    int32_t nTransformStep;
    uint8_t bAnyaTransformed; // Set when transform begins
    uint8_t bFrozenAnyaSpawned; // Frozen Anya monster created
    uint8_t bNihlathakSpawned; // Set to 1 after Frozenstein guard monster (classId 0x202) spawned from preset
    uint8_t bAnyaMonsterAlive; // Anya NPC monster spawned
    int32_t nFrozenAnyaGUID; // GUID of frozen Anya object
    int32_t nAnyaMonsterGUID; // GUID of Anya NPC monster
    int32_t nAnyaCorpseGUID; // GUID of thawed Anya
    int32_t nNihlathakGUID; // UnitGUID of the spawned Frozenstein guard monster
    uint8_t bFrozenAnyaSpawning; // Guard: frozen Anya object (0x22e) creation started; prevents double-spawn
    uint8_t field_0xa5;
    uint8_t field_0xa6;
    uint8_t field_0xa7;
    int32_t nFrozenAnyaObjectGUID; // UnitGUID returned by CreateUnit for the frozen-Anya ice-block object (0x22e)
    uint8_t bMalachaiTalked; // Malah NPC dialog triggered
    uint8_t bAnyaReachable; // Non-Harrogath level reached
    uint8_t bAnyaCanRun; // Walk ticks > 5 or reachable
    uint8_t bAnyaInTown; // Set when rescued Anya NPC reaches Harrogath town (IsAnyaInTown)
    uint8_t field_0xB0;
    uint8_t bAnyaPositionStored; // Stored Anya coords for portal
    uint8_t bPortalSpawned; // Town portal spawned near Anya
    uint8_t field_0xB3;
    int32_t nPortalGUID; // GUID of portal object
    int32_t nPortalSpawnX; // X coord for town-portal spawned near Anya (SpawnPortalNearAnya)
    int32_t nPortalSpawnY; // Y coord for town-portal spawned near Anya
    int32_t nAnyaPortalGUID;
    POINT sAnyaPosition; // Stored Anya XY coords
    int32_t field_0xCC;
    int32_t field_0xD0;
    int32_t field_0xD4;
    int32_t nIceItemCount; // Number of ice items collected
    int32_t nWalkTickCount; // Anya walk timer counter
    uint8_t bAnyaPositionValid; // Position stored successfully
    uint8_t bObjectPresetLoaded; // Preset object found for spawn
    uint8_t bScrollOfResistanceFound; // Set when a party member holds the Scroll of Resistance quest item (CheckPlayerHasScrollOfResistance)
    uint8_t bFrozenAnyaDespawned; // Set to 1 by OnFrozenAnyaKilled after frozen-Anya placeholder monster is killed/despawned on reward
    int32_t nPresetObjectGUID; // Preset object GUID for spawn
    int32_t nPresetObjectX;
    int32_t nPresetObjectY;
    int32_t nTransformX; // Transform Anya spawn X
    int32_t nTransformY; // Transform Anya spawn Y
    int32_t nAnyaStartObjectGUID;
    int32_t nPresetObjectUnit; // Unit pointer for preset obj
    uint8_t bTransformComplete; // Transform animation done
    uint8_t bIceScrollCollected; // Ice scroll quest item found
    uint8_t bScrollOfResistanceUsed; // Resistance scroll used
    uint8_t field_0x103;
    struct D2MapAIStrc * pDrlgMap; // DS1 map file reference map AI moved via TransferMapAI
    struct D2MapAIStrc * pAnyaRescuedDrlgMap; // DS1 map reference for rescued-Anya escort path (OnPresetObjectLoad2) map AI moved via TransferMapAI
    uint8_t bDrlgMapTaken; // DS1 map transferred to AI
    uint8_t bAnyaRescuedMapTaken; // Set when DRLG map transferred to rescued-Anya monster AI (Load2 counterpart to bDrlgMapTaken)
    uint8_t field_0x10E;
    uint8_t field_0x10F;
    int32_t nNihlathakObjectGUID;
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestDataA5Q3Strc
#ifndef D2_DEFINED_D2QuestDataA5Q4Strc
#define D2_DEFINED_D2QuestDataA5Q4Strc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestDataA5Q4Strc {
    D2QuestGUIDStrc sQuestGUID;
    uint8_t field_0x84;
    uint8_t bNihlathakSpeakTimerAdded; // Timer for Nihlathak speech added
    uint8_t bAcceptedQuest; // Player accepted quest
    uint8_t bNotifiedCompletion; // Completion notification sent
    uint8_t bPortalSpawned; // Portal to Nihlathaks Temple spawned
    uint8_t bWaypointNotActivated; // Set when the player lacks the Halls of Pain waypoint; the Nihlathak temple portal is spawned while set
    uint8_t field_0x8A;
    uint8_t field_0x8B;
    uint8_t * pRoomTarget; // Room where Nihlathak was killed
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestDataA5Q4Strc
#ifndef D2_DEFINED_D2QuestDataA5Q5Strc
#define D2_DEFINED_D2QuestDataA5Q5Strc
struct D2QuestDataA5Q5Strc {
    uint8_t bAncientsDefeated; // Set to 1 when all ancients killed
    uint8_t bQualKehkTalked; // Talked to Qual-Kehk
    uint8_t field_0x02; // padding
    uint8_t field_0x03; // padding
    uint8_t bResetTimerAdded; // Guard for ResetAncientsStatues timer
    uint8_t field_0x05; // padding
    uint8_t field_0x06; // padding
    uint8_t field_0x07; // padding
    int field_0x08; // reserved
    int nResurrectionCount; // Ancient resurrection count (>0 triggers arena reset)
    uint8_t bAncientsActive; // Ancients fight is active
    uint8_t bAncientsFightStarted; // Ancients fight has started
    uint8_t field_0x12; // padding
    uint8_t field_0x13; // padding
    int anStatueObjectGUID[3]; // Object GUIDs for 3 ancient statues (Madawc/Talic/Korlic)
    int anAncientMonsterGUID[3]; // Monster GUIDs for 3 spawned ancients
    uint8_t abAncientSpawned[3]; // Flags: ancient[i] has been spawned
    uint8_t field_0x2F; // padding
    int anStatueMode[3]; // Statue animation modes (2=normal, 3=activating, 4=spawned)
    uint8_t abAncientDead[3]; // Flags: ancient[i] killed (Madawc/Korlic/Talic)
    uint8_t field_0x3F; // padding
    int nSpawnedAncientCount; // Count of ancients spawned (0-3)
    int nAncientsAlive; // Count of living ancients (decremented on kill)
    uint8_t bAncientsSpawned; // All ancients have spawned
    uint8_t field_0x49; // padding
    uint8_t bQuestCompleted; // Set on load when Completed or FinishedInPreviousGame; gates Worldstone Keep portal animation (Objects_InitFn73)
    uint8_t field_0x4B; // padding
    int nAltarObjectMode; // reserved
    int nAltarGUID; // reserved
    int nPlayersOnSummit; // Count of living players currently on Arreat Summit; zeroed then re-counted by ResurrectAncients to decide arena reset
    uint8_t bSummitDoorInitialized; // reserved
    uint8_t field_0x59;
    uint8_t field_0x5a;
    uint8_t field_0x5b;
    int nSummitDoorGUID; // reserved
    int nSummitDoorObjectMode; // reserved
};

#endif // D2_DEFINED_D2QuestDataA5Q5Strc
#ifndef D2_DEFINED_D2QuestDataA5Q6Strc
#define D2_DEFINED_D2QuestDataA5Q6Strc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestDataA5Q6Strc {
    D2QuestGUIDStrc sQuestGUID;
    uint8_t field_0x84;
    uint8_t field_0x85;
    uint8_t bAcceptedQuest; // Set when quest accepted/Tyrael talked (IsBaalAlive checks this to gate Worldstone descent)
    uint8_t field_0x87;
    int32_t nPlayersInWorldstone; // Count of players in Worldstone Chamber
    uint8_t * pRoomTarget; // Room where Baal was killed
    uint8_t bAnyaTransformed; // Set when Anya-rescue prerequisite completes (SequenceFilter/Q36_Callback_13); gates Ancients-statue gossip and in-progress restore
    uint8_t field_0x91;
    uint8_t field_0x92;
    uint8_t field_0x93;
    int32_t nBaalPortalObjectMode; // Initialized to 1
    uint8_t bCreatedTentacle; // Baal tentacle object spawned
    uint8_t field_0x99;
    uint8_t field_0x9A;
    uint8_t field_0x9B;
    int32_t nLastPortalObjectMode; // Initialized to 1
    uint8_t bZooInitialized;
    uint8_t field_0xa1;
    uint8_t field_0xa2;
    uint8_t field_0xa3;
    int32_t nZooMonsterId; // MonStats row rolled by InitFuncZoo; sent as the uint16 payload in 0x50 QuestSpecial packet (sSendQuestSpecialPacket)
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestDataA5Q6Strc
#ifndef D2_DEFINED_D2QuestDataCallbacksStrc
#define D2_DEFINED_D2QuestDataCallbacksStrc
struct D2QuestDataCallbacksStrc {
    QUESTCALLBACKFN fpQuestStateHandler[15];
};

#endif // D2_DEFINED_D2QuestDataCallbacksStrc
#ifndef D2_DEFINED_D2QuestSpecificDataUnion
#define D2_DEFINED_D2QuestSpecificDataUnion
union D2QuestSpecificDataUnion {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct D2QuestDataA1Q1Strc * pA1Q1;
    struct D2QuestDataA1Q2Strc * pA1Q2;
    struct D2QuestDataA1Q3Strc * pA1Q3;
    struct D2QuestDataA1Q4Strc * pA1Q4;
    struct D2QuestDataA1Q5Strc * pA1Q5;
    struct D2QuestDataA1Q6Strc * pA1Q6;
    struct D2QuestDataA2Q0Strc * pA2Q0;
    struct D2QuestDataA2Q1Strc * pA2Q1;
    struct D2QuestDataA2Q2Strc * pA2Q2;
    struct D2QuestDataA2Q3Strc * pA2Q3;
    struct D2QuestDataA2Q4Strc * pA2Q4;
    struct D2QuestDataA2Q5Strc * pA2Q5;
    struct D2QuestDataA2Q6Strc * pA2Q6;
    struct D2QuestDataA2Q7Strc * pA2Q7;
    struct D2QuestDataA2Q8Strc * pA2Q8;
    struct D2QuestDataA3Q0Strc * pA3Q0;
    struct D2QuestDataA3Q1Strc * pA3Q1;
    struct D2QuestDataA3Q2Strc * pA3Q2;
    struct D2QuestDataA3Q3Strc * pA3Q3;
    struct D2QuestDataA3Q4Strc * pA3Q4;
    struct D2QuestDataA3Q5Strc * pA3Q5;
    struct D2QuestDataA3Q6Strc * pA3Q6;
    struct D2QuestDataA3Q7Strc * pA3Q7;
    struct D2QuestDataA4Q1Strc * pA4Q1;
    struct D2QuestDataA4Q2Strc * pA4Q2;
    struct D2QuestDataA4Q3Strc * pA4Q3;
    struct D2QuestDataA5Q1Strc * pA5Q1;
    struct D2QuestDataA5Q2Strc * pA5Q2;
    struct D2QuestDataA5Q3Strc * pA5Q3;
    struct D2QuestDataA5Q4Strc * pA5Q4;
    struct D2QuestDataA5Q5Strc * pA5Q5;
    struct D2QuestDataA5Q6Strc * pA5Q6;
    struct D2QuestDataStrc * pA1Q0; // added: missing quest union member (assigned =0 in code)
    struct D2QuestDataStrc * pA4Q0; // added: missing quest union member (assigned =0 in code)
    struct D2QuestDataStrc * pA4Q4; // added: missing quest union member (assigned =0 in code)
};

#endif // D2_DEFINED_D2QuestSpecificDataUnion
#ifndef D2_DEFINED_D2QuestDataStrc
#define D2_DEFINED_D2QuestDataStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestDataStrc {
    eD2QuestsInternal nQuestNoInternal;
    struct SGAMEDATA * pGame;
    uint8_t nAct;
    uint8_t bIsNotIntroduction;
    uint8_t bIsActive;
    uint8_t nStateFlagPrev;
    uint8_t nStateFlag;
    uint8_t nInitNo;
    uint8_t field_0xe;
    uint8_t field_0xf;
    eD2Quests nSequenceQuestId;
    uint8_t nQuestPacketFlags; // Byte copied into the 0x5D quest-state packet; only ever written/read as a byte
    uint8_t pad_0x15[3];
    D2QuestSpecificDataUnion pQuestSpecificData; // Each quest has its own substructure here
    D2QuestGUIDStrc sQuestGUID;
    D2QuestDataCallbacksStrc sStateFunctions;
    struct D2NPCMessageTableStrc * pNpcMessages;
    eD2Quests nQuestIdReal;
    eD2Quests nSubQuestId;
    bool (__fastcall *fpStatusFilter)(struct D2QuestDataStrc *, struct D2UnitStrc *, struct D2BitBufferStrc *, struct D2BitBufferStrc *, BYTE *);
    bool (__fastcall *fpActiveFilter)(struct D2QuestDataStrc *, int32_t, struct D2UnitStrc *, struct D2BitBufferStrc *, struct D2UnitStrc *);
    bool (__fastcall *fpSequenceFilter)(struct D2QuestDataStrc *);
    struct D2QuestDataStrc * pPrev;
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestDataStrc