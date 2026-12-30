// The wide view: the game's 800x600 mode (resolution 2, in-game only; the menus use 1) drawn wider
// and, if the player asks for the taller view, higher. Off unless D2_WIDE names a width or D2_TALL
// a height: D2_WIDE=1068 is 16:9 at 600 lines, 1400 is 21:9. The panels keep their 800x600 layout,
// centred.
#pragma once

#include <stdlib.h>

// The widest at 600 lines and at more, and the highest. The buffers are sized by these.
//
// The client draws, and the server sends monsters for, the player's room and those around it, which a
// view must not outreach. Outdoor rooms are 40 subtiles square, so what is sure to lie within them is
// |x|/2 + |y| <= 640 pixels from the player: 1400x600 and 1232x720 all but do. 1600x900 does not: on a
// walk, gaps in 7 frames of 10 and monsters first appearing inside the picture. A room further out has
// no monsters until the game populates it, and doing that early would change the game.
enum { kWideScreenMax = 1400, kWideScreenMaxTall = 1232, kTallScreenMax = 720 };

inline int TallScreen_Clamp(int nHeight) {
    return nHeight >= kTallScreenMax ? (int)kTallScreenMax : 600;
}

inline int WideScreen_Clamp(int nWidth, int nHeight) {
    const int nMax = nHeight > 600 ? kWideScreenMaxTall : kWideScreenMax;
    nWidth &= ~3;
    return nWidth < 800 ? 800 : nWidth > nMax ? nMax : nWidth;
}

// The player's choice of height, from D2_TALL.
inline int TallScreen_Choice() {
    static const int s_nChoice = [] {
        const char * szHeight = getenv("D2_TALL");
        return TallScreen_Clamp(szHeight ? atoi(szHeight) : 600);
    }();
    return s_nChoice;
}

// Whether the game being played allows the taller view: single player does, a server's game only
// once the server has said so (D2Game/Player/TallView.h). Before the first game it is taken as
// allowed, so that the page shapes its picture for the player's choice.
inline bool & TallScreen_Allowed() {
    static bool s_bAllowed = true;
    return s_bAllowed;
}

inline int TallScreen_Wanted() {
    return TallScreen_Allowed() ? TallScreen_Choice() : 600;
}

// The height in use: 600, or the player's choice. Written on the game's thread only, between two of
// its frames, as the width is.
inline int & TallScreen_InUse() {
    static int s_nHeight = 600;
    return s_nHeight;
}

// The width in use. It starts as D2_WIDE and, in the browser, follows the window's shape: written
// on the game's thread only, between two of its frames (WebHost_TakeWidth,
// ClientModeInGame::ApplyWidth).
inline int & WideScreen_InUse() {
    static int s_nWidth = [] {
        const char * szWidth = getenv("D2_WIDE");
        return WideScreen_Clamp(szWidth ? atoi(szWidth) : 800, TallScreen_Choice());
    }();
    return s_nWidth;
}

// The in-game width: 800 when the wide view is off. A multiple of 4, as the renderers' rows are.
inline int WideScreen_Width() {
    return WideScreen_InUse();
}

// The in-game height: 600 when the taller view is off.
inline int WideScreen_Height() {
    return TallScreen_InUse();
}

// The widest and highest the game's window can be: a smaller view in use does not make a larger
// window one the player resized, which the game leaves alone (D2GFX.cpp's ResizeWindow).
inline int WideScreen_WindowLimit() {
    return kWideScreenMax;
}
inline int WideScreen_WindowHeightLimit() {
    return kTallScreenMax;
}

// How far a panel laid out for 800x600 moves right and down to stay centred.
inline int WideScreen_PanelShift() {
    return (WideScreen_Width() - 800) / 2;
}
inline int WideScreen_PanelShiftY() {
    return (WideScreen_Height() - 600) / 2;
}
// How far what is laid out against the bottom of 600 lines moves down.
inline int WideScreen_BottomShift() {
    return WideScreen_Height() - 600;
}

// The menus stay 800x600. The page can continue a menu's background past its sides, and is told
// which one is up: each picture file as it is loaded, and each full-screen picture as it is drawn
// (WebHost.cpp). Nothing anywhere else.
#if defined(__EMSCRIPTEN__)
void WideScreen_PictureLoaded(const char * szFile, const void * pPicture);
void WideScreen_PictureDrawn(const void * pPicture);
#else
inline void WideScreen_PictureLoaded(const char *, const void *) {}
inline void WideScreen_PictureDrawn(const void *) {}
#endif
