#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/D2Common.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2ClientStrc;
struct D2SCmdQuestEventTriggerStrc;
struct D2SCmdChatStartStrc;
struct D2SCmdPresetTalkStrc;
struct D2SCmdAddToMercenaryListStrc;
struct D2SCmdQuestDataStrc;
struct D2SCmdQuestAlertStrc;
struct D2SCmdCreateMissileStrc;
struct D2SCmdWelcomeBackStrc;
struct D2SCmdSystemMsgStrc;
struct D2PartyDataStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2LevelId;
typedef uint32_t eD2Skills;
typedef uint32_t eD2UnitType;

D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdNewRoomStrc {
    uint8_t nPacketId;
    uint16_t nTileX;
    uint16_t nTileY;
    uint8_t nLevelId;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdRemoveRoomStrc {
    uint8_t nPacketId;
    uint16_t nTileX;
    uint16_t nTileY;
    uint8_t nLevelId;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdStatChangeControlExpDwordStrc {
    uint8_t nPacketId;
    uint32_t dwExpDelta;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdStatChangeControlDwordStrc {
    uint8_t nPacketId;
    uint8_t nStatId;
    uint32_t dwValue;
}; D2_PACKED_END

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
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdItemAcceptStrc {
    uint8_t nPacketId; // 0x58
    uint32_t nUnitGUID;
    uint8_t nUIType;
    uint8_t nUIState;
}; D2_PACKED_END

struct D2SCmdQuestPicksStrc {
    uint8_t nPacketId;
    uint8_t nAvailableQuest[37];
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdSetWarpDestStrc {
    uint8_t nPacketId;
    uint8_t nPortalFlags;
    uint8_t nDestLevelId;
    uint32_t dwUnitGUID;
}; D2_PACKED_END

struct D2SCmdVideoPlayStrc {
    D2SCmdVideoPlayStrc() = default;
    D2SCmdVideoPlayStrc(uint16_t v) { *reinterpret_cast<uint16_t*>(this) = v; }
    operator uint16_t() const { return *reinterpret_cast<const uint16_t*>(this); }
    D2SCmdVideoPlayStrc(uint8_t byId, uint8_t byAct) : nId(byId), nAct(byAct) {}

    uint8_t nId;
    uint8_t nAct;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdWaypointListStrc {
    uint8_t nPacketId; // 0x63
    int32_t nUnitGUID;
    D2WaypointStrc sWaypoints;
}; D2_PACKED_END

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
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeMonsterIDNoPathStrc {
    uint8_t nPacketId;
    uint32_t dwMonsterGUID;
    uint8_t nExtraData;
    uint8_t nTargetUnitType;
    uint32_t dwTargetGUID;
    uint8_t nHpPercent;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUpdateRosterStrc {
    uint8_t nPacketId;
    uint32_t dwUnitGUID;
    uint16_t nPartyId;
    uint16_t nLevel;
    uint16_t wFlags;
    uint16_t wIsPartied;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdTradeNameStrc {
    uint8_t nPacketId; // 0x78
    char szName[16];
    int32_t nUnitGUID;
}; D2_PACKED_END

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
struct D2SCmdFlagDataStrc {
    uint8_t nPacketId; // 0x84
    uint8_t nFlag; // DL
    uint8_t aData[402];
};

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
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdHeartbeatPingStrc {
    uint8_t nPacketId;
    uint32_t adwZero[8];
}; D2_PACKED_END

#ifndef D2_DEFINED_D2SCmdPartyLocUpdateStrc
#define D2_DEFINED_D2SCmdPartyLocUpdateStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdPartyLocUpdateStrc {
    uint8_t nPacketId; // Packet opcode (0x90)
    uint32_t nPlayerGUID; // GUID of player whose roster position changed
    int32_t nPlayerX; // X-coordinate sent by server for roster update
    int32_t nPlayerY; // Y-coordinate sent by server for roster update
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdPartyLocUpdateStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdDeltaAllSkillsStrc {
    D2SCmdDeltaAllSkillsStrc() = default;
    D2SCmdDeltaAllSkillsStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2SCmdDeltaAllSkillsStrc(uint8_t byPacketId, uint32_t dwGUID, int8_t nDelta, uint8_t byElemType, uint8_t byPage) : nPacketId(byPacketId), dwUnitGUID(dwGUID), nBonusDelta(nDelta), nSkillElemType(byElemType), nSkillPage(byPage) {}

    uint8_t nPacketId;
    uint32_t dwUnitGUID;
    int8_t nBonusDelta;
    uint8_t nSkillElemType;
    uint8_t nSkillPage;
}; D2_PACKED_END

struct D2SCmdItemExStrc {
    uint8_t nPacketId;
    uint8_t nAction;
    uint8_t nFullPacketSize;
    uint8_t nCategory;
    int nItemGUID;
    char aBitStream[244];
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdItemUnitExStrc {
    uint8_t nPacketId; // 0x9D
    uint8_t nAction; // byte stack arg
    uint8_t nPacketSize;
    uint8_t nComponent;
    int32_t nItemGUID; // the item's GUID, or -1
    uint8_t nOwnerUnitType; // [pOwner] or 6
    int32_t nOwnerGUID; // the owner's GUID, or -1
    uint8_t aBitStream[244];
}; D2_PACKED_END

union D2SCmdStatChangeMonsterValueUnion {
    uint8_t nValue8;
    uint16_t nValue16;
    uint32_t nValue32;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2GSPacketSrv_CMD_BYTE_INT {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t nUnitGUID;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdTextDataStrc {
    uint8_t nPacketId; // 0x83 or 0x88
    char szText[4]; // unbounded strcpy in the original
    uint16_t nFlag;
    uint16_t nDataLen;
    uint16_t field_0x09;
    uint8_t aData[401];
}; D2_PACKED_END

union D2SCmdSkillUnion {
    D2SCmdSkillIDStrc p4C;
    D2SCmdSkillXYStrc p4D;
};

union D2SCmdPartyStatUnion {
    D2SCmdPartyStatUpdateStrc p7F;
    D2SCmdPartyLocUpdateStrc p90;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdStatChangeMonsterStrc {
    uint8_t nPacketId;
    uint8_t nStatId;
    uint32_t dwMercGUID;
    D2SCmdStatChangeMonsterValueUnion uValue;
}; D2_PACKED_END

#ifndef D2_DEFINED_D2SCmdItemSetFlagStrc
#define D2_DEFINED_D2SCmdItemSetFlagStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdItemSetFlagStrc {
    uint8_t nPacketId;
    uint32_t dwItemGUID;
    eD2ItemFlag eItemFlag;
    BOOL bSet;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdItemSetFlagStrc

namespace D2Game::GAME::SCmd {

void __fastcall SendStateCommand(struct D2ClientStrc * pClient, uint8_t nPacketId);
void __fastcall SendNewGame(struct D2ClientStrc * pClient, uint8_t nPacketId, ::SGAMEDATA * pGame);
// Server-to-client act load command. Opcode 0x03. Instructs client to load a new act.
void __fastcall SendNewAct(struct D2ClientStrc * pClient, uint8_t nPacketId, uint8_t nAct, uint32_t nMapSeed, uint32_t nAutomap, uint16_t nArea);
void __fastcall SendCmdByteInt(struct D2ClientStrc * pClient, uint8_t nPacketId, int nUnitType, int32_t nUnitGUID);
// Server-to-client portal flags notification. Opcode 0x5F, 5 bytes. Sends player's portal flags (GetPlayerPortalFlags) during character load sequence.
void __fastcall SendPortalFlags(struct D2ClientStrc * pClient, uint8_t nPacketId, uint32_t dwPortalFlags);
// Server-to-client NPC health update. Opcode 0x0C, 9 bytes.
void __fastcall SendUnitChange(struct D2ClientStrc * pClient, uint8_t nPacketId, uint8_t nUnitType, uint32_t nUnitGUID, uint8_t nMessageType, uint8_t nHitClass, uint8_t nHpPercent);
// Server-to-client object state update. Opcode 0x0E, 12 bytes.
void __fastcall SendUnitChangeID(struct D2ClientStrc * pClient, uint8_t nPacketId, uint8_t nObjectType, uint32_t dwUnitGUID, uint8_t nMessageType, uint8_t bIsTargetable, uint32_t nAnimMode);
// Server-to-client player stop message. Opcode 0x0D, 13 bytes. Sent when player stops moving.
void __fastcall SendUnitChangeXY(struct D2ClientStrc * pClient, uint8_t nPacketId, uint8_t nUnitType, uint32_t nUnitGUID, uint8_t nMessageType, uint16_t wX, uint16_t wY, uint8_t nHitClass, uint8_t nHpPercent);
// Server-to-client character to object message. Opcode 0x10, 16 bytes.
void __fastcall SendUnitChangeIDPos(struct D2ClientStrc * pClient, uint8_t nPacketId, uint8_t nUnitType, uint32_t dwGUID, uint8_t nMessageType, uint8_t nTargetType, uint32_t dwTargetGUID, uint16_t wX, uint16_t wY);
// Server-to-client player move message. Opcode 0x0F, 16 bytes.
void __fastcall SendUnitChangeXYPos(struct D2ClientStrc * pClient, uint8_t nPacketId, uint8_t nUnitType, uint32_t dwGUID, uint8_t nMessageType, uint16_t wX, uint16_t wY, uint8_t nHitClass, uint16_t wX2, uint16_t wY2);
// Server-to-client monster move to entity message. Opcode 0x68, 21 bytes.
void __fastcall SendUnitChangeMonsterIDPath(struct D2ClientStrc * pClient, uint8_t nPacketId, uint32_t nMonsterGUID, uint8_t nMode, uint8_t nTargetUnitType, uint32_t dwTargetGUID, uint8_t nStepNum);
// Server-to-client monster move message. Opcode 0x67, 16 bytes.
void __fastcall SendUnitChangeMonsterXYPath(struct D2ClientStrc * pClient, uint8_t nPacketId, uint32_t nMonsterGUID, uint8_t nMoveType, uint16_t wX, uint16_t wY, uint8_t nStepNum);
void __fastcall SendUnitChangeMonsterIDPathEx(struct D2ClientStrc * pClient, uint8_t nPacketId, uint32_t nMonsterGUID, uint8_t nMode, uint8_t nTargetUnitType, uint32_t dwTargetGUID, uint8_t nDistance, uint8_t nHpPercent, uint8_t nHitClass);
void __fastcall SendUnitChangeMonsterXYPathEx(struct D2ClientStrc * pClient, uint8_t nPacketId, uint32_t nMonsterGUID, uint8_t nMoveType, uint16_t wDestXParam, uint16_t wDestY, uint8_t nDistance, uint8_t nHpPercent, uint8_t nHitClass);
void __fastcall SendUnitChangeMonsterIDNoPath(struct D2ClientStrc * pClient, uint8_t nAnimMode, uint32_t dwNpcGUID, uint8_t nExtraData, uint8_t nTargetUnitType, uint32_t dwTargetGUID, uint8_t nHpPercent);
// Server-to-client monster state update. Opcode 0x69.
void __fastcall SendUnitChangeMonsterXYNoPath(struct D2ClientStrc * pClient, uint8_t nPacketId, uint32_t dwMonsterGUID, uint8_t nState, uint16_t wX, uint16_t wY, uint8_t nModeData, uint8_t nHitClass);
// Server-to-client monster attack message. Opcode 0x6C.
void __fastcall SendUnitChangeMonsterIDPosition(struct D2ClientStrc * pClient, uint8_t nPacketId, uint32_t dwMonsterGUID, uint8_t nAttackType, uint8_t nTargetUnitType, uint32_t dwTarget, uint8_t nModeData, uint16_t wX, uint16_t wY);
// Server-to-client monster action message. Opcode 0x6B.
void __fastcall SendUnitChangeMonsterXYPosition(struct D2ClientStrc * pClient, uint8_t nPacketId, uint32_t dwMonsterGUID, uint8_t nAction, uint16_t wX, uint16_t wY, uint8_t nModeData, uint8_t nHitClass, uint16_t wX2, uint16_t wY2);
// Server-to-client monster stop message. Opcode 0x6D.
void __fastcall SendUnitChangeMonsterNeutral(struct D2ClientStrc * pClient, uint32_t dwMonsterGUID, uint16_t nX, uint16_t nY, uint8_t nHpPercent128);
void __fastcall SendWarpXY(struct D2ClientStrc * pClient, uint8_t nPacketId, int nUnitType, uint32_t nUnitGUID, uint16_t wX, uint16_t wY, uint8_t bWarpFade);
// Server-to-client map reveal. Opcode 0x07, 6 bytes. Reveals automap area around tile coordinate.
void __fastcall SendMapReveal(struct D2ClientStrc * pClient, int nAreaId, uint16_t nTileX, uint16_t nTileY);
// Server-to-client map hide. Opcode 0x08, 6 bytes.
void __fastcall SendRemoveRoom(struct D2ClientStrc * pClient, int nLevelId, uint16_t nTileX, uint16_t nTileY);
// Server-to-client level warp assignment. Opcode 0x09.
void __fastcall SendNewUnit(struct D2ClientStrc * pClient, uint8_t nPacketId, uint8_t nUnitType, uint32_t dwGUID, uint8_t nClassId, uint16_t wX, uint16_t wY);
// Server-to-client world object assignment. Opcode 0x51.
void __fastcall SendNewObject(struct D2ClientStrc * pClient, uint8_t nPacketId, uint8_t nObjectType, uint32_t dwObjectGUID, uint16_t wClassId, uint16_t wX, uint16_t wY, uint8_t nState, uint8_t nInteraction);
void __fastcall SendRemoveUnit(struct D2ClientStrc * pClient, uint8_t nPacketId, eD2UnitType eUnitType, uint32_t pUnitGUID);
// Server-to-client experience gain notification. Uses size-based opcode encoding: 0x1A (2 bytes), 0x1B (3 bytes), 0x1C (5 bytes).
void __fastcall SendExperience(struct D2ClientStrc * pClient, uint32_t nCurrentExp, uint32_t nPreviousExp);
void __fastcall SendSetAttribute(struct D2ClientStrc * pClient, uint16_t nAttributeId, uint32_t nValue);
// Server-to-client merc attribute update. Opcodes 0x9E, 0x9F, 0xA0.
void __fastcall SendMercAttribute(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, uint16_t nValue, uint32_t dwMercGUID);
// Server-to-client merc experience update. Opcodes 0xA1, 0xA2, 0xA0.
void __fastcall SendMercExperience(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, uint16_t nExp, uint32_t nMercGUID, uint32_t nMaxExp);
// Server-to-client skill event: skill id, skill level, caster type+GUID, target type+GUID, two params. Opcode 0xA3.
void __fastcall SendProgressiveSkill(struct D2ClientStrc * pClient, uint8_t nProgressParam, uint16_t nSkillId, uint16_t nSkillLevel, int32_t nCasterType, uint32_t dwCasterGUID, int32_t nTargetType, uint32_t dwTargetGUID, uint32_t dwTargetX, uint32_t dwTargetY);
// Server-to-client NPC heal message. Opcode 0xAB.
void __fastcall SendHealthUpdate(struct D2ClientStrc * pClient, uint8_t nUnitType, uint32_t dwUnitGUID, uint8_t nHpPercent128);
// Server-to-client state skill move. Opcode 0xA5.
void __fastcall SendForceStopSkill(struct D2ClientStrc * pClient, uint8_t nUnitType, uint32_t dwUnitGUID, uint16_t nSkillId);
// Server-to-client attribute update for units. Opcode 0x20.
void __fastcall SendStatChangePlayer(struct D2ClientStrc * pClient, uint8_t nPacketId, uint32_t nUnitGUID, uint16_t nAttributeId, uint32_t dwValue);
// Server-to-client player HP/MP update. Opcode 0x18.
void __fastcall SendPlayerCommonStatChangeBig(struct D2ClientStrc * pClient, uint16_t nLife, uint16_t nMana, uint16_t nStamina, uint8_t bLifePercent, uint8_t bManaPercent, uint16_t nX, uint16_t nY, uint8_t nDeltaX, uint8_t nDeltaY);
// Server-to-client life/mana update. Opcode 0x95.
void __fastcall SendPlayerCommonStatChangeMedium(struct D2ClientStrc * pClient, uint16_t nLife, uint16_t nMana, uint16_t nStamina, uint16_t nX, uint16_t nY, uint8_t nDeltaX, uint8_t nDeltaY);
// Server-to-client walk verification. Opcode 0x96.
void __fastcall SendPlayerCommonStatChangeSmall(struct D2ClientStrc * pClient, uint16_t nStamina, uint16_t nX, uint16_t nY, uint8_t nDeltaX, uint8_t nDeltaY);
void __fastcall SendSetSkillLevel(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, uint16_t eSkill, uint8_t nBaseAmount, uint8_t bRemove);
void __fastcall SendUpdateItemSkill(struct D2ClientStrc * pClient, uint8_t eUnitType, int32_t nUnitGUID, eD2Skills eSkill, uint8_t nNewQuantity);
// Server-to-client set skill assignment. Opcode 0x23.
void __fastcall SendSetSkill(struct D2ClientStrc * pClient, uint8_t nUnitType, uint32_t dwUnitGUID, uint8_t nSkillSlot, uint16_t wSkill, uint32_t dwReserved);
void __fastcall SendSetAllSkills(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit);
void __fastcall SendSkillTabBonusDelta(struct D2ClientStrc * pClient, uint32_t dwPlayerGUID, int8_t nBonusDelta, uint8_t neSkillEType, int32_t bAllPages, uint8_t nSkillPage);
void __stdcall NoOpThreeArgs(int32_t nUnused1, int32_t nUnused2, int32_t nUnused3);
void __fastcall SendChatStart(struct D2ClientStrc * pClient, struct D2SCmdChatStartStrc * pPacket);
void __fastcall SendSystemMsg(struct D2ClientStrc * pClient, struct D2SCmdSystemMsgStrc * pEventPacket);
void __fastcall SendNpcInfo(struct D2ClientStrc * pClient, struct D2SCmdPresetTalkStrc * pPacket);
void __fastcall SendActTimeOfDay(struct D2ClientStrc * pClient, struct D2SCmdActTimeOfDayStrc * pPacketData);
void __fastcall QueueThreeBytePacket(struct D2ClientStrc * pClient, uint8_t * pPacket);
void __fastcall SendPlayerJoin(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2ClientStrc * pOtherClient);
void __fastcall SendRemoveClient(struct D2ClientStrc * pClient, uint32_t dwLeavingPlayerGUID);
void __fastcall SendTradeRequest(struct D2ClientStrc * pClient, uint8_t byTradeAction);
void __fastcall SendTradeName(struct D2ClientStrc * pClient, struct D2SCmdTradeNameStrc * pPacketData);
// Server-to-client summon log update. Opcode 0x7A.
void __fastcall SendUpdatePet(struct D2ClientStrc * pClient, uint8_t nAction, int32_t nPetType, uint32_t dwGUID, uint32_t dwMercGUID, uint16_t wClassId);
// DL bUnused: both callers set DL=1 (as for 0x7A); overwritten here before any read.
void __fastcall SendUpdatePetParams(struct D2ClientStrc * pClient, uint8_t bUnused, int32_t byAction, uint32_t dwPetGUID, uint32_t dwMercUnitGUID, uint16_t wMercType, uint32_t dwOwnerUnitGUID, uint32_t dwMercExperience);
// Server-to-client gold amount in trade. Opcode 0x79.
void __fastcall SendTradeGold(struct D2ClientStrc * pClient, uint32_t dwGold, uint8_t nTradeId);
void __fastcall SendAllyPartyInfo0x90PartyAutoMapInfo(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit);
void __fastcall SendItemUnitEx(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, uint8_t byActionArg, eD2ItemFlag eItemFlag, BOOL bSerializeFull);
void __fastcall SendRemoveItemFromContainer(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, eD2ItemFlag eItemFlag);
void __fastcall SendItemEquip(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, eD2ItemFlag eItemFlag);
void __fastcall SendIndirectSwapBodyItem(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, eD2ItemFlag eItemFlag);
void __fastcall SendItemUnequip(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, eD2ItemFlag eItemFlag);
void __fastcall SendItemSwapBodyItem(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, eD2ItemFlag eItemFlag);
void __fastcall SendItemWeaponSwitch(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, eD2ItemFlag eItemFlag);
void __fastcall SendUpdateItemStats(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, char bIsEquipped, int32_t nStatId, uint32_t nStatValue, uint16_t nStatLayerOrCount);
void __fastcall SendSetSpellIcon(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, uint8_t nItemSlot, BOOL bUseUnitGUID, int32_t nUnused, uint16_t nSkillId);
void __fastcall SendItemSetFlag(struct D2ClientStrc * pClient, struct D2UnitStrc * pTargetUnit, eD2ItemFlag eItemFlag, BOOL bSet);
void __fastcall SendItemAutoUnequip(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, eD2ItemFlag eItemFlag);
void __fastcall SendDestroyHandItem(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit);
void __fastcall SendItemInSocket(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, eD2ItemFlag eItemFlag);
void __fastcall SendItemMoveToBodyLoc(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, eD2ItemFlag eItemFlag);
void __fastcall SendItemUpdateModifiers(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit);
void __fastcall SendItemUpdateRequirementsMet(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, uint8_t byActionByte);
void __fastcall SendUpdateItemPacket(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, eD2ItemFlag eItemFlag);
void __fastcall SendSetItemBroken(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemUnit, uint32_t dwFlags, uint32_t dwBrokenFlag);
void __fastcall SendItemCopyToCursor(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, eD2ItemFlag eItemFlag);
void __fastcall SendSkillXY(struct D2ClientStrc * pClient, uint8_t attackerType, uint32_t attackerGUID, uint16_t targetX, uint16_t targetY, uint32_t skillID, uint16_t unused, uint8_t skillLevel, int32_t packetIdModifier);
void __fastcall SendUnitCastSkillTarget0x4DUnitCastSkillXY(struct D2ClientStrc * pClient, uint8_t nUnitType, uint32_t dwAttackerGUID, uint8_t nTargetType, uint32_t dwTargetGUID, uint16_t wSkillId, uint16_t wUnused, uint8_t nSkillLevel, int32_t nPacketIdModifier);
void __fastcall SendPlayerQuestInfo(struct D2ClientStrc * pClient, uint8_t nPacketId, uint8_t nUpdateType, uint32_t nUnitGUID, struct D2BitBufferStrc * pBitBuffer, uint8_t nActionType);
void __fastcall SendInteractionStop(struct D2ClientStrc * pClient, uint8_t nPacketId, char eUnitType, int32_t nMonsterGUID, uint32_t dwUnused);
void __fastcall SendGameQuestRecord(struct D2ClientStrc * pClient, uint8_t * pPacket);
void __fastcall SendQuestState(struct D2ClientStrc * pClient, struct D2SCmdQuestAlertStrc * pPacket);
void __fastcall SendNpcTransaction(struct D2ClientStrc * pClient, uint8_t nPacketid, uint8_t nResult, int32_t nGold, int32_t nUnitGUID, uint8_t nTradeType);
void __fastcall SendPlaySound(struct D2ClientStrc * pClient, struct D2SCmdPlaySoundStrc * pPacket);
void __fastcall SendAddToMercenaryList(struct D2ClientStrc * pClient, struct D2SCmdAddToMercenaryListStrc * pPacket);
void __fastcall SendQuestSpecial(struct D2ClientStrc * pClient, struct D2SCmdQuestDataStrc * pPacket);
void __fastcall SendQuestPickS(struct D2ClientStrc * pClient, struct D2SCmdQuestPicksStrc * pPacket0x5E);
void __fastcall SendPlayerQuestLog(struct D2ClientStrc * pClient, uint8_t * pPacket);
void __fastcall SendUnitDoOverlay(struct D2ClientStrc * pClient, uint8_t nUnitType, uint32_t dwUnitGUID, uint16_t nOverlayId);
void __fastcall SendChangeMonsterUnit(struct D2ClientStrc * pClient, uint32_t dwUnitGUID, uint8_t byNpcClassOrType, uint16_t wNpcCodeParam, uint16_t wUMods01, uint16_t wUMod2, uint16_t wIsChampion);
void __fastcall SendItemAccept(struct D2ClientStrc * pClient, struct D2SCmdItemAcceptStrc * pPacket);
void __fastcall SendSetWarpDest(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit);
void __fastcall SendCanGoToAct(struct D2ClientStrc * pClient, uint8_t nAct);
void __fastcall SendWaypointList(struct D2ClientStrc * pClient, struct D2SCmdWaypointListStrc * pWaypointData);
void __fastcall SendScoreUpdate(struct D2ClientStrc * pClient, uint32_t nUnitGUID, uint16_t wKillCountArg);
void __stdcall HaltAlways();
void __fastcall SendMissileData(struct D2ClientStrc * pClient, struct D2SCmdCreateMissileStrc * pMissileData);
void __fastcall SendSynchDeadBody(struct D2ClientStrc * pClient, struct D2UnitStrc * pOwnerUnit, struct D2UnitStrc * pCorpseUnit, uint8_t byCorpseFlagArg);
void __fastcall SendUpdateRoster(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit);
void __fastcall SendSyncHotkeys(struct D2ClientStrc * pClient, uint8_t nHotkeySlot, int32_t nSkillId, int32_t bIsLeftSkill, uint32_t dwHotkeyArg);
void __fastcall SendLoadMonsterCof(struct D2ClientStrc * pClient, uint32_t dwMonSeed);
void __fastcall SendPortalOwnership(::SGAMEDATA * pGame, struct D2ClientStrc * pClient, uint32_t dwPortalObjGUID, uint32_t dwPortalGUIDArg);
void __fastcall SendTextPacket0x83(struct D2ClientStrc * pClient, char * szText, uint16_t wDataLen, uint16_t wExtraFlag, uint16_t wParam, void * pData);
void __fastcall SendTextPacket0x88(struct D2ClientStrc * pClient, char * szText, uint16_t wDataLen, uint16_t wExtraFlag, uint16_t wParam, void * pData);
void __fastcall SendPlayerRelationship(struct D2ClientStrc * pClient, uint32_t dwTargetArg, uint8_t byTypeArg);
void __fastcall SendPlayerFlagsArgument(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2SCmdPlayerFlagsStrc * pPacket);
void __fastcall SendRelationshipUpdateSender(::SGAMEDATA * pGame, uint32_t nUnitGUID, uint32_t nOtherUnitGUID, uint16_t wRelationFlags);
void __fastcall SendPlayerFlags(struct D2UnitStrc * pUnit, uint32_t nUnitGUID, uint32_t nOtherUnitGUID, uint16_t wRelationFlags);
void __fastcall SendPlayerPartyArgument(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * pPacketBuf);
void __fastcall SendAssignPlayerToPartySender(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall SendPlayerParty(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
void __fastcall SendLinkDeadBodyArgument(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * pPacketBuf);
void __fastcall SendCorpseAssignSender(::SGAMEDATA * pGame, int32_t nUnitGUID, int32_t nCorpseGUID, bool byCorpseFlagArg);
void __fastcall SendCorpseAssign(struct D2ClientStrc * pClient, uint32_t dwUnitGUID_param, uint32_t dwCorpseGUIDArg, bool byCorpseFlagArg);
void __fastcall SendQuestEventTrigger(struct D2ClientStrc * pClient, struct D2SCmdQuestEventTriggerStrc * pPacket0x89);
void __fastcall SendNpcWantsInteract(struct D2ClientStrc * pClient, struct D2SCmdNpcHailStartStrc * pPacket);
void __fastcall SendHeartbeatPing(struct D2ClientStrc * pClient, int32_t dwSendTick);
void __fastcall SendWelcomeBack(struct D2ClientStrc * pClient, struct D2SCmdWelcomeBackStrc * pD2GSPacketSrv0x91);
void __fastcall SendSetSpawnerMonster(struct D2ClientStrc * pClient, uint32_t nUnitGUID, uint16_t wSpawnClassId);
void __fastcall SendMercReviveCost(struct D2ClientStrc * pClient, uint16_t wMercNameId, uint32_t dwReviveCost);
void __fastcall SendWeaponSwitch(struct D2ClientStrc * pClient);
void __fastcall SendNearbyUnitPositionPacket(struct D2ClientStrc * pClient);
void __fastcall SendPreloadMonster(struct D2ClientStrc * pClient, int16_t nClassId);
void __fastcall SendDataTableUpdate(struct D2ClientStrc * pClient, bool bUnknown, int16_t nTxtRunesSize, size_t nStreamSize, void * nStream);
void __fastcall SendUnitStateOnEx(struct D2ClientStrc * pClient, uint8_t byUnitType, uint32_t nUnitGUID, uint32_t dwStateId);
void __fastcall SendUnitStateOffEx(struct D2ClientStrc * pClient, uint8_t byUnitType, uint32_t nUnitGUID, uint32_t dwStateId);
void __fastcall SendAddMonster(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit);
void __fastcall SendAddUnit0xA8SetState(struct D2ClientStrc * pClient, uint8_t * pPacket, size_t nPacketSize);
void __fastcall SendAssignPlayer(struct D2ClientStrc * pClient, uint32_t nUnitGUID, uint8_t byCharClass2, char * szCharNameSrc, uint16_t wSrcPosX, uint16_t wSrcPosY);
void __fastcall SendStatChangeControlGoldByteDelta(struct D2ClientStrc * pClient, uint32_t nNewValue, uint32_t nCurrentValue);
BOOL __fastcall SendAllSocketedItems(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, uint32_t eItemFlags);
void __fastcall SendItemEx(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, uint8_t nItemAction, eD2ItemFlag eItemFlag, uint32_t bIsCrude);
void __fastcall SendItemAddToGround(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, eD2ItemFlag eItemFlag);
void __fastcall SendItemPickedFromGround(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, eD2ItemFlag eItemFlags);
void __fastcall SendItemDroppedToGround(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, eD2ItemFlag eItemFlags);
void __fastcall SendItemOnGround(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, eD2ItemFlag eItemFlags);
void __fastcall SendItemPutInContainer(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, eD2ItemFlag eItemFlags);
void __fastcall SendItemAddQuantity(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, eD2ItemFlag eItemFlags);
void __fastcall SendItemSwapInContainer(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, eD2ItemFlag eItemFlags);
void __fastcall SendItemPutInBelt(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, eD2ItemFlag eItemFlags);
void __fastcall SendItemRemoveFromBelt(struct D2ClientStrc * pClient, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pUnit, eD2ItemFlag eItemFlag);
void __fastcall SendItemSwapInBelt(struct D2ClientStrc * pClient, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pUnit, eD2ItemFlag eItemFlag);
void __fastcall SendItemToCursor(struct D2ClientStrc * pClient, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pUnit);
void __fastcall SendItemHandleInShop(struct D2ClientStrc * pClient, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pUnit, uint8_t nAction);
BOOL __fastcall StringCheckIfStringLengthDoNotExceedSize(char * szText, int32_t nMaxLength);
void __fastcall SendEventMessagesThunk(struct D2ClientStrc * pClient, struct D2SCmdSystemMsgStrc * pEventPacket);
// 5 internal functions (defined in .cpp)

} // namespace D2Game::GAME::SCmd