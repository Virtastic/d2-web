// Win32Posix in the browser (WebHost.cpp): the file systems the game starts with, and the
// hand-off of finished frames to the page, which owns the canvas and the WebGPU device.
#pragma once

#if defined(__EMSCRIPTEN__)

#include <stdint.h>

// Mounts the archives (/mpq, read from the server by ranges) and the player's files (/save, the
// browser's private storage). Called first in main(), on the game's own thread.
void WebHost_Start(void);

// The width the page's window asks for (web/shape.mjs), or the one in use when it asks for none.
int WebHost_WantedWidth(void);

// Takes a width and a height (WideScreen.h) and tells the page they are in use. The game's thread,
// between frames, and in a game only with everything that was laid out for the size before
// (ClientModeInGame.cpp).
void WebHost_TakeShape(int nWidth, int nHeight);

// Runs what the page's thread has queued for this one: SDL's input callbacks arrive that way.
void WebHost_RunQueued(void);

// A message box: the page shows the text. It cannot be waited for, so the default answer stands.
void WebHost_ShowMessage(const char* szCaption, const char* szText);

struct WebFrame {
    const void* pPixels;       // nWidth x nHeight, 1 byte a pixel at depth 8, B G R A at depth 32
    int nWidth;
    int nHeight;
    int nDepth;
    const uint32_t* pPalette;  // 256 ARGB words, for depth 8
    int nViewX;                // where the picture goes in the canvas, in its pixels
    int nViewY;
    int nViewWidth;
    int nViewHeight;
    int nScaleMode;            // Win32PosixScale
    bool bWait;                // vsync: wait until the page has taken the frame before it
};

// Copies the frame and leaves it for the page. Never blocks on the page for more than 50 ms, and not
// at all while its tab is hidden.
void WebHost_Present(const WebFrame& tFrame);

// The page's tab is hidden: nothing it would show is looked at.
bool WebHost_PageHidden(void);

// The player's loot settings (D2Client/UI/LootFilter.cpp): bit 0, pick gold up by walking over it; the
// other bits change with every new text of the filter, which the page has then left in /loot.txt.
uint32_t WebHost_Loot(void);

// The video options' gamma and contrast (D2Uni), which the page's last pass applies to the picture:
// gamma | contrast << 8, or 0 where they leave it as drawn (web/enhance.mjs, toneValues).
void WebHost_SetTone(uint32_t nTone);

// The time in its video of the picture about to be presented, and the video's length; a negative
// time: no video. The page sets it beside the sound it is playing, to measure how far apart they are.
void WebHost_VideoStamp(double dPictureMs, double dLengthMs);

// For a renderer, as it sends a frame: that stamp as the page's meter reads it (web/video-sync.mjs),
// { the picture's time plus one, the video's length, the picture's number among those sent, when it
// was sent in tenths of a millisecond }. All zero but the length when the frame is no video picture.
void WebHost_VideoSend(uint32_t aOut[4]);

// Whether the page has taken the last frame presented: one more then would not wait.
bool WebHost_FrameTaken(void);

// The software renderer's unfinished frame as it stands (sdlCore.cpp), when it is 8 bits deep and
// of this size: false otherwise.
bool WebHost_CopyBackBuffer(uint8_t* pOut, int nWidth, int nHeight);

// The game has drawn its world and is about to draw panels and text over it (sdlCore.cpp). The
// page's enhancements (web/enhance.mjs) tell the two apart by it; nothing happens unless they ask.
void WebHost_WorldDrawn(void);
// The software renderer's world, kept for the frame being drawn, if the page asks for it.
void WebHost_KeepWorld(const uint8_t* pPixels, int nWidth, int nHeight);

#endif  // __EMSCRIPTEN__
