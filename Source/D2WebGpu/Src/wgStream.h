// The command stream and what the page keeps of the game's pictures and tables (D2WebGpu.h).
#pragma once

#if defined(__EMSCRIPTEN__)

#include <stdint.h>

namespace D2WebGpu {

constexpr uint16_t kNoRow = 0xffff;

// Instance flags (word 5); bits 0-3 are the atlas layer, 16-23 the class, 24-31 the colour.
enum : uint32_t {
    kStep2 = 1u << 4,       // two source rows for each screen row (unit shadows)
    kUpward = 1u << 5,      // source rows go up the screen from the origin
    kShear = 1u << 6,       // each row one pixel further left
    // Full colour, a draw without a picture: a soft streak from nLightA to nLightB (x | y << 16) in
    // place of a whole rectangle, dwLightSteps saying how much of it shows, 0 to 255, and above that
    // (1 << 16) that it is a flake of snow.
    kStreak = kShear,
    kLit = 1u << 7,         // shade through the light ramp between two values
    kSwap = 1u << 8,        // blend table indexed [source][destination], not [destination][source]
    kPicture = 1u << 9,     // else the colour
    kShift8 = 1u << 10,     // light accumulators are 8.8, not 8.7
    // The clipped lit tile primitives do not move along the light when they clip (D2gfx.cpp,
    // DrawGroundTileWithPerspective and ...WithPerspectiveLight): a run cut on the left takes the
    // light of its own start, and a diamond cut at the top starts at the first row's light.
    kRunLight = 1u << 11,   // tile pictures: coverage is 1 + the column within its run
    kEdgeHalf = 1u << 12,   // the left clip edge is half the width, else 0
    kTopLight = 1u << 13,   // a floor diamond
    // Four corners (the perspective view): dwMin, dwMax, dwOrigin and nRow0 are the corners
    // (x | y << 16) of a triangle strip, nLightA the light's intensity at each (a byte), nLightB,
    // dwLightSteps and aMore the texel (u | v << 16) at each.
    kQuad = 1u << 14,
    // In a kept frame (KeepBegin): aFrom says where it was a tick ago.
    kMoves = 1u << 15,
};

// Flags in the bits of dwAtlas that a place in a 2048 x 2048 layer leaves free.
enum : uint32_t {
    kNudgeX = 11,             // three bits each: eighths of a pixel the draw stands further right
    kNudgeY = 27,             // and down than its place says (not four corners)
    kEighths = 1u << 14,      // the four corners are in eighths of a pixel
    kIntensity = 1u << 15,    // full colour: the shade row is a light intensity, 0 to 255
    kWhole = 1u << 30,        // with kMoves: on whole pixels at any detail (text)
    kPointer = 1u << 31,      // with kMoves: goes with the mouse
    kPlaceMask = 0x07ff07ffu,
};

// A flag in the bits of dwSize that no picture's size needs (above the height; 12 to 15 are the
// enlarger's). Full colour: the picture is a floor tile's whole image with water in it (the two high
// bits of a texel's coverage say how much, 0: none), and the class's colour byte says which of its
// blocks this draws: x / 16 + 9 * y / 8 (a draw of four corners draws the whole tile).
enum : uint32_t { kWater = 1u << 28 };

// How a draw is put over what is there.
enum class Put : uint32_t {
    Over,      // written, or blended with the backdrop where it has a blend table
    Multiply,  // full colour only: the blend that needs its own pipeline
    Shadow,    // full colour only: as Over, or by the page's choice into a mask that softens them all
};

// Full colour: what stands in Instance::dwTables2's low half in place of a blend table's row.
enum Blend : uint16_t { kQuarter = 1, kHalf = 2, kThreeQuarters = 3, kAdd = 4, kMultiply = 5, kBrightest = 6 };

// What the page asks for, taken over at the start of a frame.
bool FullColour();  // the scene is drawn in colours, not in palette indices
bool Fine();        // movement between ticks is finer than a pixel
void TakeWishes(bool bPlain);  // bPlain: neither, whatever the page asks for

// One draw. The page reads exactly these twenty words.
struct Instance {
    uint32_t dwMin;      // x | y << 16, signed: the destination rectangle, clipped unless it moves
    uint32_t dwMax;      // exclusive
    uint32_t dwOrigin;   // x | y << 16, signed
    uint32_t dwAtlas;    // u | v << 16
    uint32_t dwSize;     // w | h << 16
    uint32_t dwFlags;
    int32_t nRow0;       // the source row at the origin
    uint32_t dwTables;   // palette row | shade row << 16
    uint32_t dwTables2;  // blend rows' first | light ramp's first << 16
    int32_t nLightA, nLightB;
    uint32_t dwLightSteps;  // dA | dB << 16, signed, added each source row
    // The light's colour, as Tint() gives it (0: white). Four corners (kQuad): texels in the first
    // two words, then each corner's colour in 16 bits (Tint16). Else the colour where nLightA
    // starts, where nLightB starts, 16 rows below that, and 16 rows below the first.
    uint32_t aMore[4];
    // With kMoves: the four corners a tick ago (kQuad), else in the first word how much further
    // right and down the whole draw was, in eighths of a pixel (x | y << 16, signed).
    uint32_t aFrom[4];
};
static_assert(sizeof(Instance) == 80, "web/scene-pipes.mjs reads twenty words");

// What a light (D2GfxLightStrc's word: intensity, red, green, blue) takes away from each channel:
// its colour scaled so that the strongest is whole, the intensity staying the shade tables' work.
// Red, green and blue alike give 0, and so today's picture.
inline uint32_t Tint(uint32_t nRed, uint32_t nGreen, uint32_t nBlue) {
    uint32_t nMost = nRed > nGreen ? nRed : nGreen;
    nMost = nBlue > nMost ? nBlue : nMost;
    if (!nMost) {
        return 0;
    }
    return (255 - nRed * 255 / nMost) | (255 - nGreen * 255 / nMost) << 8 | (255 - nBlue * 255 / nMost) << 16;
}
inline uint32_t Tint(uint32_t dwLight) {
    return Tint((dwLight >> 8) & 255, (dwLight >> 16) & 255, dwLight >> 24);
}
// The same in 5, 6 and 5 bits.
inline uint16_t Tint16(uint32_t dwTint) {
    return (uint16_t)((dwTint >> 3 & 31) | (dwTint >> 10 & 63) << 5 | (dwTint >> 19 & 31) << 11);
}

// A picture as the atlas holds it.
struct Picture {
    uint16_t u, v, w, h;
    uint8_t layer;
};

// Fills the texels (index, coverage pairs), w x h, zeroed.
typedef void (*DecodeFn)(const void* pSource, uint8_t* pTexels, int w, int h);

// The picture with this content, decoded and sent if the page has not got it. nBytes of pSource
// identify it. False when it is larger than a layer.
bool GetPicture(uint32_t nKind, const void* pSource, uint32_t nBytes, int w, int h, DecodeFn pfnDecode, Picture* pOut);

// As GetPicture, for a picture put together from several sources: the caller's key is made with
// HashBytes over all that decides its texels, so that nothing is decoded to look it up.
uint64_t HashBytes(const void* pData, uint32_t nBytes, uint64_t nSeed);
bool GetPictureKeyed(uint64_t nKey, const void* pSource, int w, int h, DecodeFn pfnDecode, Picture* pOut);

// The first row of the table at pTable, of nRows rows of 256 bytes, sent if need be. A table of
// one row is known by its content, a larger one by its address and checked once a frame.
uint16_t GetTable(const uint8_t* pTable, int nRows);
// While on, GetTable looks nothing up: only the places of the draws are wanted.
void PlacesOnly(bool bOn);

// A kept frame: the draws from here to KeepEnd are one picture that the page keeps and draws again at
// each refresh of the display, everything that moves (kMoves) on its way from where it was a tick
// ago to where it is. Nothing in it points into the game's memory.
void KeepBegin();
struct Kept {
    int nViewX, nViewY, nViewWidth, nViewHeight, nScaleMode;
    uint32_t nRecordUs;
    bool bMoves;             // else it is one still picture, but for the mouse
    bool bFine;              // it moves by less than a pixel
    bool bWater;             // it has water, which the page moves by itself
    int nMouseX, nMouseY;    // the mouse as it was drawn
    int aClip[3];            // what the tiles that are not four corners are cut to: left, right, bottom
    double fTick;            // when the tick was, by emscripten_get_now
};
void KeepEnd(const Kept& t);
// Where the mouse is now, between ticks.
void SendMouse(int nX, int nY);

// (x0, y0) to (x1, y1) bounds what it writes and must be inside the scene. bReadsDst: it blends.
void Draw(const Instance& tInstance, int x0, int y0, int x1, int y1, bool bReadsDst, Put ePut = Put::Over);

void SetScene(int nWidth, int nHeight);
void SendPalette(const uint32_t* pArgb);
void SendCheck(const uint8_t* pPixels, int nWidth, int nHeight);
// The world is drawn and nothing over it: the page's enhancements keep the scene as it is.
void SendWorld();
// The lights on the picture being recorded (D2WebGpu.h, 17).
void SendLights(const uint32_t* pWords, uint32_t nWords);
// Reads the game's lights for this picture and sends them (wgLights.cpp).
void SendGameLights(bool bPerspective, int nWidth, int nHeight);
// nRecordUs: what the game's thread took from the frame's BeginScene to here.
void SendFrame(int nViewX, int nViewY, int nViewWidth, int nViewHeight, int nScaleMode, uint32_t nRecordUs);
// The end of a picture that is not shown: its check runs, nothing is presented. bSent: it was
// drawn at all.
void HoldFrame(bool bSent);
// The scene's indices, width x height bytes, once the page has drawn everything sent.
bool ReadScene(uint8_t* pOut);
// Forgets everything sent: the page lost its device, or the renderer starts again.
void CheckEpoch();

}  // namespace D2WebGpu

#endif
