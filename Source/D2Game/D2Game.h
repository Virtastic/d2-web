// Public interface of D2Game: the functions, globals and types the other modules use.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Headers/D2MaxPlayers.h"

// Forward declarations
struct D2AiGeneralStrc;
struct D2AiParamStrc;
struct D2BitBufferStrc;
struct D2ControlStrc;
struct D2DamageStrc;
struct D2DynamicPathStrc;
struct D2EventEntryStrc;
struct D2SCmdPresetTalkMessageListStrc;
struct D2InactiveItemRecordStrc;
struct D2InactiveMonsterRecordStrc;
struct D2InactiveUnitRecordStrc;
struct D2InventoryStrc;
struct D2LinkNodeStrc;
struct D2LowQualityItemsTxt;
struct D2MapAIStrc;
struct D2MercForHire;
struct D2ModeChangeStrc;
struct D2MonsterAiCmdStrc;
struct D2MonsterAiSubStrc;
struct D2MonsterDataMinionList;
struct D2MonsterPathParamStrc;
struct D2MonsterRegionFieldSubStrc;
struct D2NPCMessageStrc;
struct D2NPCMessageTableStrc;
struct D2NodeUnkownStrc;
struct D2NpcPlayerInteractionStrc;
struct D2NpcProxyInventoryStrc;
struct D2NpcTradeItemStrc;
struct D2NpcTradeStateStrc;
struct D2ObjectModeArg;
struct D2ObjectsTxt;
struct D2ParsedTreasureClassEntriesStrc;
struct D2PathPosStrc;
struct D2PetDataStrc;
struct D2PetListStrc;
struct D2PetStrc;
struct D2QuestArgStrc;
struct D2QuestArgStrcUnion1;
struct D2QuestArgStrcUnion2;
struct D2QuestArgStrcUnion3;
struct D2QuestDataA1Q1Strc;
struct D2QuestDataA1Q2Strc;
struct D2QuestDataA1Q3Strc;
struct D2QuestDataA1Q4Strc;
struct D2QuestDataA1Q4SubStrc;
struct D2QuestDataA1Q5Strc;
struct D2QuestDataA1Q6Strc;
struct D2QuestDataA2Q0Strc;
struct D2QuestDataA2Q1Strc;
struct D2QuestDataA2Q2Strc;
struct D2QuestDataA2Q3Strc;
struct D2QuestDataA2Q4Strc;
struct D2QuestDataA2Q5Strc;
struct D2QuestDataA2Q6Strc;
struct D2QuestDataA2Q7Strc;
struct D2QuestDataA2Q8Strc;
struct D2QuestDataA3Q0Strc;
struct D2QuestDataA3Q1Strc;
struct D2QuestDataA3Q2Strc;
struct D2QuestDataA3Q3Strc;
struct D2QuestDataA3Q4Strc;
struct D2QuestDataA3Q5Strc;
struct D2QuestDataA3Q6Strc;
struct D2QuestDataA3Q7Strc;
struct D2QuestDataA4Q1Strc;
struct D2QuestDataA4Q2Strc;
struct D2QuestDataA4Q3Strc;
struct D2QuestDataA5Q1Strc;
struct D2QuestDataA5Q2Strc;
struct D2QuestDataA5Q3Strc;
struct D2QuestDataA5Q4Strc;
struct D2QuestDataA5Q5Strc;
struct D2QuestDataA5Q6Strc;
struct D2QuestDataCallbacksStrc;
struct D2QuestDataStrc;
struct D2QuestGUIDStrc;
union D2QuestSpecificDataUnion;
struct D2RareAffixTxt;
struct D2RoomCoordListStrc;
struct D2RoomStrc;
struct D2SUnitMsg23Strc;
struct D2SUnitMsg99Strc;
struct D2SUnitMsg9AStrc;
struct D2SUnitMsg9EStrc;
struct D2SUnitMsgA1Strc;
struct D2SUnitMsgA3Strc;
struct D2SUnitMsgA4Strc;
struct D2SUnitMsgA5Strc;
struct D2SUnitMsgABStrc;
union D2SUnitMsgArgsUnion;
struct D2SUnitProxyStrc_Line0x85;
struct D2SkillsTxt;
struct D2StatListExStrc;
struct D2TimerListStrc;
struct D2TimerStrc;
struct D2TradeItemUidPairStrc;
struct D2UnitStrc;
struct SGAMEDATA;
union uD2QuestArgStrcUnion;

#ifndef D2_DEFINED_FN_Draw
#define D2_DEFINED_FN_Draw
typedef BOOL (__fastcall *Draw)(struct D2ControlStrc * pControl);
#endif
#ifndef D2_DEFINED_FN_fpBaalWaveFunction
#define D2_DEFINED_FN_fpBaalWaveFunction
typedef BOOL (__fastcall *fpBaalWaveFunction)(::SGAMEDATA * pGame, struct D2UnitStrc * pAttacker, struct D2UnitStrc * pTarget, int nSkillLvl, uint32_t nCallbackArg);
#endif
#ifndef D2_DEFINED_FN_fpExecuteOnUnitFunction
#define D2_DEFINED_FN_fpExecuteOnUnitFunction
typedef BOOL (__fastcall *fpExecuteOnUnitFunction)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
#endif
#ifndef D2_DEFINED_FN_fpUnitTest
#define D2_DEFINED_FN_fpUnitTest
typedef int (__fastcall *fpUnitTest)(struct D2UnitStrc *, struct D2UnitStrc *);
#endif

#ifndef D2_DEFINED_D2AiGeneralStrc
#define D2_DEFINED_D2AiGeneralStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2AiGeneralStrc {
    int nFunctionId;
    void (__fastcall *fpFunction)(::SGAMEDATA *, struct D2UnitStrc *, struct D2AiParamStrc *);
    int nAiFlags;
    int nOwnerGUID;
    eD2UnitType eOwnerType;
    int nArgs[3];
    struct D2MonsterAiCmdStrc * pCmdCurrent;
    struct D2MonsterAiCmdStrc * pCmdLast;
    struct SGAMEDATA * pGame;
    int nOwnerGUIDEx;
    eD2UnitType eOwnerTypeEx;
    struct D2MonsterDataMinionList * pMinionList;
    struct D2MapAIStrc * pMapAi;
    int nMinionSpawnClassId;
}; D2_PACKED_END
#endif // D2_DEFINED_D2AiGeneralStrc
#ifndef D2_DEFINED_D2AiListStrc
#define D2_DEFINED_D2AiListStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2AiListStrc {
    D2AITypes eAIType;
    void (__fastcall *fpInit)(::SGAMEDATA *, struct D2UnitStrc *, struct D2AiParamStrc *);
    void (__fastcall *fpMain)(::SGAMEDATA *, struct D2UnitStrc *, struct D2AiParamStrc *);
    void (__fastcall *fpSecondary)(::SGAMEDATA *, struct D2UnitStrc *, struct D2AiParamStrc *);
}; D2_PACKED_END
#endif // D2_DEFINED_D2AiListStrc
#ifndef D2_DEFINED_D2ArenaTxt
#define D2_DEFINED_D2ArenaTxt
struct D2ArenaTxt {
    int dwSuicide;
    int dwPlayerKill;
    int dwPlayerKillPercent;
    int dwMonsterKill;
    int dwPlayerDeath;
    int dwPlayerDeathPercent;
    int dwMonsterDeath;
};
#endif // D2_DEFINED_D2ArenaTxt
#ifndef D2_DEFINED_D2BaalFxSpiritSpawnStrc
#define D2_DEFINED_D2BaalFxSpiritSpawnStrc
struct D2BaalFxSpiritSpawnStrc {
    int nFrameThreshold;
    int nSpawnInterval; // spawn a spirit when frame % nSpawnInterval == 0
    int bSpawnSpirit;
};
#endif // D2_DEFINED_D2BaalFxSpiritSpawnStrc
#ifndef D2_DEFINED_D2BNetSystemInfoStrc
#define D2_DEFINED_D2BNetSystemInfoStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2BNetSystemInfoStrc {
    uint32_t adwHeader[10]; // copied to packet FF01
    char szCompilationData[128]; // at most 0x80 characters
    uint32_t dw0xA8;
    uint32_t dw0xAC;
    uint32_t dw0xB0;
    uint32_t dw0xB4;
    uint32_t dw0xB8;
    uint32_t dw0xBC;
    uint32_t dw0xC0;
    uint32_t dw0xC4;
    uint32_t dw0xC8;
    uint32_t dw0xCC;
    uint32_t dw0xD0;
    uint16_t w0xD4;
    uint32_t adw0xD6[5]; // unaligned
    uint16_t w0xEA; // not read here
    uint32_t dw0xEC;
    int32_t aSomeInts[8];
    uint32_t dw0x110;
}; D2_PACKED_END
#endif // D2_DEFINED_D2BNetSystemInfoStrc
#ifndef D2_DEFINED_D2CharItemStrc
#define D2_DEFINED_D2CharItemStrc
struct D2CharItemStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    int dwItemCode;
    char nBodyLoc;
    uint8_t nItemCount;
    uint8_t field_0x6;
    uint8_t field_0x7;
};
#endif // D2_DEFINED_D2CharItemStrc
#ifndef D2_DEFINED_D2ChatMessage
#define D2_DEFINED_D2ChatMessage
struct D2ChatMessage {
    char nMessageId;
    char nMessageType;
    char nLocale;
    char szMessage[256];
    char szTarget[16];
};
#endif // D2_DEFINED_D2ChatMessage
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
#ifndef D2_DEFINED_D2CreateMonsterUnitStrc
#define D2_DEFINED_D2CreateMonsterUnitStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2CreateMonsterUnitStrc {
    int32_t nUnitGUID;
    int32_t nMonstatId;
    int32_t nX;
    int32_t nY;
    int32_t eMonsterType;
    int32_t nOwnerGUID;
    eD2UnitType eUnitType;
}; D2_PACKED_END
#endif // D2_DEFINED_D2CreateMonsterUnitStrc
#ifndef D2_DEFINED_D2DamageStrc
#define D2_DEFINED_D2DamageStrc
struct D2DamageStrc {
    int dwHitFlags;
    uint16_t wResultFlags;
    short wExtra;
    int dwPhysDamage;
    int dwEnDmgPct;
    int dwFireDmg;
    int dwBurnDmg;
    int dwBurnLen;
    int dwLtngDamage;
    int dwMagDamage;
    int dwColdDmg;
    int dwPoisDamage;
    int dwPoisLength;
    int dwColdLength;
    int dwFrzLength;
    int dwLifeLeech;
    int dwManaLeech;
    int dwStamLeech;
    int dwStunLen;
    int dwAbsLife;
    int dwDmgTotal;
    int dwAuraStatValue2;
    int dwPiercePct;
    int dwDamageRate;
    int dwAuraStatValue5;
    int dwHitClass;
    uint8_t nHitClassActiveSet;
    uint8_t nConvType;
    uint8_t nReserved66;
    uint8_t nReserved67;
    int dwConvPct;
    int nOverlay;
};
#endif // D2_DEFINED_D2DamageStrc
#ifndef D2_DEFINED_D2DifficultyLevelsTxt
#define D2_DEFINED_D2DifficultyLevelsTxt
struct D2DifficultyLevelsTxt {
    int ResistPenalty;
    int DeathExpPenalty;
    int UberCodeOddsNormal;
    int UberCodeOddsGood;
    int MonsterSkillBonus;
    int MonsterFreezeDivisor;
    int MonsterColdDivisor;
    int AiCurseDivisor;
    int UltraCodeOddsNormal;
    int UltraCodeOddsGood;
    int LifeStealDivisor;
    int ManaStealDivisor;
    int UniqueDamageBonus;
    int ChampionDamageBonus;
    int HireableBossDamagePercent;
    int MonsterCEDamagePercent;
    int StaticFieldMin;
    int GambleRare;
    int GambleSet;
    int GambleUnique;
    int GambleUber;
    int GambleUltra;
};
#endif // D2_DEFINED_D2DifficultyLevelsTxt
#ifndef D2_DEFINED_D2EventEntryStrc
#define D2_DEFINED_D2EventEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2EventEntryStrc {
    eD2TimerType nTimerType; // type of timer, varies between unit types
    uint8_t pad_0x1;
    short nFlags;
    int nFrame;
    struct D2UnitStrc * pUnit; // unit the timer is assigned to
    int nUnitGUID; // global unique identifier of the unit
    eD2UnitType eUnitType; // unit type of the unit this timer is assigned to
    int nUnitGid; // Mostly 0, sometimes set as item uid
    struct D2TimerListStrc * pPreviousTimer; // previous timer overall
    struct D2TimerListStrc * pNextTimerList; // next timer overall
    struct D2TimerListStrc * pPreviousTimerOnUnit; // previous timer assigned to this unit
    struct D2TimerListStrc * pNextTimerOnUnit; // next timer assigned to this unit
    struct D2TimerListStrc * pTimerList; // timer list this timer belongs to
    void (__fastcall *nfpTimerFunction)(::SGAMEDATA *, struct D2UnitStrc *);
}; D2_PACKED_END
#endif // D2_DEFINED_D2EventEntryStrc
#ifndef D2_DEFINED_D2EventStrc
#define D2_DEFINED_D2EventStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2EventStrc {
    D2EventEntryStrc aEvents[600];
    struct D2EventStrc * pNext;
    struct D2EventStrc * pPrev;
}; D2_PACKED_END
#endif // D2_DEFINED_D2EventStrc
#ifndef D2_DEFINED_D2GambleTxt
#define D2_DEFINED_D2GambleTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2GambleTxt {
    char szCode[4];
    int nLevel;
    int nItemClassId;
}; D2_PACKED_END
#endif // D2_DEFINED_D2GambleTxt
#ifndef D2_DEFINED_D2NpcTradeStateStrc
#define D2_DEFINED_D2NpcTradeStateStrc
struct D2NpcTradeStateStrc {
    uint8_t bStoreFilled; // set to 1 after FillNpcStore runs; callers skip the refill while it is set
    uint8_t bHirelingsInitialized; // ProcessNpcAction sets it to 1 the first time it runs
    uint8_t nAct; // NPC act; GetActCappedLevel indexes the Normal level caps with it
    uint8_t bHasStore; // must be set before ProcessNpcAction / HandleResurrect refill the store
    uint8_t unk0x04;
    uint8_t unk0x05;
    uint8_t unk0x06;
    uint8_t bRefillStorePending; // HandleTradeAction clears it, resets the proxy and refills the store
    uint32_t dwLastTradeTick; // GetTickCount() stored by QueueTradeAction and FillNpcStore
    struct D2NpcTradeItemStrc * pTradeList1; // 0xc-byte rows read by FillNpcStore
    int nTradeList1;
    uint32_t * pTradeList2; // dword item codes read by FillNpcStore
    int nTradeList2;
};
#endif // D2_DEFINED_D2NpcTradeStateStrc
#ifndef D2_DEFINED_D2GameNpcStrc
#define D2_DEFINED_D2GameNpcStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GameNpcStrc {
    int nMonStatsId;
    struct D2InventoryStrc * pInventory;
    struct D2NpcProxyInventoryStrc * pProxyInventories; // head of D2NpcProxyInventoryStrc nodes (GetPlayerProxyInventory walks it, RemovePlayerProxyInventory unlinks)
    int bGambler;
    struct D2MercForHire * pHirelingSlots;
    struct D2SUnitProxyStrc_Line0x85 * pProxyQueue; // head of D2SUnitProxyStrc_Line0x85 entries: pushed by AddItemToNpcProxy/AddTradeQueueEntry, drained by ProcessNpcItemQueue, freed by FreeNpcProxyData
    struct D2NpcPlayerInteractionStrc * pPlayerInteractions; // head of D2NpcPlayerInteractionStrc nodes (AddPlayerInteraction pushes, RemovePlayerFromNpc unlinks)
    int bTrading;
    D2NpcTradeStateStrc sTrade; // trade/shop state block; callers pass its address as one object
    int unk0x3C;
    int nNpcGUID;
}; D2_PACKED_END
#endif // D2_DEFINED_D2GameNpcStrc
#ifndef D2_DEFINED_D2GSMsg67GameLogonSPStrc
#define D2_DEFINED_D2GSMsg67GameLogonSPStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GSMsg67GameLogonSPStrc {
    uint8_t nOpcode; // 0x67
    char szGameName[16];
    eD2HostGameType eHostGameType;
    eD2PlayerClassID ePlayerClass;
    uint8_t nTemplate;
    uint8_t nDifficulty;
    char szCharName[16];
    uint16_t nArena;
    eD2ArenaFlags eArenaFlags;
    uint8_t nArenaReserved1;
    uint8_t nArenaReserved2;
    uint8_t nLanguageCode; // SetupGameChecks requires < 0xF
}; D2_PACKED_END
#endif // D2_DEFINED_D2GSMsg67GameLogonSPStrc
#ifndef D2_DEFINED_D2GSMsg6CUploadSaveStrc
#define D2_DEFINED_D2GSMsg6CUploadSaveStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GSMsg6CUploadSaveStrc {
    uint8_t nOpcode; // 0x6C
    uint8_t nChunkSize;
    uint32_t nTotalSize; // halts if >= 0x2000
    uint8_t aData[0]; // nChunkSize bytes
}; D2_PACKED_END
#endif // D2_DEFINED_D2GSMsg6CUploadSaveStrc
#ifndef D2_DEFINED_D2SCmdQuestEventTriggerStrc
#define D2_DEFINED_D2SCmdQuestEventTriggerStrc
struct D2SCmdQuestEventTriggerStrc {
    operator uint16_t() const { return *reinterpret_cast<const uint16_t*>(this); }

    uint8_t nPacketId;
    uint8_t nEventType;
};
#endif // D2_DEFINED_D2SCmdQuestEventTriggerStrc
#ifndef D2_DEFINED_D2SCmdSetSkillItemRefsStrc
#define D2_DEFINED_D2SCmdSetSkillItemRefsStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdSetSkillItemRefsStrc {
    uint8_t packetId;
    uint8_t unitType;
    uint8_t bRemove;
    uint32_t unitId;
    uint16_t skill;
    uint8_t nBaseAmount;
    uint8_t nLevelBonus;
    uint8_t bBody;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdSetSkillItemRefsStrc
#ifndef D2_DEFINED_D2SCmdChatStartStrc
#define D2_DEFINED_D2SCmdChatStartStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdChatStartStrc {
    uint8_t nPacketId;
    uint8_t nMessageType;
    uint8_t nLanguage;
    uint8_t nMsgSubType;
    uint32_t nUnitGUID;
    uint8_t nMessageColor;
    uint8_t nColor;
    char szName[16];
    char szMessage[256];
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdChatStartStrc
#ifndef D2_DEFINED_D2SCmdPlaySoundStrc
#define D2_DEFINED_D2SCmdPlaySoundStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdPlaySoundStrc {
    D2SCmdPlaySoundStrc() = default;
    D2SCmdPlaySoundStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2SCmdPlaySoundStrc(uint8_t byPacketId, uint8_t byUnitType, int32_t nGUID, uint16_t wSound) : nPacketId(byPacketId), nUnitType(byUnitType), nUnitGUID(nGUID), nSoundId(wSound) {}

    uint8_t nPacketId; // 0x2C
    uint8_t nUnitType; // [pUnit]
    int32_t nUnitGUID; // the unit's GUID
    uint16_t nSoundId;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdPlaySoundStrc
#ifndef D2_DEFINED_D2SCmdSkillIDStrc
#define D2_DEFINED_D2SCmdSkillIDStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdSkillIDStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint16_t wSkillId;
    uint8_t nSkillLevel;
    uint8_t nTargetType;
    uint32_t dwTargetGUID;
    uint16_t wUnused;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdSkillIDStrc
#ifndef D2_DEFINED_D2SCmdSkillXYStrc
#define D2_DEFINED_D2SCmdSkillXYStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdSkillXYStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint32_t dwSkillId;
    uint8_t nSkillLevel;
    uint16_t wTargetX;
    uint16_t wTargetY;
    uint16_t wUnused;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdSkillXYStrc
#ifndef D2_DEFINED_D2SCmdActTimeOfDayStrc
#define D2_DEFINED_D2SCmdActTimeOfDayStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdActTimeOfDayStrc {
    uint8_t nHeader; // 0x53
    int32_t nCycleIndex; // day/night time index, 0-5
    int32_t nTicks; // ticks into the current cycle
    uint8_t bEclipse; // eclipse flag
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdActTimeOfDayStrc
#ifndef D2_DEFINED_D2SCmdQuestAlertStrc
#define D2_DEFINED_D2SCmdQuestAlertStrc
struct D2SCmdQuestAlertStrc {
    uint8_t nPacketId; // 0x5D
    uint8_t nQuestId;
    uint8_t nAlertFlags;
    uint8_t nFilterStatus;
    int16_t nExtra;
};
#endif // D2_DEFINED_D2SCmdQuestAlertStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeMonsterXYPathStrc
#define D2_DEFINED_D2SCmdUnitChangeMonsterXYPathStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeMonsterXYPathStrc {
    uint8_t nPacketId;
    uint32_t dwMonsterGUID;
    uint8_t nMoveType;
    uint16_t wX;
    uint16_t wY;
    uint8_t nStepNum;
    uint8_t nHitClass;
    uint8_t nPathType;
    uint16_t wVelocityPct;
    uint8_t nMaxDistance;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdUnitChangeMonsterXYPathStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeMonsterIDPathStrc
#define D2_DEFINED_D2SCmdUnitChangeMonsterIDPathStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeMonsterIDPathStrc {
    uint8_t nPacketId;
    uint32_t dwMonsterGUID;
    uint8_t nMode;
    uint16_t wX;
    uint16_t wY;
    uint8_t nTargetType;
    uint32_t dwTargetGUID;
    uint8_t nStepNum;
    uint8_t nReserved;
    uint8_t nPathType;
    uint16_t wVelocityPct;
    uint8_t nMaxDistance;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdUnitChangeMonsterIDPathStrc
#ifndef D2_DEFINED_D2SCmdPartyStatUpdateStrc
#define D2_DEFINED_D2SCmdPartyStatUpdateStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdPartyStatUpdateStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint16_t nUnitLife;
    int nUnitGUID;
    short nAreaID;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdPartyStatUpdateStrc
#ifndef D2_DEFINED_D2SCmdNpcHailStartStrc
#define D2_DEFINED_D2SCmdNpcHailStartStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdNpcHailStartStrc {
    uint8_t nPacketId; // 0x8A
    uint8_t nUnitType; // 1
    uint32_t nUnitGUID; // unaligned
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdNpcHailStartStrc
#ifndef D2_DEFINED_D2SCmdPlayerFlagsStrc
#define D2_DEFINED_D2SCmdPlayerFlagsStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdPlayerFlagsStrc {
    uint8_t nPacketId; // Packet opcode (0x8C)
    uint32_t nUnitGUID; // GUID of the player whose relationship list entry this is
    uint32_t nOtherUnitGUID; // GUID of the player the entry refers to
    uint16_t wRelationFlags; // D2UnitPlayerListStrc.nRelationshipFlags (low word)
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdPlayerFlagsStrc
#ifndef D2_DEFINED_D2SCmdPlayerPartyStrc
#define D2_DEFINED_D2SCmdPlayerPartyStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdPlayerPartyStrc {
    uint8_t nPacketId; // 0x8D
    int32_t nUnitGUID; // the unit's GUID, or -1
    int16_t nPartyId;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdPlayerPartyStrc
#ifndef D2_DEFINED_D2SCmdPartyLocUpdateStrc
#define D2_DEFINED_D2SCmdPartyLocUpdateStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdPartyLocUpdateStrc {
    uint8_t nPacketId; // Packet opcode (0x90)
    uint32_t nPlayerGUID; // GUID of player whose roster position changed
    int32_t nPlayerX; // X-coordinate sent by server for roster update
    int32_t nPlayerY; // Y-coordinate sent by server for roster update
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdPartyLocUpdateStrc
#ifndef D2_DEFINED_D2InactiveItemRecordStrc
#define D2_DEFINED_D2InactiveItemRecordStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2InactiveItemRecordStrc {
    struct D2InactiveItemRecordStrc * pNext;
    int nDespawnTimer;
    int nPlayerGUID;
    short nItemDataSize;
    uint8_t itemData[1];
}; D2_PACKED_END
#endif // D2_DEFINED_D2InactiveItemRecordStrc
#ifndef D2_DEFINED_D2InactiveMonsterRecordStrc
#define D2_DEFINED_D2InactiveMonsterRecordStrc
struct D2InactiveMonsterRecordStrc {
    int nPosX;
    int nPosY;
    int nClassId;
    int nUnitGUID;
    int eUnitFlags;
    int eUnitFlagsEx;
    uint32_t nTypeFlags;
    int nOwnerId; // owner monster id, -1 if none
    struct D2MonsterDataMinionList * pMinionList;
    struct D2MapAIStrc * pMapAi;
    int nAiCmdType;
    int eLevelId;
    uint16_t nNameSeed;
    uint8_t nMonUMods[9];
    uint8_t field_0x3b;
    short nBossNo;
    uint8_t field_0x3e;
    uint8_t field_0x3f;
    int nExperience;
    int nMaxHp;
    int nHitpoints;
    int nAiArgument;
    int nAiArgument2;
    int nGameFrame;
    struct D2InactiveMonsterRecordStrc * pNext;
};
#endif // D2_DEFINED_D2InactiveMonsterRecordStrc
#ifndef D2_DEFINED_D2InactiveUnitListStrc
#define D2_DEFINED_D2InactiveUnitListStrc
struct D2InactiveUnitListStrc {
    int nX;
    int nY;
    struct D2InactiveItemRecordStrc * pInactiveItems;
    struct D2InactiveMonsterRecordStrc * pInactiveMonsters;
    struct D2InactiveUnitRecordStrc * pInactiveUnits;
    struct D2InactiveUnitListStrc * pNext;
};
#endif // D2_DEFINED_D2InactiveUnitListStrc
#ifndef D2_DEFINED_D2ItemGenContextStrc
#define D2_DEFINED_D2ItemGenContextStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ItemGenContextStrc {
    struct D2UnitStrc * pUnit;
    struct D2SeedStrc * pSeed; // seed the new item is rolled from: &pUnit->sSeed, the room seed, or 0
    struct SGAMEDATA * pGame;
    int nItemLevel;
    uint32_t field_0x10;
    int nItemClassid;
    int dwMode;
    int nPosX;
    int nPosY;
    struct D2RoomStrc * pDrlgRoom;
    uint16_t usually_one;
    short wItemFormat;
    int bFromCustomData; // Nonzero => item built from custom/preset data (save load, transmute, named/ear item) rather than a fresh random drop; gates seed/flag/durability copy in CreateItemInstance (read as *(int*)&somethingCustom)
    eD2ItemQuality eQuality;
    int nQuantity;
    uint32_t durability;
    uint32_t maxDurability;
    uint32_t dwFileIndex;
    eD2ItemFlag neD2ItemFlag;
    int nInitSeed;
    int nModSeed;
    BYTE bGrade;
    uint8_t field_0x51;
    uint8_t field_0x52;
    uint8_t field_0x53;
    int nPresetQuantity; // Preset item quantity/stack count; overrides computed amount (gold/quiver count) in InitItemBaseStats when > 0
    char szCustomName[16];
    int nForcePrefix[3]; // Forced magic prefix ids (>0 forces, <0 disables prefix); sRollMagicPrefixSuffix, the rare rolls and the cube outputs
    int nForceSuffix[3]; // Forced magic suffix ids (>0 forces); sRollMagicPrefixSuffix, the rare rolls and the cube outputs
    eD2ItemFlag nFlags;
}; D2_PACKED_END
#endif // D2_DEFINED_D2ItemGenContextStrc
#ifndef D2_DEFINED_D2LevelPlayerCountArgStrc
#define D2_DEFINED_D2LevelPlayerCountArgStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2LevelPlayerCountArgStrc {
    eD2LevelId eLevelId; // Level to count in; compared with DrlgRoomGetLevelIdFromRoom of each unit's room
    int32_t nCount; // Incremented by the IterateAllUnits callback for each unit whose room is in eLevelId; IterateAllUnits walks only pUnitList[0], so these are players
}; D2_PACKED_END
#endif // D2_DEFINED_D2LevelPlayerCountArgStrc
#ifndef D2_DEFINED_D2LinkNodeStrc
#define D2_DEFINED_D2LinkNodeStrc
struct D2LinkNodeStrc {
    struct D2LinkNodeStrc * pNext;
    struct D2LinkNodeStrc * pPrev;
};
#endif // D2_DEFINED_D2LinkNodeStrc
#ifndef D2_DEFINED_D2LowQualityItemsTableStrc
#define D2_DEFINED_D2LowQualityItemsTableStrc
struct D2LowQualityItemsTableStrc {
    int nSize;
    struct D2LowQualityItemsTxt * pTable;
};
#endif // D2_DEFINED_D2LowQualityItemsTableStrc
#ifndef D2_DEFINED_D2LowQualityItemsTxt
#define D2_DEFINED_D2LowQualityItemsTxt
struct D2LowQualityItemsTxt {
    char Name[32]; // binfields FIELDTYPE_ASCII
    uint16_t wNameStringId;
};
#endif // D2_DEFINED_D2LowQualityItemsTxt
#ifndef D2_DEFINED_D2MapAIStrc
#define D2_DEFINED_D2MapAIStrc
struct D2MapAIStrc {
    int nSize;
    struct D2PathPosStrc * pPosition;
};
#endif // D2_DEFINED_D2MapAIStrc
#ifndef D2_DEFINED_D2MercForHire
#define D2_DEFINED_D2MercForHire
struct D2MercForHire {
    uint16_t nNameStringId;
    uint8_t field_0x2;
    uint8_t field_0x3;
    int nSeed;
    int bActive;
    int field5_0xc;
};
#endif // D2_DEFINED_D2MercForHire
#ifndef D2_DEFINED_D2MissileDamageDataStrc
#define D2_DEFINED_D2MissileDamageDataStrc
struct D2MissileDamageDataStrc {
    int nFlags;
    int nMinDamage;
    int nMaxDamage;
    int nFireMinDamage;
    int nFireMaxDamage;
    int nFireLength;
    int nLightMinDamage;
    int nLightMaxDamage;
    int nMagicMinDamage;
    int nMagicMaxDamage;
    int nColdMinDamage;
    int nColdMaxDamage;
    int nColdLength;
    int nPoisonMinDamage;
    int nPoisonMaxDamage;
    int nPoisonLength;
    int nPoisonCount;
    int nLifeDrainMinDamage;
    int nLifeDrainMaxDamage;
    int nManaDrainMinDamage;
    int nManaDrainMaxDamage;
    int nStaminaDrainMinDamage;
    int nStaminaDrainMaxDamage;
    int nStunLength;
    int nBurningMin;
    int nBurningMax;
    int nBurnLength;
    int nDemonDamagePercent;
    int nUndeadDamagePercent;
    int nDamageTargetAC;
    int nDamagePercent;
};
#endif // D2_DEFINED_D2MissileDamageDataStrc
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
#ifndef D2_DEFINED_D2MonModeTableRowStrc
#define D2_DEFINED_D2MonModeTableRowStrc
struct D2MonModeTableRowStrc {
    BOOL (__fastcall *pfnStart)(::SGAMEDATA *, struct D2ModeChangeStrc *);
    BOOL (__fastcall *pfnUpdate)(::SGAMEDATA *, struct D2UnitStrc *);
    void (__fastcall *pfnEnd)(::SGAMEDATA *, struct D2UnitStrc *);
    BOOL bScheduleEvents;
};
#endif // D2_DEFINED_D2MonModeTableRowStrc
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
#ifndef D2_DEFINED_D2MonsterAiStrc
#define D2_DEFINED_D2MonsterAiStrc
struct D2MonsterAiStrc {
    struct D2MonsterAiSubStrc * pAiSub;
};
#endif // D2_DEFINED_D2MonsterAiStrc
#ifndef D2_DEFINED_D2MonsterAiSubStrc
#define D2_DEFINED_D2MonsterAiSubStrc
struct D2MonsterAiSubStrc {
    struct D2UnitStrc * pUnit;
    uint32_t nState;
    struct D2MonsterAiSubStrc * pNext;
};
#endif // D2_DEFINED_D2MonsterAiSubStrc
#ifndef D2_DEFINED_D2MonsterCastPetStrc
#define D2_DEFINED_D2MonsterCastPetStrc
struct D2MonsterCastPetStrc {
    uint32_t nFlags;
    struct D2UnitStrc * pPlayer;
    int32_t classId;
    int32_t nFunctionId; // value: the summon skills store 0/ids here
    uint32_t nMode;
    uint32_t nX;
    uint32_t nY2;
    uint32_t nType;
    uint32_t nSkillCalc;
};
#endif // D2_DEFINED_D2MonsterCastPetStrc
#ifndef D2_DEFINED_D2MonsterDataMinionList
#define D2_DEFINED_D2MonsterDataMinionList
struct D2MonsterDataMinionList {
    int nMinionGUID;
    struct D2MonsterDataMinionList * pNext;
};
#endif // D2_DEFINED_D2MonsterDataMinionList
#ifndef D2_DEFINED_D2MonsterPathParamOrNameUnion
#define D2_DEFINED_D2MonsterPathParamOrNameUnion
union D2MonsterPathParamOrNameUnion {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint16_t * wszMonsterName; // client/common: super-unique name buffer (SetSuperUniqueName), freed by D2Client FreeMonster
    struct D2MonsterPathParamStrc * pPathParam; // server: AllocAiParam block
};
#endif // D2_DEFINED_D2MonsterPathParamOrNameUnion
#ifndef D2_DEFINED_D2MonsterPathParamStrc
#define D2_DEFINED_D2MonsterPathParamStrc
struct D2MonsterPathParamStrc {
    uint8_t bPathFlag0; // cleared when the cached target changes or a path is found (GetPathCount)
    uint8_t bPathFlag1;
    uint8_t field_0x2;
    uint8_t field_0x3;
    struct D2UnitStrc * pLastTarget; // DynamicPath target unit cached by GetPathCount
    int32_t nLastTargetX;
    int32_t nLastTargetY;
    int32_t nVelocity; // applied as UNITSTAT_velocitypercent by sSetVelocityPercent
    int32_t nDistanceToTarget;
    int32_t nPathTypeOverride; // one-shot override consumed and cleared by AddGamePathCount
    int32_t nVelocityOverride; // one-shot; ApplyCombatAndMonStats halts unless -126..126
    uint8_t nStepsOverride; // one-shot; clamped to 0x4D by SetCombatAndMonStats
    uint8_t field_0x21;
    uint8_t field_0x22;
    uint8_t field_0x23;
};
#endif // D2_DEFINED_D2MonsterPathParamStrc
#ifndef D2_DEFINED_D2MonsterRegionFieldSubStrc
#define D2_DEFINED_D2MonsterRegionFieldSubStrc
struct D2MonsterRegionFieldSubStrc {
    uint8_t aComponentVariants[16]; // Component variant index per slot (16 slots, indexed by MonStats2.aComponents[i])
};
#endif // D2_DEFINED_D2MonsterRegionFieldSubStrc
#ifndef D2_DEFINED_D2MonsterRegionFieldStrc
#define D2_DEFINED_D2MonsterRegionFieldStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2MonsterRegionFieldStrc {
    int16_t nClassId; // Monster class ID from MonStats.txt
    uint8_t nRarity; // Rarity from MonStats.txt
    uint8_t pad;
    D2MonsterRegionFieldSubStrc aArray[3]; // Shuffled by SeedRollChampionPack
}; D2_PACKED_END
#endif // D2_DEFINED_D2MonsterRegionFieldStrc
#ifndef D2_DEFINED_D2NodeUnkownStrc
#define D2_DEFINED_D2NodeUnkownStrc
struct D2NodeUnkownStrc {
    uint32_t field0_0x0;
    uint32_t field1_0x4;
};
#endif // D2_DEFINED_D2NodeUnkownStrc
#ifndef D2_DEFINED_D2NpcItemTablesStrc
#define D2_DEFINED_D2NpcItemTablesStrc
struct D2NpcItemTablesStrc {
    uint8_t * pTradeItems; // allocated trade item array, 12 bytes per entry
    int nTradeCount;
    void * pQuestItems; // allocated quest item array, 4 bytes per entry
    int nQuestCount;
};
#endif // D2_DEFINED_D2NpcItemTablesStrc
#ifndef D2_DEFINED_D2NPCMessageStrc
#define D2_DEFINED_D2NPCMessageStrc
struct D2NPCMessageStrc {
    int nMonStatsId;
    short nStringIndex;
    short nPad;
    int32_t bMenu;
};
#endif // D2_DEFINED_D2NPCMessageStrc
#ifndef D2_DEFINED_D2NPCMessageTableStrc
#define D2_DEFINED_D2NPCMessageTableStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2NPCMessageTableStrc {
    D2NPCMessageStrc pMessages[16];
    int nMessagesCount;
}; D2_PACKED_END
#endif // D2_DEFINED_D2NPCMessageTableStrc
#ifndef D2_DEFINED_D2NpcPlayerInteractionStrc
#define D2_DEFINED_D2NpcPlayerInteractionStrc
struct D2NpcPlayerInteractionStrc {
    int nPlayerGUID; // player GUID; AddPlayerInteraction stores it
    uint32_t bGambling;
    struct D2NpcPlayerInteractionStrc * pNext; // next entry
};
#endif // D2_DEFINED_D2NpcPlayerInteractionStrc
#ifndef D2_DEFINED_D2NpcProxyInventoryStrc
#define D2_DEFINED_D2NpcProxyInventoryStrc
struct D2NpcProxyInventoryStrc {
    struct D2InventoryStrc * pInventory; // per-player proxy inventory returned by GetPlayerProxyInventory
    int nPlayerGUID; // matched against the player's GUID
    struct D2NpcProxyInventoryStrc * pNext; // next entry
};
#endif // D2_DEFINED_D2NpcProxyInventoryStrc
#ifndef D2_DEFINED_D2NpcTradeItemStrc
#define D2_DEFINED_D2NpcTradeItemStrc
struct D2NpcTradeItemStrc {
    uint8_t nMin;
    uint8_t nMax;
    uint8_t nMagicMin;
    uint8_t nMagicMax;
    uint32_t dwItemCode;
    uint8_t nMagicLvl;
    uint8_t field_0x9;
    uint8_t field_0xa;
    uint8_t field_0xb;
};
#endif // D2_DEFINED_D2NpcTradeItemStrc
#ifndef D2_DEFINED_D2ObjectControlSub0x1110
#define D2_DEFINED_D2ObjectControlSub0x1110
D2_PACKED_BEGIN struct __attribute__((packed)) D2ObjectControlSub0x1110 {
    struct D2RoomStrc * pRoom;
    POINT sCoords;
    struct D2ObjectControlSub0x1110 * pPrev;
}; D2_PACKED_END
#endif // D2_DEFINED_D2ObjectControlSub0x1110
#ifndef D2_DEFINED_D2ObjectInitFnArg
#define D2_DEFINED_D2ObjectInitFnArg
struct D2ObjectInitFnArg {
    struct SGAMEDATA * pGame;
    struct D2UnitStrc * pObject;
    struct D2RoomStrc * pRoom;
    struct D2SeedStrc * pSeed;
    struct D2ObjectsTxt * pObjectTxt;
    int32_t nX; // spawn/placement X coord (used by SpawnMonster/BlockCollisionPath in init fns)
    int32_t nY; // spawn/placement Y coord
};
#endif // D2_DEFINED_D2ObjectInitFnArg
#ifndef D2_DEFINED_D2ObjectModeArg
#define D2_DEFINED_D2ObjectModeArg
struct D2ObjectModeArg {
    struct SGAMEDATA * pGame;
    struct D2UnitStrc * pVictim;
};
#endif // D2_DEFINED_D2ObjectModeArg
#ifndef D2_DEFINED_D2ObjectOperateFnArg
#define D2_DEFINED_D2ObjectOperateFnArg
D2_PACKED_BEGIN struct __attribute__((packed)) D2ObjectOperateFnArg {
    D2ObjectModeArg sArg;
    struct D2UnitStrc * pAttacker;
    struct D2SeedStrc * pSeed;
    int nObjectClassId;
}; D2_PACKED_END
#endif // D2_DEFINED_D2ObjectOperateFnArg
#ifndef D2_DEFINED_D2ObjectRngStrc
#define D2_DEFINED_D2ObjectRngStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ObjectRngStrc {
    uint8_t nAct; // Act number from LevelsTxt
    uint8_t pad_0x1[3];
    int nRoomsProcessed;
    int nLevelRooms; // Init to 0x7FFFFFFF
    int pad_0xC;
    int nHealthShrines;
    int nPointsSize1; // Number of points1 entries, max 10
    int nPointsSize2; // Number of points2 entries, max 4
    int nMonClassId; // Cached monster class for object animations, init -1
    POINT aPoints2[4]; // Object placement exclusion zones
    POINT aPoints1[10]; // Object placement positions
}; D2_PACKED_END
#endif // D2_DEFINED_D2ObjectRngStrc
#ifndef D2_DEFINED_D2ObjectSpawnOffsetGroupStrc
#define D2_DEFINED_D2ObjectSpawnOffsetGroupStrc
struct D2ObjectSpawnOffsetGroupStrc {
    int * pOffsets; // -> a run of (dx,dy) int pairs
    int nCount; // pair count
};
#endif // D2_DEFINED_D2ObjectSpawnOffsetGroupStrc
#ifndef D2_DEFINED_D2ObjectsTxt
#define D2_DEFINED_D2ObjectsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2ObjectsTxt {
    char Name[64];
    uint16_t NameWideString[64];
    char Token[2];
    char TokenNul; // the NUL CompileTxt writes after column Token
    char SpawnMax;
    bool Selectable[8];
    char TrapProb;
    uint8_t field_0xcd;
    uint8_t field_0xce;
    uint8_t field_0xcf;
    int SizeX;
    int SizeY;
    uint32_t FrameCnt[8]; // per-mode frame count, 24.8 fixed point; read with an unsigned >> 8
    short FrameDelta[8];
    bool CycleAnim[8];
    uint8_t Lit[8];
    bool BlocksLight[8];
    bool HasCollision[8];
    bool IsAttackable;
    uint8_t Start[8];
    char OrderFlag[8];
    bool EnvEffect;
    bool IsDoor;
    bool BlocksVis;
    char Orientation;
    bool PreOperate;
    char Trans;
    bool Mode[8];
    uint8_t field_0x147;
    int Xoffset;
    int Yoffset;
    bool Draw;
    bool HD;
    bool TR;
    bool LG;
    bool RA;
    bool LA;
    bool RH;
    bool LH;
    bool SH;
    bool S1;
    bool S2;
    bool S3;
    bool S4;
    bool S5;
    bool S6;
    bool S7;
    bool S8;
    uint8_t TotalPieces;
    uint8_t XSpace;
    uint8_t YSpace;
    char Red;
    char Green;
    char Blue;
    char SubClass;
    int NameOffset;
    uint8_t field_0x16c;
    bool MonsterOK;
    char OperateRange;
    uint8_t ShrineFunction; // read zero-extended (movzx) by sDispatchShrineServerActivate
    char Act;
    bool Lockable;
    bool Gore;
    bool Restore;
    bool RestoreVirgins;
    bool Sync;
    uint8_t field_0x176;
    uint8_t field_0x177;
    int Parm[8]; // Objects.txt Parm0..Parm7; the bin field table (TXT loader) fills them
    char nTgtFX;
    char nTgtFY;
    char nTgtBX;
    char nTgtBY;
    char Damage;
    bool CollisionSubst;
    uint8_t field_0x19e;
    uint8_t field_0x19f;
    int Left;
    int Top;
    int Width;
    int Height;
    char Beta;
    uint8_t InitFn;
    uint8_t PopulateFn;
    char OperateFn;
    eD2ObjectClientFn ClientFn;
    bool Overlay;
    char BlockMissile;
    uint8_t DrawUnder;
    bool OpenWarp;
    uint8_t field_0x1b9;
    uint8_t field_0x1ba;
    uint8_t field_0x1bb;
    int AutoMap;
}; D2_PACKED_END
#endif // D2_DEFINED_D2ObjectsTxt
#ifndef D2_DEFINED_D2ObjGroupTxt
#define D2_DEFINED_D2ObjGroupTxt
struct D2ObjGroupTxt {
    uint32_t dwId[8];
    uint8_t nDensity[8];
    uint8_t nProbability[8];
    uint8_t nShrines;
    uint8_t nWells;
    uint16_t pad0x32;
};
#endif // D2_DEFINED_D2ObjGroupTxt
#ifndef D2_DEFINED_D2SCmdSystemMsgStrc
#define D2_DEFINED_D2SCmdSystemMsgStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdSystemMsgStrc {
    uint8_t nPacketId;
    uint8_t nMessageType;
    uint8_t nColor;
    uint32_t nMessageValue;
    uint8_t nArgTypes;
    char szName1[16];
    char szName2[16];
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdSystemMsgStrc
#ifndef D2_DEFINED_D2PacketListStrc
#define D2_DEFINED_D2PacketListStrc
struct D2PacketListStrc {
    int nSize;
    char pBytes[512]; // packet bytes; sQueuePacketForClient starts a new list when nSize+n > 0x200
    struct D2PacketListStrc * pNext; // next list in the client's send / free chain
};
#endif // D2_DEFINED_D2PacketListStrc
#ifndef D2_DEFINED_D2ParsedTreasureClassEntriesStrc
#define D2_DEFINED_D2ParsedTreasureClassEntriesStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ParsedTreasureClassEntriesStrc {
    int32_t nCumulativeWeightClassic; // Cumulative weight for Classic linear scan
    int32_t nCumulativeWeightExpansion; // Cumulative weight for Expansion binary search
    int16_t nItemClassId; // Item class ID or nested TC ID
    int16_t nItemLinkNodeId; // Multiplier for gold/quiver quantity
    eTCFlags nFlags; // 0x01=gold, 0x02=quiver, 0x04=nested TC, 0x80=expansion
    uint8_t pad13; // padding
    uint16_t aQualityMods[6]; // Quality modifiers of the entry: cm (magic), cr (rare), cs (set), cu (unique), ce, cg
    uint8_t pad26[2]; // padding to 28 bytes
}; D2_PACKED_END
#endif // D2_DEFINED_D2ParsedTreasureClassEntriesStrc
#ifndef D2_DEFINED_D2ParsedTreasureClassStrc
#define D2_DEFINED_D2ParsedTreasureClassStrc
struct D2ParsedTreasureClassStrc {
    int16_t nGroup;
    int16_t nLevel;
    int32_t nEntriesCount;
    int32_t nTotalWeightClassic; // Sum of all entry weights (Classic mode)
    int32_t nTotalWeightExpansion; // Sum of all entry weights (Expansion mode)
    int32_t nProb; // Picks per roll (negative = pick once)
    int32_t nNoDrop; // NoDrop weight (party scaling)
    uint8_t pad24[2];
    int16_t nMagic; // Magic quality modifier
    int16_t nRare; // Rare quality modifier
    int16_t nSet; // Set quality modifier
    int16_t nUnique; // Unique quality modifier
    int16_t nFromTCOffset0x30;
    int16_t nFromTCOffset0x32;
    uint8_t pad38[2];
    struct D2ParsedTreasureClassEntriesStrc * pEntries;
};
#endif // D2_DEFINED_D2ParsedTreasureClassStrc
#ifndef D2_DEFINED_D2PartyDataStrc
#define D2_DEFINED_D2PartyDataStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2PartyDataStrc {
    uint32_t nUnitGUID;
    uint32_t nLifePercent;
    eD2LevelId eLevelId;
    uint8_t nSkippedUpdates;
    uint8_t field_0xd;
    uint8_t field_0xe;
    uint8_t field_0xf;
    struct D2PartyDataStrc * pPrev;
}; D2_PACKED_END
#endif // D2_DEFINED_D2PartyDataStrc
#ifndef D2_DEFINED_D2PathPosStrc
#define D2_DEFINED_D2PathPosStrc
struct D2PathPosStrc {
    int nDirection;
    int nXpos;
    int nYpos;
};
#endif // D2_DEFINED_D2PathPosStrc
#ifndef D2_DEFINED_D2PathTypeArg
#define D2_DEFINED_D2PathTypeArg
#pragma pack(push, 1)
struct D2PathTypeArg {
    D2PathPointStrc tStartCoord; // Search start point (X, Y); CalcPath stores the unit's subtile X | Y << 16 here
    D2PathPointStrc tTargetCoord; // Search target point (X, Y); CalcPath copies nTargetX/nTargetY here as one dword
    struct D2RoomStrc * pRoom; // Source room
    struct D2RoomStrc * pRoomNext; // Destination room
    int field_0x10; // Padding.
    uint8_t nIdaStarVariable;
    uint8_t _pad15; // Padding.
    uint8_t _pad16; // Alignment padding (see _pad15).
    uint8_t _pad17; // Alignment padding (see _pad15).
    int nDistMax; // Max search distance
    uint8_t nIdaStarInitCopy; // Byte copy of D2DynamicPathStrc::nIdaStarVariable; used as A* minimum heuristic cost lower-bound in FindPathAStar (read as a byte)
    uint8_t _pad1D[3]; // Never read or written: CalcPath stores only the byte.
    int ePathType; // eD2PathTypes for this search
    int nUnitSize; // Unit collision size
    eD2CollisionShapeType nCollisionPattern; // Unit interaction width
    int nCollisionMask; // Collision check pattern
    struct D2DynamicPathStrc * pDynamicPath; // Owner dynamic path
};
#pragma pack(pop)
#endif // D2_DEFINED_D2PathTypeArg
#ifndef D2_DEFINED_D2PetDataStrc
#define D2_DEFINED_D2PetDataStrc
struct D2PetDataStrc {
    int nSeed;
    int nNameId;
    int nType;
};
#endif // D2_DEFINED_D2PetDataStrc
#ifndef D2_DEFINED_D2PetListStrc
#define D2_DEFINED_D2PetListStrc
struct D2PetListStrc {
    struct D2PetStrc * pPets;
    int nPets2;
    int nMax;
};
#endif // D2_DEFINED_D2PetListStrc
#ifndef D2_DEFINED_D2PetStrc
#define D2_DEFINED_D2PetStrc
struct D2PetStrc {
    uint32_t nFlags; // bit 0: the pet is dead and waits to be revived
    int nPetGUID;
    D2PetDataStrc pPetData;
    struct D2PetStrc * pNext;
};
#endif // D2_DEFINED_D2PetStrc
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
#ifndef D2_DEFINED_D2QuestGUIDStrc
#define D2_DEFINED_D2QuestGUIDStrc
struct D2QuestGUIDStrc {
    int aPlayerGUID[32];
    uint16_t nPlayerCount; // Number of valid aPlayerGUID entries
    short field2_0x82;
};
#endif // D2_DEFINED_D2QuestGUIDStrc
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
#ifndef D2_DEFINED_QUESTCALLBACKFN
#define D2_DEFINED_QUESTCALLBACKFN
typedef void (__fastcall *QUESTCALLBACKFN)(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
#endif // D2_DEFINED_QUESTCALLBACKFN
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
#ifndef D2_DEFINED_D2RareAffixTableStrc
#define D2_DEFINED_D2RareAffixTableStrc
struct D2RareAffixTableStrc {
    int nSize; // row count; RareAffixesGetLine bounds-checks against this
    struct D2RareAffixTxt * pTable; // base of the 0x48-byte row array
    struct D2RareAffixTxt * pSuffixStart; // first suffix row; GetMaxToRoll(0) iterates from here to pPrefixStart
    struct D2RareAffixTxt * pPrefixStart; // first prefix row; GetMaxToRoll(1) iterates from here to the end of the table
};
#endif // D2_DEFINED_D2RareAffixTableStrc
#ifndef D2_DEFINED_D2RareAffixTxt
#define D2_DEFINED_D2RareAffixTxt
struct D2RareAffixTxt {
    uint8_t field_0x0;
    uint8_t field_0x1;
    uint8_t field_0x2;
    uint8_t field_0x3;
    uint8_t field_0x4;
    uint8_t field_0x5;
    uint8_t field_0x6;
    uint8_t field_0x7;
    uint8_t field_0x8;
    uint8_t field_0x9;
    uint8_t field_0xa;
    uint8_t field_0xb;
    uint16_t wNameStrId;
    short version; // binfields FIELDTYPE_SHORT
    short itype1; // binfields FIELDTYPE_CODE_SHORT
    short itype2; // binfields FIELDTYPE_CODE_SHORT
    short itype3; // binfields FIELDTYPE_CODE_SHORT
    short itype4; // binfields FIELDTYPE_CODE_SHORT
    short itype5; // binfields FIELDTYPE_CODE_SHORT
    short itype6; // binfields FIELDTYPE_CODE_SHORT
    short itype7; // binfields FIELDTYPE_CODE_SHORT
    short etype1; // binfields FIELDTYPE_CODE_SHORT
    short etype2; // binfields FIELDTYPE_CODE_SHORT
    short etype3; // binfields FIELDTYPE_CODE_SHORT
    short etype4; // binfields FIELDTYPE_CODE_SHORT
    char name[32]; // binfields FIELDTYPE_ASCII
    uint8_t field_0x46;
    uint8_t field_0x47;
};
#endif // D2_DEFINED_D2RareAffixTxt
#ifndef D2_DEFINED_D2ResistTableEntry
#define D2_DEFINED_D2ResistTableEntry
D2_PACKED_BEGIN struct __attribute__((packed)) D2ResistTableEntry {
    int nDamageFieldOffset; // byte offset of dmg field in D2DamageStrc
    eD2UnitStat eResistStat; // resistance stat
    eD2UnitStat eMaxResistStat; // max-resist stat
    eD2UnitStat ePierceStat; // pierce/-resist stat
    eD2UnitStat eAbsorbPctStat; // absorb-percent stat
    eD2UnitStat eAbsorbFlatStat; // absorb-flat stat
    int nDisplayIndex; // element/display index
    int nFlag7; // skip-when-attacker-monster flag
    int nEnabled; // entry-enabled flag
    char * nEventId; // log/event id
    int field_28; // byte flag (low byte used)
}; D2_PACKED_END
#endif // D2_DEFINED_D2ResistTableEntry
#ifndef D2_DEFINED_D2SkillCallbackContextStrc
#define D2_DEFINED_D2SkillCallbackContextStrc
struct D2SkillCallbackContextStrc {
    struct SGAMEDATA * pGame;
    struct D2UnitStrc * pUnit;
    int nHitCount; // ApplyAreaEffect: callbacks that returned nonzero so far; 0 in InvokeCallbackNoTarget
    void * pCallbackArg; // the builder's caller-supplied argument (damage block, event data, ...)
};
#endif // D2_DEFINED_D2SkillCallbackContextStrc
#ifndef D2_DEFINED_D2StateExArgStrc
#define D2_DEFINED_D2StateExArgStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2StateExArgStrc {
    struct D2UnitStrc * pUnit;
    struct D2UnitStrc * pTarget;
    eD2Skills eSkill;
    int32_t nSkillLvl;
    int32_t nDurationInFrames;
    eD2UnitStat eStat;
    int32_t nSkillCalc;
    eD2States eAuraState;
    void (__fastcall *pFunction)(struct D2UnitStrc *, eD2States, struct D2StatListExStrc *);
}; D2_PACKED_END
#endif // D2_DEFINED_D2StateExArgStrc
#ifndef D2_DEFINED_D2SUnitEventStrc
#define D2_DEFINED_D2SUnitEventStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SUnitEventStrc {
    uint8_t nUnitEvent;
    uint8_t field_0x1;
    uint16_t nFlags;
    int32_t nQueueNo; // 0 = one-shot, freed after dispatch
    int32_t nOwnerKey; // integer match key: unit GUID, packed stat id or row id, per registering caller
    eD2Skills eSkill; // callback arg 6: skill id, or packed stat id (layer<<16|stat) for item-stat events
    int32_t nSkillLevel; // callback arg 7
    BOOL (__fastcall *fpItemEventFunc)(::SGAMEDATA *, uint32_t, struct D2UnitStrc *, struct D2UnitStrc *, struct D2DamageStrc *, eD2Skills, int);
    struct D2SUnitEventStrc * pPrev; // back link toward the list head
    struct D2SUnitEventStrc * pNext; // forward link
}; D2_PACKED_END
#endif // D2_DEFINED_D2SUnitEventStrc
#ifndef D2_DEFINED_D2SUnitMsg23Strc
#define D2_DEFINED_D2SUnitMsg23Strc
struct D2SUnitMsg23Strc {
    uint32_t dwSkillOwnerGUID;
    uint16_t nSkillId;
    uint8_t nSkillSlot;
};
#endif // D2_DEFINED_D2SUnitMsg23Strc
#ifndef D2_DEFINED_D2SUnitMsg99Strc
#define D2_DEFINED_D2SUnitMsg99Strc
struct D2SUnitMsg99Strc {
    uint16_t nSkillId;
    uint8_t nSkillLevel;
    uint8_t nTargetType;
    uint32_t dwTargetGUID;
    uint8_t field_0x8;
};
#endif // D2_DEFINED_D2SUnitMsg99Strc
#ifndef D2_DEFINED_D2SUnitMsg9AStrc
#define D2_DEFINED_D2SUnitMsg9AStrc
struct D2SUnitMsg9AStrc {
    uint16_t nSkillId;
    uint8_t nSkillLevel;
    uint8_t field_0x3;
    uint16_t nTargetX;
    uint16_t nTargetY;
    uint8_t field_0x8;
    uint8_t pad_0x9[3]; // the writer allocates 8 + 0xc (UnitQueuePacket0x9A)
};
#endif // D2_DEFINED_D2SUnitMsg9AStrc
#ifndef D2_DEFINED_D2SUnitMsg9EStrc
#define D2_DEFINED_D2SUnitMsg9EStrc
struct D2SUnitMsg9EStrc {
    int32_t nUnitGUID;
    uint8_t nStatId;
    uint8_t field_0x5;
    uint8_t field_0x6;
    uint8_t field_0x7;
    uint32_t dwStatValue;
};
#endif // D2_DEFINED_D2SUnitMsg9EStrc
#ifndef D2_DEFINED_D2SUnitMsgA1Strc
#define D2_DEFINED_D2SUnitMsgA1Strc
struct D2SUnitMsgA1Strc {
    int32_t nUnitGUID;
    uint8_t nStatId;
    uint8_t field_0x5;
    uint8_t field_0x6;
    uint8_t field_0x7;
    int32_t nOldValue;
    int32_t nNewValue;
};
#endif // D2_DEFINED_D2SUnitMsgA1Strc
#ifndef D2_DEFINED_D2SUnitMsgA3Strc
#define D2_DEFINED_D2SUnitMsgA3Strc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SUnitMsgA3Strc {
    uint8_t nProgressParam;
    uint8_t field_0x1;
    uint16_t nSkillId;
    uint16_t nSkillLevel;
    uint8_t field_0x6;
    uint8_t field_0x7;
    eD2UnitType eUnitType;
    int32_t nUnitGUID;
    eD2UnitType eTargetType;
    int32_t nTargetGUID;
    uint32_t dwTargetX;
    uint32_t dwTargetY;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SUnitMsgA3Strc
#ifndef D2_DEFINED_D2SUnitMsgA4Strc
#define D2_DEFINED_D2SUnitMsgA4Strc
struct D2SUnitMsgA4Strc {
    operator uint16_t() const { return *reinterpret_cast<const uint16_t*>(this); }

    int16_t nClassId;
    uint8_t pad_0x2[2]; // the writer allocates 8 + 4 (UnitQueuePacket0xA4)
};
#endif // D2_DEFINED_D2SUnitMsgA4Strc
#ifndef D2_DEFINED_D2SUnitMsgA5Strc
#define D2_DEFINED_D2SUnitMsgA5Strc
struct D2SUnitMsgA5Strc {
    uint8_t nUnitType;
    uint8_t field_0x1;
    uint8_t field_0x2;
    uint8_t field_0x3;
    int32_t nUnitGUID;
    uint16_t nSkillId;
};
#endif // D2_DEFINED_D2SUnitMsgA5Strc
#ifndef D2_DEFINED_D2SUnitMsgABStrc
#define D2_DEFINED_D2SUnitMsgABStrc
struct D2SUnitMsgABStrc {
    uint8_t nUnitType;
    uint8_t field_0x1;
    uint8_t field_0x2;
    uint8_t field_0x3;
    int32_t nUnitGUID;
    uint8_t nHpPercent128;
};
#endif // D2_DEFINED_D2SUnitMsgABStrc
#ifndef D2_DEFINED_D2SUnitMsgArgsUnion
#define D2_DEFINED_D2SUnitMsgArgsUnion
union D2SUnitMsgArgsUnion {
    D2SUnitMsg23Strc s23;
    D2SUnitMsg99Strc s99;
    D2SUnitMsg9AStrc s9A;
    D2SUnitMsg9EStrc s9E;
    D2SUnitMsgA1Strc sA1;
    D2SUnitMsgA3Strc sA3;
    D2SUnitMsgA4Strc sA4;
    D2SUnitMsgA5Strc sA5;
    D2SUnitMsgABStrc sAB;
};
#endif // D2_DEFINED_D2SUnitMsgArgsUnion
#ifndef D2_DEFINED_D2SUnitMsgStrc
#define D2_DEFINED_D2SUnitMsgStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SUnitMsgStrc {
    struct D2SUnitMsgStrc * pNext;
    uint8_t nOpcode; // S->C opcode the drain (UnitQueuePacketSend) switches on; written as a byte
    uint8_t pad_0x5[3]; // header padding before uArgs (zeroed by the dword store at +4)
    D2SUnitMsgArgsUnion uArgs; // per-opcode payload; each writer allocates only 8 + its member size (0xC..0x28)
}; D2_PACKED_END
#endif // D2_DEFINED_D2SUnitMsgStrc
#ifndef D2_DEFINED_D2SUnitProxyStrc_Line0x85
#define D2_DEFINED_D2SUnitProxyStrc_Line0x85
struct D2SUnitProxyStrc_Line0x85 {
    struct D2UnitStrc * pUnit;
    int nAction; // trade action (sAddTradeQueueEntry p2); ProcessNpcItemQueue counts entries with 4
    uint32_t dwTradeParam; // trade parameter (AddTradeQueueEntry p1; 0 from AddItemToNpcProxy); ProcessNpcItemQueue tests it nonzero and clears it
    int nEntryType; // 1 = item held for the NPC (AddItemToNpcProxy), 0 = queued trade action (AddTradeQueueEntry)
    struct D2SUnitProxyStrc_Line0x85 * pNext; // Next node in the NPC proxy singly-linked list; push-front in AddItemToNpcProxy and sAddTradeQueueEntry, walked by ProcessNpcItemQueue and sFreeNpcProxyData
};
#endif // D2_DEFINED_D2SUnitProxyStrc_Line0x85
#ifndef D2_DEFINED_D2TaskQueueSlotStrc
#define D2_DEFINED_D2TaskQueueSlotStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TaskQueueSlotStrc {
    uint32_t nSlotIndex; // index into gaTaskQueueHeadArray / aTaskQueueCriticalSections (0..31); stored
    int32_t nTaskCount; // tasks enqueued into this slot; 0, +1 per task
    D2LinkNodeStrc sTaskList; // self-linked head of this slot's task list
    D2LinkNodeStrc sSlotLink; // link in the gsTaskQueueListHead ring of slots
}; D2_PACKED_END
#endif // D2_DEFINED_D2TaskQueueSlotStrc
#ifndef D2_DEFINED_D2TimerStrc
#define D2_DEFINED_D2TimerStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TimerStrc {
    eD2TimerType nTimerType; // the type of the timer, this varies between unit types
    uint8_t field_0x1;
    uint16_t nFlags;
    int nFrame;
    struct D2UnitStrc * pUnit; // the unit the timer is assigned to
    int nUnitGUID; // the global unique identifier of the unit the list is assigned to
    eD2UnitType eUnitType; // the unit type of the unit this timer is assigned to
    int32_t nEventKey; // passed to the timer callback as arg 4; mostly 0, sometimes an item GUID
    int32_t nEventData; // Second timer argument, passed to the callback as nEventData
    struct D2TimerStrc * pNextTimerList; // next timer in the type/frame bucket list; also the free-list link inside a pool
    struct D2TimerStrc * pPrevTimerList; // previous timer in the type/frame bucket list (sRemoveAndRecycleTimer, SetEventInternal)
    struct D2TimerStrc * pNextTimerOnUnit; // the next timer assigned to this unit
    struct D2TimerStrc * pPrevTimerOnUnit; // previous timer on the same unit: sAllocTimerToUnit links it
    BOOL (__fastcall *nfpTimerFunction)(::SGAMEDATA *, struct D2UnitStrc *, eD2TimerTypeDWORD, int32_t, int32_t); // function called when the timer ends
}; D2_PACKED_END
#endif // D2_DEFINED_D2TimerStrc
#ifndef D2_DEFINED_D2TimerListStrc
#define D2_DEFINED_D2TimerListStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TimerListStrc {
    D2TimerStrc pTimerList[600]; // allocated in realtime
    struct D2TimerStrc * pFirstList; // head of this pool's free-timer list (initially &pTimerList[0])
    struct D2TimerListStrc * pNextList; // unknown whenever it actually points to another TimerList, always NULL
}; D2_PACKED_END
#endif // D2_DEFINED_D2TimerListStrc
#ifndef D2_DEFINED_D2TradeItemUidPairStrc
#define D2_DEFINED_D2TradeItemUidPairStrc
struct D2TradeItemUidPairStrc {
    int nUID; // CreateStructure0xc stores its nUID argument
    uint32_t nUIDOther;
    struct D2TradeItemUidPairStrc * pNext; // next node; SetUidOther and PlrTradeFreeTradeCopyInventory walk it
};
#endif // D2_DEFINED_D2TradeItemUidPairStrc
#ifndef D2_DEFINED_D2TradeRecordStrc
#define D2_DEFINED_D2TradeRecordStrc
struct D2TradeRecordStrc {
    int32_t nSaveSize;
    void * pSaveBuffer;
    struct D2TradeItemUidPairStrc * pUidPairList;
    uint32_t nGoldOffered;
    uint32_t nGold;
    uint32_t dwAcceptLockEndTick;
};
#endif // D2_DEFINED_D2TradeRecordStrc
#ifndef D2_DEFINED_D2UnitDataPlayerArenaStrc
#define D2_DEFINED_D2UnitDataPlayerArenaStrc
struct D2UnitDataPlayerArenaStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    int nScore; // Arena score accumulator - modified by kills/deaths/suicides via D2ArenaTxt. Sent to clients as int16.
    int bScoreDirty; // Set to 1 when score changes, triggers broadcast via UpdatePlayerKillState
};
#endif // D2_DEFINED_D2UnitDataPlayerArenaStrc
#ifndef D2_DEFINED_D2UnitDataPlayerInteractedNPCStrc
#define D2_DEFINED_D2UnitDataPlayerInteractedNPCStrc
struct D2UnitDataPlayerInteractedNPCStrc {
    struct D2BitBufferStrc * pIntro;
    struct D2BitBufferStrc * pIntro2;
};
#endif // D2_DEFINED_D2UnitDataPlayerInteractedNPCStrc
#ifndef D2_DEFINED_D2UnitDataPlayerPetsStrc
#define D2_DEFINED_D2UnitDataPlayerPetsStrc
struct D2UnitDataPlayerPetsStrc {
    struct D2PetListStrc * pPetList; // Lists for each pet type
};
#endif // D2_DEFINED_D2UnitDataPlayerPetsStrc
#ifndef D2_DEFINED_D2UnitFindArgStrc
#define D2_DEFINED_D2UnitFindArgStrc
struct D2UnitFindArgStrc {
    int nFlags;
    int nPad04; // Unused; zeroed.
    struct D2UnitStrc * pAttacker;
    int nX;
    int nY;
    int nDistance;
    int nMaxArrayEntries;
    int nIndex;
    POINT * pCoords;
    int (__fastcall *fpUnitTest)(struct D2UnitStrc *, struct D2UnitFindArgStrc *);
    int nReserved28; // Unused; zeroed.
    int nReserved2c; // Unused; zeroed.
    int nReserved30; // Unused; zeroed.
    int nReserved34; // Unused; zeroed.
};
#endif // D2_DEFINED_D2UnitFindArgStrc
#ifndef D2_DEFINED_D2UnitNodeStrc
#define D2_DEFINED_D2UnitNodeStrc
struct D2UnitNodeStrc {
    struct D2UnitStrc * pUnit;
    struct D2NodeUnkownStrc * pUnknown;
    struct D2UnitNodeStrc * pPrev;
    struct D2UnitNodeStrc * pNext;
};
#endif // D2_DEFINED_D2UnitNodeStrc
#ifndef D2_DEFINED_D2UnitPartyControlSubSub
#define D2_DEFINED_D2UnitPartyControlSubSub
struct D2UnitPartyControlSubSub {
    int32_t nUnitGUID;
    struct D2UnitPartyControlSubSub * pNext;
};
#endif // D2_DEFINED_D2UnitPartyControlSubSub
#ifndef D2_DEFINED_D2UnitPlayerListStrc
#define D2_DEFINED_D2UnitPlayerListStrc
struct D2UnitPlayerListStrc {
    int32_t nUnitGUID;
    int32_t nRelationshipFlags; // Bitmask: 0x2=Muted, 0x4=Squelched, 0x8=Hostile
    int32_t nHostileDelay; // Timestamp for 10s waypoint/portal block after going hostile
    BOOL bIsPartied; // True if in same party
    struct D2UnitPlayerListStrc * pNext;
};
#endif // D2_DEFINED_D2UnitPlayerListStrc
#ifndef D2_DEFINED_D2UnitQuestDataListStrc
#define D2_DEFINED_D2UnitQuestDataListStrc
struct D2UnitQuestDataListStrc {
    struct D2QuestDataStrc * pQuestData;
    struct D2UnitQuestDataListStrc * pNext;
};
#endif // D2_DEFINED_D2UnitQuestDataListStrc
#ifndef D2_DEFINED_D2UnknownCreateMonsterStrc
#define D2_DEFINED_D2UnknownCreateMonsterStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2UnknownCreateMonsterStrc {
    struct SGAMEDATA * pGame;
    struct D2RoomStrc * pRoom;
    struct D2RoomCoordListStrc * pCoordList;
    int32_t nClassId;
    eD2MonsterAnimMode eMode;
    int nGUID;
    int nX;
    int nY;
    int32_t nSpawnRadius;
    int16_t nFlags;
}; D2_PACKED_END
#endif // D2_DEFINED_D2UnknownCreateMonsterStrc
#ifndef D2_DEFINED_D2UnknownItemRelatedStruct
#define D2_DEFINED_D2UnknownItemRelatedStruct
D2_PACKED_BEGIN struct __attribute__((packed)) D2UnknownItemRelatedStruct {
    char nEquipLoc; // 5-bit equip slot from save file
    uint8_t nStorageType; // 3-bit storage location/page from save file
    uint32_t nItemLevel;
    uint32_t nItemClassid;
    char Mode;
    char eQuality;
    int nPriceMaybe;
    uint32_t durability;
    uint32_t maxDurability;
    uint32_t nPosX;
    uint32_t nPosY;
    int dwFileIndex;
    eD2ItemFlag neD2ItemFlag;
    uint32_t nInitSeed;
    uint32_t nModSeed;
    char pageMaybe;
    char bGrade;
    char szCustomName[16]; // sPlrSaveCreateItemFromSaveData copies this NUL-terminated field into D2ItemGenContextStrc.szCustomName
    uint16_t wItemFormat;
    char szCode[4];
}; D2_PACKED_END
#endif // D2_DEFINED_D2UnknownItemRelatedStruct
#ifndef D2_DEFINED_D2WarpChanceStrc
#define D2_DEFINED_D2WarpChanceStrc
struct D2WarpChanceStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    int nChancePct;
    int nOffset;
};
#endif // D2_DEFINED_D2WarpChanceStrc

// Functions
namespace D2Game {
// Sets the global DontNoSafeGameBool flag. When true, suppresses game-save on exit; used to mark games that should not persist (e.g. aborted/error states).
void __fastcall PlayerSaveEnableSaveFileWriting(BOOL bEnable);
struct D2UnitStrc * __stdcall QServerFindUnitInFirstActiveGame(eD2UnitType eUnitType, DWORD dwUnitId);
} // namespace D2Game
namespace D2Game::GAME::Event {
void __fastcall SetEvent(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int eTimerType, int nDelay, int32_t nEventKey, int32_t nEventData);
} // namespace D2Game::GAME::Event
namespace D2Game::GAME::Server {
void __stdcall InitServer();
void __stdcall ShutdownServer();
int __stdcall FreeServer();
void __stdcall SetForcedGameSeed(uint32_t dwForcedSeed);
void HandleAnyIncomingPacket();
void __fastcall Unlock(::SGAMEDATA * pGame);
void __stdcall InitStartingAct(int nAct);
void __stdcall QServerShutdownAllGames();
int32_t __stdcall GetUnitCountByServerId(uint16_t nServerId);
int32_t __stdcall SrvProcessAllGames(int32_t bLimitFrameSkip);
int32_t __stdcall QServerDispatchAndCleanup(uint32_t * pTokenCursor, int32_t bForceDispatch);
int __stdcall QServerInitServerState();
} // namespace D2Game::GAME::Server
namespace D2Game::Monster {
int32_t __fastcall PlayerMultiplyer(int32_t nPlayers);
} // namespace D2Game::Monster
namespace D2Game::Objects::ObjectsRgn {
void __fastcall Debug(::SGAMEDATA * pGame);
} // namespace D2Game::Objects::ObjectsRgn
namespace D2Game::PLAYER::Player {
void __fastcall CommandPlayersX(DWORD count);
} // namespace D2Game::PLAYER::Player
namespace D2Game::Quests::QUESTS::A1Q2 {
void __fastcall ExecuteOnUnitFunc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
} // namespace D2Game::Quests::QUESTS::A1Q2
namespace D2Game::Seed {
__attribute__((noinline)) inline int32_t __fastcall RollBetweenMinAndMax(struct D2SeedStrc * pSeed, int32_t nMin, uint32_t nMax);
inline int32_t __fastcall RollRange(struct D2SeedStrc * pSeed, int32_t nMin, int32_t nMax);
__attribute__((noinline)) inline int32_t __fastcall RollRangeInclusive(struct D2SeedStrc * pSeed, int32_t nMinValue, int32_t nMaxValue);
} // namespace D2Game::Seed
namespace D2Game::SKILLS::SkillEMonst {
BOOL __fastcall BaalWaveFunc(::SGAMEDATA * pGame, struct D2UnitStrc * pAttacker, struct D2UnitStrc * pUnit, int32_t nSkillLvl, uint32_t nCallbackArg);
} // namespace D2Game::SKILLS::SkillEMonst

namespace D2Game::Seed {
#ifndef D2_DEFINED_INLINE_RollBetweenMinAndMax
#define D2_DEFINED_INLINE_RollBetweenMinAndMax
__attribute__((noinline)) inline int32_t __fastcall RollBetweenMinAndMax(D2SeedStrc * pSeed, int32_t nMin, uint32_t nMax) {
    return D2_SeedRollLimited(pSeed, nMax) + nMin;
}
#endif
#ifndef D2_DEFINED_INLINE_RollRange
#define D2_DEFINED_INLINE_RollRange
inline int32_t __fastcall RollRange(D2SeedStrc * pSeed, int32_t nMin, int32_t nMax) {
    uint32_t dSeedResult;
    if (nMax <= nMin) {
      return nMin;
    }

    uint32_t nRangeWidth = nMax - nMin;
    if (nRangeWidth & nRangeWidth - 1) {
      dSeedResult = D2_SeedRoll(pSeed);
      return (int)(dSeedResult % nRangeWidth) + nMin;
    }

    dSeedResult = D2_SeedRoll(pSeed);
    return (nRangeWidth - 1 & dSeedResult) + nMin;
}
#endif
#ifndef D2_DEFINED_INLINE_RollRangeInclusive
#define D2_DEFINED_INLINE_RollRangeInclusive
__attribute__((noinline)) inline int32_t __fastcall RollRangeInclusive(D2SeedStrc * pSeed, int32_t nMinValue, int32_t nMaxValue) {
    if (nMinValue >= nMaxValue) {
      return nMinValue;
    }

    uint32_t nRandResult = D2Common::Seed::RandomRandomNumberSelector(pSeed, nMaxValue - nMinValue + 1);
    return nRandResult + nMinValue;
}
#endif
} // namespace D2Game::Seed
