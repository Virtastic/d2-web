#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2CorpseStrc;
struct D2InventoryToBeUpdatedStrc;
struct D2PoolManagerStrc;
struct D2UnitStrc;

#ifndef D2_DEFINED_D2InventoryGridInfoStrc
#define D2_DEFINED_D2InventoryGridInfoStrc
struct D2InventoryGridInfoStrc {
    struct D2UnitStrc * pFirstItem; // First item in this grid page
    struct D2UnitStrc * pLastItem; // Last item in this grid page
    uint8_t bWidth;
    uint8_t bHeight;
    short nPad;
    struct D2UnitStrc * * pGridCells; // Width*Height flat array of struct D2UnitStrc* cells (one per grid square), indexed [bWidth*y + x]
};

#endif // D2_DEFINED_D2InventoryGridInfoStrc
#ifndef D2_DEFINED_D2InventoryStrc
#define D2_DEFINED_D2InventoryStrc
struct D2InventoryStrc {
    int nSignatureMagic; // Always 0x01020304
    struct D2PoolManagerStrc * pMemory;
    struct D2UnitStrc * pOwner;
    struct D2UnitStrc * pFirstItem;
    struct D2UnitStrc * pLastItem;
    struct D2InventoryGridInfoStrc * pGrids; // Array of grid info entries
    int nGridCount;
    int dwPrimaryWeaponGUID;
    struct D2UnitStrc * pCursorItem; // Item held on cursor
    int nOwnerGUID;
    int nItemCount;
    struct D2InventoryToBeUpdatedStrc * pUpdates; // Linked list of pending updates
    struct D2InventoryToBeUpdatedStrc * pUpdatesLast;
    struct D2CorpseStrc * pCorpse; // Corpse linked list head
    struct D2CorpseStrc * pCorpseLast;
    int nCorpseCount;
};

#endif // D2_DEFINED_D2InventoryStrc