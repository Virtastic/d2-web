#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2InventoryStrc;
struct D2UnitStrc;
typedef uint8_t eD2InventoryGrid;
typedef uint8_t eD2InventoryGridType;

#ifndef D2_DEFINED_D2ItemInventoryNodeStrc
#define D2_DEFINED_D2ItemInventoryNodeStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ItemInventoryNodeStrc {
    struct D2InventoryStrc * pInventory; // Socketed items inventory
    struct D2UnitStrc * pPrevItem; // Previous item in linked list
    struct D2UnitStrc * pNextItem; // Next item in linked list
    eD2InventoryGrid eInventoryGrid; // Grid type
    eD2InventoryGridType eInventoryGridType; // Grid subtype
    uint8_t unk0xE;
    uint8_t unk0xF;
    struct D2UnitStrc * pPrevItemInPage; // Previous item in page linked list
    struct D2UnitStrc * pNextItemInPage; // Next item in page linked list
}; D2_PACKED_END

#endif // D2_DEFINED_D2ItemInventoryNodeStrc