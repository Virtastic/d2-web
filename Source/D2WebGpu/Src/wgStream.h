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
};

// One draw. The page reads exactly these sixteen words.
struct Instance {
    uint32_t dwMin;      // x | y << 16, signed: the destination rectangle, already clipped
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
};
static_assert(sizeof(Instance) == 64, "web/renderer.mjs reads sixteen words");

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

// (x0, y0) to (x1, y1) bounds what it writes and must be inside the scene. bReadsDst: it blends.
void Draw(const Instance& tInstance, int x0, int y0, int x1, int y1, bool bReadsDst);

void SetScene(int nWidth, int nHeight);
void SendPalette(const uint32_t* pArgb);
void SendCheck(const uint8_t* pPixels, int nWidth, int nHeight);
// The world is drawn and nothing over it: the page's enhancements keep the scene as it is.
void SendWorld();
// nRecordUs: what the game's thread took from the frame's BeginScene to here.
void SendFrame(int nViewX, int nViewY, int nViewWidth, int nViewHeight, int nScaleMode, uint32_t nRecordUs);
// The end of a picture that is not shown: its check runs, nothing is presented.
void HoldFrame();
// The scene's indices, width x height bytes, once the page has drawn everything sent.
bool ReadScene(uint8_t* pOut);
// Forgets everything sent: the page lost its device, or the renderer starts again.
void CheckEpoch();

}  // namespace D2WebGpu

#endif
