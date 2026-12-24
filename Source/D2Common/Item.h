#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;

namespace D2Common {

BOOL __stdcall ProcessSetItemEquip(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, int32_t nEquipMode, int32_t bUpdateStates);
// Enables/disables the partial-set-bonus states on a set
// item according to how many set pieces are currently equipped. Only acts on quality==5 (set) items whose
// setitems.txt addFunc is nonzero. For addFunc==1 it iterates the set's other members and toggles each
// gaSetItemBonusStates entry disabled/enabled via ToggleStateDisabled based on the corresponding bit in
// nEquippedMask (the equipped-pieces bitmask). For addFunc==2 it derives a piece count and enables the first
// N bonus states while disabling the rest. Returns 1 if a set-bonus update was applied, 0 otherwise.
BOOL __fastcall UpdateSetItemStates(struct D2UnitStrc * pUnit, uint32_t nEquippedMask);
BOOL __fastcall ManageSetBonusStatList(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, int32_t nMode);

} // namespace D2Common