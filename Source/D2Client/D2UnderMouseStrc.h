#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SkillStrc;
struct D2UnitStrc;

#ifndef D2_DEFINED_D2UnderMouseStrc
#define D2_DEFINED_D2UnderMouseStrc
struct D2UnderMouseStrc {
    uint32_t flags;
    struct D2UnitStrc * pPlayer;
    struct D2UnitStrc * pTarget;
    uint32_t nX;
    uint32_t nY;
    int32_t nMoveActionType; // Action type for movement: 1=left skill, 3=right skill. Passed as nActionType to ExecuteSkillAction via sMovePlayerToPosition
    int32_t nAttackActionType; // Action type for unit attacks: 0/1=move, 2=left skill, 4=right skill. Passed directly as nActionType to ExecuteSkillAction
    struct D2SkillStrc * pSkill;
};

#endif // D2_DEFINED_D2UnderMouseStrc