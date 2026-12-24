#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2RoomCoordListStrc;
struct D2TileLibraryEntryStrc;

#ifndef D2_DEFINED_D2DrlgTileDataStrc
#define D2_DEFINED_D2DrlgTileDataStrc
struct D2DrlgTileDataStrc {
    int nScreenX; // Screen X coordinate (from minimap->screen transform)
    int nScreenY; // Screen Y coordinate (from minimap->screen transform + 0x28)
    int nPosX; // Tile X relative to room origin
    int nPosY; // Tile Y relative to room origin
    struct D2RoomCoordListStrc * pRoomCoordList; // Room coord-list entry this wall tile belongs to (from the coord-index grid), NULL when the room has none; used for player-occlusion tests
    int nFlags; // Tile draw flags: 0x400 hidden while alpha is 0, 0x8 hidden after a fade-to-hide, 0x1c000 render-layer mask, 0x20000 drawn this frame (dWallPass)
    struct D2TileLibraryEntryStrc * pTileLibraryEntry; // Pointer to DT1 tile library entry
    int nTileType; // Tile orientation/type (0=floor, 3=left wall, 4=right wall, 0xD=shadow, etc)
    struct D2DrlgTileDataStrc * pNext; // Next tile in linked list (or next in array when no links)
    int nTransitionFlags; // Bit0 = wall currently faded for player occlusion (selects aIntensityTable_Mode1 in dWallPass), bit1 = fade in progress, bit2 = hide when the fade ends (sAddWallTile, dWallPass)
    uint8_t nCurrentAlpha; // Current wall alpha (0xFF opaque, 0 hidden); drawn via DrawTransWallTile when not 0xFF, interpolated nAlphaStart->nAlphaEnd while nTransitionFlags bit1 is set (dWallPass, Wall2DrawWallTilesWithAlpha)
    uint8_t nAlphaStart; // Fade start alpha; sAddWallTile sets 0x80/0xFF when the wall starts fading, the room-tile initialisers 0xFF
    uint8_t nAlphaEnd; // Fade target alpha; copied to nCurrentAlpha when the fade deadline nFadeEndTime passes
    uint8_t nIntensity; // unused
    int nFadeEndTime; // GetTickCount() timestamp when fade animation ends
};

#endif // D2_DEFINED_D2DrlgTileDataStrc