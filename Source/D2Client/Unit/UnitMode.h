#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ServerMessageHandleStrc;
struct D2UnitStrc;
typedef uint32_t eD2PlayerAnimMode;
typedef uint32_t eD2UnitType;

namespace D2Client::UNIT::UnitMode {

// Client-side: handles the local
// player attempting to interact with a unit identified by type+GUID. Finds the client-side target unit;
// dispatches by unit type: PLAYER/MONSTER face the target and send interact request 0x13 (monster throttled
// to 200ms); ITEM sends pickup 0x16 (with inventory-open flag). For OBJECT, clears the server path target
// and, if the object is interactable, faces it and either starts a melee/kick skill cast or sends interact
// 0x13. Special handling for object class 0x194 (uses Kick/Attack depending on equipped-weapon code and death
// anim) and 0x178 (sends type-2 interact when dead, attack-skill when walking). No return; communicates via
// NET_D2GS_CLIENT_Send_* packets.
void __fastcall InteractAnyObject(uint16_t eUnitType, DWORD nUnitGUID);
void __fastcall ClickWithSkillOnUnitOrCoord(eD2UnitModeAction eModeAction, struct D2UnitStrc * pUnit, int32_t nTargetOrX, int32_t nUnitGUIDOrY, uint32_t dwUnused);
BOOL __fastcall HandleMessage(int32_t nMessageType, struct D2UnitStrc * pUnit, struct D2ServerMessageHandleStrc * pMessage, int32_t eNeutralMode);
void __fastcall ShowElementalHitOverlay(struct D2UnitStrc * pUnit, int32_t nAnimMode);
void __fastcall SetAnimMode(struct D2UnitStrc * pUnit, eD2PlayerAnimMode nAnimMode);
void __fastcall SetAnimModeSilent(struct D2UnitStrc * pUnit, int32_t nAnimMode);
void __fastcall SendWalkToPosition(struct D2UnitStrc * pUnit, int32_t nTargetX, int32_t nTargetY, int32_t bUsePathMove);
void __fastcall ExecuteSkillAction(eD2UnitModeAction nActionType, struct D2UnitStrc * pUnit, int32_t nTargetOrX, int32_t nTargetGUIDOrY, uint32_t dwUnused);
void __fastcall ExecuteDeferredAction(struct D2UnitStrc * pUnit);
// 7 internal functions (defined in .cpp)

} // namespace D2Client::UNIT::UnitMode