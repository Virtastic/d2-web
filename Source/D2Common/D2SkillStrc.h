#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SkillsTxt;

#ifndef D2_DEFINED_D2SkillStrc
#define D2_DEFINED_D2SkillStrc
struct D2SkillStrc {
    struct D2SkillsTxt * pRecord; // Pointer to skill txt record
    struct D2SkillStrc * pNext; // Next skill in linked list
    int nMode; // Animation mode (anim/monanim from txt)
    int fFlags; // Skill flags (8=client-allocated)
    int dwTargetInfo; // Target info (unit GUID or coordinates)
    int dwTargetType; // Target type
    int nPar1; // Skill parameter 1 (generic)
    int nPar2; // Skill parameter 2 (generic)
    int nPar3; // Skill parameter 3 (generic)
    int nPar4; // Skill parameter 4 (generic)
    int nLevel; // Base skill level (hard points)
    int nLevelBonus; // Bonus skill levels from items/passives
    int nQuantity; // Quantity (scroll/book charges)
    int nOwnerGUID; // Owner item GUID (-1 for innate skills)
    int nCharges; // Remaining charges (item skills)
    int bItemSkill; // 1 if granted by item, 0 if innate
};

#endif // D2_DEFINED_D2SkillStrc