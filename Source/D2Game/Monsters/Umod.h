#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;

namespace D2Game::Monsters::Umod {

void __fastcall MonumodRollNameSeed(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnique);
void __fastcall MonumodApplyHpBonus(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnique);
void __fastcall MonumodApplyChampionLevelBonus(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnknown);
void __fastcall MonumodApplyChampionStats(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnique);
// Applies the Cold Enchanted monster modifier (umod) to pUnit. Validates the unit is a live UNIT_MONSTER with
// a game pointer and that bUnknown (apply flag) is set, then ORs 0x40 into the monster-data type flags, sets
// a 80% (0x50) damage-resist stat, applies champion stats, and adds cold min/max damage scaled from
// monlvl.txt DM[] by difficulty (clamped 0-2) using GetUmodConstant(diff+0x16/+0x19) percentages, plus a
// fixed 150-frame (0x96) cold length. No-op if unit/game null or apply flag clear. Server-side monster spawn
// modifier.
void __fastcall MonumodApplyGhostly(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnknown);
void __fastcall MonumodApplyFanatic(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnique);
void __fastcall MonumodApplyPossessed(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnique);
void __fastcall MonumodApplyBerserk(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnique);
void __fastcall MonumodSetEventTimer(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnused);
// Monster unique-modifier handler that grants resistances. For a monster unit (when bUnknown is set),
// dispatched by nIndex (modifier id): index 0x1c doubles armorclass and adds 0x32 to damageresist; 8 ("Stone
// Skin") and 0x1b raise cold/fire/light resist (+0x28 / +0x14) but bail once two or more resists are already
// capped (>99); single-element mods 9/0x12/0x11/0x17 add +0x4b to fire/cold/light/poison resist, 0x19 adds
// +0x14 magicresist. Modifies the unit's resist stats in place via SetUnitStat. Callers ignore the result.
int __fastcall MagicResist(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnknown);
void __fastcall TeleHeal(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnique);
void __fastcall AuraEnchanted(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnknown);
void __fastcall ExtraStrong(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnique);
void __fastcall ExtraFast(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnknown);
void __fastcall FireEnchanted(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnique);
void __fastcall LightningEnchanted(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnique);
void __fastcall ColdEnchanted(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnique);
void __fastcall PoisonEnchanted(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnique);
void __fastcall ManaBurn(struct D2UnitStrc * pUnit, int32_t nIndex, BOOL bUnique);
// 1 internal function (defined in .cpp)

} // namespace D2Game::Monsters::Umod