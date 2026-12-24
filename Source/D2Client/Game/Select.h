#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SkillStrc;
struct D2SkillsTxt;
struct D2UnitStrc;
struct SGAMEDATA;

struct D2CoordUnsignedStrc {
    D2CoordUnsignedStrc() = default;
    D2CoordUnsignedStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2CoordUnsignedStrc(uint32_t nX, uint32_t nY) : nX(nX), nY(nY) {}

    uint32_t nX;
    uint32_t nY;
};

namespace D2Client::GAME::Select {

int __stdcall GetConstant13X();
int __stdcall GetConstant13Y();
void __stdcall ClearSelectedUnit();
void __stdcall SetCanBeSelectedToFalse();
void __fastcall SetPetSeedTimestamp(struct D2UnitStrc * bEnabled, struct D2UnitStrc * pUnit, int32_t nTimestamp);
void __fastcall SetExclusionRect(RECT * pRect);
int __fastcall UnitIsOfTypeMonster(struct D2UnitStrc * pUnit, ::SGAMEDATA * pGame);
// Client-side skill targeting resolver (D2Game::Game::Select). Given a candidate target unit and the
// requested cast position (*pX/*pY), returns the unit/coords the skill should actually act on. If the
// candidate is an already-active player it is kept as-is; otherwise (for non-flags4&1 skills) the candidate
// is dropped and its dynamic-path coords are substituted. If the requested position equals the local player's
// own position, it is nudged to the tile in front of the player (GetPositionNextToPlayerDirection).
// Suppresses targeting while moving for certain bUseFlags combos. Finally, if the player can use the skill
// (CanUseSkillCheck) it applies skill-flag-driven target selection: flag 0x40 -> sSkillFindTargetInRange,
// flag 0x20 + bAllowDirectional -> facing-direction target, flag 0x80 -> ground coords. Returns the resolved
// target unit (may be null) and writes resolved coords back through pX/pY.
struct D2UnitStrc * __fastcall CheckTarget(struct D2SkillStrc * pSkill, struct D2UnitStrc * pUnit, int32_t * pX, int32_t * pY, uint8_t bUseFlags, int32_t bAllowDirectional);
void __stdcall InitConstants();
struct D2UnitStrc * __stdcall GetSelectedUnit();
void __fastcall UpdateUnitSelection(struct D2UnitStrc * pUnit);
void __stdcall UpdateSelectedUnit();
// 9 internal functions (defined in .cpp)

} // namespace D2Client::GAME::Select