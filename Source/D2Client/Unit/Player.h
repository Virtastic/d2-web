#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2SCmdSynchDeadBodyStrc;
struct D2RoomStrc;
struct D2ServerMessageHandleStrc;
struct D2SkillStrc;
struct D2UnderMouseStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2UnitType;
#ifndef D2_DEFINED_FN_PFN_PlayerModeMoveFn
#define D2_DEFINED_FN_PFN_PlayerModeMoveFn
typedef void (__fastcall *PFN_PlayerModeMoveFn)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, DWORD nModeIndex, int32_t nX, int32_t nY);
#endif
#ifndef D2_DEFINED_FN_pfnPlayerModeNetMsg
#define D2_DEFINED_FN_pfnPlayerModeNetMsg
typedef void (__fastcall *pfnPlayerModeNetMsg)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient, int32_t nModeIndex);
#endif

struct D2PlayerInitStatsStrc {
    int nInitHealth; // Initial health for this class mode
    uint32_t nInitAttributes; // Initial attribute flags/value for this class mode
    int nInitMana; // Initial mana control: 0=advance, 1=check end, 2=end/hold, 3=freeze at 0x100
};

#ifndef D2_DEFINED_D2PlayerModeAttribsStrc
#define D2_DEFINED_D2PlayerModeAttribsStrc
struct D2PlayerModeAttribsStrc {
    int nStepMode; // 0 = no movement; 1 = step the path + play footstep sound (Walk/Run/TownWalk/KnockBack); 2 = skill/action mode: step the path only while GetFlags bit0 is set, then re-issue the current skill
    int nFrameAdvanceMode; // 0 = advance every frame (loop); 1 = advance only while not at end of frame cycle; 2 = at end of cycle set nGfxCurrentFrame = nFrameCount - 0x100 and halt (nAnimSpeed = 0); 3 = clamp nGfxCurrentFrame to 0x100 and halt
    int nCompleteMode; // When the mode is considered finished: 0 = never (Death/Neutral/Dead); 1 = when the path step reports done; 2 or 3 = when IsAtEndOfFrameCycle reports done
};

#endif // D2_DEFINED_D2PlayerModeAttribsStrc
#ifndef D2_DEFINED_D2PlayerModeFnPairStrc
#define D2_DEFINED_D2PlayerModeFnPairStrc
struct D2PlayerModeFnPairStrc {
    void (__fastcall *pfnMoveToLocation)(::SGAMEDATA *, struct D2UnitStrc *, DWORD, int32_t, int32_t); // Called by PlrModesMoveToLocation as gaPlayerModeMoveFuncs[n*2]: RET 0xc, three stack arguments
    void (__fastcall *pfnStartMode)(::SGAMEDATA *, struct D2UnitStrc *, DWORD, struct D2UnitStrc *); // Called by StartModeID as gaPlayerModeMoveFuncs[n*2+1]: RET 8, two stack arguments
};

#endif // D2_DEFINED_D2PlayerModeFnPairStrc
#ifndef D2_DEFINED_D2PlayerModeNetMsgStrc
#define D2_DEFINED_D2PlayerModeNetMsgStrc
struct D2PlayerModeNetMsgStrc {
    void (__fastcall *pfnSend)(::SGAMEDATA *, struct D2UnitStrc *, struct D2ClientStrc *, int32_t); // Handler that sends the net message for this player animation mode
    int32_t nMoveModeByte; // Mode byte sent in packet 0x0F PlayerMove (read as a byte by SendPlayerMoveOrObject / SendPlayerMove / SendPlayerStop)
    int32_t nObjModeByte; // Mode byte sent in packet 0x10 CharToObj; equals nMoveModeByte except for the move/stop modes, where it is one higher
};

#endif // D2_DEFINED_D2PlayerModeNetMsgStrc
struct D2PlayerMsgUnknownStrc {
    uint32_t nValue;
    uint32_t nValue2;
    void * pFunction;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2PlayerWaypointsStrc {
    short wSetOrDel;
    uint64_t Waypoint : 64;
    uint8_t field_0xa;
    uint8_t field_0xb;
    uint8_t field_0xc;
    uint8_t field_0xd;
    uint8_t field_0xe;
    uint8_t field_0xf;
}; D2_PACKED_END

namespace D2Client::UNIT::Player {

// Client-side reaction handler invoked
// when a unit stat changes; dwStatIdAndSubIndex packs the stat id (high 16 bits, eD2UnitStat) and a sub-index
// (low 16 bits), nValue is the new value. Dispatches on stat id: item_lightradius/item_lightcolor update the
// unit's rendered light; item_nonclassskill/item_singleskill add or remove a granted skill on a player
// (AddSkill when newly granted and class-eligible, RemoveSkillCallback when value drops to 0 and skill level
// is gone); item_charged_skill adds/removes a charged item skill (decoding charge level/max from the
// sub-index and item charge count, gated on the item owner matching the player). All other stats are no-ops
// here. Player/UI-side only.
void __fastcall OnStatChanged(uint32_t dwUnused, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, uint32_t dwStatIdAndSubIndex, uint32_t dwUnused2, int32_t nValue);
void __fastcall JoinRoomSetup(struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY);
void __fastcall FreePlayerUnit(struct D2UnitStrc * pUnit);
BOOL __fastcall PlayerMessage(int32_t nMessageType, struct D2UnitStrc * pUnit, struct D2ServerMessageHandleStrc * pMessage, int32_t eNeutralMode);
uint32_t __fastcall SkillCheckAuraRange(struct D2SkillStrc * pSkill, struct D2UnitStrc * pUnit, int * pnMinX, int * pnMinY);
BOOL __stdcall CheckPendingInteraction(int32_t nTargetType, int32_t nTargetGUID);
void __stdcall ClearRecursionClick();
BOOL __fastcall IsUnitNotMoving(struct D2UnderMouseStrc * pUnderMouse);
int __fastcall ClickMap(int32_t clickType, int32_t nX, int32_t nY, uint16_t mouseEventFlags);
uint8_t __stdcall GetWeaponTypeForAnimation(struct D2UnitStrc * pPlayerUnit, struct D2UnitStrc * pUnit);
void __fastcall HandlePlayerDeath(struct D2SCmdSynchDeadBodyStrc * pDeathMsg);
void __fastcall WarpPlayerAndContinueMove(struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom, uint16_t nNewX, uint16_t nNewY);
void __fastcall UnitProcessPlayerModeSimulation(struct D2UnitStrc * pUnit);
uint16_t * __fastcall GetMonsterOwnerId(struct D2UnitStrc * pUnit);
void __fastcall UpdateMonsterAllegiance(struct D2UnitStrc * pUnit, uint8_t byOldAllegiance, uint8_t byNewAllegiance);
void __stdcall ClearServerAndClientUnitLists();
void __stdcall CUnitUpdateClientFramesAndAI(struct D2UnitStrc * * pUnitHashTable);
void __fastcall HandshakeSetClientPlayerUnit(struct D2UnitStrc * pUnit);
struct D2UnitStrc * __stdcall GetPlayerUnitUI();
struct D2UnitStrc * __stdcall UnitGetControlUnit();
uint32_t __stdcall IsPlayerDead();
// 29 internal functions (defined in .cpp)

} // namespace D2Client::UNIT::Player