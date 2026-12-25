#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2ClientStrc;
struct D2SCmdPresetTalkMessageListStrc;
struct D2SCmdWelcomeBackStrc;
struct D2InventoryStrc;
struct D2MapAIStrc;
struct D2ObjectInitFnArg;
struct D2ObjectOperateFnArg;
struct D2QuestDataA1Q5Strc;
struct D2QuestDataStrc;
struct D2QuestGUIDStrc;
struct D2RoomStrc;
struct D2SeedStrc;
struct D2UnitDataPlayerInteractedNPCStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2ItemQuality;
typedef uint32_t eD2LevelId;
typedef uint32_t eD2QuestState;
typedef uint32_t eD2Quests;
typedef uint8_t eAct;
#ifndef D2_DEFINED_FN_QUESTUPDATE
#define D2_DEFINED_FN_QUESTUPDATE
typedef uint8_t (__fastcall *QUESTUPDATE)(::SGAMEDATA * pGame, struct D2QuestDataStrc * pQuestData);
#endif
#ifndef D2_DEFINED_FN_fpExecuteOnUnitFunction
#define D2_DEFINED_FN_fpExecuteOnUnitFunction
typedef BOOL (__fastcall *fpExecuteOnUnitFunction)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
#endif

#ifndef D2_DEFINED_QUESTCALLBACKFN
#define D2_DEFINED_QUESTCALLBACKFN
typedef void (__fastcall *QUESTCALLBACKFN)(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);

#endif // D2_DEFINED_QUESTCALLBACKFN
#ifndef D2_DEFINED_D2SCmdQuestEventTriggerStrc
#define D2_DEFINED_D2SCmdQuestEventTriggerStrc
struct D2SCmdQuestEventTriggerStrc {
    operator uint16_t() const { return *reinterpret_cast<const uint16_t*>(this); }

    uint8_t nPacketId;
    uint8_t nEventType;
};

#endif // D2_DEFINED_D2SCmdQuestEventTriggerStrc
#ifndef D2_DEFINED_D2NPCMessageStrc
#define D2_DEFINED_D2NPCMessageStrc
struct D2NPCMessageStrc {
    int nMonStatsId;
    short nStringIndex;
    short nPad;
    int32_t bMenu;
};

#endif // D2_DEFINED_D2NPCMessageStrc
#ifndef D2_DEFINED_D2QuestArgStrcUnion1
#define D2_DEFINED_D2QuestArgStrcUnion1
struct D2QuestArgStrcUnion1 {
    struct D2SCmdPresetTalkMessageListStrc * pTextControl;
    int nIndex;
};

#endif // D2_DEFINED_D2QuestArgStrcUnion1
#ifndef D2_DEFINED_D2QuestArgStrcUnion2
#define D2_DEFINED_D2QuestArgStrcUnion2
struct D2QuestArgStrcUnion2 {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    short nNPCNo;
    uint8_t field_0x2;
    uint8_t field_0x3;
    uint16_t nMessageIndex;
    uint8_t field_0x6;
    uint8_t field_0x7;
};

#endif // D2_DEFINED_D2QuestArgStrcUnion2
#ifndef D2_DEFINED_D2QuestArgStrcUnion3
#define D2_DEFINED_D2QuestArgStrcUnion3
struct D2QuestArgStrcUnion3 {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    int nOldLevel;
    int nNewLevel;
};

#endif // D2_DEFINED_D2QuestArgStrcUnion3
#ifndef D2_DEFINED_D2QuestInitDataExtended
#define D2_DEFINED_D2QuestInitDataExtended
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestInitDataExtended {
    void (__fastcall *fpQuestInit)(struct D2QuestDataStrc *);
    uint8_t nAct; // read as a byte
    uint8_t _pad05[3];
    int field2_0x8;
    uint8_t bNoSetState; // read as a byte
    uint8_t _pad0D[3];
    eD2QuestsInternal nQuestNoInternal;
    eD2Quests nQuestIdReal;
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestInitDataExtended
#ifndef D2_DEFINED_D2QuestTimerStrc
#define D2_DEFINED_D2QuestTimerStrc
struct D2QuestTimerStrc {
    uint8_t (__fastcall *pfUpdate)(::SGAMEDATA *, struct D2QuestDataStrc *);
    struct D2QuestDataStrc * pQuest;
    int dwTicks;
    int dwTimeout;
    struct D2QuestTimerStrc * pNext;
};

#endif // D2_DEFINED_D2QuestTimerStrc
#ifndef D2_DEFINED_D2UnitQuestDataListStrc
#define D2_DEFINED_D2UnitQuestDataListStrc
struct D2UnitQuestDataListStrc {
    struct D2QuestDataStrc * pQuestData;
    struct D2UnitQuestDataListStrc * pNext;
};

#endif // D2_DEFINED_D2UnitQuestDataListStrc
union D2QuestJoinFrameSlotUnion {
    struct SGAMEDATA * pGameSaved; // pGame kept across the join handlers
    D2SCmdQuestEventTriggerStrc sPacket0x89; // the 0x89 packet built in the same slot at the end
};

#ifndef D2_DEFINED_uD2QuestArgStrcUnion
#define D2_DEFINED_uD2QuestArgStrcUnion
union uD2QuestArgStrcUnion {
    D2QuestArgStrcUnion1 sNpcActivate;
    D2QuestArgStrcUnion2 sNpcMessage;
    D2QuestArgStrcUnion3 sLevelChange;
    struct { int32_t nNpcClassId; int32_t nMessageIndex; } sNpcGossip;
};

#endif // D2_DEFINED_uD2QuestArgStrcUnion
#ifndef D2_DEFINED_D2QuestArgStrc
#define D2_DEFINED_D2QuestArgStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestArgStrc {
    struct SGAMEDATA * pGame;
    int nEvent;
    struct D2UnitStrc * pTarget;
    struct D2UnitStrc * pPlayer;
    int field4_0x10;
    uD2QuestArgStrcUnion sQuestArgs;
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestArgStrc
// =============================================================================
// Global data (co-located with struct definitions)
// =============================================================================

namespace D2Game::Quests::QUESTS {

extern D2QuestInitDataExtended aQuestInitDataExtended[37];

struct D2BitBufferStrc * __fastcall GetQuestBitBuffer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
struct D2UnitDataPlayerInteractedNPCStrc * __fastcall GetPlayerInteractedNpcs(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall FreeQuestDataList(::SGAMEDATA * pGame, struct D2UnitQuestDataListStrc * pQuestDataList);
struct D2QuestDataStrc * __fastcall GetQuestDataByQuestNoInternal(::SGAMEDATA * pGame, eD2QuestsInternal eQuestNoInternal);
int * __fastcall FindNodeByGuid(intptr_t pQuestGUID, int nGuid);
BOOL __fastcall AttachToUnitByQuestId(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2QuestsInternal nQuestNoInternal);
void __fastcall AddGossipMessageOnMonster(struct D2QuestDataStrc * pQuestData, struct D2SCmdPresetTalkMessageListStrc * sTextMessage, int32_t nMonStatsId, int32_t nMessageIndexMaybe);
void __fastcall FreeQuestControl(::SGAMEDATA * pGame);
struct D2SeedStrc * __fastcall GetQuestControlSeed(::SGAMEDATA * pGame);
void __fastcall OnMonsterKilled(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pKiller);
void __fastcall OnPlayerEnteredArea(::SGAMEDATA * pGame, int32_t ePreviousLevelId, int32_t eEnteredLevelId, struct D2UnitStrc * pUnit);
void __fastcall OnPlayerDisconnect(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer);
void __fastcall OnUnitInteraction(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pUnit);
void __fastcall OnNpcInteraction(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnitStrc, struct D2UnitStrc * pUnit, struct D2SCmdPresetTalkMessageListStrc * pGSPacketSrv0x27_Text);
void __fastcall OnNpcDeactivate(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pTarget);
void __fastcall OnItemPickedUp(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pUnit);
void __fastcall OnItemDropped(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pUnit);
void __fastcall OnItemEvent(::SGAMEDATA * pGame, struct D2UnitStrc * pTarget);
// Advances the quest tick counter and fires/reschedules/frees expired quest timers in pQuestControl->pTimer.
void __fastcall ProcessQuestTimers(::SGAMEDATA * pGame);
void __fastcall AddQuestTimer(struct D2QuestDataStrc * pQuestData, QUESTUPDATE fpQuestUpdate, int32_t nTimeout);
void __fastcall GetQuestLogDisplayState(struct D2QuestDataStrc * pQuestData, uint8_t * pQuestData2, struct D2BitBufferStrc * pBitBuffer);
void __fastcall DebugPrint(::SGAMEDATA * pGame, char * szMessage, char * szFile, int32_t nLine);
void __fastcall RemoveQuestItemFromPlayer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t dwItemCode);
void __fastcall SendQuestUpdateToPlayer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nInternalQuestNo);
void __fastcall SetStateAndBroadcast(struct D2QuestDataStrc * pQuestData, int nPrevStateFlag, struct D2UnitStrc * pUnit, ::fpExecuteOnUnitFunction fpFunction, uint8_t bExecute);
void __fastcall SetStateFlag(struct D2QuestDataStrc * pQuestData, int32_t nState, char * szSourceFile, uint32_t nSourceLine);
void __fastcall OnNpcGossip(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, uint32_t nNpcGUID, uint16_t nGossipIndex);
int32_t __stdcall GetQuestSpecificDataPtr(::SGAMEDATA * pGame);
uint32_t __stdcall CheckIntroductionFlagByInternalQuestId(::SGAMEDATA * pGame, eD2QuestsInternal nQuestNoInternal);
void __fastcall SendGameQuestRecordPrepare(::SGAMEDATA * pGame, struct D2ClientStrc * pClient);
uint32_t __fastcall NpcWantsInteract(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pNpcUnit);
// Sets a quest record state in the game quest tracking system. Validates quest control pointer and updates the quest state via the quest record interface.
void __fastcall SetQuestRecordState(::SGAMEDATA * pGame, eD2Quests eQuest, eD2QuestState eState);
int __fastcall GetQuestRecordState(::SGAMEDATA * pGame, eD2Quests eQuestId, int32_t nUnused);
void __fastcall DispatchMonsterCreateToA2Q4(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, int32_t nMonsterClassId);
// Finds the QUESTINT_SistersToTheSlaughter entry in pGame's quest list (pPrev chain) and returns GetQuestSpecificFlag for it; halts when there is none.
uint32_t __fastcall GetSistersToTheSlaughterSpecificFlag(::SGAMEDATA * pGame);
void __fastcall HandleClientQuestMessage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD dwItemGUID);
void __fastcall InitFuncJerhynPosition(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncJerhynPosition2(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncTaintedSunAltar(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncMalus(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncCainGibbet(struct D2ObjectInitFnArg * pInitArg);
void __fastcall DispatchObjectEvent(::SGAMEDATA * pGame, struct D2UnitStrc * pObject);
void __fastcall InitFuncLamEsenTome(struct D2ObjectInitFnArg * pInitArg);
void __fastcall CheckGoldenBirdDrop(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall OnGoldenBirdCouncilKilled(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit);
void __fastcall IntroNPCFillInPacketWithIntroNpcIdsInAct(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eAct nActNo);
uint32_t __fastcall HasItemWithBitfield1Flag0x02(struct D2UnitStrc * pUnit);
void __fastcall AddPlayerToList(struct D2QuestGUIDStrc * pQuestGUID, int32_t nPlayerGUID);
BOOL __fastcall RemovePlayerFromList(struct D2QuestGUIDStrc * pQuestGUID, int32_t nPlayerGUID);
// Returns 1 if iValue is one of the first nPlayerCount entries of pQuestGUID->aPlayerGUID, else 0.
BOOL __fastcall SearchForValueInIntArray32(struct D2QuestGUIDStrc * pQuestGUID, int32_t iValue);
BOOL __fastcall HasPlayerParticipated(struct D2QuestDataStrc * pQuestData, int32_t nPlayerGUID);
int __fastcall GetPlayerCount(intptr_t pQuestGUID);
void __fastcall SetPlayerCountToZero(struct D2QuestGUIDStrc * pQuestGUID);
void __fastcall RemovePlayerFromQuest(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall FindSpawnableLocation(struct D2RoomStrc * pRoom, POINT * pPoint, uint32_t nScanRadius, int32_t neCollisionFlags, struct D2RoomStrc * * pRoomsNear, int32_t nMaxTries, int32_t nSearchIterations);
void __fastcall RemoveItemFromRoomAndDelete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall SetRewardAndFinishFlags(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall SendQuestInfoToUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall SetSuccessFinishStates(::SGAMEDATA * pGame, struct D2QuestGUIDStrc * pQuestGUID, eD2Quests eQuestId, int32_t nSoundId);
void __fastcall SendNpcInfoPacket(struct D2UnitStrc * pUnit, struct D2UnitStrc * pNpcUnit, short wNpcClassId);
BOOL __fastcall SendQuestInfoAndEventTrigger(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall NotifyPlayersAboutEvent(::SGAMEDATA * pGame, uint8_t nEventId);
void __fastcall SendNpcGossipPacket(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
BOOL __fastcall IsPortalFromDuriel(::SGAMEDATA * pGame, POINT * pPoint, eD2LevelId eLevelId, struct D2RoomStrc * * ppRoom);
BOOL __fastcall OpenQuestChest(struct D2ObjectOperateFnArg * pOperation);
void __fastcall SendQuestState(struct D2UnitStrc * pUnit, int32_t nQuestId);
void __fastcall SendQuestStatePacket(struct D2UnitStrc * pUnit, int bQuestId, uint8_t bReasoned);
void __fastcall NoOpQuestArgs(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs, uint32_t nUnused);
struct D2UnitStrc * __fastcall SpawnMonsterNearCoords(::SGAMEDATA * pGame, int32_t nSpawnX, int32_t nSpawnY, struct D2RoomStrc * pRoom, int32_t bSetResurrectFlag, uint32_t nMonstatClassId);
void __fastcall OnUniqueMonsterSpawned(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
uint32_t __fastcall CheckSpecialLevelCondition(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2LevelId eSourceLevelId, eD2LevelId eDestLevelId);
struct D2UnitStrc * __fastcall SpawnSuperUniqueAtPoint(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, POINT * pPoint, int32_t nType, int32_t nSuperUnique);
void __fastcall DispatchPresetObjectLoad(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2MapAIStrc * pMapAI);
void __fastcall AttachToUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom, BOOL bExpectedResult);
void __fastcall AllocQuestControl(::SGAMEDATA * pGame);
void __fastcall RemoveQuestTimer(struct D2QuestDataStrc * pQuestData, QUESTUPDATE pQuestUpdate);
void __fastcall RefreshQuestDataForUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall OnPlayerJoinGame(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nExperienceFrame);
struct D2UnitStrc * __fastcall ItemRewardItemInInventory(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t szRewardCode, int32_t nRewardLevel, eD2ItemQuality eQuality, BOOL bMustDrop);
void __fastcall ProcessActTransition(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pMonster, int32_t nDestinationAct, int32_t nUnused);
void __fastcall HellPortalActChange(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2LevelId nLevelId, struct D2UnitStrc * pObject);
BOOL __fastcall CheckNearbyPrisoners(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnitFallback);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
void __fastcall PlaceJerhyn(struct D2QuestDataStrc * pQuestData, struct D2ObjectInitFnArg * pObjectInitArg);
void __fastcall PlaceGuardInFrontOfJerhyn(struct D2QuestDataStrc * pQuestData, struct D2ObjectInitFnArg * pObjectInitArg);
BYTE __fastcall CheckJerhynShouldBlock(::SGAMEDATA * pGame);
BOOL __fastcall ShouldBlockJerhyn(::SGAMEDATA * pGame);
void __fastcall JerhynNpcAILogic(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, BOOL * pbRunDefaultAi, BOOL * pbDelayNextMove);
BOOL __fastcall OperateFuncA4Q2DiabloSealCreateGlow1(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncA4Q2DiabloSealCreateGlow2(struct D2ObjectOperateFnArg * pOperation);
BOOL __fastcall OperateFuncA4Q2DiabloSealCreateGlow3(struct D2ObjectOperateFnArg * pOperation);
// 12 internal functions (defined in .cpp)

} // namespace D2Game::Quests::QUESTS