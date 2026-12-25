#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2GameViewStrc;
struct D2PoolManagerStrc;
struct D2TileLibraryEntryStrc;
struct D2UIMouseMsgStrc;

struct D2DrawWallStrc {
    int nWorldX; // World X coordinate, used for screen position calculation
    int nWorldY; // World Y coordinate, used for screen position calculation
    uint8_t _pad_0x08[12]; // Unused/padding
    uint32_t nDrawFlags; // Draw flags bitfield: 0x400=transparent/hidden, 0x8=hidden, 0x20000=onscreen, 0x1c000=render layer, 0x400=skip alpha draw
    struct D2TileLibraryEntryStrc * pTileEntry; // Pointer to tile library entry (sprite/texture data)
    int nTileType; // Tile type/sentinel: 0xF = invalid/skip
    uint8_t _pad_0x20[4]; // Unused/padding
    uint32_t nStateFlags; // State flags: bit0=intensity mode1, bit1=fading active, bit2=scheduled remove
    uint8_t nCurrentAlpha; // Current alpha value (0=fully transparent, 0xFF=opaque). Interpolated during fade.
    uint8_t nAlphaStart; // Fade animation start alpha
    uint8_t nAlphaEnd; // Fade animation end alpha
    uint8_t field_0x2b;
    uint32_t nFadeDeadlineTick; // GetTickCount() deadline for fade animation completion
};

namespace D2Client::UI::Draw {

void __stdcall LoadingsScreen();
void __fastcall LoadGame(int32_t bAdvanceFrame);
void __stdcall ToggleMiniPanel();
void __stdcall InitUI();
void __stdcall FreeDraw();
void __fastcall DrawUI(struct D2GameViewStrc * pGameView);
void __fastcall AdjustMemoryBudget(struct D2PoolManagerStrc * pMemory, int32_t bInitSpriteCache);
void __fastcall GfxShutdownSpriteCacheAndCofSystem(int32_t nMemoryPoolHandle);
void __fastcall NoOpScreenMode(int32_t nScreenMode);
void __stdcall PfHandlerCallbackCloseActivePanels(struct D2UIMouseMsgStrc * pMsg);

} // namespace D2Client::UI::Draw