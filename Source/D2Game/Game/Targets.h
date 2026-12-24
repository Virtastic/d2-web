#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;
struct SGAMEDATA;

#ifndef D2_DEFINED_D2NodeUnkownStrc
#define D2_DEFINED_D2NodeUnkownStrc
struct D2NodeUnkownStrc {
    uint32_t field0_0x0;
    uint32_t field1_0x4;
};

#endif // D2_DEFINED_D2NodeUnkownStrc
#ifndef D2_DEFINED_D2UnitNodeStrc
#define D2_DEFINED_D2UnitNodeStrc
struct D2UnitNodeStrc {
    struct D2UnitStrc * pUnit;
    struct D2NodeUnkownStrc * pUnknown;
    struct D2UnitNodeStrc * pPrev;
    struct D2UnitNodeStrc * pNext;
};

#endif // D2_DEFINED_D2UnitNodeStrc
namespace D2Game::GAME::Targets {

void __fastcall AddTargetToTrackingList(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2NodeUnkownStrc * pNodeUnknown);
void __fastcall CreateUnitNode(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2NodeUnkownStrc * pUnknown, int32_t nTableIndex);
void __fastcall AddNodeToTable(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2NodeUnkownStrc * pNodeUnknown, int32_t nNodeTableIndex);
void __fastcall UnitFreeUnitNodes(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
// Unlinks and frees the D2UnitNodeStrc entry for pUnit from the game's pUnitNodes target table. Walks the
// doubly-linked node list for the unit's current nNodeTableIndex, patches predecessor/successor pointers (and
// updates the list head for tail-anchored tables, index >= D2_MAX_PLAYERS), frees the node via
// FogServerMemory, then sets nNodeTableIndex to D2_UNIT_NODES_NONE (0xB at eight players: not in a table).
// No-ops if pGame/pUnit is null, the unit type is not PLAYER or MONSTER, or the unit is in no table already.
void __fastcall MonsterFreeUnitNodes(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);

} // namespace D2Game::GAME::Targets