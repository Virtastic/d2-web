#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2UnitType;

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
namespace D2Game::UNIT::SUnitMsg {

// Sets all base stats for a newly
// created player unit from CharStats.txt (str, dex, vit, energy, HP, mana, stamina at fixed-point *256,
// level=1, nextexp for level 1, attack/velocity/animrate=100). If nAct != 0, also raises the unit to
// gaStartingLevelByAct[nAct] via DamageSetUnitToLevel.
void __fastcall PlayerInitBaseStats(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t nAct);
void __fastcall SendPlayerPartyInfoThunk(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOtherUnit);
void __fastcall PlayerStatsLevelUp(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ClearStats(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall PlayerAssignStatPoint(struct D2UnitStrc * pUnit, uint32_t eStatType);
void __fastcall PlayerSendStateListToClient(struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient);
void __fastcall PlayerSendStateDeltaToClient(struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient);
void __fastcall PlayerSendStateUpdate(struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient, int32_t nStateUpdateType);
void __fastcall PlayerSendOverlayToClient(struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient);
void __fastcall SendRemoveObject(struct D2UnitStrc * pItem, struct D2ClientStrc * pClient);
void __fastcall PlayerSendHoverTextToClient(struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient);
void __fastcall SendSoundPacketToClient(struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient);
void __fastcall QueueUseSkillOnTarget(struct D2UnitStrc * pUnit, int32_t nSkillId, uint8_t nSkillLevel, uint8_t nTargetType, uint32_t dwTargetGUID, uint8_t byUnused);
void __fastcall QueueUseSkillOnPoint(struct D2UnitStrc * pUnit, int32_t nSkillId, uint8_t nSkillLevel, uint16_t wTargetX, uint16_t wTargetY, uint8_t byUnused);
void __fastcall QueueUnitStat(struct D2UnitStrc * pUnit, uint16_t eUnitStat, uint32_t dwStatValue);
void __fastcall QueueUnitStatChange(struct D2UnitStrc * pUnit, uint16_t nStatId, int32_t nOldValue, int32_t nNewValue);
void __fastcall QueueUnitLifePercent(struct D2UnitStrc * pUnit, uint8_t nHpPercent128);
void __fastcall SendUnitMessagePacket(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, uint16_t nSkillId, uint16_t nSkillLevel, uint32_t dwTargetX, uint32_t dwTargetY, uint8_t nProgressParam);
void __fastcall QueueEndSkillMove(struct D2UnitStrc * pUnit, int wSkillId);
void __fastcall QueueBaalWave(struct D2UnitStrc * pUnit, int32_t nClassId);
void __fastcall QueueSetSkill(struct D2UnitStrc * pMemory, int byTypeId, uint16_t wCoords, uint32_t dwData);
void __fastcall UnitQueuePacketSend(struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient);
void __fastcall UnitQueuePacketFree(struct D2UnitStrc * pUnit);
void __fastcall SendInitUnitPacket(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient);
// 3 internal functions (defined in .cpp)

} // namespace D2Game::UNIT::SUnitMsg