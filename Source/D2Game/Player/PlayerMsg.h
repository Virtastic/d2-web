#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2SCmdSystemMsgStrc;
struct D2SkillStrc;
struct D2StatListExStrc;
struct D2UnitStrc;
struct D2WaypointStrc;
struct SGAMEDATA;
typedef uint32_t eD2LevelId;
typedef uint32_t eD2MonsterAnimMode;
typedef uint32_t eD2Skills;
typedef uint32_t eD2States;
typedef uint32_t eD2UnitType;

struct D2SCmdChatStartStrc;
struct D2ChatMessage;

struct D2ChatBroadcastCtx {
    struct D2SCmdChatStartStrc * pPacketData;
    struct D2ChatMessage * pChatMessage;
    uint32_t nSenderGUID;
};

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
D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdWalkXYStrc {
    uint8_t nCmd; // 0x01
    uint16_t wX; // target X
    uint16_t wY; // target Y
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdWalkIDStrc {
    uint8_t nCmd; // 0x02
    uint32_t eUnitType; // unit type enum
    uint32_t dwUnitGUID; // target unit GUID
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdRunXYStrc {
    uint8_t nCmd; // 0x03
    uint16_t wX; // target X
    uint16_t wY; // target Y
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdRunIDStrc {
    uint8_t nCmd; // 0x04
    uint32_t eUnitType; // unit type enum
    uint32_t dwUnitGUID; // target unit GUID
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdLSkillXYStrc {
    uint8_t nCmd; // 0x05
    uint16_t wX; // target X
    uint16_t wY; // target Y
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdLStartSkillIDStrc {
    uint8_t nCmd; // 0x06
    uint32_t eUnitType; // unit type enum
    uint32_t dwUnitGUID; // target unit GUID
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdLStartSkillIDShiftStrc {
    uint8_t nCmd; // 0x07
    uint32_t eUnitType; // unit type enum
    uint32_t dwUnitGUID; // target unit GUID
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdLPathSkillXYStrc {
    uint8_t nCmd; // 0x08
    uint16_t wX; // target X
    uint16_t wY; // target Y
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdLPathSkillIDStrc {
    uint8_t nCmd; // 0x09
    uint32_t eUnitType; // unit type enum
    uint32_t dwUnitGUID; // target unit GUID
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdLPathSkillIDShiftStrc {
    uint8_t nCmd; // 0x0A
    uint32_t eUnitType; // unit type enum
    uint32_t dwUnitGUID; // target unit GUID
}; D2_PACKED_END

struct D2GSPacketClt0x0B_Keepalive {
    operator uint8_t() const { return *reinterpret_cast<const uint8_t*>(this); }

    uint8_t nCmd; // 0x0B opcode
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdRSkillXYStrc {
    uint8_t nCmd; // 0x0C opcode
    uint16_t nX; // target X coord
    uint16_t nY; // target Y coord
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdRStartSkillIDStrc {
    uint8_t nCmd; // 0x0D opcode
    uint32_t nUnitType; // eD2UnitType (<6)
    uint32_t nGUID; // target unit GUID
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdRStartSkillIDShiftStrc {
    uint8_t nCmd; // 0x0E opcode
    uint32_t nUnitType; // eD2UnitType (<6)
    uint32_t nGUID; // target unit GUID
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdRPathSkillXYStrc {
    uint8_t nCmd; // 0x0F opcode
    uint16_t nX; // target X coord
    uint16_t nY; // target Y coord
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdRPathSkillIDStrc {
    uint8_t nCmd; // 0x10 opcode
    uint32_t nUnitType; // eD2UnitType (<6)
    uint32_t nGUID; // target unit GUID
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdRPathSkillIDShiftStrc {
    uint8_t nCmd; // 0x11 opcode
    uint32_t nUnitType; // eD2UnitType (<6)
    uint32_t nGUID; // target unit GUID
}; D2_PACKED_END

struct D2CCmdStopChannelSkillStrc {
    operator uint8_t() const { return *reinterpret_cast<const uint8_t*>(this); }

    uint8_t nCmd; // 0x12 opcode
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdInteractStrc {
    uint8_t nCmd; // 0x13 opcode
    uint32_t nUnitType; // eD2UnitType (<=UNIT_WARP)
    uint32_t nGUID; // target unit GUID
}; D2_PACKED_END

struct D2CCmdOverheadMessageStrc {
    uint8_t nCmd; // 0x14 opcode
    uint8_t unk0x01; // unknown byte
    uint8_t nLangCode; // language/locale code
    char szMsg[1]; // variable-length: message str (max 256), followed by sender str (max 16)
};

struct D2CCmdChatMessageStrc {
    uint8_t nCmd; // 0x15 opcode
    uint8_t nMsgId; // message ID
    uint8_t nMsgType; // message type/subtype
    uint8_t nLocale; // locale/language code
    char szMsg[1]; // variable-length: msg str (max 256) followed by target name str (max 16); empty target = broadcast, non-empty = whisper
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdOperateItemStrc {
    uint8_t nCmd; // 0x16
    eD2UnitType eUnitType;
    uint32_t dwTargetGUID;
    int bSetting; // BOOL passed to InteractOrPick
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdDropItemGroundStrc {
    uint8_t nCmd; // 0x17
    uint32_t dwItemGUID;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdInsertItemInvGridStrc {
    uint8_t nCmd; // 0x18
    uint32_t dwItemGUID;
    int nX;
    int nY;
    uint32_t nBufferId;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdRemoveItemInvGridStrc {
    uint8_t nCmd; // 0x19
    uint32_t dwItemGUID;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdInsertItemBodyStrc {
    uint8_t nCmd; // 0x1A
    uint32_t dwItemGUID;
    uint32_t dwBodyLoc;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdInsertRmvOppItemBodyStrc {
    uint8_t nCmd; // 0x1B
    uint32_t dwItemGUID;
    uint32_t dwBodyLoc;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdRemoveItemBodyStrc {
    uint8_t nCmd; // 0x1C
    uint16_t nBodyLoc;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdSwapItemBodyStrc {
    uint8_t nCmd; // 0x1D
    uint32_t dwItemGUID;
    uint32_t dwBodyLoc;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdDoubleSwapItemBodyStrc {
    uint8_t nCmd; // 0x1E
    uint32_t dwItemGUID;
    uint32_t dwBeltSlot;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdSwapItemInvGridStrc {
    uint8_t nCmd; // 0x1F
    uint32_t dwCursorItemGUID;
    uint32_t dwGridItemGUID;
    int32_t nGridX;
    int32_t nGridY;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdUseItemInvGridStrc {
    uint8_t nCmd; // 0x20
    uint32_t dwItemGUID;
    int nX;
    int nY;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdStackItemStrc {
    uint8_t nCmd; // 0x21
    uint32_t dwItemGUID1;
    uint32_t dwItemGUID2;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdUnstackItemStrc {
    uint8_t nCmd; // 0x22
    uint32_t dwItemGUID;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdInsertItemBeltStrc {
    uint8_t nCmd; // 0x23
    uint32_t dwItemGUID;
    uint32_t nBeltSlotOrIndex;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdRemoveItemBeltStrc {
    uint8_t nCmd; // 0x24
    uint32_t dwItemGUID;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdSwapItemBeltStrc {
    uint8_t nCmd; // 0x25
    uint32_t dwItemGUID;
    uint32_t dwTargetGUID;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdUseItemStrc {
    uint8_t nCmd;
    uint32_t dwItemGUID;
    int bUseOnMerc;
    uint32_t dwUnused;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdUseItemOnItemStrc {
    uint8_t nCmd; // opcode 0x27
    uint32_t dwTargetItemGUID; // item to apply scroll/stack to
    uint32_t dwScrollGUID; // scroll or stack source item
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdInsertItemItemInvStrc {
    uint8_t nCmd; // opcode 0x28
    uint32_t dwGemGUID; // gem/rune/jewel on cursor
    uint32_t dwSocketableGUID; // socketed base item
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdInvAddScrollToBookStrc {
    uint8_t nCmd; // opcode 0x29
    uint32_t dwScrollGUID; // scroll to insert
    uint32_t dwBookGUID; // tome/book target
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdInvTransmogrifyBoxStrc {
    uint8_t nCmd; // opcode 0x2A
    uint32_t dwCursorItemGUID; // item on cursor to place
    uint32_t dwCubeGUID; // Horadric Cube target
}; D2_PACKED_END

struct D2GSPacketClt0x2C_DeadStub {
    operator uint8_t() const { return *reinterpret_cast<const uint8_t*>(this); }

    uint8_t nCmd; // opcode 0x2C - always returns BAD_PARAMS
};

struct D2GSPacketClt0x2D_DeadStub {
    operator uint8_t() const { return *reinterpret_cast<const uint8_t*>(this); }

    uint8_t nCmd; // opcode 0x2D - always returns BAD_PARAMS
};

struct D2GSPacketClt0x2E_DeadStub {
    operator uint8_t() const { return *reinterpret_cast<const uint8_t*>(this); }

    uint8_t nCmd; // opcode 0x2E - always returns OK
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdGetQuestDialogStrc {
    uint8_t nCmd;
    uint32_t dwUnused;
    uint32_t dwNpcGUID;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdEndQuestDialogStrc {
    uint8_t nCmd; // opcode 0x30
    uint32_t dwPad; // unused padding (client sends 0)
    uint32_t dwNpcGUID; // NPC unit GUID to cancel dialog on
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdQuestDialogStrc {
    uint8_t nCmd;
    uint32_t dwNpcGUID;
    uint16_t nGossipId;
    uint16_t wUnused;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdPurchaseTransactionStrc {
    uint8_t nCmd; // opcode 0x32
    uint32_t dwNpcGUID; // vendor NPC GUID
    uint32_t dwItemGUID; // item being purchased
    uint32_t dwFlags; // bit31=special; bits16-30=nClientGUID (tab/mode); bits0-15=nBuyMode (buy cost param); masked to 0x7fffffff for lookup
    uint32_t dwCost; // gold cost paid
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdSellTransactionStrc {
    uint8_t nPacketId;
    int nNpcGUID;
    int nItemGUID;
    uint16_t nMode;
    uint16_t wUnused;
    int32_t nPrice; // Client-computed sell price: CalcTransactionCostThunk result, sent by ClickItemLeft. The server ignores it and recomputes.
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdIdentifyTransactionStrc {
    uint8_t nCmd; // opcode 0x34
    uint32_t dwNpcGUID; // Cain NPC GUID
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdRepairTransactionStrc {
    uint8_t nCmd; // opcode 0x35
    uint32_t dwNpcGUID; // gamble NPC GUID
    uint32_t dwItemGUID; // gamble item GUID
    uint16_t wUnused; // gamble nClientGUID (item type/index)
    uint16_t wPad; // padding
    uint32_t dwRepairFlags; // ProcessRepair nRepairFlags: bit 31 = repair all
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdHireMercenaryTransactionStrc {
    uint8_t nCmd; // opcode 0x36
    int32_t nNpcGUID; // GUID of NPC offering mercs
    uint16_t nMercId; // merc table index to hire
    uint16_t _pad; // padding / unused
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdIdentifyGambleTransactionStrc {
    uint8_t nCmd; // opcode 0x37
    uint32_t dwItemGUID; // GUID of gambled item to reveal/identify
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdSubscribeToVendorStrc {
    uint8_t nCmd; // opcode 0x38
    uint32_t eNpcGUID;
    uint32_t dwMenuId; // menu option selected (trade/identify/repair/gamble/hire/quest)
    uint32_t dwParams; // additional menu parameters
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdStatChangeStrc {
    uint8_t nCmd; // opcode 0x3A
    uint16_t wStatPacked; // low byte: stat index 0-15; high byte: repeat count 0-99 (repeats = count+1). The handler reads it as one word.
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdNewSkillStrc {
    uint8_t nCmd; // opcode 0x3B
    uint16_t eSkillId; // eD2Skills skill to level up
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdSetSkillStrc {
    uint8_t nCmd; // opcode 0x3C
    uint32_t dwSkillIdWithHand; // eD2Skills in bits 30-0; bit31=1 left hand, bit31=0 right hand
    uint32_t dwOwnerId; // item owner GUID for oskills; -1 for normal skills
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdCheckDoorCollisionStrc {
    uint8_t nCmd; // opcode 0x3D
    uint32_t dwObjectGUID; // GUID of UNIT_OBJECT to activate (door/shrine/chest/waypoint/quest)
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdReadQuestScrollStrc {
    uint8_t nCmd; // opcode 0x3E
    uint32_t dwUnitGUID; // GUID of item/object for quest interaction (UNIT_ITEM type=4)
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdPlaySoundStrc {
    uint8_t nCmd; // opcode 0x3F
    uint16_t nEmoteId; // emote sound id; valid range 0x19-0x20 (8 emotes)
}; D2_PACKED_END

struct D2CCmdRequestQuestStatusStrc {
    operator uint8_t() const { return *reinterpret_cast<const uint8_t*>(this); }

    uint8_t nCmd; // opcode 0x40; op-only packet (nSize==1)
};

struct D2CCmdRestartStrc {
    operator uint8_t() const { return *reinterpret_cast<const uint8_t*>(this); }

    uint8_t nCmd; // opcode 0x41; op-only packet (nSize==1); restores HP/mana/stamina and teleports to town
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdInsertItemObjectStrc {
    uint8_t nCmd; // opcode 0x44
    uint8_t _pad1[4]; // unused bytes 1-4
    uint32_t nObjectGUID; // object/orifice GUID
    uint32_t nStaffGUID; // staff item GUID
    int16_t nItemId; // item type id
    uint8_t _pad2[2]; // padding to 0x11
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdHireableInteractStrc {
    uint8_t nCmd;
    uint32_t nNpcGUID;
    uint32_t nMercGUID;
    eD2UnitType eUnitType;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdHireableMoveStrc {
    uint8_t nCmd; // opcode 0x47
    uint32_t nMercGUID; // mercenary unit GUID
    uint16_t nTargetX; // target X coordinate
    uint8_t _pad1[2]; // padding
    uint16_t nTargetY; // target Y coordinate
    uint8_t _pad2[2]; // padding to 0xD
}; D2_PACKED_END

struct D2CCmdCutsceneDoneStrc {
    operator uint8_t() const { return *reinterpret_cast<const uint8_t*>(this); }

    uint8_t nCmd;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdWarpToWaypointStrc {
    uint8_t nCmd; // opcode 0x49
    uint32_t nWaypointGUID; // waypoint object GUID
    uint16_t nWaypointId; // waypoint destination id
    uint8_t _pad[2]; // padding to 9 bytes
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdRequestUnitUpdateStrc {
    uint8_t nCmd; // opcode 0x4B
    uint32_t eUnitType; // unit type (0-5 validated)
    uint32_t nUnitGUID; // unit GUID to force update
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdTransmogrifyItemStrc {
    uint8_t nCmd;
    uint32_t dwItemGUID;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdHeardWelcomeStrc {
    uint8_t nCmd; // opcode 0x4D
    uint16_t nNpcId; // NPC MonStats id to clear intro-spoken flag
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdClickButtonStrc {
    uint8_t nCmd;
    uint16_t nButton;
    uint32_t dwGoldAmount;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdPlayerDropGoldStrc {
    uint8_t nCmd; // opcode 0x50
    uint32_t nUnitId; // player unit id (self)
    uint32_t nGoldAmount; // gold amount to drop
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdSetHotkeyStrc {
    uint8_t nCmd; // opcode 0x51
    uint32_t nSkillAndHotkeyIndex; // bits[14:0]=skill id, bits[20:16]=hotkey slot index (must be <0x10)
    int32_t nItemGUID; // skill level / charge level for skill lookup
}; D2_PACKED_END

struct D2GSPacketClt0x52_Unused {
    operator uint8_t() const { return *reinterpret_cast<const uint8_t*>(this); }

    uint8_t nCmd; // opcode 0x52 — always returns BAD_PARAMS (stub)
};

struct D2CCmdWalkToRunStrc {
    operator uint8_t() const { return *reinterpret_cast<const uint8_t*>(this); }

    uint8_t nCmd; // opcode 0x53 — gamepad run toggle; 1B op-only, no payload
};

struct D2CCmdRunToWalkStrc {
    operator uint8_t() const { return *reinterpret_cast<const uint8_t*>(this); }

    uint8_t nCmd;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdQuestCompleteSeenStrc {
    uint8_t nCmd; // opcode 0x58
    uint16_t nQuestId; // quest index; must be < QUEST_ActIntroduced
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdMoveNPCStrc {
    uint8_t nCmd; // opcode 0x59
    uint32_t nUnitType; // unit type; validated <= 5
    uint32_t nUnitGUID; // NPC unit GUID for FindUnitFromTable
    uint32_t nY; // target Y coordinate passed to SetAiArgument(2)
    uint32_t nX; // target X coordinate passed to SetAiArgument(3)
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdPartyParamStrc {
    uint8_t nCmd;
    uint8_t nActionIndex;
    uint8_t bOn;
    uint32_t dwPlayerGUID;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdPartyActionStrc {
    uint8_t nCmd;
    uint8_t nActionIndex;
    uint32_t dwPlayerGUID;
}; D2_PACKED_END

struct D2CCmdWeaponSwapStrc {
    operator uint8_t() const { return *reinterpret_cast<const uint8_t*>(this); }

    uint8_t nCmd; // opcode 0x60 — weapon swap; 1B op-only, expansion-only
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdSwapItemHireableStrc {
    uint8_t nCmd;
    uint16_t nBodyLoc;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdRezzMercenaryTransactionStrc {
    uint8_t nCmd; // opcode 0x62 — expansion NPC sell
    uint32_t dwNpcGUID; // item GUID passed to SUNITNPC_HandleSellAction
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdGridToBeltStrc {
    uint8_t nCmd;
    uint32_t dwItemGUID;
}; D2_PACKED_END

struct D2CCmdWardenResponseStrc {
    operator uint8_t() const { return *reinterpret_cast<const uint8_t*>(this); }

    uint8_t nCmd; // opcode 0x66 — Warden stub; always returns OK, no processing
};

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
#ifndef D2_DEFINED_D2WarpChanceStrc
#define D2_DEFINED_D2WarpChanceStrc
struct D2WarpChanceStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    int nChancePct;
    int nOffset;
};

#endif // D2_DEFINED_D2WarpChanceStrc
namespace D2Game::PLAYER::PlayerMsg {

struct D2WaypointStrc * __fastcall GetWaypointsForCurrentDifficulty(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall UpgradeLifeAndHitClass(struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient);
void __fastcall SendReassignPlayer(struct D2UnitStrc * pUnitStrc, struct D2ClientStrc * pClient, uint8_t bWarpFade);
void __fastcall SendUnitCast0x4d(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient, ::SGAMEDATA * pGameParam);
void __fastcall SendPlayerMoveOrObject(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient, int32_t nModeIndex);
void __fastcall SendPlayerMove(::SGAMEDATA * pGame, struct D2UnitStrc * pUnitRaw, struct D2ClientStrc * pClient, int32_t nModeIndex);
void __fastcall SendPlayerStop(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient, eD2MonsterAnimMode eAnimMode);
void __fastcall PlrMsgSendPlayerStopToOtherClient(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient, int32_t nModeIndex);
void __fastcall DispatchPlayerModeNetMsg(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient);
void __fastcall SendAttributeUpdate(struct D2UnitStrc * pUnit, int nStatId, uint32_t dwStatValue, struct D2UnitStrc * pOwnerUnit);
BOOL __fastcall SendLifeManaStaminaLocationUpdate(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, int32_t bForceUpdate);
void __fastcall SendInitUpdateAttributes(struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient);
eD2ServerIncomingStatus __fastcall InteractOrPick(struct D2UnitStrc * pUnit, eD2UnitType eUnitType, uint32_t uuid, BOOL bSetting, ::SGAMEDATA * pGame);
eD2ServerIncomingStatus __thiscall IsItemOnCursor(::SGAMEDATA * pThis, struct D2UnitStrc * pUnit, uint32_t dwItemGUID);
eD2ServerIncomingStatus __thiscall IsPlayerTheOwner(::SGAMEDATA * pThis, struct D2UnitStrc * pOwner, uint32_t nItemGid);
eD2ServerIncomingStatus __thiscall ItemBelongsToUnit(::SGAMEDATA * pThis, struct D2UnitStrc * pOwner, uint32_t nItemGid);
eD2ServerIncomingStatus __thiscall ItemBelongsToInventoryOf(::SGAMEDATA * pThis, struct D2UnitStrc * pPlayer, uint32_t nItemGid);
eD2ServerIncomingStatus __fastcall ReceiveWalkToLocation(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdWalkXYStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveWalkToEntity(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdWalkIDStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveRunToLocation(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdRunXYStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveRunToEntity(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdRunIDStrc * pPacket, uint32_t nSize);
void __fastcall SendInventoryFullMessage(struct D2UnitStrc * pUnit);
eD2ServerIncomingStatus __fastcall ReceiveLeftSkillOnLocation(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdLSkillXYStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveLeftSkillOnEntity(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdLStartSkillIDStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveLeftSkillOnEntityEx(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdLStartSkillIDShiftStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveLeftSkillOnLocationEx(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdLPathSkillXYStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveCheckRangeThenLeftSkillOnEntity(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdLPathSkillIDStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveLeftSkillOnEntityEx3(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdLPathSkillIDShiftStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveKeepalive(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2GSPacketClt0x0B_Keepalive * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveRightSkillOnLocation(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdRSkillXYStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveRightSkillOnEntity(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdRStartSkillIDStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveRightSkillOnEntityEx(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdRStartSkillIDShiftStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveRightSkillOnLocationEx(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdRPathSkillXYStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveCheckRangeThenRightSkillOnEntity(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdRPathSkillIDStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveRightSkillOnEntityEx3(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdRPathSkillIDShiftStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveCancelChanneledSkill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdStopChannelSkillStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveOverheadMessage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdOverheadMessageStrc * pPacket, uint32_t nSize);
void __fastcall ChatBroadcastToClient(struct D2ClientStrc * pClient, struct D2ChatBroadcastCtx * pContext);
void __fastcall ChatDeliverWhisper(struct D2ClientStrc * pClient, struct D2ChatBroadcastCtx * pContext);
void __fastcall SendChat(struct D2ClientStrc * pClient, struct D2SCmdChatStartStrc * pPacket);
eD2ServerIncomingStatus __fastcall ReceiveChatMessage(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdChatMessageStrc * pPacket, uint32_t nSize);
void __fastcall PrepareClientMessage(::SGAMEDATA * pGame, char * szMessage, uint8_t nColor);
void __fastcall ChatBroadcastMessageToAllClients(::SGAMEDATA * pGame, uint32_t * pdwMessage, uint32_t nColor);
void __fastcall BroadcastEventMessage(::SGAMEDATA * pGame, struct D2SCmdSystemMsgStrc * pEventData);
eD2ServerIncomingStatus __fastcall ReceiveInteractWithEntity(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdInteractStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveInteractWithEntityEx(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdOperateItemStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveDropItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdDropItemGroundStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveItemToInventory(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdInsertItemInvGridStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceivePickUpToCursor(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdRemoveItemInvGridStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveEquipItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdInsertItemBodyStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveEquipToSwapSlot(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdInsertRmvOppItemBodyStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveUnequipToCursor(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdRemoveItemBodyStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveSwapBodyItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdSwapItemBodyStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveEquipToWeaponSwap(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdDoubleSwapItemBodyStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveSwapCursorAndGridItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdSwapItemInvGridStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveUseItemAtLocation(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdUseItemInvGridStrc * pPacket, uint32_t nSize);
// C->S 0x27 Apply Scroll to Item (9B). Packet: [op:1][itemGUID:u32][scrollGUID:u32]. Identify scroll on item, or merge stackables.
eD2ServerIncomingStatus __fastcall ReceiveUseItemOnItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdUseItemOnItemStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveMergeStackables(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdStackItemStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveRemoveStackItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdUnstackItemStrc * pPacket, uint32_t nSize);
// C->S 0x23 Item to Belt (9B). Packet: [op:1][itemGUID:u32][beltSlot:u32]. Cursor item to belt slot.
eD2ServerIncomingStatus __fastcall ReceiveItemToBelt(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdInsertItemBeltStrc * pPacket, uint32_t nSize);
// C->S 0x24 Item from Belt (5B). Packet: [op:1][itemGUID:u32]. Belt item to cursor.
eD2ServerIncomingStatus __fastcall ReceiveItemFromBelt(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdRemoveItemBeltStrc * pPacket, uint32_t nSize);
// C->S 0x25 Swap Belt Item (9B). Packet: [op:1][cursorGUID:u32][beltGUID:u32]. Swap cursor with belt item.
eD2ServerIncomingStatus __fastcall ReceiveSwapBeltItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdSwapItemBeltStrc * pPacket, uint32_t nSize);
// C->S 0x26 Use Item at Player Coords (13 bytes)
// [op:1][itemGUID:u32][arg:u32][unk0x09:u32]
// Uses item at player's current X/Y (range check 50). arg forwarded to UseItemAtCoords.
eD2ServerIncomingStatus __fastcall ReceiveUseItemAtPlayerCoords(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdUseItemStrc * pPacket, uint32_t nSize);
// C->S 0x28 Socket Item (9B). Packet: [op:1][gemGUID:u32][socketableGUID:u32]. Insert gem/rune/jewel into sockets. Handles runeword logic.
eD2ServerIncomingStatus __fastcall ReceiveSocketItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdInsertItemItemInvStrc * pPacket, uint32_t nSize);
// C->S 0x29 Split Stack (9B). Packet: [op:1][stackGUID:u32][targetGUID:u32]. Remove item from stack.
eD2ServerIncomingStatus __fastcall ReceiveScrollIntoBook(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdInvAddScrollToBookStrc * pPacket, uint32_t nSize);
// C->S 0x2A Item to Cube (9B). Packet: [op:1][cursorGUID:u32][cubeGUID:u32]. Place cursor item into Horadric Cube.
eD2ServerIncomingStatus __fastcall ReceiveItemToCube(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdInvTransmogrifyBoxStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveReturnBadParams(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2GSPacketClt0x2C_DeadStub * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveReturnBadParams2(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2GSPacketClt0x2D_DeadStub * pPacket, uint32_t nSize);
void __fastcall LoadAreaOrSpawnPortal(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2LevelId eLevel, int32_t nMasks);
eD2ServerIncomingStatus __fastcall ReceiveReturnOk(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2GSPacketClt0x2E_DeadStub * pPacket, uint32_t nSize);
// C->S 0x2F NPC Repair/Interact (9 bytes)
// [op:1][unk0x01:u32][npcGUID:u32]
// Validates NPC target, range <=10, triggers NPC AI state change.
eD2ServerIncomingStatus __fastcall ReceiveNpcInteract(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdGetQuestDialogStrc * pPacket, uint32_t nSize);
// C->S 0x30 NPC Cancel Dialog (9B). Packet: [op:1][pad:u32][npcGUID:u32]. Close NPC dialog, frees AI state, triggers quest callback.
eD2ServerIncomingStatus __fastcall ReceiveNpcCancelDialog(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdEndQuestDialogStrc * pPacket, uint32_t nSize);
// C->S 0x31 handler for NPC gossip interaction packet; validates length and forwards NPC GUID + gossip option id to OnNpcGossip.
eD2ServerIncomingStatus __fastcall ReceiveNpcGossip(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdQuestDialogStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveNpcBuyConfirm(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdPurchaseTransactionStrc * pPacket, uint32_t nSize);
// C->S 0x33 handler for NPC sell transaction packet; validates packet length and forwards GUIDs/mode/param to SellItem.
eD2ServerIncomingStatus __fastcall ReceiveNpcSell(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdSellTransactionStrc * pBytes, uint32_t nSize);
// C->S 0x35 NPC Repair (17B). Packet: [op:1][npcGUID:u32][itemGUID:u32][params:8B]. Repair item at smithy. Checks durability, ethereal.
eD2ServerIncomingStatus __fastcall ReceiveNpcRepair(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdRepairTransactionStrc * pPacket, uint32_t nSize);
// C->S 0x34 NPC Identify Items (5B). Packet: [op:1][npcGUID:u32]. Batch identify at Cain. Iterates inventory, charges gold.
eD2ServerIncomingStatus __fastcall ReceiveCainIdentify(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdIdentifyTransactionStrc * pPacket, uint32_t nSize);
// C->S 0x36 Hire Mercenary (9B). Packet: [op:1][npcGUID:u32][mercId:u32]. Hire merc, rolls stats, checks gold.
eD2ServerIncomingStatus __fastcall ReceiveHireMerc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdHireMercenaryTransactionStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveResurrectMerc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdRezzMercenaryTransactionStrc * pPacket, uint32_t nSize);
// C->S 0x37 Gamble Confirm (5B). Packet: [op:1][itemGUID:u32]. Reveal gambled item.
eD2ServerIncomingStatus __fastcall ReceiveGambleConfirm(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdIdentifyGambleTransactionStrc * pPacket, uint32_t nSize);
// C->S 0x38 NPC Menu Select (13B). Packet: [op:1][npcGUID:u32][menuId:u32][params:4B]. Select NPC menu option (trade/identify/repair/gamble/hire/quest).
eD2ServerIncomingStatus __fastcall ReceiveNpcMenuSelect(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdSubscribeToVendorStrc * pPacket, uint32_t nSize);
// C->S 0x39 DISABLED. Stub - always returns BAD_PARAMS.
eD2ServerIncomingStatus __fastcall ReceiveReturnBadParams3(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, char * pBytes, uint32_t nSize);
// C->S 0x3A Add Stat Point (3B). Packet: [op:1][statId:u16]. Stat 0-15, supports repeat count up to 100.
eD2ServerIncomingStatus __fastcall ReceiveAllocStatPoint(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdStatChangeStrc * pPacket, uint32_t nSize);
// C->S 0x3B Add Skill Point (3B). Packet: [op:1][skillId:u16]. Validates skill exists and can be leveled.
eD2ServerIncomingStatus __fastcall ReceiveAllocSkillPoint(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdNewSkillStrc * pPacket, uint32_t nSize);
// C->S 0x3C Select Skill (9B). Packet: [op:1][skillId:u32][??:u32]. Bit 31 of skillId = left(1)/right(0) slot.
eD2ServerIncomingStatus __fastcall ReceiveSelectSkill(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdSetSkillStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveActivateObject(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdCheckDoorCollisionStrc * pPacket, uint32_t nSize);
// C->S 0x3E Quest Item Interact (5B). Packet: [op:1][unitGUID:u32]. Validates same act, range 10, calls HandleClientQuestMessage.
eD2ServerIncomingStatus __fastcall ReceiveQuestItemPickup(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdReadQuestScrollStrc * pPacket, uint32_t nSize);
// C->S 0x3F Play Emote (3B). Packet: [op:1][emoteId:u16]. Values 0x19-0x20 only. Blocked if unit has flag bit 10.
eD2ServerIncomingStatus __fastcall ReceivePlayEmote(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdPlaySoundStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveRefreshQuestData(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdRequestQuestStatusStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveResurrect(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdRestartStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceivePartyScreenToggle(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2CCmdPartyParamStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceivePartyScreenAction(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2CCmdPartyActionStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveStaffInOrifice1(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, char * pBytes, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveStaffInOrifice2(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, char * pBytes, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveStaffInOrifice(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdInsertItemObjectStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveChangeTp(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, char * pBytes, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveNpcInteractMerc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdHireableInteractStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveCommandMercenary(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdHireableMoveStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveCutsceneOver(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdCutsceneDoneStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveTakeWaypoint(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdWarpToWaypointStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveResetNpcIntroFlag(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdHeardWelcomeStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveForceUnitUpdate(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdRequestUnitUpdateStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveTransmogrifyItem2(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdTransmogrifyItemStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveClickButton(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdClickButtonStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveDropGold(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdPlayerDropGoldStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveSetHotkey(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdSetHotkeyStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceivePacket0x52(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2GSPacketClt0x52_Unused * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveStartRunning(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdWalkToRunStrc * pPacket, uint32_t nSize);
// C->S 0x54 Stop Running (1B). Packet: [op:1]. If the player is in mode 3 (Run), sets mode 2 (Walk). Sent by the client's CmdStopRun.
eD2ServerIncomingStatus __fastcall ReceiveStopRunning(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdRunToWalkStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveMarkQuestDone(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdQuestCompleteSeenStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveCommandNPC(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdMoveNPCStrc * pPacket, uint32_t nSize);
void __fastcall PlrModesStatExpireCallbackClearState(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
eD2ServerIncomingStatus __fastcall ReceiveSyncPosition(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, char * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveWeaponSwap(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdWeaponSwapStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveMercEquipItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdSwapItemHireableStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveItemToBeltAuto(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdGridToBeltStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall ReceiveWardenResponseReturnOk(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2CCmdWardenResponseStrc * pPacket, uint32_t nSize);
eD2ServerIncomingStatus __fastcall HandleIncomingPacketAfterClientCheck(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, char * pBytes, uint32_t nSize);
void __fastcall BroadcastPlayerSlain(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pVictim);
void __fastcall SendPlayerStopAndAtributeUpdate(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient, int32_t nStopReason);
// 27 internal functions (defined in .cpp)

} // namespace D2Game::PLAYER::PlayerMsg