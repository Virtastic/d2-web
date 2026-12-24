#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/D2StatInfoStrc.h"

// Forward declarations
struct D2PoolManagerStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2Skills;
typedef uint32_t eD2States;
typedef uint32_t eD2UnitType;
struct D2StatListExStrc;
#ifndef D2_DEFINED_FN_PFN_StatExpireCallback
#define D2_DEFINED_FN_PFN_StatExpireCallback
typedef void (__fastcall *PFN_StatExpireCallback)(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
#endif
#ifndef D2_DEFINED_FN_fpStatListExChangeCb
#define D2_DEFINED_FN_fpStatListExChangeCb
typedef void (__fastcall *fpStatListExChangeCb)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemOwner, eD2Skills eSkill, int32_t nOldValue, int32_t nNewValue);
#endif

struct D2StatListExStrc;

#ifndef D2_DEFINED_D2ChangedStatArrayStrc
#define D2_DEFINED_D2ChangedStatArrayStrc
struct D2ChangedStatArrayStrc {
    int * pChangedStatIds; // Sorted array of packed stat IDs (statIndex<<16|subIndex)
    short wCount; // Number of changed stat IDs
    short wCapacity; // Allocated capacity (grows by 4)
};

#endif // D2_DEFINED_D2ChangedStatArrayStrc
#ifndef D2_DEFINED_D2StatListStrc
#define D2_DEFINED_D2StatListStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2StatListStrc {
    struct D2PoolManagerStrc * pMemory; // Memory pool for allocations
    struct D2UnitStrc * pUnitAttached; // Unit this stat list is attached to (the owner's unit)
    eD2UnitType eOwnerType; // Unit type of the stat list creator
    int nOwnerGUID; // GUID of the stat list creator
    int nFlags; // eD2StatListFlags bitmask
    eD2States eState; // State associated with this list (e.g. frozen, amplify_damage)
    int nTimeout; // Frame countdown for expiration (decremented each frame)
    eD2Skills eSkill; // Skill that created this stat list
    int nSkillLevel; // Level of the skill that created this list
    D2StatInfoStrc sBaseStats; // Base stat array
    struct D2StatListExStrc * pPrevLink; // Previous stat list in linked chain (used for iteration)
    struct D2StatListExStrc * pNextLink; // Next stat list in linked chain
    struct D2StatListExStrc * pParent; // Parent stat list (the unit's main D2StatListExStrc)
    void (__fastcall *fpExpire)(struct D2UnitStrc *, eD2States, struct D2StatListExStrc *); // Callback when stat list expires/is removed, fn(struct D2StatListExStrc*)
}; D2_PACKED_END

#endif // D2_DEFINED_D2StatListStrc
#ifndef D2_DEFINED_D2StatListExStrc
#define D2_DEFINED_D2StatListExStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2StatListExStrc {
    D2StatListStrc sStatList; // Base stat list (60 bytes) - contains base stats, links, flags
    struct D2StatListExStrc * pActiveHead; // Head of active child stat list chain (items, buffs)
    struct D2StatListExStrc * pInactiveHead; // Head of inactive/disabled child stat list chain (flag 0x2000)
    struct D2UnitStrc * pOwner; // The unit that owns this stat list
    D2StatInfoStrc sFullStats; // Combined/full stat array (base + all child contributions)
    D2ChangedStatArrayStrc sChangedStats; // Array of changed packed stat IDs for network sync (4 bytes each)
    int * pStateFlags; // Dynamic bitfield array: [0..N-1]=active states, [N..2N-1]=changed states
    void (__fastcall *fpCallback)(::SGAMEDATA *, struct D2UnitStrc *, struct D2UnitStrc *, eD2Skills, int32_t, int32_t);
    struct SGAMEDATA * pGame; // Game context pointer
}; D2_PACKED_END

#endif // D2_DEFINED_D2StatListExStrc