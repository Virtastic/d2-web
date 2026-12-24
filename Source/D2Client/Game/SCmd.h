#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SCmdPlayerCommonStatChangeBigDecodedStrc;
struct D2SCmdPlayerCommonStatChangeMediumDecodedStrc;
struct D2SCmdPlayerCommonStatChangeSmallDecodedStrc;
struct D2SCmdNewActStrc;
struct D2SCmdSetSkillItemRefsStrc;
struct D2SCmdChatStartStrc;
struct D2SCmdPresetTalkStrc;
struct D2SCmdInteractionEnableStrc;
struct D2SCmdTransactionResultsStrc;
struct D2SCmdPlaySoundStrc;
struct D2SCmdSkillIDStrc;
struct D2SCmdSkillXYStrc;
struct D2SCmdAddToMercenaryListStrc;
struct D2SCmdActTimeOfDayStrc;
struct D2SCmdNewClientStrc;
struct D2SCmdQuestAlertStrc;
struct D2SCmdUnitChangeMonsterXYPathStrc;
struct D2SCmdUnitChangeMonsterIDPathStrc;
struct D2SCmdCreateMissileStrc;
struct D2SCmdChatEndStrc;
struct D2SCmdUpdatePetStrc;
struct D2SCmdPartyStatUpdateStrc;
struct D2SCmdUpdatePetParamsStrc;
struct D2SCmdLinkTownPortalStrc;
struct D2SCmdPlayerButtonStrc;
struct D2SCmdPlayerFlagsStrc;
struct D2SCmdPlayerPartyStrc;
struct D2SCmdLinkDeadBodyStrc;
struct D2SCmdPartyLocUpdateStrc;
struct D2SCmdWelcomeBackStrc;
struct D2ServerCmdStrc;
struct D2UnitStrc;
typedef int eD2ItemFlag;
typedef uint32_t eD2UnitStat;
#ifndef D2_DEFINED_FN_D2NET_CLIENT_D2GStoCLT
#define D2_DEFINED_FN_D2NET_CLIENT_D2GStoCLT
typedef void (__fastcall *D2NET_CLIENT_D2GStoCLT)(char * pBytes);
#endif
#ifndef D2_DEFINED_FN_D2NET_CLIENT_D2GStoCLT_Unit
#define D2_DEFINED_FN_D2NET_CLIENT_D2GStoCLT_Unit
typedef void (__fastcall *D2NET_CLIENT_D2GStoCLT_Unit)(struct D2UnitStrc * pUnit, char * pBytes);
#endif

#ifndef D2_DEFINED_D2CCmdPartyParamSendStrc
#define D2_DEFINED_D2CCmdPartyParamSendStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdPartyParamSendStrc {
    uint8_t nId;
    uint8_t nActionType;
    uint8_t bToggle;
    int nPlayerGUID;
}; D2_PACKED_END

#endif // D2_DEFINED_D2CCmdPartyParamSendStrc
#ifndef D2_DEFINED_D2SCmdNewGameStrc
#define D2_DEFINED_D2SCmdNewGameStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdNewGameStrc {
    D2SCmdNewGameStrc() = default;
    D2SCmdNewGameStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2SCmdNewGameStrc(uint8_t nPacketId, uint8_t nDifficulty, uint32_t dwArenaFlags, uint8_t nExpansion, uint8_t nLadder) : nPacketId(nPacketId), nDifficulty(nDifficulty), dwArenaFlags(dwArenaFlags), nExpansion(nExpansion), nLadder(nLadder) {}

    uint8_t nPacketId;
    uint8_t nDifficulty;
    uint32_t dwArenaFlags;
    uint8_t nExpansion;
    uint8_t nLadder;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdNewGameStrc
#ifndef D2_DEFINED_D2SCmdNewUnitStrc
#define D2_DEFINED_D2SCmdNewUnitStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdNewUnitStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nClassId;
    uint16_t wX;
    uint16_t wY;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdNewUnitStrc
#ifndef D2_DEFINED_D2SCmdRemoveUnitStrc
#define D2_DEFINED_D2SCmdRemoveUnitStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdRemoveUnitStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdRemoveUnitStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeStrc
#define D2_DEFINED_D2SCmdUnitChangeStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nMessageType;
    uint8_t nHitClass;
    uint8_t nHpPercent;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdUnitChangeStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeXYStrc
#define D2_DEFINED_D2SCmdUnitChangeXYStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeXYStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nMessageType;
    uint16_t wX;
    uint16_t wY;
    uint8_t nHitClass;
    uint8_t nHpPercent;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdUnitChangeXYStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeIDStrc
#define D2_DEFINED_D2SCmdUnitChangeIDStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeIDStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nMessageType;
    uint8_t bIsTargetable;
    uint32_t dwAnimMode;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdUnitChangeIDStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeXYPosStrc
#define D2_DEFINED_D2SCmdUnitChangeXYPosStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeXYPosStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nMessageType;
    uint16_t wX;
    uint16_t wY;
    uint8_t nHitClass;
    uint16_t wX2;
    uint16_t wY2;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdUnitChangeXYPosStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeIDPosStrc
#define D2_DEFINED_D2SCmdUnitChangeIDPosStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeIDPosStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nMessageType;
    uint8_t nTargetType;
    uint32_t dwTargetGUID;
    uint16_t wX;
    uint16_t wY;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdUnitChangeIDPosStrc
#ifndef D2_DEFINED_D2SCmdUnitDoOverlayStrc
#define D2_DEFINED_D2SCmdUnitDoOverlayStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitDoOverlayStrc {
    D2SCmdUnitDoOverlayStrc() = default;
    D2SCmdUnitDoOverlayStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2SCmdUnitDoOverlayStrc(uint8_t nPacketId, uint8_t nUnitType, uint32_t dwUnitGUID, uint16_t wOverlayId) : nPacketId(nPacketId), nUnitType(nUnitType), dwUnitGUID(dwUnitGUID), wParam(wOverlayId) {}

    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint16_t wParam;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdUnitDoOverlayStrc
#ifndef D2_DEFINED_D2SCmdWarpXYStrc
#define D2_DEFINED_D2SCmdWarpXYStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdWarpXYStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint16_t wX;
    uint16_t wY;
    uint8_t bWarpFade;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdWarpXYStrc
#ifndef D2_DEFINED_D2SCmdStatChangePlayerStrc
#define D2_DEFINED_D2SCmdStatChangePlayerStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdStatChangePlayerStrc {
    uint8_t nPacketId;
    uint32_t dwUnitGUID;
    uint8_t nAttributeId;
    uint32_t dwValue;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdStatChangePlayerStrc
#ifndef D2_DEFINED_D2SCmdSetSkillStrc
#define D2_DEFINED_D2SCmdSetSkillStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdSetSkillStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nSkillSlot;
    uint16_t wSkillId;
    uint32_t dwSkillOwnerGUID;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdSetSkillStrc
#ifndef D2_DEFINED_D2SCmdGameQuestRecordStrc
#define D2_DEFINED_D2SCmdGameQuestRecordStrc
struct D2SCmdGameQuestRecordStrc {
    uint8_t nPacketId;
    uint8_t szQuestBits[96]; // game quest record, raw copy of pQuestControl->pQuestFlags
};

#endif // D2_DEFINED_D2SCmdGameQuestRecordStrc
#ifndef D2_DEFINED_D2SCmdSetSpellIconStrc
#define D2_DEFINED_D2SCmdSetSpellIconStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdSetSpellIconStrc {
    D2SCmdSetSpellIconStrc() = default;
    D2SCmdSetSpellIconStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2SCmdSetSpellIconStrc(uint8_t nPacketId, uint8_t nItemSlot, uint32_t nUnitGUID, uint16_t nSkillId) : nPacketId(nPacketId), nItemSlot(nItemSlot), nUnitGUID(nUnitGUID), nSkillId(nSkillId) {}

    uint8_t nPacketId;
    uint8_t nItemSlot; // 0xff when the unit GUID is used
    uint32_t nUnitGUID;
    uint16_t nSkillId;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdSetSpellIconStrc
#ifndef D2_DEFINED_D2SCmdItemSetFlagStrc
#define D2_DEFINED_D2SCmdItemSetFlagStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdItemSetFlagStrc {
    uint8_t nPacketId;
    uint32_t dwItemGUID;
    eD2ItemFlag eItemFlag;
    BOOL bSet;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdItemSetFlagStrc
#ifndef D2_DEFINED_D2SCmdQuestDataStrc
#define D2_DEFINED_D2SCmdQuestDataStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdQuestDataStrc {
    uint8_t nPacketId; // 0x50
    uint16_t nMessageType; // 1/2/4/0xd/0x17 or quest id (Q36)
    uint16_t aPayload[6]; // word stores at +3,+5,+7; stone-order word loop from +3
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdQuestDataStrc
#ifndef D2_DEFINED_D2SCmdNewObjectStrc
#define D2_DEFINED_D2SCmdNewObjectStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdNewObjectStrc {
    uint8_t nPacketId;
    uint8_t nObjectType;
    uint32_t dwObjectGUID;
    uint16_t wClassId;
    uint16_t wX;
    uint16_t wY;
    uint8_t nState;
    uint8_t nInteraction;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdNewObjectStrc
#ifndef D2_DEFINED_D2SCmdChangeMonsterUnitStrc
#define D2_DEFINED_D2SCmdChangeMonsterUnitStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdChangeMonsterUnitStrc {
    uint8_t nPacketId;
    uint32_t dwUnitGUID;
    uint8_t nUnitType;
    uint16_t wNameSeed;
    uint16_t wUMods01;
    uint16_t wUMod2;
    uint16_t wIsChampion;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdChangeMonsterUnitStrc
#ifndef D2_DEFINED_D2SCmdRemoveClientStrc
#define D2_DEFINED_D2SCmdRemoveClientStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdRemoveClientStrc {
    uint8_t nPacketId;
    uint32_t dwPlayerGUID;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdRemoveClientStrc
#ifndef D2_DEFINED_D2SCmdPortalFlagsStrc
#define D2_DEFINED_D2SCmdPortalFlagsStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdPortalFlagsStrc {
    uint8_t nPacketId;
    uint32_t dwFlags;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdPortalFlagsStrc
#ifndef D2_DEFINED_D2SCmdInteractionStopStrc
#define D2_DEFINED_D2SCmdInteractionStopStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdInteractionStopStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nUnused;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdInteractionStopStrc
#ifndef D2_DEFINED_D2SCmdScoreUpdateStrc
#define D2_DEFINED_D2SCmdScoreUpdateStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdScoreUpdateStrc {
    uint8_t nPacketId;
    uint32_t dwUnitGUID;
    uint16_t wKillCount;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdScoreUpdateStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeMonsterXYNoPathStrc
#define D2_DEFINED_D2SCmdUnitChangeMonsterXYNoPathStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeMonsterXYNoPathStrc {
    uint8_t nPacketId;
    uint32_t dwMonsterGUID;
    uint8_t nState;
    uint16_t wX;
    uint16_t wY;
    uint8_t nModeParam;
    uint8_t nHitClass;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdUnitChangeMonsterXYNoPathStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeMonsterXYPositionStrc
#define D2_DEFINED_D2SCmdUnitChangeMonsterXYPositionStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeMonsterXYPositionStrc {
    uint8_t nPacketId;
    uint32_t dwMonsterGUID;
    uint8_t nAction;
    uint16_t wX;
    uint16_t wY;
    uint8_t nModeParam;
    uint8_t nHitClass;
    uint16_t wX2;
    uint16_t wY2;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdUnitChangeMonsterXYPositionStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeMonsterIDPositionStrc
#define D2_DEFINED_D2SCmdUnitChangeMonsterIDPositionStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeMonsterIDPositionStrc {
    uint8_t nPacketId;
    uint32_t dwMonsterGUID;
    uint8_t nAttackType;
    uint8_t nTargetUnitType;
    uint32_t dwTargetGUID;
    uint8_t nModeParam;
    uint16_t wX;
    uint16_t wY;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdUnitChangeMonsterIDPositionStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeMonsterNeutralStrc
#define D2_DEFINED_D2SCmdUnitChangeMonsterNeutralStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeMonsterNeutralStrc {
    uint8_t nPacketId;
    uint32_t dwMonsterGUID;
    uint16_t wX;
    uint16_t wY;
    uint8_t nHpPercent128;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdUnitChangeMonsterNeutralStrc
#ifndef D2_DEFINED_D2SCmdSynchDeadBodyStrc
#define D2_DEFINED_D2SCmdSynchDeadBodyStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdSynchDeadBodyStrc {
    uint8_t nPacketId;
    uint8_t bAssign;
    uint32_t dwPlayerGUID;
    uint32_t dwCorpseGUID;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdSynchDeadBodyStrc
#ifndef D2_DEFINED_D2SCmdTradeGoldStrc
#define D2_DEFINED_D2SCmdTradeGoldStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdTradeGoldStrc {
    uint8_t nPacketId;
    uint8_t nTradeId;
    uint32_t dwGold;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdTradeGoldStrc
#ifndef D2_DEFINED_D2SCmdSyncHotkeysStrc
#define D2_DEFINED_D2SCmdSyncHotkeysStrc
struct D2SCmdSyncHotkeysStrc {
    D2SCmdSyncHotkeysStrc() = default;
    D2SCmdSyncHotkeysStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2SCmdSyncHotkeysStrc(uint8_t nPacketId, uint8_t nHotkeySlot, uint16_t wSkillId, uint32_t dwHotkeyArg) : nPacketId(nPacketId), nHotkeySlot(nHotkeySlot), wSkillId(wSkillId), dwHotkeyArg(dwHotkeyArg) {}

    uint8_t nPacketId; // 0x7B
    uint8_t nHotkeySlot;
    uint16_t wSkillId; // skill id in the low 12 bits, 0x8000 = left-hand skill
    uint32_t dwHotkeyArg;
};

#endif // D2_DEFINED_D2SCmdSyncHotkeysStrc
#ifndef D2_DEFINED_D2SCmdSetItemBrokenStrc
#define D2_DEFINED_D2SCmdSetItemBrokenStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdSetItemBrokenStrc {
    uint8_t nPacketId;
    uint8_t nOwnerUnitType;
    uint32_t dwOwnerGUID;
    uint32_t dwItemGUID;
    uint32_t dwItemState; // 0x100 broke, 0x200 repaired
    uint32_t dwBrokenFlag;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdSetItemBrokenStrc
#ifndef D2_DEFINED_D2SCmdLoadMonsterCofsStrc
#define D2_DEFINED_D2SCmdLoadMonsterCofsStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdLoadMonsterCofsStrc {
    uint8_t nPacketId;
    uint32_t dwUnused;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdLoadMonsterCofsStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdSetAllSkillsEntryStrc {
    uint16_t wSkillId;
    uint8_t nSkillLevel;
}; D2_PACKED_END

#ifndef D2_DEFINED_D2SCmdDeadHirelingStrc
#define D2_DEFINED_D2SCmdDeadHirelingStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdDeadHirelingStrc {
    uint8_t nPacketId;
    uint16_t wMercNameId;
    uint32_t dwReviveCost;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdDeadHirelingStrc
#ifndef D2_DEFINED_D2SCmdProgressiveSkillStrc
#define D2_DEFINED_D2SCmdProgressiveSkillStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdProgressiveSkillStrc {
    uint8_t nPacketId;
    uint8_t nProgressParam;
    uint16_t wSkillId;
    uint16_t wSkillLevel;
    uint8_t nCasterType;
    uint32_t dwCasterGUID;
    uint8_t nTargetType;
    uint32_t dwTargetGUID;
    uint32_t dwTargetX;
    uint32_t dwTargetY;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdProgressiveSkillStrc
#ifndef D2_DEFINED_D2SCmdForceStopSkillStrc
#define D2_DEFINED_D2SCmdForceStopSkillStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdForceStopSkillStrc {
    D2SCmdForceStopSkillStrc() = default;
    D2SCmdForceStopSkillStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2SCmdForceStopSkillStrc(uint8_t nPacketId, uint8_t nUnitType, uint32_t dwUnitGUID, uint16_t wSkillId) : nPacketId(nPacketId), nUnitType(nUnitType), dwUnitGUID(dwUnitGUID), wSkillId(wSkillId) {}

    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint16_t wSkillId;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdForceStopSkillStrc
#ifndef D2_DEFINED_D2SCmdUnitStateOnExStrc
#define D2_DEFINED_D2SCmdUnitStateOnExStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitStateOnExStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nStateId;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdUnitStateOnExStrc
#ifndef D2_DEFINED_D2SCmdUnitStateOnValExStrc
#define D2_DEFINED_D2SCmdUnitStateOnValExStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitStateOnValExStrc {
    uint8_t nPacketId; // 0xA8
    uint8_t nUnitType;
    int32_t nUnitGUID;
    uint8_t nPacketSize;
    uint8_t nStateId;
    uint8_t aBitStream[244];
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdUnitStateOnValExStrc
#ifndef D2_DEFINED_D2SCmdUnitStateOffExStrc
#define D2_DEFINED_D2SCmdUnitStateOffExStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitStateOffExStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nStateId;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdUnitStateOffExStrc
#ifndef D2_DEFINED_D2SCmdUnitStateAllExStrc
#define D2_DEFINED_D2SCmdUnitStateAllExStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitStateAllExStrc {
    uint8_t nPacketId; // 0xAA
    uint8_t nUnitType;
    int32_t nUnitGUID;
    uint8_t nPacketSize;
    uint8_t aBitStream[244];
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdUnitStateAllExStrc
#ifndef D2_DEFINED_D2SCmdHealthUpdateStrc
#define D2_DEFINED_D2SCmdHealthUpdateStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdHealthUpdateStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nHpPercent128;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdHealthUpdateStrc
#ifndef D2_DEFINED_D2SCmdWardenDataStrc
#define D2_DEFINED_D2SCmdWardenDataStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdWardenDataStrc {
    uint8_t nPacketId; // 0xAE
    uint16_t nDataSize; // word SI
    uint8_t aData[509];
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdWardenDataStrc
#ifndef D2_DEFINED_D2NET_CLIENT_D2GS_ServerToClient
#define D2_DEFINED_D2NET_CLIENT_D2GS_ServerToClient
struct D2NET_CLIENT_D2GS_ServerToClient {
    void (__fastcall *fpIncomingHandler)(char *);
    int32_t nExpectedSize;
    void (__fastcall *fpIncomingHandlerUnit)(struct D2UnitStrc *, char *);
};

#endif // D2_DEFINED_D2NET_CLIENT_D2GS_ServerToClient
#ifndef D2_DEFINED_D2RosterMercArg
#define D2_DEFINED_D2RosterMercArg
struct D2RosterMercArg {
    int nSeed;
    int nInitSeed;
    int nZero;
};

#endif // D2_DEFINED_D2RosterMercArg
struct D2SCmdPayload_5u32_u8 {
    uint32_t aData[5];
    uint8_t nPacketTail;
    uint8_t field_0x15;
    uint8_t field_0x16;
    uint8_t field_0x17;
};

struct D2SCmdPayload_u32_u16 {
    D2SCmdPayload_u32_u16() = default;
    D2SCmdPayload_u32_u16(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2SCmdPayload_u32_u16(uint32_t dwPacketHead, uint16_t wPacketBody) : dwPacketHead(dwPacketHead), wPacketBody(wPacketBody) {}

    uint32_t dwPacketHead;
    uint16_t wPacketBody;
    uint8_t field_0x6;
    uint8_t field_0x7;
};

struct D2SCmdPayload_u32_u16_u8 {
    D2SCmdPayload_u32_u16_u8() = default;
    D2SCmdPayload_u32_u16_u8(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2SCmdPayload_u32_u16_u8(uint32_t dwPacketHead, uint16_t wPacketBody, uint8_t nPacketTail) : dwPacketHead(dwPacketHead), wPacketBody(wPacketBody), nPacketTail(nPacketTail) {}

    uint32_t dwPacketHead;
    uint16_t wPacketBody;
    uint8_t nPacketTail;
    uint8_t field_0x7;
};

#ifndef D2_DEFINED_D2ServerMessageHandleStrc
#define D2_DEFINED_D2ServerMessageHandleStrc
struct D2ServerMessageHandleStrc {
    uint32_t nSkillId;
    uint32_t nItemId;
    uint32_t nTargetUnitType;
    uint32_t nTargetUnitId;
    uint32_t nSkillLvl;
    uint32_t nMaxDistance;
    int32_t nTargetX; // Target X coordinate (zeroed before HandleMessage dispatch)
};

#endif // D2_DEFINED_D2ServerMessageHandleStrc
namespace D2Client::GAME::SCmd {

int32_t __stdcall GetTxtMonStatsSize();
void __fastcall ClearPlayerTradeFields(struct D2UnitStrc * pUnit);
void __stdcall SaveCharacter();
void __fastcall SCmdConnectionState(uint8_t * pBytes, uint32_t nSize);
void __fastcall SCmdNewGame(struct D2SCmdNewGameStrc * pBytes);
void __fastcall SCmdNewAct(struct D2SCmdNewActStrc * pBytes);
void __fastcall ReceiveIgnoreShared3(char * pBytes);
void __stdcall SCmdLoadSuccess();
void __fastcall SCmdStartAct(char * pBytes);
// The teardown that undoes 0x04.
void __fastcall SCmdUnloadComplete(char * pBytes);
void __fastcall SCmdEndGame(char * pBytes);
void __fastcall SCmdNewRoom(char * pBytes);
void __fastcall SCmdRemoveRoom(char * pBytes);
void __fastcall SCmdAssignLevelWarp(struct D2SCmdNewUnitStrc * pBytes);
void __fastcall SCmdNewObject(struct D2SCmdNewObjectStrc * pBytes);
void __fastcall SCmdQuestStatus(char * pBytes);
void __fastcall SCmdRemoveObject(struct D2SCmdRemoveUnitStrc * pBytes);
void __fastcall SCmdUnitCtrl(char * pBytes);
void __fastcall SCmdUnitChange(struct D2UnitStrc * pUnit, struct D2SCmdUnitChangeStrc * pBytes);
void __fastcall SCmdUnitChangeXY(struct D2UnitStrc * pUnit, struct D2SCmdUnitChangeXYStrc * pBytes);
void __fastcall SCmdUnitChangeID(struct D2UnitStrc * pUnit, struct D2SCmdUnitChangeIDStrc * pBytes);
void __fastcall SCmdUnitChangeXYPos(struct D2UnitStrc * pUnit, struct D2SCmdUnitChangeXYPosStrc * pBytes);
void __fastcall SCmdUnitChangeIDPos(struct D2UnitStrc * pUnit, struct D2SCmdUnitChangeIDPosStrc * pBytes);
void __fastcall SCmdUnitChangeMonsterXYPath(struct D2UnitStrc * pUnit, struct D2SCmdUnitChangeMonsterXYPathStrc * pBytes);
void __fastcall SCmdUnitChangeMonsterIDPath(struct D2UnitStrc * pUnit, struct D2SCmdUnitChangeMonsterIDPathStrc * pBytes);
void __fastcall SCmdUnitChangeMonsterXYNoPath(struct D2UnitStrc * pUnit, struct D2SCmdUnitChangeMonsterXYNoPathStrc * pBytes);
void __fastcall D2GSReceiveNpcStateToEntity(struct D2UnitStrc * pUnit, char * pBytes);
void __fastcall SCmdUnitChangeMonsterXYPosition(struct D2UnitStrc * pUnit, struct D2SCmdUnitChangeMonsterXYPositionStrc * pBytes);
void __fastcall SCmdUnitChangeMonsterIDPosition(struct D2UnitStrc * pUnit, struct D2SCmdUnitChangeMonsterIDPositionStrc * pBytes);
void __fastcall SCmdUnitChangeMonsterNeutral(struct D2UnitStrc * pUnit, struct D2SCmdUnitChangeMonsterNeutralStrc * pBytes);
void __fastcall SCmdUnitIgnore(struct D2UnitStrc * pUnit, char * pBytes);
void __fastcall SCmdUnitIgnore2(struct D2UnitStrc * pUnit, char * pBytes);
void __fastcall SCmdUnitIgnore3(struct D2UnitStrc * pUnit, char * pBytes);
void __fastcall SCmdUnitIgnore4(struct D2UnitStrc * pUnit, char * pBytes);
void __fastcall SCmdUnitIgnore5(struct D2UnitStrc * pUnit, char * pBytes);
void __fastcall SCmdUnitDoOverlay(struct D2SCmdUnitDoOverlayStrc * pBytes);
void __fastcall SCmdIgnore(char * pBytes);
void __fastcall SCmdIgnore2(char * pBytes);
void __fastcall SCmdIgnore3(char * pBytes);
void __fastcall SCmdWarpXY(struct D2SCmdWarpXYStrc * pBytes);
void __fastcall SCmdUnitPath(struct D2UnitStrc * pUnit, char * pBytes);
void __fastcall SCmdUpdate(char * pBytes);
void __fastcall SCmdInteractionEnable(struct D2SCmdInteractionEnableStrc * pBytes);
void __fastcall SCmdInteractionStop(struct D2SCmdInteractionStopStrc * pBytes);
void __fastcall SCmdGameQuestRecord(struct D2SCmdGameQuestRecordStrc * pBytes);
void __fastcall RecalcInventoryItemStats(struct D2UnitStrc * pUnit);
void __fastcall SCmdUpdateMonsterStat(uint8_t * pBytes);
void __fastcall SCmdProgressiveSkill(struct D2SCmdProgressiveSkillStrc * pBytes);
void __fastcall SCmdForceStopSkill(struct D2SCmdForceStopSkillStrc * pBytes);
void __fastcall SCmdPreloadMonster(char * pBytes);
void __fastcall SCmdStatChangeControlGoldByteDelta(char * pBytes);
void __fastcall SCmdSetPlayerStat(struct D2SCmdStatChangePlayerStrc * pBytes);
void __fastcall SCmdPlayerCommonStatChangeBig(char * pBytes);
void __fastcall SCmdPlayerCommonStatChangeMedium(char * pBytes);
void __fastcall SCmdUpdateStaminaAndPosition(char * pBytes);
void __fastcall SCmdSetSkillLevel(char * pBytes);
void __fastcall D2GSReceiveSkillTabBonusDelta(char * pBytes);
void __fastcall SCmdSetAllSkills(char * pBytes);
void __fastcall SCmdSetSkillItemRefS(struct D2SCmdSetSkillItemRefsStrc * pBytes);
void __fastcall SCmdSetSkill(struct D2SCmdSetSkillStrc * pBytes);
void __fastcall SCmdSetSpawnerMonster(char * pBytes);
void __fastcall SCmdItemSkillID(char * pBytes);
void __fastcall SCmdItemSkillXY(char * pBytes);
void __fastcall SCmdSkillID(struct D2UnitStrc * pUnit, struct D2SCmdSkillIDStrc * pBytes);
void __fastcall SCmdSkillXY(struct D2UnitStrc * pUnit, struct D2SCmdSkillXYStrc * pBytes);
void __fastcall SCmdChatStart(struct D2SCmdChatStartStrc * pBytes);
void __fastcall SCmdClearHoverText(struct D2SCmdChatEndStrc * pBytes);
void __fastcall SCmdEventMessage(char * pBytes);
void __fastcall SCmdPresetTalk(struct D2SCmdPresetTalkStrc * pBytes);
void __fastcall SCmdTransactionResults(struct D2SCmdTransactionResultsStrc * pBytes);
void __fastcall SCmdPlaySound(struct D2SCmdPlaySoundStrc * pBytes);
void __fastcall SCmdItemUpdateStat(char * pBytes);
void __fastcall SCmdAssignCursorItem(struct D2SCmdSetSpellIconStrc * pBytes);
void __fastcall SCmdSetItemFlag(struct D2SCmdItemSetFlagStrc * pBytes);
void __fastcall SCmdRemoveCursorItem(char * pBytes);
void __fastcall SCmdIgnore4(char * pBytes);
void __fastcall D2GSReceiveRecalcEquippedItems(char * pBytes);
void __fastcall D2GSReceiveRecalcEquippedItems2(char * pBytes);
void __fastcall SCmdUpdateEnvironment(struct D2SCmdActTimeOfDayStrc * pBytes);
void __fastcall SCmdQuestSpecial(struct D2SCmdQuestDataStrc * pBytes);
void __fastcall SCmdIgnore5(char * pBytes);
void __fastcall SCmdInitMercenaryList(char * pBytes);
void __fastcall SCmdAddToMercenaryList(struct D2SCmdAddToMercenaryListStrc * pBytes);
void __fastcall SCmdChangeMonsterUnit(struct D2SCmdChangeMonsterUnitStrc * pBytes);
void __fastcall SCmdHoradricCube(char * pBytes);
void __fastcall SCmdNewPlayerUnit(char * pBytes);
void __fastcall SCmdPlayerJoined(struct D2SCmdNewClientStrc * pBytes);
void __fastcall SCmdPlayerLeft(struct D2SCmdRemoveClientStrc * pBytes);
void __fastcall SCmdQuestState(struct D2SCmdQuestAlertStrc * pBytes);
void __fastcall SCmdQuestPicks(char * pBytes);
void __fastcall SCmdWelcomeBack(struct D2SCmdWelcomeBackStrc * pBytes);
void __fastcall SCmdClearInventory(char * pBytes);
void __fastcall SCmdPortalFlags(struct D2SCmdPortalFlagsStrc * pBytes);
void __fastcall SCmdSetWarpDest(char * pBytes);
void __fastcall SCmdPlayCutScene(char * pBytes);
void __fastcall SCmdWaypointMenu(char * pBytes);
void __fastcall SCmdScoreUpdate(struct D2SCmdScoreUpdateStrc * pPacket);
void __fastcall SCmdIgnore6(char * pBytes);
void __fastcall SCmdCreateMissile(struct D2SCmdCreateMissileStrc * pBytes);
void __fastcall SCmdAssignPlayerToCorpse(struct D2SCmdSynchDeadBodyStrc * pBytes);
void __fastcall SCmdUpdateRoster(char * pBytes);
void __fastcall SCmdTradeRequest(uint8_t * pBytes);
void __fastcall SCmdTradeName(char * pBytes);
void __fastcall SCmdTradeGold(struct D2SCmdTradeGoldStrc * pBytes);
void __fastcall SCmdUpdatePet(struct D2SCmdUpdatePetStrc * pBytes);
void __fastcall SCmdAssignMerc(struct D2SCmdUpdatePetParamsStrc * pBytes);
void __fastcall SCmdSyncHotkeys(struct D2SCmdSyncHotkeysStrc * pBytes);
void __fastcall SCmdSetItemUnused(char * pBytes);
void __fastcall SCmdSetItemState(struct D2SCmdSetItemBrokenStrc * pBytes);
void __fastcall SCmdLoadMonsterCofs(struct D2SCmdLoadMonsterCofsStrc * pBytes);
void __fastcall SCmdPartyMemberUpdate(struct D2SCmdPartyStatUpdateStrc * pBytes);
void __fastcall SCmdPartyLocUpdate(struct D2SCmdPartyLocUpdateStrc * pBytes);
void __fastcall SCmdLinkTownPortal(struct D2SCmdLinkTownPortalStrc * pBytes);
void __fastcall SCmdQuestEventTrigger(char * pBytes);
void __fastcall SCmdNpcInteract(char * pBytes);
void __fastcall SCmdPlayerButton(struct D2SCmdPlayerButtonStrc * pBytes);
void __fastcall SCmdPlayerFlags(struct D2SCmdPlayerFlagsStrc * pBytes);
void __fastcall SCmdPlayerParty(struct D2SCmdPlayerPartyStrc * pPacket);
void __fastcall SCmdLinkDeadBody(struct D2SCmdLinkDeadBodyStrc * pBytes);
// Packet 0x9B: hands the unsigned words at +1 and +3 to SetPlayersMercInfo.
void __fastcall SCmdDeadHireling(struct D2SCmdDeadHirelingStrc * pBytes);
void __fastcall D2GSIncoming0x9(char * pBytes);
void __fastcall SCmdPong(char * pBytes);
void __fastcall SCmdItemEx(uint8_t * pBytes);
void __fastcall SCmdItemAction(uint8_t * pBytes);
void __fastcall SCmdCopyRunewordRecord(char * pBytes);
void __fastcall SCmdSetUnitState(struct D2SCmdUnitStateOnExStrc * pBytes);
void __fastcall SCmdUnitStateOnValEx(struct D2SCmdUnitStateOnValExStrc * pBytes);
void __fastcall SCmdUnitStateOffEx(struct D2SCmdUnitStateOffExStrc * pBytes);
void __fastcall SCmdUnitStateAllEx(struct D2SCmdUnitStateAllExStrc * pBytes);
void __fastcall SCmdUpdateLifePercent(struct D2SCmdHealthUpdateStrc * pBytes);
void __fastcall sSCmd_NewMonsterEx(char * pPacketData);
void __fastcall SCmdWardenData(struct D2SCmdWardenDataStrc * pBytes);
void __fastcall D2GSPacketHandleTo0xAF(char * pBytes, uint32_t nSize);
void __fastcall FreeServerCmd(struct D2UnitStrc * pUnit);
void __fastcall ProcessIncomingPacketBuffer(struct D2UnitStrc * pUnit);
// 9 internal functions (defined in .cpp)

} // namespace D2Client::GAME::SCmd