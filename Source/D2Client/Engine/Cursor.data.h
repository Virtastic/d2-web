#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct DC6;

// Current animation frame index for the cursor sprite. Incremented by animation speed from CursorDataTable,
// wraps using sUIGetCursorMaxFrames. Used by MouseDrawCursorSprite to select frame from pCursorsDC6[6].
extern int32_t gCursorAnimationFrame;

namespace D2Client::Cursor {
extern DC6 * pCursorsDC6[7];
extern int nCursorDataIndex;
} // namespace D2Client::Cursor
