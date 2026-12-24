// The wide view: the game's 800x600 mode (resolution 2, in-game only; the menus use 1) drawn wider
// at the same height. Off unless D2_WIDE names a width: D2_WIDE=1068 is
// 16:9, 1400 is 21:9. The panels keep their 800x600 layout, centred.
#pragma once

#include <stdlib.h>

enum { kWideScreenMax = 1400 };

inline int WideScreen_Clamp(int nWidth) {
    nWidth &= ~3;
    return nWidth < 800 ? 800 : nWidth > kWideScreenMax ? (int)kWideScreenMax : nWidth;
}

// The width in use. It starts as D2_WIDE and, in the browser, follows the window's shape: written
// on the game's thread only, between two of its frames (WebHost_TakeWidth,
// ClientModeInGame::ApplyWidth).
inline int & WideScreen_InUse() {
    static int s_nWidth = [] {
        const char * szWidth = getenv("D2_WIDE");
        return WideScreen_Clamp(szWidth ? atoi(szWidth) : 800);
    }();
    return s_nWidth;
}

// The in-game width: 800 when the wide view is off. A multiple of 4, as the renderers' rows are.
inline int WideScreen_Width() {
    return WideScreen_InUse();
}

// The widest the game's window can be: a narrower width in use does not make a wide window one the
// player resized, which the game leaves alone (D2GFX.cpp's ResizeWindow).
inline int WideScreen_WindowLimit() {
    return kWideScreenMax;
}

// How far a panel laid out for 800 moves right to stay centred.
inline int WideScreen_PanelShift() {
    return (WideScreen_Width() - 800) / 2;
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
