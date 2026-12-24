#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct DC6;

extern RGBQUAD nColor;

namespace D2Client::UI::Help {
extern BOOL bSeenHelpMenu;
extern DC6 * pHelpBorder;
extern DC6 * HelpWhiteBullet;
extern DC6 * HelpYellowBullet;
extern int32_t gbMiniPanel;
} // namespace D2Client::UI::Help
