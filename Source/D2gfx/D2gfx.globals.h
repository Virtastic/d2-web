// Data of module D2gfx that no single translation unit holds. Declarations another
// module references come first; the rest compile only inside D2gfx.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2GfxHelperStrc;

extern ::D2GfxHelperStrc * D2GfxRendereInitFunctionsStrc;
namespace D2gfx::D2GFX {
extern eD2RendererMode eRendererMode;
} // namespace D2gfx::D2GFX

namespace D2gfx {
extern int gnTileClipXMax;
extern int gnTileClipYMin;
extern int gnTileInnerClipYMax;
extern int gnTileInnerClipXMin;
extern int gnMinTileScreenY;
extern int gnTileInnerClipYMinRow;
extern int gnTileInnerClipYMin;
extern int gnTileInnerClipXMax_b;
extern int gnMinTileDrawY;
extern BYTE * * gpPaletteBlendLookupTable;
} // namespace D2gfx
namespace D2gfx::D2GFX {
extern int gaGroundTileRowOffsets[15];
extern int gaGroundTileRowWidths[15];
extern int gaGroundTileSrcPointers[15];
extern uint32_t gnGfxOverlayMode;
extern int gnTileInnerClipZMin;
extern int gnTileClipXMin;
extern int gnTileInnerXMax;
extern int gnTileClipZMax;
extern int gnTileViewportXOffset;
extern uint8_t gpLineBufferTileArray[32][32][32];
extern int gnTileInnerClipXMax;
// Screen-space tile clip bounds. SIGNED: the extended view starts off-screen, so the minimums are genuinely
// negative (typically -16 for Z and -32 for X against a 800x553 view).
extern int gnTileClipZMin;
extern int gnTileClipBottom;
extern uint8_t gaPaletteColorLUT[49][256];
} // namespace D2gfx::D2GFX
