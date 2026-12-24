#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ItemsTxt;

extern D2ItemsTxt * pD2CompArmor;
extern short * pD2CompItemsShortStructure;
// 9 item palette-transform slots of 0x6900 bytes (D2FileReadFile writes 0x1500 at +nSlot*0x6900) = 0x3B100
// bytes. The guild-emblem primary colour table follows; LoadGuildEmblemIcon reads it as base-1.
extern uint8_t gaItemPaletteTransformData[241920];
