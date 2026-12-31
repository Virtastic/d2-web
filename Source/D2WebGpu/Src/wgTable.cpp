// The renderer table (D2WebGpu.h). What each slot draws is worked out as D2Uni and D2gfx's software
// primitives work it out, up to the pixels: those are the page's. Window, palette, cutscene and size
// slots are D2Uni's own.
#if defined(__EMSCRIPTEN__)

#include <SDL3/SDL.h>
#include <emscripten.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include <algorithm>
#include <set>
#include <string>
#include <vector>

#include "Source/D2Uni/Src/uniInternal.h"
#include "Source/D2Client/Game/Draw.h"
#include "Source/D2Win/DC6.h"
#include "Source/D2Win/DC6Block.h"
#include "Source/D2Win/Src/D2WinImage.h"
#include "Source/D2gfx/D2gfx.globals.h"
#include "Source/D2gfx/Src/D2GFX.h"
#include "Source/Win32Posix/SmoothPresenter.h"
#include "Source/Win32Posix/Win32PosixLockstep.h"
#include "Source/Win32Posix/Win32PosixUser.h"
#include "Source/D2WebGpu/D2WebGpu.h"
#include "Source/D2WebGpu/Src/wgStream.h"
#include "Source/D2WebGpu/Src/wgPerspective.h"
#include "Source/D2Client/D2GfxSettingsStrc.h"

using namespace D2CMP::SRC;

namespace {

using D2WebGpu::Instance;
using D2WebGpu::kNoRow;
using D2WebGpu::Picture;

// The class of a draw, kept beside each pixel: kind in the high nibble, draw mode in the low.
enum Kind { kClear, kFill, kLine, kFloor, kWall, kRoof, kTileShadow, kImage, kShifted, kCrop, kClipped, kUnitShadow };

bool s_bCheck;
uint32_t s_aPalette[256];
double s_fFrameBegan;  // this frame's BeginScene

// In a check run, one line the first time the game reaches a slot in a mode, or a way of drawing
// within it: a check says nothing about what a run never asked for.
void Reach(int nSlot, const char* szWhat, int nMode = 0) {
    static std::set<std::string> s_aSeen;
    if (!s_bCheck) {
        return;
    }
    char szLine[96];
    snprintf(szLine, sizeof(szLine), "%d %s mode %d", nSlot, szWhat, nMode);
    if (s_aSeen.insert(szLine).second) {
        fprintf(stderr, "D2WebGpu: reached %s\n", szLine);
    }
}

int Width() { return gnUniScreenWidth; }
int Height() { return gnUniScreenHeight; }

uint32_t Pair(int x, int y) { return (uint32_t)(uint16_t)x | (uint32_t)(uint16_t)y << 16; }

// ---- one draw

struct Blit {
    int x0, y0, x1, y1;  // the destination, clipped to the scene here
    int ox = 0, oy = 0, row0 = 0;
    const Picture* pPicture = nullptr;
    uint32_t dwFlags = 0;
    uint16_t nPalette = kNoRow, nShade = kNoRow, nBlend = kNoRow, nRamp = kNoRow;
    int nLightA = 0, nLightB = 0, nStepA = 0, nStepB = 0;
    BYTE nColor = 0;
    int nClass = 0;
    uint32_t aTint[4] = {};  // Instance::aMore, for a draw that is not four corners
    int nIntensity = -1;     // full colour: the light in place of a shade row
    D2WebGpu::Put ePut = D2WebGpu::Put::Over;
    bool bWater = false;     // D2WebGpu::kWater

    void TintAll(uint32_t dwTint) { aTint[0] = aTint[1] = aTint[2] = aTint[3] = dwTint; }
};

// ---- the perspective view

namespace Persp = D2WebGpu::Persp;

const D2GfxSettingsStrc* s_pSettings;

// The setting: the software renderer draws no such view, so then a check run compares only what
// follows the world, over a copy of ours (WebGpu_WorldDrawn).
bool PerspectiveSet() { return s_pSettings && s_pSettings->bPerspectiveEnabled; }
bool s_bInterface;
// The interface is drawn as the software renderer draws it.
bool s_bWorld;
bool Projected() { return PerspectiveSet() && s_bWorld; }
// Frames between ticks (SmoothFrames.cpp): an extra one is in no check, shot or record, and a
// tick's own is in all of them and not shown.
bool s_bExtra, s_bHold;
// A tick's own picture that nothing will look at is not drawn. Its calls still load their sprites
// and tiles and answer as ever: the game goes by that, and a frame between ticks draws the same.
bool s_bMuted, s_bSkipped;
// What a draw stands off its whole pixel, in eighths (a frame between ticks).
int s_nNudgeX, s_nNudgeY;
// A wall of this frame is drawn: a shadow after it does not lie on the bare ground.
bool s_bWalls;
Win32Posix::Weather s_eWeather;  // what the lines being drawn are
void UseSmoothPresenter();
extern "C" bool WebGpu_FrameShown(void);  // wgStream.cpp
bool Check() { return s_bCheck && !s_bExtra && (!PerspectiveSet() || s_bInterface); }
// Whether the unit being drawn takes the perspective scale (the player's own does not).
bool Scaling() { return s_pSettings->bPerspectiveCapable && s_pSettings->bPerspectiveEnabled; }
void View() { Persp::SetView(Width(), Height()); }

// The picture and tables of an instance.
void Common(const Blit& t, Instance& i) {
    if (t.pPicture) {
        i.dwFlags |= D2WebGpu::kPicture | t.pPicture->layer;
        i.dwAtlas = Pair(t.pPicture->u, t.pPicture->v);
        i.dwSize = Pair(t.pPicture->w, t.pPicture->h) | (t.bWater ? D2WebGpu::kWater : 0u);
    }
    uint16_t nShade = t.nShade;
    if (t.nIntensity >= 0) {
        nShade = (uint16_t)t.nIntensity;
        i.dwAtlas |= D2WebGpu::kIntensity;
    }
    i.dwTables = (uint32_t)t.nPalette | (uint32_t)nShade << 16;
    i.dwTables2 = (uint32_t)t.nBlend | (uint32_t)t.nRamp << 16;
}

bool Reads(const Blit& t) { return t.nBlend != kNoRow && t.ePut == D2WebGpu::Put::Over; }

// The bounds of a draw on the scene.
struct Bounds {
    int x0, y0, x1, y1;

    void Add(int x, int y) {
        x0 = x < x0 ? x : x0;
        y0 = y < y0 ? y : y0;
        x1 = x > x1 ? x : x1;
        y1 = y > y1 ? y : y1;
    }
    // Cut to the scene. Whether anything is left.
    bool Clip() {
        x0 = x0 < 0 ? 0 : x0;
        y0 = y0 < 0 ? 0 : y0;
        x1 = x1 > Width() ? Width() : x1;
        y1 = y1 > Height() ? Height() : y1;
        return x0 < x1 && y0 < y1;
    }
};

// ---- a kept frame's draws (SmoothPresenter.h, fpKeepDraw)
//
// The page moves them, so they are not cut to the screen here. They wait until where they were a tick
// ago is known too: a draw of four corners is worked out twice, the second time for its corners.

struct Moving {
    Instance t;
    Bounds tBounds;
    bool bReads;
    D2WebGpu::Put ePut;
};
std::vector<Moving> s_aMoving;
size_t s_nMovedAgain;     // the next one that the second time gives the corners of
bool s_bKeptMoves;        // anything in the frame does
bool s_bKeptWater;        // and whether it has water
bool Moves() { return Persp::GetPose() != Persp::Pose::None; }

void Send(const Instance& t, Bounds tBounds, bool bReads, D2WebGpu::Put ePut) {
    const int nKind = (int)(t.dwFlags >> 20 & 15);
    s_bWalls |= nKind == kWall || nKind == kRoof;
    s_bKeptWater |= nKind == kFloor && (t.dwSize & D2WebGpu::kWater);
    if (Moves()) {
        s_aMoving.push_back({t, tBounds, bReads, ePut});
    } else if (tBounds.Clip()) {
        D2WebGpu::Draw(t, tBounds.x0, tBounds.y0, tBounds.x1, tBounds.y1, bReads, ePut);
    }
}

// The corners of the next draw of four, as they were a tick ago.
void WasAt(const uint32_t (&aCorners)[4], const Bounds& tBounds) {
    while (s_nMovedAgain < s_aMoving.size() && !(s_aMoving[s_nMovedAgain].t.dwFlags & D2WebGpu::kQuad)) {
        s_nMovedAgain++;
    }
    if (s_nMovedAgain >= s_aMoving.size()) {
        return;
    }
    Moving& tMoving = s_aMoving[s_nMovedAgain++];
    const uint32_t aNow[4] = {tMoving.t.dwMin, tMoving.t.dwMax, tMoving.t.dwOrigin, (uint32_t)tMoving.t.nRow0};
    if (memcmp(aNow, aCorners, sizeof(aNow))) {
        memcpy(tMoving.t.aFrom, aCorners, sizeof(aCorners));
        tMoving.t.dwFlags |= D2WebGpu::kMoves;
        tMoving.tBounds.Add(tBounds.x0, tBounds.y0);
        tMoving.tBounds.Add(tBounds.x1, tBounds.y1);
    }
}

void SendMoving(int nMoveX, int nMoveY, Win32Posix::SmoothPresenter::How eHow) {
    using How = Win32Posix::SmoothPresenter::How;
    for (Moving& tMoving : s_aMoving) {
        Instance& t = tMoving.t;
        Bounds& tBounds = tMoving.tBounds;
        if (t.dwFlags & D2WebGpu::kQuad) {
            s_bKeptMoves |= (t.dwFlags & D2WebGpu::kMoves) != 0;
        } else {
            // Marked if it stands still too: it is not cut to where tiles end.
            t.dwFlags |= D2WebGpu::kMoves;
            t.aFrom[0] = Pair(nMoveX, nMoveY);
            t.dwAtlas |= eHow == How::Whole ? D2WebGpu::kWhole : eHow == How::Pointer ? D2WebGpu::kPointer : 0u;
            if (eHow == How::Pointer) {
                tBounds = {0, 0, Width(), Height()};
            } else {
                s_bKeptMoves |= nMoveX || nMoveY;
                const Bounds tNow = tBounds;
                tBounds.Add(tNow.x0 + (nMoveX >> 3), tNow.y0 + (nMoveY >> 3));
                tBounds.Add(tNow.x1 + ((nMoveX + 7) >> 3), tNow.y1 + ((nMoveY + 7) >> 3));
            }
        }
        if (tBounds.Clip()) {
            D2WebGpu::Draw(t, tBounds.x0, tBounds.y0, tBounds.x1, tBounds.y1, tMoving.bReads, tMoving.ePut);
        }
    }
    s_aMoving.clear();
}

// Tables, class and picture from t; the corners, texels and light from tQuad.
void EmitQuad(const Blit& t, const Persp::Quad& tPlace) {
    if (s_bMuted) {
        return;
    }
    Persp::Quad tQuad = tPlace;
    const int nUnit = Persp::Unit();
    if (nUnit > 1) {
        for (int i = 0; i < 4; i++) {
            int nX = tQuad.nX[i] + s_nNudgeX, nY = tQuad.nY[i] + s_nNudgeY;
            tQuad.nX[i] = nX < -32768 ? -32768 : nX > 32767 ? 32767 : nX;
            tQuad.nY[i] = nY < -32768 ? -32768 : nY > 32767 ? 32767 : nY;
        }
    }
    Bounds tBounds = {tQuad.nX[0], tQuad.nY[0], tQuad.nX[0], tQuad.nY[0]};
    uint32_t aCorners[4];
    for (int i = 0; i < 4; i++) {
        tBounds.Add(tQuad.nX[i], tQuad.nY[i]);
        aCorners[i] = Pair(tQuad.nX[i], tQuad.nY[i]);
    }
    if (nUnit > 1) {
        tBounds = {tBounds.x0 >> 3, tBounds.y0 >> 3, (tBounds.x1 + 7) >> 3, (tBounds.y1 + 7) >> 3};
    }
    if (Persp::GetPose() == Persp::Pose::Before) {
        WasAt(aCorners, tBounds);
        return;
    }
    Instance i = {};
    i.dwMin = aCorners[0];
    i.dwMax = aCorners[1];
    i.dwOrigin = aCorners[2];
    i.nRow0 = (int32_t)aCorners[3];
    i.dwFlags = t.dwFlags | D2WebGpu::kQuad | (uint32_t)t.nClass << 16 | (uint32_t)t.nColor << 24;
    Common(t, i);
    i.dwAtlas |= nUnit > 1 ? D2WebGpu::kEighths : 0;
    i.nLightA = (int32_t)((uint32_t)tQuad.aLight[0] | (uint32_t)tQuad.aLight[1] << 8 | (uint32_t)tQuad.aLight[2] << 16 |
                          (uint32_t)tQuad.aLight[3] << 24);
    i.nLightB = (int32_t)Pair(tQuad.nU[0], tQuad.nV[0]);
    i.dwLightSteps = Pair(tQuad.nU[1], tQuad.nV[1]);
    i.aMore[0] = Pair(tQuad.nU[2], tQuad.nV[2]);
    i.aMore[1] = Pair(tQuad.nU[3], tQuad.nV[3]);
    i.aMore[2] = tQuad.aTint[0] | (uint32_t)tQuad.aTint[1] << 16;
    i.aMore[3] = tQuad.aTint[2] | (uint32_t)tQuad.aTint[3] << 16;
    Send(i, tBounds, Reads(t), t.ePut);
}

void Emit(const Blit& t) {
    Bounds tBounds = {t.x0, t.y0, t.x1, t.y1};
    if (s_bMuted || Persp::GetPose() == Persp::Pose::Before || (!Moves() && !tBounds.Clip()) ||
        t.x0 >= t.x1 || t.y0 >= t.y1) {
        return;
    }
    Instance i = {};
    i.dwMin = Pair(tBounds.x0, tBounds.y0);
    i.dwMax = Pair(tBounds.x1, tBounds.y1);
    i.dwOrigin = Pair(t.ox, t.oy);
    i.dwFlags = t.dwFlags | (uint32_t)t.nClass << 16 | (uint32_t)t.nColor << 24;
    Common(t, i);
    if (t.pPicture && (s_nNudgeX | s_nNudgeY)) {
        i.dwAtlas |= (uint32_t)s_nNudgeX << D2WebGpu::kNudgeX | (uint32_t)s_nNudgeY << D2WebGpu::kNudgeY;
        tBounds.x1 += s_nNudgeX != 0;
        tBounds.y1 += s_nNudgeY != 0;
    }
    i.nRow0 = t.row0;
    i.nLightA = t.nLightA;
    i.nLightB = t.nLightB;
    i.dwLightSteps = Pair(t.nStepA, t.nStepB);
    memcpy(i.aMore, t.aTint, sizeof(i.aMore));
    Send(i, tBounds, Reads(t), t.ePut);
}

// The blend by one of the game's tables: the table itself, or in full colour what it stands for.
void SetBlend(Blit& t, const BYTE* pTable) {
    if (!D2WebGpu::FullColour()) {
        t.nBlend = D2WebGpu::GetTable(pTable, 256);
        return;
    }
    static const struct {
        int nTable;
        D2WebGpu::Blend eBlend;
    } aBlends[] = {{2, D2WebGpu::kQuarter}, {1, D2WebGpu::kHalf},         {0, D2WebGpu::kThreeQuarters},
                   {0x41, D2WebGpu::kAdd},  {0x42, D2WebGpu::kMultiply}, {0x43, D2WebGpu::kBrightest}};
    for (const auto& tBlend : aBlends) {
        if (pTable == gapUniPaletteTables[tBlend.nTable]) {
            t.nBlend = tBlend.eBlend;
            t.ePut = tBlend.eBlend == D2WebGpu::kMultiply ? D2WebGpu::Put::Multiply : D2WebGpu::Put::Over;
            return;
        }
    }
}

// A shadow: through the 75 % table over what is there, or plain. A unit's is colour 0, a tile's has
// colours of its own.
void SetShadow(Blit& t) {
    if (gpUniSettings->bBlendedShadows && !s_bMuted) {
        SetBlend(t, gapUniPaletteTables[0]);
        if (D2WebGpu::FullColour() && !s_bWalls) {
            t.ePut = D2WebGpu::Put::Shadow;
        }
    }
}

void Fill(int x0, int y0, int x1, int y1, BYTE nColor, int nClass) {
    Blit t = {x0, y0, x1, y1};
    t.nColor = nColor;
    t.nClass = nClass;
    Emit(t);
}

// ---- cels

// The bytes of nRows rows of a cel's run-length data.
uint32_t CelBytes(const uint8_t* p, int nRows) {
    const uint8_t* pBegan = p;
    while (nRows > 0) {
        uint8_t nToken = *p++;
        if (nToken == 0x80) {
            nRows--;
        } else if (!(nToken & 0x80)) {
            p += nToken;
        }
    }
    return (uint32_t)(p - pBegan);
}

// The rows in the order the data holds them: which way they go up the screen is the draw's.
void DecodeCel(const void* pSource, uint8_t* pTexels, int w, int h) {
    const uint8_t* p = (const uint8_t*)pSource;
    int x = 0;
    for (int y = 0; y < h;) {
        uint8_t nToken = *p++;
        if (nToken == 0x80) {
            y++;
            x = 0;
        } else if (nToken & 0x80) {
            x += nToken & 0x7f;
        } else {
            for (int i = 0; i < nToken; i++, x++) {
                if (x < w) {
                    pTexels[(y * w + x) * 2] = p[i];
                    pTexels[(y * w + x) * 2 + 1] = 1;
                }
            }
            p += nToken;
        }
    }
}

// A picture by fnGet. Where the same draw was a tick ago, only whether it got one matters.
template <typename F>
bool PictureOnce(Picture* pOut, F fnGet) {
    if (Persp::GetPose() == Persp::Pose::Before) {
        *pOut = Picture();
        return !Persp::Cull(false);
    }
    return !Persp::Cull(!fnGet());
}

bool CelPicture(const DC6Block* pBlock, Picture* pOut) {
    if (s_bMuted || pBlock->nWidth <= 0 || pBlock->nHeight <= 0) {
        return false;
    }
    return PictureOnce(pOut, [&] {
        const uint8_t* pData = (const uint8_t*)pBlock->data;
        return D2WebGpu::GetPicture(0, pData, CelBytes(pData, pBlock->nHeight), pBlock->nWidth, pBlock->nHeight,
                                    DecodeCel, pOut);
    });
}

// UniPaletteTableForMode (uniSprite.cpp): the blend table of a sprite's draw mode.
const BYTE* BlendForMode(int nDrawMode) {
    static const int aTables[7] = {2, 1, 0, 0x41, 0x42, -1, 0x43};
    if ((unsigned)nDrawMode > 6 || aTables[nDrawMode] < 0) {
        return nullptr;
    }
    return gapUniPaletteTables[aTables[nDrawMode]];
}

bool CelOffScreen(const DC6Block* pCel, int nPosX, int nPosY) {
    const int nMargin = Persp::Margin();
    int nX = nPosX + pCel->nOffsetX;
    if (!(nX < gnUniBackBufferWidth + nMargin && nX + pCel->nWidth >= -nMargin)) {
        return true;
    }
    int nY = nPosY + (pCel->nOffsetY >> 1);
    return nY < -nMargin || nY - pCel->nHeight >= gnUniBackBufferHeight + nMargin;
}

// A sprite's shade: a remap, and for one of the light levels the intensity it was picked by.
struct Shade {
    const BYTE* pTable = nullptr;
    int nIntensity = -1;
};

Shade ShadeFor(DWORD dwGamma, int nDrawMode) {
    if (nDrawMode == 7) {
        return {gapUniPaletteTables[0x46], -1};
    }
    int nIntensity = (int)(dwGamma & 0xFF);
    return nIntensity == 0xFF ? Shade() : Shade{gapUniPaletteTables[(nIntensity >> 3) + 3], nIntensity};
}

// The tables of a sprite: shade and palette are remaps, blend reads the destination. With shade
// and blend both, the blitters pass the palette over.
void CelTables(Blit& t, const Shade& tShade, const BYTE* pBlend, const BYTE* pPalette) {
    if (tShade.pTable && pBlend) {
        pPalette = nullptr;
    }
    if (pPalette) {
        t.nPalette = D2WebGpu::GetTable(pPalette, 1);
    }
    if (tShade.nIntensity >= 0 && D2WebGpu::FullColour()) {
        t.nIntensity = tShade.nIntensity;
    } else if (tShade.pTable) {
        t.nShade = D2WebGpu::GetTable(tShade.pTable, 1);
    }
    if (pBlend) {
        SetBlend(t, pBlend);
    }
}

Persp::Cel PerspCel(const DC6Block* pBlock) {
    return {pBlock->nWidth, pBlock->nHeight, pBlock->nOffsetX, pBlock->nOffsetY, (pBlock->nFlip & 1) != 0};
}

// A sprite where the perspective view puts it, its tables as Image's.
void SpriteQuad(const DC6Block* pBlock, Persp::Quad tQuad, const Shade& tShade, const BYTE* pBlend,
                const BYTE* pPalette, int nClass, uint32_t dwTint = 0) {
    tQuad.aTint[0] = tQuad.aTint[1] = tQuad.aTint[2] = tQuad.aTint[3] = D2WebGpu::Tint16(dwTint);
    Picture tPicture;
    if (!CelPicture(pBlock, &tPicture)) {
        return;
    }
    Blit t = {};
    t.pPicture = &tPicture;
    t.nClass = nClass;
    CelTables(t, tShade, pBlend, pPalette);
    EmitQuad(t, tQuad);
}

// D2CMP's DrawCelFrame: the frame standing on (nDrawX, nDrawY).
void Cel(const DC6Block* pBlock, int nDrawX, int nDrawY, const Shade& tShade, const BYTE* pBlend, const BYTE* pPalette,
         int nClass, uint32_t dwTint = 0) {
    nDrawX += pBlock->nOffsetX;
    nDrawY += pBlock->nOffsetY;
    int nRows = pBlock->nHeight;
    int nSkipped = 0;
    const bool bDown = pBlock->nFlip & 1;
    const bool bWhole = Moves() && !bDown;  // cut to the screen where the page draws it
    if (nDrawY - nRows < 0 && !bWhole) {
        nRows = nDrawY + 1;
    }
    if (nDrawY >= gnUniBackBufferHeight && !bWhole) {
        nSkipped = nDrawY - gnUniBackBufferHeight + 1;
        nRows -= nSkipped;
        nDrawY = gnUniBackBufferHeight - 1;
    }
    Picture tPicture;
    if (nRows <= 0 || !CelPicture(pBlock, &tPicture)) {
        return;
    }
    Blit t = {nDrawX, bDown ? nDrawY : nDrawY - nRows + 1, nDrawX + pBlock->nWidth, bDown ? nDrawY + nRows : nDrawY + 1};
    t.ox = nDrawX;
    t.oy = nDrawY;
    t.row0 = nSkipped;
    t.dwFlags = bDown ? 0 : D2WebGpu::kUpward;
    t.pPicture = &tPicture;
    t.nClass = nClass;
    t.TintAll(dwTint);
    CelTables(t, tShade, pBlend, pPalette);
    Emit(t);
}

// D2CMP's DrawCelFrameFromGfxData: nDrawLines rows from nSkipLines up, between two columns.
void CelRows(const DC6Block* pBlock, int nDrawX, int nDrawY, int nLeft, int nRight, const BYTE* pBlend, int nSkipLines,
             int nDrawLines, int nClass) {
    nDrawY += pBlock->nOffsetY;
    nDrawX += pBlock->nOffsetX;
    int nBottom = nDrawY - nSkipLines;
    int nTop = nBottom - nDrawLines;
    if (nBottom < -Persp::Margin() || nTop >= gnUniBackBufferHeight + Persp::Margin()) {
        return;
    }
    const bool bDown = pBlock->nFlip & 1;
    if (!Moves() || bDown) {
        nTop = nTop < 0 ? 0 : nTop;
        nBottom = nBottom >= gnUniBackBufferHeight ? gnUniBackBufferHeight - 1 : nBottom;
    }
    int nRows = nBottom - nTop;
    Picture tPicture;
    if (nRows <= 0 || !CelPicture(pBlock, &tPicture)) {
        return;
    }
    Blit t = {nDrawX, bDown ? nBottom : nBottom - nRows + 1, nDrawX + pBlock->nWidth,
              bDown ? nBottom + nRows : nBottom + 1};
    if (nLeft || nRight) {
        t.x0 = t.x0 < nLeft ? nLeft : t.x0;
        t.x1 = t.x1 > nRight ? nRight : t.x1;
    }
    t.ox = nDrawX;
    t.oy = bDown ? nBottom : nDrawY;
    t.row0 = bDown ? nDrawY - nBottom : 0;
    t.dwFlags = bDown ? 0 : D2WebGpu::kUpward;
    t.pPicture = &tPicture;
    t.nClass = nClass;
    CelTables(t, Shade(), pBlend, nullptr);
    Emit(t);
}

// SpriteCache::GetOrLoadSprite writes into what it is given (it rescales nDirection and sets
// pDC6Block), so a second lookup of the same record finds another picture. In check mode the
// software renderer gets the record as the game handed it over, and ours keeps what one lookup
// leaves, as it does without the check. Take the copy before Sprite().
struct SoftData {
    D2GfxDataStrc t;
    D2GfxDataStrc* p;
    explicit SoftData(const D2GfxDataStrc* pData) : p(nullptr) {
        if (s_bCheck && pData) {
            t = *pData;
            p = &t;
        }
    }
};

bool Sprite(D2GfxDataStrc* pData) {
    return SpriteCache::GetOrLoadSprite(pData, 0, 1) && pData->pDC6Block;
}

// ---- the slot sweep (D2_WEBGPU=slots, -gpucheck -gpuslots)
//
// Play does not reach every slot and draw mode. The sweep calls them with arguments of the kinds
// their callers pass, on top of each game frame, with a sprite and tiles that frame drew, through
// the same entries as the game's calls: the software renderer draws them too.

bool s_bSlots;

// The largest sprite of the frame's world: a unit's or an object's, whose record names no file.
struct Seen {
    D2GfxDataStrc tData;
    int nArea = 0;

    void Keep(const D2GfxDataStrc* pData, const DC6Block* pBlock) {
        if (pBlock->nWidth * pBlock->nHeight > nArea) {
            nArea = pBlock->nWidth * pBlock->nHeight;
            tData = *pData;
        }
    }
    D2GfxDataStrc Get() const { return tData; }
};
Seen s_tSeenImage;

struct SeenTile {
    D2TileLibraryEntryStrc* pTile = nullptr;
    int nX = 0, nY = 0, nPanels = 0;
    DWORD aLight[8] = {};
};
SeenTile s_tSeenWall, s_tSeenShadow;

BOOL Image(D2GfxDataStrc* pData, int nPosX, int nPosY, DWORD dwGamma, int nDrawMode, const BYTE* pPalette,
           int nClass) {
    if (!Sprite(pData) || (!Projected() && CelOffScreen(pData->pDC6Block, nPosX, nPosY))) {
        return 0;
    }
    const Shade tShade = ShadeFor(dwGamma, nDrawMode);
    if (Projected()) {
        Persp::Quad tQuad;
        if (!Persp::Image(PerspCel(pData->pDC6Block), nPosX, nPosY, Scaling(), &tQuad)) {
            return 0;
        }
        SpriteQuad(pData->pDC6Block, tQuad, tShade, BlendForMode(nDrawMode), pPalette, nClass << 4 | (nDrawMode & 15),
                   D2WebGpu::Tint((uint32_t)dwGamma));
        return 1;
    }
    Cel(pData->pDC6Block, nPosX, nPosY, tShade, BlendForMode(nDrawMode), pPalette, nClass << 4 | (nDrawMode & 15),
        D2WebGpu::Tint((uint32_t)dwGamma));
    return 1;
}

BOOL __fastcall DrawImage(D2GfxDataStrc* pData, int nPosX, int nPosY, DWORD dwGamma, int nDrawMode, BYTE* pPalette) {
    SoftData tSoft(pData);
    Reach(33, "DrawImage", nDrawMode);
    if ((dwGamma & 0xFF) != 0xFF) {
        Reach(33, "DrawImage shaded", nDrawMode);
    }
    if (pPalette) {
        Reach(33, "DrawImage remapped", nDrawMode);
    }
    BOOL bDrawn = Image(pData, nPosX, nPosY, dwGamma, nDrawMode, pPalette, kImage);
    if (s_bSlots && s_bWorld && bDrawn) {
        s_tSeenImage.Keep(tSoft.p, pData->pDC6Block);
    }
    if (Check()) {
        UniFunctionTable.nfpDrawImage(tSoft.p, nPosX, nPosY, dwGamma, nDrawMode, pPalette);
    }
    return bDrawn;
}

void __fastcall DrawPerspectiveImage(D2GfxDataStrc* pData, int nPosX, int nPosY, DWORD dwGamma, int nDrawMode,
                                     int nScreenMode, BYTE* pPalette) {
    SoftData tSoft(pData);
    Reach(32, "DrawPerspectiveImage", nDrawMode);
    Persp::Quad tQuad;
    // nPosX, nPosY are the world's here, where the view is set.
    if (!PerspectiveSet()) {
        Image(pData, nPosX, nPosY, dwGamma, nDrawMode, pPalette, kImage);
    } else if (Sprite(pData) && Persp::PerspectiveImage(PerspCel(pData->pDC6Block), nPosX, nPosY, nScreenMode, &tQuad)) {
        SpriteQuad(pData->pDC6Block, tQuad, ShadeFor(dwGamma, nDrawMode), BlendForMode(nDrawMode), pPalette,
                   kImage << 4 | (nDrawMode & 15), D2WebGpu::Tint((uint32_t)dwGamma));
    }
    if (Check()) {
        UniFunctionTable.nfpDrawPerspectiveImage(tSoft.p, nPosX, nPosY, dwGamma, nDrawMode, nScreenMode, pPalette);
    }
}

void __fastcall DrawShiftedImage(D2GfxDataStrc* pData, int nPosX, int nPosY, DWORD dwGamma, DRAWMODE eDrawMode,
                                 GLOBALPALLETE nShift) {
    const BYTE* pShift = nShift ? gapUniPaletteTables[nShift + 0x34] : nullptr;
    SoftData tSoft(pData);
    Reach(34, "DrawShiftedImage", (int)eDrawMode);
    Image(pData, nPosX, nPosY, dwGamma, (int)eDrawMode, pShift, kShifted);
    if (Check()) {
        UniFunctionTable.nfpDrawShiftedImage(tSoft.p, nPosX, nPosY, dwGamma, eDrawMode, nShift);
    }
}

void __fastcall DrawVerticalCropImage(D2GfxDataStrc* pData, int nPosX, int nPosY, int nSkipLines, int nDrawLines,
                                      int nDrawMode) {
    SoftData tSoft(pData);
    Reach(35, "DrawVerticalCropImage", nDrawMode);
    Persp::Quad tQuad;
    if (Projected()) {
        if (Sprite(pData) &&
            Persp::CropImage(PerspCel(pData->pDC6Block), nPosX, nPosY, nSkipLines, nDrawLines, Scaling(), &tQuad)) {
            SpriteQuad(pData->pDC6Block, tQuad, Shade(), BlendForMode(nDrawMode), nullptr, kCrop << 4 | (nDrawMode & 15));
        }
    } else if (Sprite(pData) && !CelOffScreen(pData->pDC6Block, nPosX, nPosY)) {
        CelRows(pData->pDC6Block, nPosX, nPosY, 0, Moves() ? 0 : Width(), BlendForMode(nDrawMode), nSkipLines, nDrawLines,
                kCrop << 4 | (nDrawMode & 15));
    }
    if (Check()) {
        UniFunctionTable.nfpDrawVerticalCropImage(tSoft.p, nPosX, nPosY, nSkipLines, nDrawLines, nDrawMode);
    }
}

// The rectangle test of uniSprite.cpp's sUniClipImage.
void ClippedImage(const DC6Block* pCel, int nPosX, int nPosY, const int* pCrop, int nDrawMode) {
    int nLeft = pCrop[0] < 0 ? 0 : pCrop[0];
    int nRight = pCrop[1] < gnUniBackBufferWidth ? pCrop[1] : gnUniBackBufferWidth;
    int nX = nPosX + pCel->nOffsetX;
    if (nRight < nLeft || !(nX < nRight && nLeft <= nX + pCel->nWidth)) {
        return;
    }
    int nTop = pCrop[2] < 0 ? 0 : pCrop[2];
    int nBottom = pCrop[3] < gnUniBackBufferHeight ? pCrop[3] : gnUniBackBufferHeight;
    int nY = nPosY + pCel->nOffsetY;
    if (nBottom < nTop || nY < nTop || nBottom < nY - pCel->nHeight) {
        return;
    }
    int nSkip = nY > nBottom ? nY - nBottom - 1 : 0;
    int nLines = nY - pCel->nHeight < nTop ? nY - nTop - nSkip + 1 : pCel->nHeight - nSkip;
    CelRows(pCel, nPosX, nPosY, nLeft, nRight, BlendForMode(nDrawMode), nSkip, nLines,
            kClipped << 4 | (nDrawMode & 15));
}

void __fastcall DrawClippedImage(D2GfxDataStrc* pData, int nPosX, int nPosY, void* pCropRect, int nDrawMode) {
    SoftData tSoft(pData);
    Reach(38, "DrawClippedImage", nDrawMode);
    Persp::Quad tQuad;
    if (!Sprite(pData)) {
    } else if (!Projected()) {
        ClippedImage(pData->pDC6Block, nPosX, nPosY, (const int*)pCropRect, nDrawMode);
    } else if (Persp::ClippedImage(PerspCel(pData->pDC6Block), nPosX, nPosY, (const int*)pCropRect, Scaling(), &tQuad)) {
        SpriteQuad(pData->pDC6Block, tQuad, Shade(), BlendForMode(nDrawMode), nullptr, kClipped << 4 | (nDrawMode & 15));
    }
    if (Check()) {
        UniFunctionTable.nfpDrawClippedImage(tSoft.p, nPosX, nPosY, pCropRect, nDrawMode);
    }
}

// Full colour: which of the cel's rows stands on the ground, in place of the light ramp a shadow has
// none of. What lies about it is where the unit touches the ground (scene-wgsl.mjs, shadows).
void SetFoot(Blit& t, const DC6Block* pBlock) {
    if (D2WebGpu::FullColour()) {
        t.nRamp = (uint16_t)pBlock->nOffsetY;
    }
}

// D2CMP's DrawCelFrameCentered: every second row, sheared one pixel a row, all one colour.
void UnitShadow(const DC6Block* pBlock, int nPosX, int nPosY) {
    int nWidth = pBlock->nWidth;
    int nHeight = pBlock->nHeight;
    int nLeft = nPosX - nHeight + pBlock->nOffsetX;
    const int nMargin = Persp::Margin();
    if (!(nLeft < gnUniBackBufferWidth + nMargin && nLeft + nWidth + nHeight >= -nMargin)) {
        return;
    }
    int nTop = nPosY + (pBlock->nOffsetY >> 1);
    if (nTop < -nMargin || nTop - (nHeight >> 1) >= gnUniBackBufferHeight + nMargin) {
        return;
    }
    int nHalf = pBlock->nOffsetY / 2;
    int x = nPosX + pBlock->nOffsetX + nHalf;
    int y = nPosY + nHalf;
    int nRows = (uint32_t)nHeight >> 1;
    int nClipped = 0;
    if (y - nHeight / 2 < 0 && !Moves()) {
        nRows = y + 1;
    }
    if (y >= gnUniBackBufferHeight && !Moves()) {
        nClipped = y - gnUniBackBufferHeight + 1;
        nRows -= nClipped;
        y = gnUniBackBufferHeight - 1;
    }
    Picture tPicture;
    if (nRows <= 0 || !CelPicture(pBlock, &tPicture)) {
        return;
    }
    x -= nClipped;
    Blit t = {x - nRows + 1, y - nRows + 1, x + nWidth, y + 1};
    t.ox = x;
    t.oy = y;
    t.row0 = 2 * nClipped;
    t.dwFlags = D2WebGpu::kUpward | D2WebGpu::kStep2 | D2WebGpu::kShear;
    t.pPicture = &tPicture;
    t.nClass = kUnitShadow << 4;
    // Colour 0 where the cel has a pixel: the palette row is not used, the colour is.
    SetShadow(t);
    SetFoot(t, pBlock);
    Emit(t);
}

void __fastcall DrawShadow(D2GfxDataStrc* pData, int nPosX, int nPosY) {
    SoftData tSoft(pData);
    Reach(36, gpUniSettings->bBlendedShadows ? "DrawShadow blended" : "DrawShadow plain");
    Persp::Quad tQuad;
    Picture tPicture;
    if (!Sprite(pData)) {
    } else if (!Projected()) {
        UnitShadow(pData->pDC6Block, nPosX, nPosY);
    } else if (Persp::Shadow(PerspCel(pData->pDC6Block), nPosX, nPosY, Scaling(), &tQuad) &&
               CelPicture(pData->pDC6Block, &tPicture)) {
        Blit t = {};
        t.dwFlags = D2WebGpu::kShear;  // the colour, 0, where the cel has a pixel
        t.pPicture = &tPicture;
        t.nClass = kUnitShadow << 4;
        SetShadow(t);
        SetFoot(t, pData->pDC6Block);
        EmitQuad(t, tQuad);
    }
    if (Check()) {
        UniFunctionTable.nfpDrawShadow(tSoft.p, nPosX, nPosY);
    }
}

// ---- tiles

// What FillYBufferFast (D2gfx) clips the tile primitives to.
struct TileClip {
    int nLeft, nRight, nBottom;
};

TileClip GetTileClip() {
    TileClip t = {0, Width(), Height() - 0x2f};
    if (D2gfx::D2GFX::gnGfxOverlayMode == 1) {
        t.nRight -= Width() / 2;
    } else if (D2gfx::D2GFX::gnGfxOverlayMode == 2) {
        t.nLeft = Width() / 2;
    }
    return t;
}

// The raw floor block: a diamond of 256 bytes.
void DecodeDiamond(const void* pSource, uint8_t* pTexels, int w, int h) {
    const uint8_t* p = (const uint8_t*)pSource;
    for (int y = 0; y < h; y++) {
        for (int i = 0; i < D2gfx::D2GFX::gaGroundTileRowWidths[y]; i++) {
            int x = D2gfx::D2GFX::gaGroundTileRowOffsets[y] + i;
            pTexels[(y * w + x) * 2] = p[D2gfx::D2GFX::gaGroundTileSrcPointers[y] + i];
            pTexels[(y * w + x) * 2 + 1] = (uint8_t)(1 + i);
        }
    }
}

// A block of skip and count pairs, a row ending at 0, 0.
void DecodeRuns(const void* pSource, uint8_t* pTexels, int w, int h) {
    const uint8_t* p = (const uint8_t*)pSource;
    int x = 0;
    for (int y = 0; y < h;) {
        int nSkip = *p++;
        int nCount = *p++;
        if (!nSkip && !nCount) {
            y++;
            x = 0;
            continue;
        }
        x += nSkip;
        for (int i = 0; i < nCount; i++, x++) {
            if (x < w) {
                pTexels[(y * w + x) * 2] = p[i];
                pTexels[(y * w + x) * 2 + 1] = (uint8_t)(1 + (i < 254 ? i : 254));
            }
        }
        p += nCount;
    }
}

bool GetRuns(const uint8_t* pData, int nRows, Picture* pOut) {
    const uint8_t* p = pData;
    int x = 0, nWide = 32;
    for (int y = 0; y < nRows;) {
        int nSkip = *p++;
        int nCount = *p++;
        if (!nSkip && !nCount) {
            y++;
            x = 0;
            continue;
        }
        x += nSkip + nCount;
        nWide = x > nWide ? x : nWide;
        p += nCount;
    }
    return D2WebGpu::GetPicture(1, pData, (uint32_t)(p - pData), nWide > 512 ? 512 : nWide, nRows, DecodeRuns, pOut);
}

bool RunsPicture(const uint8_t* pData, int nRows, Picture* pOut) {
    return !s_bMuted && PictureOnce(pOut, [&] { return GetRuns(pData, nRows, pOut); });
}

// A tile block at (x, y), its rows going down.
Blit Block(const Picture& tPicture, int x, int y, const TileClip& tClip, int nKind) {
    Blit t = {x, y, x + tPicture.w, y + tPicture.h};
    if (!Moves()) {  // else the page cuts it, where it draws it (Kept::aClip)
        t.x0 = t.x0 < tClip.nLeft ? tClip.nLeft : t.x0;
        t.x1 = t.x1 > tClip.nRight ? tClip.nRight : t.x1;
        t.y1 = t.y1 > tClip.nBottom ? tClip.nBottom : t.y1;
    }
    t.ox = x;
    t.oy = y;
    t.pPicture = &tPicture;
    t.nClass = nKind << 4;
    return t;
}

uint32_t ClipLight(const TileClip& tClip) {
    return D2WebGpu::kRunLight | (tClip.nLeft ? D2WebGpu::kEdgeHalf : 0);
}

// gaPaletteColorLUT's 32 light levels, as table rows.
uint16_t LightRows() {
    return D2WebGpu::GetTable(&D2gfx::D2GFX::gaPaletteColorLUT[0][0], 32);
}

int Delta(int a, int b) { return a > b ? a - b : b - a; }

// The colour at a floor block's corner: the mean of the four cells its intensity is the mean of.
uint32_t CornerTint(const D2GfxLightExStrc* p, int a, int b, int c, int d) {
    return D2WebGpu::Tint(
        (p[a].sLight.nRed + p[b].sLight.nRed + p[c].sLight.nRed + p[d].sLight.nRed) >> 2,
        (p[a].sLight.nGreen + p[b].sLight.nGreen + p[c].sLight.nGreen + p[d].sLight.nGreen) >> 2,
        (p[a].sLight.nBlue + p[b].sLight.nBlue + p[c].sLight.nBlue + p[d].sLight.nBlue) >> 2);
}

// The blend table a roof or shadow takes for its alpha, null below 0x40.
const BYTE* AlphaTable(BYTE nAlpha) {
    return nAlpha >= 0xc0 ? gapUniPaletteTables[0]
           : nAlpha >= 0x80 ? gapUniPaletteTables[1]
           : nAlpha >= 0x40 ? gapUniPaletteTables[2]
                            : nullptr;
}

constexpr int kFloorWide = 160, kFloorHigh = 80;
bool WaterPicture(D2TileLibraryEntryStrc* pTile, Picture* pOut);
bool FloorBlock(const D2GroundSubTileStrc& tSub);

// The game draws its roofs as ground too (dFloor.cpp): full colour tells them apart, as no mist lies
// on them.
int GroundKind(const D2TileLibraryEntryStrc* pTile) {
    return pTile->nOrientation && D2WebGpu::FullColour() ? kRoof : kFloor;
}

// UniDrawGroundTile and D2gfx's DrawGroundTile, without perspective.
void GroundTile(D2TileLibraryEntryStrc* pTile, int nPosX, int nPosY, const D2GfxLightExStrc* pLight,
                int nScreenPanels) {
    if (!SpriteCache::AllocEntry(pTile, 1, 0) || s_bMuted) {
        return;
    }
    nPosX -= 0x50;
    if (nScreenPanels == 1) {
        nPosX -= gnUniBackBufferWidth / 4;
    } else if (nScreenPanels == 2) {
        nPosX += gnUniBackBufferWidth / 4;
    }
    TileClip tClip = GetTileClip();
    Picture tWater;
    const bool bWater = D2WebGpu::FullColour() && WaterPicture(pTile, &tWater);
    for (int i = 0; i < pTile->nSubTiles; i++) {
        const D2GroundSubTileStrc* pSub = &pTile->pSubTiles[i];
        int x = nPosX + pSub->nOffsetX;
        int y = nPosY + pSub->nOffsetY;
        const int m = Persp::Margin();
        if (!(pSub->wFormat & 1) || y < -0x10 - m || y >= tClip.nBottom + m || x < tClip.nLeft - 0x20 - m ||
            x >= tClip.nRight + m) {
            continue;
        }
        const D2GfxLightExStrc* pCell = &pLight[pSub->nSubIdxHi * 8 + pSub->nSubIdxLo];
        const int n01 = pCell[8].sLight.nIntensity;
        const int n12 = pCell[17].sLight.nIntensity;
        const int n11 = pCell[9].sLight.nIntensity;
        const int n21 = pCell[10].sLight.nIntensity;
        const int n22 = pCell[18].sLight.nIntensity;

        Picture tPicture;
        bool bPicture = (pSub->wFormat & 4)
                            ? RunsPicture(pSub->pPixelData, 0xf, &tPicture)
                            : D2WebGpu::GetPicture(2, pSub->pPixelData, 256, 32, 0xf, DecodeDiamond, &tPicture);
        if (!bPicture) {
            continue;
        }
        Blit t = Block(tPicture, x, y, tClip, GroundKind(pTile));
        // Water ripples across the whole tile: the block is cut out of its image by the page. A block
        // of runs has another shape, and stays still.
        if (bWater && !(pSub->wFormat & 4) && FloorBlock(*pSub) && !(pSub->nOffsetX & 15) && !(pSub->nOffsetY & 7)) {
            t.pPicture = &tWater;
            t.ox = x - pSub->nOffsetX;
            t.oy = y - pSub->nOffsetY;
            t.nColor = (BYTE)(pSub->nOffsetX / 16 + 9 * (pSub->nOffsetY / 8));
            t.bWater = true;
        }
        // The colour runs across the block whether or not the intensity does.
        t.aTint[0] = CornerTint(pCell, 16, 17, 9, 8);
        t.aTint[1] = CornerTint(pCell, 2, 10, 9, 1);
        t.aTint[2] = CornerTint(pCell, 19, 17, 11, 10);
        t.aTint[3] = CornerTint(pCell, 26, 18, 25, 17);
        if (!D2WebGpu::FullColour() &&
            (gpUniSettings->bLowQuality || Delta(n22, n21) + Delta(n12, n11) + Delta(n21, n11) < 10)) {
            t.nShade = (uint16_t)(LightRows() + (n11 >> 3));
        } else {
            int c0 = (pCell[16].sLight.nIntensity + n12 + n11 + n01) >> 2;
            int c1 = (pCell[2].sLight.nIntensity + n21 + n11 + pCell[1].sLight.nIntensity) >> 2;
            int c2 = (pCell[19].sLight.nIntensity + n12 + pCell[11].sLight.nIntensity + n21) >> 2;
            int c3 = (pCell[26].sLight.nIntensity + n22 + pCell[25].sLight.nIntensity + n12) >> 2;
            t.dwFlags |= D2WebGpu::kLit | ClipLight(tClip) | ((pSub->wFormat & 4) ? 0 : D2WebGpu::kTopLight);
            t.nRamp = LightRows();
            t.nLightA = c0 << 4;
            t.nStepA = c3 - c0;
            t.nLightB = c1 << 4;
            t.nStepB = c2 - c1;
        }
        Reach(31, t.dwFlags & D2WebGpu::kLit ? ((pSub->wFormat & 4) ? "DrawGroundTile runs lit" : "DrawGroundTile diamond lit")
                                             : ((pSub->wFormat & 4) ? "DrawGroundTile runs flat" : "DrawGroundTile diamond flat"));
        Emit(t);
    }
}

// Whether a floor tile's block is part of its image.
bool FloorBlock(const D2GroundSubTileStrc& tSub) {
    return (tSub.wFormat & 1) && tSub.nOffsetX >= 0 && tSub.nOffsetY >= 0 && tSub.nOffsetX + 32 <= kFloorWide &&
           tSub.nOffsetY + 15 <= kFloorHigh;
}

// The bytes DecodeRuns reads of a block of nRows rows.
uint32_t RunsBytes(const uint8_t* pData, int nRows) {
    const uint8_t* p = pData;
    for (int y = 0; y < nRows;) {
        int nSkip = *p++;
        int nCount = *p++;
        y += !nSkip && !nCount;
        p += nCount;
    }
    return (uint32_t)(p - pData);
}

void DecodeFloor(const void* pSource, uint8_t* pTexels, int w, int h) {
    const D2TileLibraryEntryStrc* pTile = (const D2TileLibraryEntryStrc*)pSource;
    for (int i = 0; i < pTile->nSubTiles; i++) {
        const D2GroundSubTileStrc& tSub = pTile->pSubTiles[i];
        if (FloorBlock(tSub)) {
            uint8_t* pAt = pTexels + ((size_t)tSub.nOffsetY * w + tSub.nOffsetX) * 2;
            ((tSub.wFormat & 4) ? DecodeRuns : DecodeDiamond)(tSub.pPixelData, pAt, w, 0xf);
        }
    }
}

// The 160 x 80 image of a floor tile's blocks, which the perspective view lays over its grid. It is
// known by the blocks' places and bytes: asked for at every draw of every floor tile, so put
// together only when the page has not got it.
uint64_t FloorKey(D2TileLibraryEntryStrc* pTile, uint64_t nSeed) {
    uint64_t nKey = nSeed;
    for (int i = 0; i < pTile->nSubTiles; i++) {
        const D2GroundSubTileStrc& tSub = pTile->pSubTiles[i];
        if (FloorBlock(tSub)) {
            const uint32_t nPlace = (uint16_t)tSub.nOffsetX | (uint32_t)(uint16_t)tSub.nOffsetY << 16;
            nKey = D2WebGpu::HashBytes(&nPlace, sizeof(nPlace), nKey ^ (tSub.wFormat & 4));
            // A raw block is a diamond of 256 bytes.
            nKey = D2WebGpu::HashBytes(tSub.pPixelData,
                                       (tSub.wFormat & 4) ? RunsBytes(tSub.pPixelData, 0xf) : 256, nKey);
        }
    }
    return nKey;
}

bool FloorPicture(D2TileLibraryEntryStrc* pTile, Picture* pOut) {
    return D2WebGpu::GetPictureKeyed(FloorKey(pTile, 3), pTile, kFloorWide, kFloorHigh, DecodeFloor, pOut);
}

// ---- water
//
// The tile libraries that have water, the palette indices their water is painted in, and whether
// only the tiles that the library itself marks (material flag 2) are water. Else the blocked subtiles
// of the others are too: a shore tile has no mark, and its water is where nobody can walk. Measured
// from the tiles' texels; a library not here stays still.
struct WaterLibrary {
    const char* szPath;
    bool bMarkedOnly;
    uint8_t aIndex[8];  // ends at a 0
};
constexpr WaterLibrary kWaterLibraries[] = {
    {"Act1\\Outdoors\\River.dt1", false, {172, 173, 174, 175, 176, 177, 15, 33}},
    {"Act1\\Outdoors\\Bridge.dt1", false, {172, 173, 174, 175, 176, 177, 15, 33}},
    {"Act1\\Outdoors\\pond.dt1", false, {235, 15, 172, 33, 236, 173}},
    {"Act3\\River\\RivBank.dt1", false, {33, 225, 226}},
    {"Act3\\River\\Pool.dt1", true, {33}},
    {"Act3\\DockTown\\Bridge.dt1", true, {33}},
    {"Act3\\Kurast\\Sets.dt1", true, {33}},
};

const WaterLibrary* WaterOf(const D2TileLibraryEntryStrc* pTile) {
    if (pTile->nOrientation || !pTile->szFilePath) {
        return nullptr;
    }
    const size_t nPath = strlen(pTile->szFilePath);
    for (const WaterLibrary& t : kWaterLibraries) {
        const size_t n = strlen(t.szPath);
        if (nPath >= n && !strcasecmp(pTile->szFilePath + nPath - n, t.szPath)) {
            return (t.bMarkedOnly && !(pTile->nFlags & 2)) ? nullptr : &t;
        }
    }
    return nullptr;
}

// The tile's image, its water marked: 1 to 3 in the two high bits of a texel's coverage, by how far
// the nearest dry texel is. A lone dark texel in a rock is no water.
void DecodeWater(const void* pSource, uint8_t* pTexels, int w, int h) {
    const D2TileLibraryEntryStrc* pTile = (const D2TileLibraryEntryStrc*)pSource;
    DecodeFloor(pSource, pTexels, w, h);
    const WaterLibrary* pWater = WaterOf(pTile);
    if (!pWater) {
        return;
    }
    static uint8_t aWet[kFloorWide * kFloorHigh];  // 1: water, 0: dry; off the image counts as water
    static uint8_t aAll[kFloorWide * kFloorHigh];  // as aWet before the lone ones go
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            const int i = y * w + x;
            const uint8_t* p = pTexels + i * 2;
            bool bWet = !p[1];
            if (p[1]) {
                for (uint8_t n : pWater->aIndex) {
                    bWet |= n && n == p[0];
                }
                if (!(pTile->nFlags & 2)) {
                    // The subtile the texel lies on: the diamond's corner is at (80, 0), and the
                    // flags are stored bottom row first.
                    const float u = (x + 0.5f - 80.0f) / 16.0f, v = (y + 0.5f) / 8.0f;
                    const int sx = std::min(std::max((int)((v + u) / 2.0f), 0), 4);
                    const int sy = std::min(std::max((int)((v - u) / 2.0f), 0), 4);
                    bWet &= (pTile->abSubTileFlags[(4 - sy) * 5 + sx] & 1) != 0;
                }
            }
            aAll[i] = bWet;
        }
    }
    const auto at = [w, h](const uint8_t* a, int x, int y) { return x < 0 || y < 0 || x >= w || y >= h || a[y * w + x]; };
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int nWet = 0;
            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    nWet += at(aAll, x + dx, y + dy);
                }
            }
            aWet[y * w + x] = aAll[y * w + x] && nWet >= 7;
        }
    }
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            uint8_t* p = pTexels + (y * w + x) * 2;
            if (!p[1] || !aWet[y * w + x]) {
                continue;
            }
            int nLevel = 3;
            for (int dy = -3; dy <= 3; dy++) {
                for (int dx = -5; dx <= 5; dx++) {
                    if (!at(aWet, x + dx, y + dy)) {
                        const int n = abs(dx) <= 2 && abs(dy) <= 1 ? 1 : 2;
                        nLevel = n < nLevel ? n : nLevel;
                    }
                }
            }
            p[1] = (uint8_t)((p[1] > 63 ? 63 : p[1]) | nLevel << 6);
        }
    }
}

// False for a tile without water.
bool WaterPicture(D2TileLibraryEntryStrc* pTile, Picture* pOut) {
    const WaterLibrary* pWater = WaterOf(pTile);
    if (!pWater) {
        return false;
    }
    uint64_t nKey = FloorKey(pTile, 4 + (uint64_t)(pWater - kWaterLibraries));
    const uint8_t aMore[2] = {(uint8_t)(pTile->nFlags & 2), 0};
    nKey = D2WebGpu::HashBytes(aMore, sizeof(aMore), nKey);
    nKey = D2WebGpu::HashBytes(pTile->abSubTileFlags, sizeof(pTile->abSubTileFlags), nKey);
    return PictureOnce(pOut, [&] { return D2WebGpu::GetPictureKeyed(nKey, pTile, kFloorWide, kFloorHigh, DecodeWater, pOut); });
}

// nAlpha under 0xff: a roof fading.
void PerspectiveFloor(D2TileLibraryEntryStrc* pTile, const D2GfxLightExStrc* pLight, BYTE nAlpha) {
    const BYTE* pBlend = nAlpha == 0xff ? nullptr : AlphaTable(nAlpha);
    Picture tPicture;
    if ((nAlpha != 0xff && !pBlend) || !SpriteCache::AllocEntry(pTile, 1, 0) || s_bMuted ||
        !PictureOnce(&tPicture, [&] { return FloorPicture(pTile, &tPicture); })) {
        return;
    }
    Blit t = {};
    Picture tWater;
    t.bWater = D2WebGpu::FullColour() && !pBlend && WaterPicture(pTile, &tWater);
    t.pPicture = t.bWater ? &tWater : &tPicture;
    t.nClass = GroundKind(pTile) << 4;
    t.dwFlags = D2WebGpu::kLit;
    t.nRamp = LightRows();
    if (pBlend) {
        t.dwFlags |= D2WebGpu::kSwap;
        SetBlend(t, pBlend);
    }
    Persp::Floor(pLight, gpUniSettings->bLowQuality, [&](const Persp::Quad& tQuad) { EmitQuad(t, tQuad); });
}

void __fastcall DrawGroundTile(D2TileLibraryEntryStrc* pTile, D2GfxLightExStrc* pLight, int nPosX, int nPosY,
                               int nWorldX, int nWorldY, BYTE nAlpha, int nScreenPanels, void* pTileData) {
    if (PerspectiveSet()) {
        PerspectiveFloor(pTile, pLight, nAlpha);
    } else {
        GroundTile(pTile, nPosX, nPosY, pLight, nScreenPanels);
    }
    if (Check()) {
        UniFunctionTable.nfpDrawGroundTile(pTile, pLight, nPosX, nPosY, nWorldX, nWorldY, nAlpha, nScreenPanels,
                                           pTileData);
    }
}

// The blocks of a wall, roof or shadow tile that are on the screen (uniSprite.cpp's three slots),
// and past D2gfx's own test.
template <typename F>
BOOL ForBlocks(D2TileLibraryEntryStrc* pTile, int nPosX, int nPosY, int nClipLeft, int nClipRight, F fnDraw) {
    BOOL bDrawn = 0;
    TileClip tClip = GetTileClip();
    for (int i = 0; i < pTile->nSubTiles; i++) {
        const D2GroundSubTileStrc* pSub = &pTile->pSubTiles[i];
        int x = nPosX + pSub->nOffsetX;
        int y = nPosY + pSub->nOffsetY;
        const int m = Persp::Margin();
        if (x >= nClipLeft - m && x < nClipRight + m && y > -0x21 - m && y < gnUniBackBufferHeight + 0x20 + m) {
            bDrawn = 1;
            Picture tPicture;
            if (y >= -0x20 - m && y < tClip.nBottom + m && x >= tClip.nLeft - 0x20 - m && x < tClip.nRight + m &&
                RunsPicture(pSub->pPixelData, 0x20, &tPicture)) {
                fnDraw(pSub, Block(tPicture, x, y, tClip, kWall));
            }
        }
    }
    return bDrawn;
}

void Panels(int nScreenPanels, int* pnLeft, int* pnRight) {
    *pnLeft = -0x20;
    *pnRight = gnUniBackBufferWidth;
    if (nScreenPanels == 2) {
        *pnLeft = *pnRight / 2 - 0x20;
    } else if (nScreenPanels == 1) {
        *pnRight -= *pnRight / 2;
    }
}

// The colours of the column a block stands in, from its two lights' words.
void Tinted(Blit& t, DWORD dwLeft, DWORD dwRight) {
    t.aTint[0] = t.aTint[3] = D2WebGpu::Tint(dwLeft);
    t.aTint[1] = t.aTint[2] = D2WebGpu::Tint(dwRight);
}

// The two light values of the column a block stands in.
void Lit(Blit& t, int c0, int c1) {
    t.dwFlags |= D2WebGpu::kLit | D2WebGpu::kShift8;
    t.nRamp = LightRows();
    t.nLightA = c0 << 5;
    t.nLightB = c1 << 5;
}

// A wall or roof in the perspective view: nPosX, nPosY are the world's. pBlend: what a
// see-through one blends by, else nothing.
BOOL PerspectiveWall(D2TileLibraryEntryStrc* pTile, int nPosX, int nPosY, const D2GfxLightStrc* pLight,
                     int nScreenPanels, const BYTE* pBlend, int nKind) {
    if (!SpriteCache::AllocEntry(pTile, 1, 0)) {
        return 0;
    }
    const uint8_t* pDone = nullptr;
    Picture tPicture;
    bool bPicture = false;
    return Persp::Wall(pTile, nPosX, nPosY, (const uint32_t*)pLight, nScreenPanels,
                       [&](const D2GroundSubTileStrc* pSub, const Persp::Quad& tQuad) {
                           if (pSub->pPixelData != pDone) {
                               pDone = pSub->pPixelData;
                               bPicture = RunsPicture(pDone, 0x20, &tPicture);
                           }
                           // A see-through wall too faint for a blend table is not drawn at all.
                           if (!bPicture || (nKind == kRoof && !pBlend)) {
                               return;
                           }
                           Blit t = {};
                           t.pPicture = &tPicture;
                           t.nClass = nKind << 4;
                           t.dwFlags = D2WebGpu::kLit;
                           t.nRamp = LightRows();
                           if (pBlend) {
                               t.dwFlags |= D2WebGpu::kSwap;
                               SetBlend(t, pBlend);
                           }
                           EmitQuad(t, tQuad);
                       });
}

BOOL Wall(D2TileLibraryEntryStrc* pTile, int nPosX, int nPosY, const D2GfxLightStrc* pLight, int nScreenPanels) {
    if (PerspectiveSet()) {
        return PerspectiveWall(pTile, nPosX, nPosY, pLight, nScreenPanels, nullptr, kWall);
    }
    if (!SpriteCache::AllocEntry(pTile, 1, 0)) {
        return 0;
    }
    int nLeft, nRight;
    Panels(nScreenPanels, &nLeft, &nRight);
    const DWORD* pColumns = (const DWORD*)pLight;
    return ForBlocks(pTile, nPosX, nPosY, nLeft, nRight, [&](const D2GroundSubTileStrc* pSub, Blit t) {
        int c0 = pColumns[pSub->nOffsetX >> 5] & 0xFF;
        int c1 = pColumns[(pSub->nOffsetX >> 5) + 1] & 0xFF;
        Tinted(t, pColumns[pSub->nOffsetX >> 5], pColumns[(pSub->nOffsetX >> 5) + 1]);
        if (D2WebGpu::FullColour() || (!gpUniSettings->bLowQuality && Delta(c1, c0) >= 10)) {
            Lit(t, c0, c1);
            t.dwFlags |= ClipLight(GetTileClip());
        } else if ((c0 << 5) >> 8 != 0x1f) {
            t.nShade = (uint16_t)(LightRows() + (c0 >> 3));
        }
        Reach(39, t.dwFlags & D2WebGpu::kLit ? "DrawWallTile lit" : "DrawWallTile flat");
        Emit(t);
    });
}

BOOL __fastcall DrawWallTile(D2TileLibraryEntryStrc* pTile, int nPosX, int nPosY, D2GfxLightStrc* pLight,
                             int nScreenPanels) {
    BOOL bDrawn = Wall(pTile, nPosX, nPosY, pLight, nScreenPanels);
    if (s_bSlots && bDrawn && !PerspectiveSet()) {
        s_tSeenWall = {pTile, nPosX, nPosY, nScreenPanels, {}};
        memcpy(s_tSeenWall.aLight, pLight, sizeof(s_tSeenWall.aLight));
    }
    if (Check()) {
        UniFunctionTable.nfpDrawWallTile(pTile, nPosX, nPosY, pLight, nScreenPanels);
    }
    return bDrawn;
}

void ShadowPanels(int nScreenPanels, int* pnLeft, int* pnRight) {
    *pnLeft = -0x20;
    *pnRight = gnUniBackBufferWidth;
    if (nScreenPanels == 1) {
        *pnRight -= 0x140;
    } else if (nScreenPanels == 2) {
        *pnLeft = 0x120;
    }
}

BOOL __fastcall DrawTransWallTile(D2TileLibraryEntryStrc* pTile, int nPosX, int nPosY, D2GfxLightStrc* pLight,
                                  int nScreenPanels, BYTE nAlpha) {
    BOOL bDrawn = 0;
    if (PerspectiveSet()) {
        bDrawn = PerspectiveWall(pTile, nPosX, nPosY, pLight, nScreenPanels, AlphaTable(nAlpha), kRoof);
    } else if (SpriteCache::AllocEntry(pTile, 1, 0)) {
        int nLeft, nRight;
        ShadowPanels(nScreenPanels, &nLeft, &nRight);
        const DWORD* pColumns = (const DWORD*)pLight;
        const BYTE* pBlend = AlphaTable(nAlpha);
        Reach(40, "DrawTransWallTile alpha/64", nAlpha >> 6);
        bDrawn = ForBlocks(pTile, nPosX, nPosY, nLeft, nRight, [&](const D2GroundSubTileStrc* pSub, Blit t) {
            if (pBlend) {
                Lit(t, pColumns[pSub->nOffsetX >> 5] & 0xFF, pColumns[(pSub->nOffsetX >> 5) + 1] & 0xFF);
                Tinted(t, pColumns[pSub->nOffsetX >> 5], pColumns[(pSub->nOffsetX >> 5) + 1]);
                // Cut at an edge it keeps the light of its run's start, as a lit wall does.
                t.dwFlags |= D2WebGpu::kSwap | ClipLight(GetTileClip());
                SetBlend(t, pBlend);
                t.nClass = kRoof << 4;
                Emit(t);
            }
        });
    }
    if (Check()) {
        UniFunctionTable.nfpDrawTransWallTile(pTile, nPosX, nPosY, pLight, nScreenPanels, nAlpha);
    }
    return bDrawn;
}

BOOL __fastcall DrawShadowTile(D2TileLibraryEntryStrc* pTile, int nPosX, int nPosY, int nDrawMode, int nScreenPanels) {
    BOOL bDrawn = 0;
    if (PerspectiveSet()) {
        // nPosX, nPosY are the world's here.
        const uint8_t* pDone = nullptr;
        Picture tPicture;
        bool bPicture = false;
        bDrawn = SpriteCache::AllocEntry(pTile, 1, 0) &&
                 Persp::ShadowTile(pTile, nPosX, nPosY, nScreenPanels,
                                   [&](const D2GroundSubTileStrc* pSub, const Persp::Quad& tQuad) {
                                       if (pSub->pPixelData != pDone) {
                                           pDone = pSub->pPixelData;
                                           bPicture = RunsPicture(pDone, 0x20, &tPicture);
                                       }
                                       if (!bPicture) {
                                           return;
                                       }
                                       Blit t = {};
                                       t.pPicture = &tPicture;
                                       t.nClass = kTileShadow << 4;
                                       SetShadow(t);
                                       EmitQuad(t, tQuad);
                                   });
    } else if (SpriteCache::AllocEntry(pTile, 1, 0)) {
        int nLeft, nRight;
        ShadowPanels(nScreenPanels, &nLeft, &nRight);
        bDrawn = ForBlocks(pTile, nPosX, nPosY, nLeft, nRight, [&](const D2GroundSubTileStrc*, Blit t) {
            SetShadow(t);
            t.nClass = kTileShadow << 4;
            Reach(41, gpUniSettings->bBlendedShadows ? "DrawShadowTile blended" : "DrawShadowTile plain", nDrawMode);
            Emit(t);
        });
        if (s_bSlots && bDrawn) {
            s_tSeenShadow = {pTile, nPosX, nPosY, nScreenPanels, {}};
        }
    }
    if (Check()) {
        UniFunctionTable.nfpDrawShadowTile(pTile, nPosX, nPosY, nDrawMode, nScreenPanels);
    }
    return bDrawn;
}

// ---- fills and lines

int Clamp(int n, int nMax) { return n < 0 ? 0 : n > nMax ? nMax : n; }

// UniDrawSolidRectEx: modes 0-2 blend the colour over, 3, 4 and 6 remap what is there.
void SolidRectEx(int nXStart, int nYStart, int nXEnd, int nYEnd, BYTE nColor, int nDrawMode) {
    Blit t = {Clamp(nXStart, gnUniBackBufferWidth), Clamp(nYStart, gnUniBackBufferHeight),
              Clamp(nXEnd, gnUniBackBufferWidth), Clamp(nYEnd, gnUniBackBufferHeight)};
    t.nClass = kFill << 4 | (nDrawMode & 15);
    const BYTE* pTable = BlendForMode(nDrawMode);
    if (pTable) {
        SetBlend(t, pTable);
    }
    if (pTable && nDrawMode >= 3) {
        t.dwFlags |= D2WebGpu::kSwap;  // [0][destination]
    } else {
        t.nColor = nColor;
    }
    Emit(t);
}

void __fastcall DrawSolidRectEx(int nXStart, int nYStart, int nXEnd, int nYEnd, BYTE nColor, DRAWMODE eDrawMode) {
    Reach(46, "DrawSolidRectEx", (int)eDrawMode);
    SolidRectEx(nXStart, nYStart, nXEnd, nYEnd, nColor, (int)eDrawMode);
    if (Check()) {
        UniFunctionTable.nfpDrawSolidRectEx(nXStart, nYStart, nXEnd, nYEnd, nColor, eDrawMode);
    }
}

void __fastcall DrawSolidRectAlpha(int nXStart, int nYStart, int nXEnd, int nYEnd, DWORD dwColor, BYTE nAlpha) {
    Reach(47, "DrawSolidRectAlpha alpha/64", nAlpha >> 6);
    if (nAlpha) {
        SolidRectEx(nXStart, nYStart, nXEnd, nYEnd, (BYTE)dwColor,
                    nAlpha >= 0xC0 ? 5 : nAlpha >= 0x80 ? 2 : nAlpha >= 0x40 ? 1 : 0);
    }
    if (Check()) {
        UniFunctionTable.nfpDrawSolidRectAlpha(nXStart, nYStart, nXEnd, nYEnd, dwColor, nAlpha);
    }
}

// UniDrawSolidRect, which clips the caller's rectangle in place.
void SolidRect(RECT* pRect, BYTE nColor) {
    if (pRect->right < 0 || pRect->left > gnUniBackBufferWidth || pRect->bottom < 0 ||
        pRect->top > gnUniBackBufferHeight) {
        return;
    }
    pRect->left = pRect->left < 0 ? 0 : pRect->left;
    pRect->right = pRect->right > gnUniBackBufferWidth ? gnUniBackBufferWidth : pRect->right;
    pRect->top = pRect->top < 0 ? 0 : pRect->top;
    pRect->bottom = pRect->bottom > gnUniBackBufferHeight ? gnUniBackBufferHeight : pRect->bottom;
    Fill(pRect->left, pRect->top, pRect->right, pRect->bottom, nColor, kFill << 4);
}

void __fastcall DrawSolidRect(RECT* pRect, BYTE nColor) {
    RECT tRect = *pRect;
    Reach(44, "DrawSolidRect");
    SolidRect(&tRect, nColor);
    if (Check()) {
        UniFunctionTable.nfpDrawSolidRect(pRect, nColor);
    } else {
        *pRect = tRect;
    }
}

void __fastcall DrawSolidSquare(POINT* pCenter, BYTE nSize, BYTE nColor) {
    Reach(45, "DrawSolidSquare");
    if (nSize) {
        int nHalf = (BYTE)(nSize - 1);
        RECT tRect = {pCenter->x - nHalf, pCenter->y - nHalf, pCenter->x + nHalf + 1, pCenter->y + nHalf + 1};
        SolidRect(&tRect, nColor);
    }
    if (Check()) {
        UniFunctionTable.nfpDrawSolidSquare(pCenter, nSize, nColor);
    }
}

// The points of a line, sent as horizontal runs.
struct Run {
    BYTE nColor;
    int nY = 0, nLeft = 0, nRight = 0;

    void Plot(int x, int y) {
        if (x < 0 || x >= gnUniBackBufferWidth || y < 0 || y >= gnUniBackBufferHeight) {
            return;
        }
        if (nRight > nLeft && y == nY && x == nRight) {
            nRight++;
        } else if (nRight > nLeft && y == nY && x == nLeft - 1) {
            nLeft--;
        } else {
            End();
            nY = y;
            nLeft = x;
            nRight = x + 1;
        }
    }

    void End() {
        if (nRight > nLeft) {
            Fill(nLeft, nY, nRight, nY + 1, nColor, kLine << 4);
        }
        nLeft = nRight = 0;
    }
};

// UniDrawLine's Bresenham.
void Line(int x, int y, int nXEnd, int nYEnd, BYTE nColor) {
    int nDX = nXEnd - x, nDY = nYEnd - y;
    int nStepX = nDX < 0 ? -1 : 1, nStepY = nDY < 0 ? -1 : 1;
    nDX = abs(nDX);
    nDY = abs(nDY);
    Run tRun = {nColor};
    tRun.Plot(x, y);
    int nError = 0;
    bool bSteep = nDX < nDY;
    for (int i = bSteep ? nDY : nDX; i > 0; i--) {
        if (bSteep) {
            nError += nDX;
            y += nStepY;
            if (nError > nDY) {
                x += nStepX;
                nError -= nDY;
            }
        } else {
            nError += nDY;
            x += nStepX;
            if (nError > nDX) {
                y += nStepY;
                nError -= nDX;
            }
        }
        tRun.Plot(x, y);
    }
    tRun.End();
}

// A drop of rain or a flake of snow in full colour: one draw, whose edges and end the page makes soft.
void Streak(int x, int y, int nXEnd, int nYEnd, BYTE nColor, BYTE nAlpha) {
    Blit t = {(x < nXEnd ? x : nXEnd) - 1, (y < nYEnd ? y : nYEnd) - 1, (x > nXEnd ? x : nXEnd) + 2,
              (y > nYEnd ? y : nYEnd) + 2};
    t.nColor = nColor;
    t.nClass = kLine << 4;
    t.dwFlags = D2WebGpu::kStreak;
    t.nLightA = (int)Pair(x, y);
    t.nLightB = (int)Pair(nXEnd, nYEnd);
    t.nStepA = nAlpha;
    t.nStepB = s_eWeather == Win32Posix::Weather::Snow;
    Emit(t);
}

void __fastcall DrawLine(int nXStart, int nYStart, int nXEnd, int nYEnd, BYTE nColor, BYTE nAlpha) {
    Reach(48, "DrawLine");
    if (s_eWeather != Win32Posix::Weather::None && D2WebGpu::FullColour()) {
        Streak(nXStart, nYStart, nXEnd, nYEnd, nColor, nAlpha);
    } else {
        Line(nXStart, nYStart, nXEnd, nYEnd, nColor);
    }
    if (Check()) {
        UniFunctionTable.nfpDrawLine(nXStart, nYStart, nXEnd, nYEnd, nColor, nAlpha);
    }
}

int StepFixed(int& nAccumulator, int nDelta) {
    nAccumulator += nDelta;
    if (nAccumulator > 0xFFFF || nAccumulator < -0xFFFF) {
        int nWhole = nAccumulator / 0x10000;
        nAccumulator -= nWhole * 0x10000;
        return nWhole;
    }
    return 0;
}

// sUniDrawRectLine's 16.16 steps: once inside the screen it stops at the first point outside.
void EdgeLine(int x, int y, int nXEnd, int nYEnd, BYTE nColor) {
    int nDX = nXEnd - x, nDY = nYEnd - y;
    if (!nDX && !nDY) {
        return;
    }
    int nLength = 0;
    while (nLength * nLength < nDX * nDX + nDY * nDY) {
        nLength++;
    }
    int nStepX = (nDX << 16) / nLength, nStepY = (nDY << 16) / nLength;
    int nFracX = 0, nFracY = 0, nStep = 0;
    auto Inside = [](int x, int y) {
        return y >= 0 && y < gnUniBackBufferHeight && x >= 0 && x < gnUniBackBufferWidth;
    };
    Run tRun = {nColor};
    while (!Inside(x, y)) {
        x += StepFixed(nFracX, nStepX);
        y += StepFixed(nFracY, nStepY);
        if (nStep >= nLength) {
            return;
        }
        nStep++;
    }
    tRun.Plot(x, y);
    while (++nStep < nLength) {
        x += StepFixed(nFracX, nStepX);
        if (x < 0 || x >= gnUniBackBufferWidth) {
            break;
        }
        y += StepFixed(nFracY, nStepY);
        if (y < 0 || y >= gnUniBackBufferHeight) {
            break;
        }
        tRun.Plot(x, y);
    }
    tRun.End();
}

void __fastcall DrawRect(RECT* pRect, BYTE nColor) {
    int nWidth = pRect->right - pRect->left;
    int nHeight = pRect->bottom - pRect->top;
    Reach(42, "DrawRect");
    if (nWidth && nHeight) {
        int x = pRect->left + (int)((unsigned)nWidth >> 1);
        int y = pRect->top + (int)((unsigned)nHeight >> 1);
        EdgeLine(x, pRect->top, pRect->right, y, nColor);
        EdgeLine(pRect->right, y, x, pRect->bottom, nColor);
        EdgeLine(x, pRect->bottom, pRect->left, y, nColor);
        EdgeLine(pRect->left, y, x, pRect->top, nColor);
    }
    if (Check()) {
        UniFunctionTable.nfpDrawRect(pRect, nColor);
    }
}

void __fastcall DrawRectEx(RECT* pRect, BYTE nColor) {
    Reach(43, "DrawRectEx");
    if (pRect->right != pRect->left && pRect->bottom != pRect->top) {
        EdgeLine(pRect->left, pRect->top, pRect->right, pRect->top, nColor);
        EdgeLine(pRect->right, pRect->top, pRect->right, pRect->bottom, nColor);
        EdgeLine(pRect->right, pRect->bottom, pRect->left, pRect->bottom, nColor);
        EdgeLine(pRect->left, pRect->bottom, pRect->left, pRect->top, nColor);
    }
    if (Check()) {
        UniFunctionTable.nfpDrawRectEx(pRect, nColor);
    }
}

// ---- the frame

void __fastcall ClearScreen(BOOL bPartial) {
    Reach(49, "ClearScreen", bPartial);
    Fill(0, 0, Width(), bPartial ? Height() - 0x2f : Height(), 0, kClear << 4);
    if (Check()) {
        UniFunctionTable.nfpClearScreen(bPartial);
    }
}

// The software renderer that a check compares with, and a lockstep run's record, are plain.
bool PlainPicture() { return s_bCheck || Win32Posix::Lockstep::On(); }

BOOL __fastcall BeginScene(BOOL bClear, BYTE nRed, BYTE nGreen, BYTE nBlue) {
    s_bWalls = false;
    s_fFrameBegan = emscripten_get_now();
    UseSmoothPresenter();  // here, after D2Uni's own start has set its
    BOOL bResult = UniFunctionTable.nfpBeginScene(bClear, nRed, nGreen, nBlue);
    D2WebGpu::CheckEpoch();
    if (!s_bMuted) {
        D2WebGpu::TakeWishes(PlainPicture());
    }
    D2WebGpu::SetScene(Width(), Height());
    View();
    s_bInterface = false;
    s_bWorld = false;
    s_tSeenImage.nArea = 0;
    s_tSeenWall.pTile = s_tSeenShadow.pTile = nullptr;
    // Where the panel is see-through below the world's rows, the perspective view leaves its
    // ground, which nothing draws over once it is turned off: clear it then.
    static bool s_bWasPerspective;
    if (s_bWasPerspective && !PerspectiveSet()) {
        Fill(0, 0, Width(), Height(), 0, kClear << 4);
        if (s_bCheck) {
            UniFunctionTable.nfpClearScreen(FALSE);
        }
    }
    s_bWasPerspective = PerspectiveSet();
    if (bClear) {
        Fill(0, 0, Width(), PerspectiveSet() ? Height() : Height() - 0x2f, 0, kClear << 4);
    }
    return bResult;
}

void SaveShot(const char* szPath, const uint8_t* pIndices) {
    std::vector<uint32_t> aPixels((size_t)Width() * Height());
    for (size_t i = 0; i < aPixels.size(); i++) {
        aPixels[i] = s_aPalette[pIndices[i]];
    }
    SDL_Surface* pShot = SDL_CreateSurfaceFrom(Width(), Height(), SDL_PIXELFORMAT_ARGB8888, aPixels.data(),
                                               Width() * (int)sizeof(uint32_t));
    if (!pShot || !SDL_SaveBMP(pShot, szPath)) {
        fprintf(stderr, "D2WebGpu: screenshot %s failed: %s\n", szPath, SDL_GetError());
    }
    SDL_DestroySurface(pShot);
}

void SlotSweep();

// Present: in a check run the software buffer goes first, to be compared with this frame.
BOOL __fastcall EndScene2() {
    if (!gpUniBackBuffer || gnUniBackBufferDepth != 8 || !Width()) {
        return 0;
    }
    if (Check()) {
        D2WebGpu::SendCheck(gpUniBackBuffer, Width(), Height());
    }
    char szShot[1024];
    if (!s_bExtra && Win32Posix_TakeShotRequest(szShot, sizeof(szShot))) {
        std::vector<uint8_t> aScene((size_t)Width() * Height());
        if (D2WebGpu::ReadScene(aScene.data())) {
            SaveShot(szShot, aScene.data());
        }
        if (Check()) {
            char szSoft[1040];
            snprintf(szSoft, sizeof(szSoft), "%s.soft.bmp", szShot);
            SaveShot(szSoft, gpUniBackBuffer);
        }
    }
    if (!s_bExtra) {
        Win32Posix::Lockstep::Present(gpUniBackBuffer, (size_t)Width(), (size_t)Height(), (size_t)gnUniBackBufferWidth,
                                      s_aPalette, sizeof(s_aPalette));
    }
    if (s_bHold) {
        D2WebGpu::HoldFrame(true);
        return 1;
    }
    int nViewX = 0, nViewY = 0, nViewWidth = Width(), nViewHeight = Height();
    Win32Posix_GetViewport(D2gfx::D2GFX::GetHwnd(), &nViewX, &nViewY, &nViewWidth, &nViewHeight);
    D2WebGpu::SendFrame(nViewX, nViewY, nViewWidth, nViewHeight, Win32Posix_GetScaleMode(),
                        (uint32_t)((emscripten_get_now() - s_fFrameBegan) * 1000.0));
    return 1;
}

const Win32Posix::SmoothPresenter s_tSmooth = {
    [] { return WebGpu_FrameShown(); },
    [] {
        if (s_bSkipped) {
            D2WebGpu::HoldFrame(false);
            return;
        }
        s_bHold = true;
        EndScene2();
        s_bHold = false;
    },
    [](bool bOn) { s_bExtra = bOn; },
    [] { EndScene2(); },
    [](bool bBegins) {
        if (bBegins) {
            s_bSkipped = !s_bCheck && !Win32Posix::Lockstep::On() && !Win32Posix_ShotWaiting();
        }
        s_bMuted = bBegins && s_bSkipped;
    },
    [] {
        s_fFrameBegan = emscripten_get_now();
        D2WebGpu::CheckEpoch();
        D2WebGpu::TakeWishes(PlainPicture());
        D2WebGpu::KeepBegin();
        s_bKeptMoves = false;
        s_bKeptWater = false;
        return D2WebGpu::Fine();
    },
    [](bool bOn) { Persp::SetFine(bOn); },
    [](int nX, int nY) {
        s_nNudgeX = nX;
        s_nNudgeY = nY;
    },
    [](int nX, int nY, int nBias, bool bScaled, double* pX, double* pY) {
        (bScaled ? Persp::ScalePositionFine : Persp::ProjectFine)(nX, nY, nBias, pX, pY);
    },
    [](int nMargin) { Persp::SetPose(Persp::Pose::Now, nMargin); },
    [] {
        bool bCorners = false;
        for (const Moving& tMoving : s_aMoving) {
            bCorners |= (tMoving.t.dwFlags & D2WebGpu::kQuad) != 0;
        }
        if (bCorners) {
            Persp::SetPose(Persp::Pose::Before, Persp::Margin());
            D2WebGpu::PlacesOnly(true);
            s_nMovedAgain = 0;
        }
        return bCorners;
    },
    [](int nMoveX, int nMoveY, Win32Posix::SmoothPresenter::How eHow) {
        Persp::SetPose(Persp::Pose::None, 0);
        D2WebGpu::PlacesOnly(false);
        SendMoving(nMoveX, nMoveY, eHow);
    },
    [](double fAgoMs, bool bFine, int nMouseX, int nMouseY) {
        D2WebGpu::Kept t = {0, 0, Width(), Height()};
        Win32Posix_GetViewport(D2gfx::D2GFX::GetHwnd(), &t.nViewX, &t.nViewY, &t.nViewWidth, &t.nViewHeight);
        t.nScaleMode = Win32Posix_GetScaleMode();
        const double fNow = emscripten_get_now();
        t.nRecordUs = (uint32_t)((fNow - s_fFrameBegan) * 1000.0);
        t.bMoves = s_bKeptMoves;
        t.bFine = bFine;
        t.bWater = s_bKeptWater;
        t.nMouseX = nMouseX;
        t.nMouseY = nMouseY;
        const TileClip tClip = GetTileClip();
        t.aClip[0] = tClip.nLeft;
        t.aClip[1] = tClip.nRight;
        t.aClip[2] = tClip.nBottom;
        t.fTick = fNow - fAgoMs;
        D2WebGpu::KeepEnd(t);
    },
    [](int nX, int nY) { D2WebGpu::SendMouse(nX, nY); },
    [](Win32Posix::Weather eWeather) { s_eWeather = eWeather; },
};

void UseSmoothPresenter() { Win32Posix::gpSmoothPresenter = &s_tSmooth; }

// The screenshot slot: 24-bit rows, as UniGetBackBuffer's.
BOOL __fastcall GetBackBuffer(BYTE* pBuffer) {
    std::vector<uint8_t> aScene((size_t)Width() * Height());
    if (aScene.empty() || !D2WebGpu::ReadScene(aScene.data())) {
        return 0;
    }
    for (uint8_t n : aScene) {
        uint32_t nColor = s_aPalette[n];
        *pBuffer++ = (BYTE)(nColor >> 16);
        *pBuffer++ = (BYTE)(nColor >> 8);
        *pBuffer++ = (BYTE)nColor;
    }
    return 1;
}

void __fastcall SetPalette(LPPALETTEENTRY pPalette) {
    UniFunctionTable.nfpSetPalette(pPalette);
    for (int i = 0; i < 256; i++) {
        s_aPalette[i] = 0xFF000000u | (uint32_t)pPalette[i].peRed << 16 | (uint32_t)pPalette[i].peGreen << 8 |
                        pPalette[i].peBlue;
    }
    D2WebGpu::SendPalette(s_aPalette);
}

// Slots left as D2Uni's, wrapped in a check run so that their use is counted: none draws by
// itself (DrawString's text comes back to DrawImage; the other two are empty).
void __fastcall CountDrawImageFast(D2GfxDataStrc* pData, int nPosX, int nPosY, BYTE nPaletteIndex) {
    Reach(37, "DrawImageFast");
    UniFunctionTable.nfpDrawImageFast(pData, nPosX, nPosY, nPaletteIndex);
}

void __fastcall CountDrawString(int nPosX, int nPosY, char* szFormat, va_list va) {
    Reach(50, "DrawString");
    UniFunctionTable.nfpDrawString(nPosX, nPosY, szFormat, va);
}

void __fastcall CountDrawLight(DWORD* pLight, DWORD* pPlayerLight, int nPosX, int nPosY) {
    Reach(51, "DrawLight");
    UniFunctionTable.nfpDrawLight(pLight, pPlayerLight, nPosX, nPosY);
}

// The setting, kept for every draw; D2Uni's part is unchanged.
BOOL __fastcall InitPerspective(D2GfxSettingsStrc* pSettings, D2GfxHelperStrc* pHelpers) {
    s_pSettings = pSettings;
    return UniFunctionTable.nfpInitPerspective(pSettings, pHelpers);
}

// The game projects with these, before and between frames.
void __fastcall SetPerspectiveScale(int nCenterX, int nCenterY) { Persp::SetOrigin(nCenterX, nCenterY); }

void __fastcall AdjustPerspectivePosition(int nX, int nY, int nBias, int* pXAdjust, int* pYAdjust) {
    View();
    Persp::Project(nX, nY, nBias, pXAdjust, pYAdjust);
}

void __fastcall PerspectiveScalePosition(int nX, int nY, int, int* pXAdjust, int* pYAdjust, BOOL bOrder) {
    View();
    Persp::ScalePosition(nX, nY, pXAdjust, pYAdjust, bOrder);
}

void __fastcall SetDefaultPerspectiveFactor() { Persp::SetDefaultScale(); }

// A frame's worth of made-up calls. The numbers are the same in every run.
void SlotSweep() {
    static uint32_t s_nRandom = 1;
    auto Random = [](int nFrom, int nTo) {
        s_nRandom = s_nRandom * 1103515245u + 12345u;
        return nFrom + (int)((s_nRandom >> 16) % (uint32_t)(nTo - nFrom + 1));
    };
    int nWidth = Width(), nHeight = Height();
    auto X = [&] { return Random(-120, nWidth + 120); };
    auto Y = [&] { return Random(-60, nHeight + 160); };

    // Perspective off for these: they are the flat view's paths.
    const D2GfxSettingsStrc* pSettings = s_pSettings;
    D2GfxSettingsStrc tSettings;
    if (s_pSettings) {
        tSettings = *s_pSettings;
        tSettings.bPerspectiveEnabled = 0;
        s_pSettings = &tSettings;
    }

    static uint32_t s_nFrame;
    int nMode = (int)(s_nFrame % 8);
    DWORD dwGamma = s_nFrame / 8 % 2 ? (DWORD)Random(0, 0xff) : 0xff;
    BYTE* pRemap = s_nFrame / 16 % 2 ? gapUniPaletteTables[0x34 + Random(1, 14)] : nullptr;
    s_nFrame++;

    if (s_tSeenImage.nArea) {
        D2GfxDataStrc t = s_tSeenImage.Get();
        DrawImage(&t, X(), Y(), dwGamma, nMode, pRemap);
        t = s_tSeenImage.Get();
        DrawShiftedImage(&t, X(), Y(), dwGamma, (DRAWMODE)nMode, (GLOBALPALLETE)Random(0, 14));
        t = s_tSeenImage.Get();
        DrawPerspectiveImage(&t, X(), Y(), dwGamma, nMode, Random(0, 2), pRemap);
        t = s_tSeenImage.Get();
        // The rows asked for are the cel's, and a clip rectangle is on the screen.
        if (Sprite(&t)) {
            int nRows = t.pDC6Block->nHeight;
            int nSkip = Random(0, nRows - 1);
            t = s_tSeenImage.Get();
            DrawVerticalCropImage(&t, X(), Y(), nSkip, Random(1, nRows - nSkip), nMode);
        }
        D2GfxTileRectStrc tRect;
        tRect.nX0 = Random(0, nWidth - 200);
        tRect.nX1 = tRect.nX0 + Random(1, 200);
        tRect.nY0 = Random(0, nHeight - 250);
        tRect.nY1 = tRect.nY0 + Random(1, 200);
        t = s_tSeenImage.Get();
        DrawClippedImage(&t, tRect.nX0 + Random(-60, 120), tRect.nY0 + Random(0, 200), &tRect, nMode);
        int nBlended = gpUniSettings->bBlendedShadows;
        for (int i = 0; i < 2; i++) {
            const_cast<int&>(reinterpret_cast<const int&>(gpUniSettings->bBlendedShadows)) = i;
            t = s_tSeenImage.Get();
            DrawShadow(&t, X(), Y());
        }
        const_cast<int&>(reinterpret_cast<const int&>(gpUniSettings->bBlendedShadows)) = nBlended;
        t = s_tSeenImage.Get();
        CountDrawImageFast(&t, X(), Y(), (BYTE)Random(0, 255));
    }

    if (s_tSeenWall.pTile) {
        D2GfxLightStrc* pLight = reinterpret_cast<D2GfxLightStrc*>(s_tSeenWall.aLight);
        for (int i = 0; i < 2; i++) {
            DrawTransWallTile(s_tSeenWall.pTile, Random(-60, nWidth), Random(-20, nHeight + 20), pLight, Random(0, 2),
                              (BYTE)Random(0, 0xfe));
        }
    }
    if (s_tSeenShadow.pTile) {
        int nBlended = gpUniSettings->bBlendedShadows;
        for (int i = 0; i < 2; i++) {
            const_cast<int&>(reinterpret_cast<const int&>(gpUniSettings->bBlendedShadows)) = i;
            DrawShadowTile(s_tSeenShadow.pTile, Random(-60, nWidth), Random(-20, nHeight + 20), 0, Random(0, 2));
        }
        const_cast<int&>(reinterpret_cast<const int&>(gpUniSettings->bBlendedShadows)) = nBlended;
    }

    for (int i = 0; i < 2; i++) {
        RECT tRect;
        tRect.left = X();
        tRect.top = Y();
        tRect.right = tRect.left + Random(0, 300);
        tRect.bottom = tRect.top + Random(0, 200);
        BYTE nColor = (BYTE)Random(0, 255);
        DrawRect(&tRect, nColor);
        DrawRectEx(&tRect, nColor);
        // The fills take ordered rectangles: the software renderer's sizes must not be negative.
        DrawSolidRect(&tRect, nColor);
        POINT tPoint = {X(), Y()};
        DrawSolidSquare(&tPoint, (BYTE)Random(0, 40), (BYTE)Random(0, 255));
        int x = X(), y = Y();
        DrawSolidRectEx(x, y, x + Random(0, 250), y + Random(0, 150), nColor, (DRAWMODE)nMode);
        x = X(), y = Y();
        DrawSolidRectAlpha(x, y, x + Random(0, 250), y + Random(0, 150), (DWORD)Random(0, 255), (BYTE)Random(0, 255));
        DrawLine(X(), Y(), X(), Y(), nColor, 0xff);
    }
    char szText[] = "Slot sweep 0123456789";
    D2gfx::D2GFX::DrawString(Random(0, nWidth - 100), Random(20, nHeight - 20), szText);

    s_pSettings = pSettings;
}

}  // namespace

extern "C" void WebGpu_WorldBegins(void) { s_bWorld = true; }

extern "C" void WebGpu_WorldDrawn(void) {
    if (s_bWorld && !s_bMuted) {
        D2WebGpu::SendGameLights(PerspectiveSet(), Width(), Height());
        D2WebGpu::SendWorld();
    }
    s_bWorld = false;
    if (s_bCheck && !s_bExtra && PerspectiveSet() && gpUniBackBuffer) {
        std::vector<uint8_t> aScene((size_t)Width() * Height());
        if (aScene.empty() || !D2WebGpu::ReadScene(aScene.data())) {
            return;
        }
        for (int y = 0; y < Height(); y++) {
            memcpy(gpUniBackBuffer + (size_t)y * gnUniBackBufferWidth, aScene.data() + (size_t)y * Width(), Width());
        }
        s_bInterface = true;
    }
    // Here, where the world has just been drawn: the software renderer's tile primitives write
    // nowhere once the frame's drawing is over.
    if (s_bSlots) {
        SlotSweep();
    }
}

D2RendererFunctionsStrc* D2WebGpu_Table() {
    static D2RendererFunctionsStrc tTable;
    const char* szMode = getenv("D2_WEBGPU");
    s_bSlots = szMode && !strcmp(szMode, "slots");
    s_bCheck = s_bSlots || (szMode && !strcmp(szMode, "check"));
    tTable = UniFunctionTable;
    tTable.nfpBeginScene = &BeginScene;
    tTable.fpEndScene2 = &EndScene2;
    tTable.nfpGetBackBuffer = &GetBackBuffer;
    tTable.nfpSetPalette = &SetPalette;
    tTable.nfpDrawGroundTile = &DrawGroundTile;
    tTable.nfpDrawPerspectiveImage = &DrawPerspectiveImage;
    tTable.nfpDrawImage = &DrawImage;
    tTable.nfpDrawShiftedImage = &DrawShiftedImage;
    tTable.nfpDrawVerticalCropImage = &DrawVerticalCropImage;
    tTable.nfpDrawShadow = &DrawShadow;
    tTable.nfpDrawClippedImage = &DrawClippedImage;
    tTable.nfpDrawWallTile = &DrawWallTile;
    tTable.nfpDrawTransWallTile = &DrawTransWallTile;
    tTable.nfpDrawShadowTile = &DrawShadowTile;
    tTable.nfpDrawRect = &DrawRect;
    tTable.nfpDrawRectEx = &DrawRectEx;
    tTable.nfpDrawSolidRect = &DrawSolidRect;
    tTable.nfpDrawSolidSquare = &DrawSolidSquare;
    tTable.nfpDrawSolidRectEx = &DrawSolidRectEx;
    tTable.nfpDrawSolidRectAlpha = &DrawSolidRectAlpha;
    tTable.nfpDrawLine = &DrawLine;
    tTable.nfpInitPerspective = &InitPerspective;
    tTable.nfpSetPerspectiveScale = &SetPerspectiveScale;
    tTable.nfpAdjustPerspectivePosition = &AdjustPerspectivePosition;
    tTable.nfpPerspectiveScalePosition = &PerspectiveScalePosition;
    tTable.nfpSetDefaultPerspectiveFactor = &SetDefaultPerspectiveFactor;
    if (s_bCheck) {
        tTable.nfpDrawImageFast = &CountDrawImageFast;
        tTable.nfpDrawString = &CountDrawString;
        tTable.nfpDrawLight = &CountDrawLight;
    }
    tTable.nfpClearScreen = &ClearScreen;
    return &tTable;
}

#endif  // defined(__EMSCRIPTEN__)
