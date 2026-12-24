// The perspective view's geometry (wgPerspective.h).
#if defined(__EMSCRIPTEN__)

#include <stdlib.h>

#include "Source/D2WebGpu/Src/wgPerspective.h"

#include "Source/D2WebGpu/Src/wgStream.h"
#include "Source/D2Uni/Src/uniInternal.h"
#include "Source/D2Client/Game/Draw.h"
#include "Source/D2Win/Src/D2WinImage.h"

using namespace D2CMP::SRC;

namespace D2WebGpu::Persp {
namespace {

// Where the six column edges of a wall stand, by the wall's direction: x and y in sub-tiles from the tile's
// origin, z the height the column's rows count from.
struct WallCorner {
    int nX, nY, nZ;
};
constexpr WallCorner kWallCorners[10][6] = {
    {},
    {{0, 5, -40}, {0, 3, -56}, {0, 1, -72}, {0, -1, -88}, {0, -3, -104}, {0, -5, -120}},
    {{-5, 0, -120}, {-3, 0, -104}, {-1, 0, -88}, {1, 0, -72}, {3, 0, -56}, {5, 0, -40}},
    {{0, 5, -40}, {0, 3, -56}, {0, 1, -72}, {1, 0, -72}, {3, 0, -56}, {5, 0, -40}},
    {{-5, 0, -120}, {-3, 0, -104}, {-1, 0, -88}, {0, -1, -88}, {0, -3, -104}, {0, -5, -120}},
    {{0, 5, -40}, {0, 3, -56}, {0, 1, -72}, {1, 0, -72}, {3, 0, -56}, {5, 0, -40}},
    {{5, 10, 40}, {5, 8, 24}, {5, 6, 8}, {5, 4, -8}, {5, 2, -24}, {5, 0, -40}},
    {{0, 5, -40}, {2, 5, -24}, {4, 5, -8}, {6, 5, 8}, {8, 5, 24}, {10, 5, 40}},
    {{0, 5, -40}, {2, 5, -24}, {4, 5, -8}, {5, 4, -8}, {5, 2, -24}, {5, 0, -40}},
    {{5, 10, 40}, {5, 8, 24}, {5, 6, 8}, {6, 5, 8}, {8, 5, 24}, {10, 5, 40}},
};

int s_nWidth = 800, s_nHeight = 600;
int s_nOriginX, s_nOriginY;
int s_nScale = 256;

// The perspective divide, by table: the depth picks the scale.
int Reciprocal(int nIndex) {
    static int s_aTable[0x2000];
    static bool s_bMade;
    if (!s_bMade) {
        s_bMade = true;
        for (int i = -0x1000; i < 0x1000; i++) {
            int nDivisor = -1;
            if (i < 2999) {
                nDivisor = i < -0xbb6 ? -5999 : i - 3000;
            }
            s_aTable[i + 0x1000] = 0x2ee000 / nDivisor;
        }
    }
    return s_aTable[(uint32_t)nIndex & 0x1fff];
}

// The products wrap as the 32-bit ones of the original do.
int Mul(int a, int b) { return (int)((uint32_t)a * (uint32_t)b); }
int Add(int a, int b) { return (int)((uint32_t)a + (uint32_t)b); }

// A corner on the screen, its texel and its light.
struct Corner {
    int nX, nY, nU, nV;
    uint8_t nLight;
    uint16_t nTint;
};

Quad Join(const Corner& a, const Corner& b, const Corner& c, const Corner& d) {
    return {{a.nX, b.nX, c.nX, d.nX}, {a.nY, b.nY, c.nY, d.nY}, {a.nU, b.nU, c.nU, d.nU},
            {a.nV, b.nV, c.nV, d.nV}, {a.nLight, b.nLight, c.nLight, d.nLight},
            {a.nTint, b.nTint, c.nTint, d.nTint}};
}

// The power of two a cel's texture is rounded up to.
int Power(int n) {
    int nSize = 1;
    while (nSize < n) {
        nSize *= 2;
    }
    return nSize;
}

int Scaled(int n) { return Mul(n, s_nScale) / 256; }

// The quad of a sprite from (nX0, nY0) to (nX1, nY1), texel columns s0 to s1 and rows of the
// texture t0 (top) to t1. The cel stands at the bottom of a texture nTexHeight high; the picture
// holds its rows from the bottom up.
Quad SpriteQuad(int nX0, int nY0, int nX1, int nY1, int s0, int s1, int t0, int t1, int nTexHeight, bool bFlip) {
    int v0 = bFlip ? t0 - (nTexHeight - 1) : nTexHeight - t0;
    int v1 = bFlip ? t1 - (nTexHeight - 1) : nTexHeight - t1;
    return Join({nX0, nY1, s0, v1, 0}, {nX0, nY0, s0, v0, 0}, {nX1, nY1, s1, v1, 0}, {nX1, nY0, s1, v0, 0});
}

// A cel's quad at a screen position: nWide x nHigh is what is drawn of a texture nTexHeight high.
void Paletted(const Cel& tCel, int nX, int nY, int nWide, int nHigh, int s0, int s1, int t0, int t1, int nTexHeight,
              bool bScale, Quad* pOut) {
    int nOffsetX = tCel.nOffsetX;
    int nTop = tCel.nOffsetY - nHigh;
    if (bScale && s_nScale != 256) {
        nHigh = Scaled(nHigh);
        nWide = Scaled(nWide);
        nTop = Scaled(nTop);
        nOffsetX = Scaled(nOffsetX);
    }
    *pOut = SpriteQuad(nOffsetX + nX, nTop + nY, nOffsetX + nX + nWide, nTop + nY + nHigh, s0, s1, t0, t1, nTexHeight,
                       tCel.bFlip);
}

bool OnScreen(const Cel& tCel, int nX, int nY) {
    return tCel.nOffsetX + nX <= s_nWidth && -1 < tCel.nOffsetX + nX + tCel.nWidth && -1 < tCel.nOffsetY + nY &&
           tCel.nOffsetY + nY - tCel.nHeight < s_nHeight;
}

// The corner tests of the tile and ordered-sprite paths, in GL's y (from the bottom).
bool Inside(const Corner& c, float fMinX, float fMaxX) {
    float fY = (float)(s_nHeight - c.nY);
    return fMinX <= (float)c.nX && (float)c.nX < fMaxX && 47.0f <= fY && fY < (float)s_nHeight;
}

Corner At(int nX, int nY, int nBias, int nU, int nV) {
    Corner c = {0, 0, nU, nV, 0};
    Project(nX, nY, nBias, &c.nX, &c.nY);
    return c;
}

// The 3 x 5 grid of a 32 x 32 block, as the strips of ganWallStripIndices cut it.
void Grid(const D2GroundSubTileStrc* pSub, const Corner (&aGrid)[5][3], const BlockFn& fnQuad) {
    for (int nRow = 0; nRow < 4; nRow++) {
        for (int nColumn = 0; nColumn < 2; nColumn++) {
            fnQuad(pSub, Join(aGrid[nRow][nColumn], aGrid[nRow][nColumn + 1], aGrid[nRow + 1][nColumn],
                              aGrid[nRow + 1][nColumn + 1]));
        }
    }
}

// The panel bounds of the tile paths.
void Panel(int nScreenPanels, float* pfMinX, float* pfMaxX, int* pnOffsetX) {
    bool bSide = nScreenPanels == 1 || nScreenPanels == 2;
    *pnOffsetX = nScreenPanels == 1 ? -160 : nScreenPanels == 2 ? 160 : 0;
    *pfMinX = bSide ? 160.0f : 0.0f;
    *pfMaxX = (float)(bSide ? s_nWidth - 160 : s_nWidth);
}

// A sub-tile in 16.16.
int Fixed(int n) { return n * 0x10000; }

}  // namespace

void SetView(int nWidth, int nHeight) {
    s_nWidth = nWidth;
    s_nHeight = nHeight;
}

void SetOrigin(int nX, int nY) {
    s_nOriginX = nX;
    s_nOriginY = nY;
}

void Project(int nX, int nY, int nBias, int* pnX, int* pnY) {
    int nDeltaX = Mul(Add(nX, -s_nOriginX), 0x18) >> 16;
    int nDeltaY = Mul(Add(nY, -s_nOriginY), 0x18) >> 16;
    int nSum = Add(nDeltaY, nDeltaX);
    int nScale = Reciprocal((Add(Mul(nBias, 0x99800), Mul(nSum, 0x9c9b8)) >> 20) + 0x1000);
    *pnX = s_nWidth / 2 + (Mul(Mul(nDeltaY - nDeltaX, nScale), 0x2d4) >> 20);
    *pnY = s_nHeight / 2 - 0x20 + (Mul(Add(Mul(nBias, 0x109a08), Mul(nSum, -0x5a800)) >> 10, nScale) >> 20);
}

void ScalePosition(int nX, int nY, int* pnX, int* pnY, bool bOrder) {
    int nDeltaX = Mul(Add(nX, -s_nOriginX), 0x18) >> 16;
    int nDeltaY = Mul(Add(nY, -s_nOriginY), 0x18) >> 16;
    int nSum = Add(nDeltaY, nDeltaX);
    int nIndex = Mul(nSum, 0x9c9b8) >> 20;
    int nScale = Reciprocal(nIndex + 0x1000);
    *pnX = s_nWidth / 2 + (Mul(Mul(nDeltaY - nDeltaX, nScale), 0x2d4) >> 20);
    nDeltaX = Mul(nSum, -0x2d4) >> 1;
    nScale = Mul(nScale, nDeltaX) >> 20;
    *pnY = s_nHeight / 2 - 0x10 + nScale;
    s_nScale = nScale - (Mul(Add(nDeltaX, 0x37400), Reciprocal(nIndex + 0x1080)) >> 20);
    s_nScale = Mul(s_nScale, bOrder ? 0x4cc : 0x466) >> 10;
}

void SetDefaultScale() { s_nScale = 256; }

bool Image(const Cel& tCel, int nX, int nY, bool bScale, Quad* pOut) {
    if (!OnScreen(tCel, nX, nY)) {
        return false;
    }
    int nTexWidth = Power(tCel.nWidth), nTexHeight = Power(tCel.nHeight);
    Paletted(tCel, nX, nY, nTexWidth, nTexHeight, 0, nTexWidth, 0, nTexHeight, nTexHeight, bScale, pOut);
    return true;
}

bool CropImage(const Cel& tCel, int nX, int nY, int nSkipLines, int nDrawLines, bool bScale, Quad* pOut) {
    int nTexWidth = Power(tCel.nWidth), nTexHeight = Power(tCel.nHeight);
    int t0, t1 = nTexHeight;
    if (!nSkipLines) {
        t0 = nTexHeight - nDrawLines;
    } else {
        t0 = nTexHeight - (nDrawLines + nSkipLines);
        t1 = nTexHeight - nSkipLines;
        nY -= nSkipLines;
    }
    Paletted(tCel, nX, nY, nTexWidth, nDrawLines, 0, nTexWidth, t0, t1, nTexHeight, bScale, pOut);
    return true;
}

bool ClippedImage(const Cel& tCel, int nX, int nY, const int* pCrop, bool bScale, Quad* pOut) {
    const D2GfxTileRectStrc* pRect = (const D2GfxTileRectStrc*)pCrop;
    int nTexWidth = Power(tCel.nWidth), nTexHeight = Power(tCel.nHeight);
    int nClipLeft = -1 < pRect->nX0 ? pRect->nX0 : 0;
    int nClipRight = pRect->nX1 <= s_nWidth ? pRect->nX1 : s_nWidth;
    int nSpriteLeft = tCel.nOffsetX + nX;
    int nSpriteRight = nSpriteLeft + tCel.nWidth;
    if (nClipLeft > nClipRight || nSpriteLeft >= nClipRight || nClipLeft > nSpriteRight) {
        return false;
    }
    int nClipTop = pRect->nY0 + 2 < 0 ? 0 : pRect->nY0 + 2;
    int nClipBottom = pRect->nY1 <= s_nHeight ? pRect->nY1 : s_nHeight;
    int nSpriteTop = tCel.nOffsetY + nY;
    if (nClipTop > nClipBottom || nClipTop > nSpriteTop || nSpriteTop - tCel.nHeight > nClipBottom) {
        return false;
    }
    int nSkipLeft = nClipLeft - nSpriteLeft;
    if (!nSkipLeft || nClipLeft < nSpriteLeft) {
        nSkipLeft = 0;
    }
    int nWide = tCel.nWidth - nSkipLeft;
    if (nClipRight <= nSpriteRight) {
        nWide += nClipRight - nSpriteRight;
    }
    int nSkipTop = nClipBottom < nSpriteTop ? nSpriteTop - 1 - nClipBottom : 0;
    int nVisible = nSpriteTop - tCel.nHeight < nClipTop ? nSpriteTop + 1 - nClipTop : tCel.nHeight;
    int nHigh = nVisible - nSkipTop;
    int nRows = nHigh, t1 = nTexHeight;
    if (nSkipTop) {
        t1 = nTexHeight - nSkipTop;
        nY -= nSkipTop;
        nRows = nVisible;
    }
    int t0 = nTexHeight - nRows;
    int s0 = 0, s1 = nWide;
    if (nSkipLeft) {
        s0 = nSkipLeft;
        nX += nSkipLeft;
        s1 = nWide + nSkipLeft;
    }
    (void)nTexWidth;
    Paletted(tCel, nX, nY, nWide, nHigh, s0, s1, t0, t1, nTexHeight, bScale, pOut);
    return true;
}

bool Shadow(const Cel& tCel, int nX, int nY, bool bScale, Quad* pOut) {
    int nTexWidth = Power(tCel.nWidth), nTexHeight = Power(tCel.nHeight);
    int nHalf = nTexHeight >> 1;
    int nOffsetY = tCel.nOffsetY >> 1;
    int nPosY = nOffsetY - nHalf;
    int nPosX = nOffsetY + tCel.nOffsetX;
    int nWide = nTexWidth;
    if (bScale && s_nScale != 256) {
        nHalf = Scaled(nHalf);
        nPosY = Scaled(nPosY);
        nPosX = Scaled(nPosX);
        nWide = Scaled(nWide);
    }
    nPosX += nX;
    int nTop = nPosY + nY, nBottom = nPosY + nY + nHalf;
    int v0 = tCel.bFlip ? 1 - nTexHeight : nTexHeight;
    int v1 = tCel.bFlip ? 1 : 0;
    *pOut = Join({nPosX, nBottom, 0, v1, 0}, {nPosX - nHalf, nTop, 0, v0, 0}, {nWide + nPosX, nBottom, nTexWidth, v1, 0},
                 {nWide + nPosX - nHalf, nTop, nTexWidth, v0, 0});
    return true;
}

bool PerspectiveImage(const Cel& tCel, int nX, int nY, int nScreenMode, Quad* pOut) {
    int nTexWidth = Power(tCel.nWidth), nTexHeight = Power(tCel.nHeight);
    int nWorldY = tCel.nOffsetY * 0x1000 + tCel.nOffsetX * -0x800 + nY;
    int nWorldX = tCel.nOffsetX * 0x800 + nX + tCel.nOffsetY * 0x1000;
    int vTop = tCel.bFlip ? 1 - nTexHeight : nTexHeight;
    int vBottom = tCel.bFlip ? 1 : 0;
    Corner a[4];
    a[0] = At(nWorldX + nTexHeight * -0x1000, nWorldY + nTexHeight * -0x1000, 0, 0, vTop);
    a[1] = At(nWorldX, nWorldY, 0, 0, vBottom);
    nWorldY += nTexWidth * -0x800;
    nWorldX += nTexWidth * 0x800;
    a[2] = At(nWorldX, nWorldY, 0, nTexWidth, vBottom);
    a[3] = At(nWorldX + nTexHeight * -0x1000, nWorldY + nTexHeight * -0x1000, 0, nTexWidth, vTop);
    int nShift = nScreenMode == 2 ? 160 : nScreenMode == 1 ? -160 : 0;
    bool bSeen = false;
    for (Corner& c : a) {
        c.nX += nShift;
        float fY = (float)(s_nHeight - c.nY);
        bSeen |= 0.0f <= (float)c.nX && c.nX < s_nWidth && 0.0f <= fY && fY < (float)(s_nHeight - 0x2f);
    }
    if (!bSeen) {
        return false;
    }
    *pOut = Join(a[1], a[0], a[2], a[3]);
    return true;
}

void Floor(const D2GfxLightExStrc* pLight, bool bLowQuality, const QuadFn& fnQuad) {
    Corner a[6][6];
    for (int nRow = 0; nRow < 6; nRow++) {
        for (int nColumn = 0; nColumn < 6; nColumn++) {
            int nV = 1;
            if (nColumn) {
                nV = nColumn == 5 ? -1 : 0;
            }
            int nU;
            if (nRow == 5) {
                nU = nV + 1;
                nV--;
            } else {
                nU = nV;
                if (!nRow) {
                    nU = nV - 1;
                    nV++;
                }
            }
            const D2GfxLightExStrc& tLight = pLight[nRow * 6 + nColumn];
            a[nRow][nColumn] = {tLight.nX, tLight.nY, nU + 0x50 + (nColumn - nRow) * 16, (nRow + nColumn) * 8 + nV,
                                (uint8_t)tLight.sLight.nIntensity, Tint16(Tint((uint32_t)tLight.sLight))};
        }
    }
    if (bLowQuality) {
        fnQuad(Join(a[0][5], a[0][0], a[5][5], a[5][0]));
        return;
    }
    for (int nRow = 0; nRow < 5; nRow++) {
        for (int nColumn = 0; nColumn < 5; nColumn++) {
            fnQuad(Join(a[nRow][nColumn], a[nRow + 1][nColumn], a[nRow][nColumn + 1], a[nRow + 1][nColumn + 1]));
        }
    }
}

bool Wall(D2TileLibraryEntryStrc* pTile, int nX, int nY, const uint32_t* pColumns, int nScreenPanels,
          const BlockFn& fnQuad) {
    float fMinX, fMaxX;
    int nShift;
    Panel(nScreenPanels, &fMinX, &fMaxX, &nShift);
    uint32_t nDirection = pTile->nDirection;
    if (nDirection > 9) {
        return false;
    }
    bool bDrawn = false;
    for (int i = 0; i < pTile->nSubTiles; i++) {
        const D2GroundSubTileStrc* pSub = &pTile->pSubTiles[i];
        int nIndex = pSub->nOffsetY;
        uint32_t nColumn = (int)pSub->nOffsetX >> 5;
        if (nColumn > 4) {
            continue;
        }
        const WallCorner& tFrom = kWallCorners[nDirection][nColumn];
        const WallCorner& tTo = kWallCorners[nDirection][nColumn + 1];
        int nNextX = Fixed(tTo.nX) + nX * 0x2000;
        int nNextY = Fixed(tTo.nY) + nY * 0x2000;
        int nFromX = Fixed(tFrom.nX) + nX * 0x2000;
        int nFromY = Fixed(tFrom.nY) + nY * 0x2000;
        int nTo = tTo.nZ - nIndex;
        int nAt = tFrom.nZ - nIndex;
        Corner aEdge[4] = {At(nFromX, nFromY, nAt, 0, 0), At(nFromX, nFromY, nAt - 0x20, 0, 32),
                           At(nNextX, nNextY, nTo - 0x20, 32, 32), At(nNextX, nNextY, nTo, 32, 0)};
        if (!(Inside(aEdge[0], fMinX, fMaxX) || Inside(aEdge[1], fMinX, fMaxX) || Inside(aEdge[2], fMinX, fMaxX) ||
              Inside(aEdge[3], fMinX, fMaxX))) {
            continue;
        }
        uint8_t n0 = (uint8_t)pColumns[nColumn];
        uint8_t n2 = (uint8_t)pColumns[nColumn + 1];
        uint32_t c0 = pColumns[nColumn], c2 = pColumns[nColumn + 1];
        uint16_t h0 = Tint16(Tint(c0)), h2 = Tint16(Tint(c2));
        uint16_t h1 = Tint16(Tint(((c0 >> 8 & 255) + (c2 >> 8 & 255)) >> 1, ((c0 >> 16 & 255) + (c2 >> 16 & 255)) >> 1,
                                  ((c0 >> 24) + (c2 >> 24)) >> 1));
        Corner aGrid[5][3];
        for (int nRow = 0; nRow < 5; nRow++) {
            int nDrop = nRow * -8;
            aGrid[nRow][0] = At(nFromX, nFromY, nAt + nDrop, 0, nRow * 8);
            aGrid[nRow][1] = At((nNextX + nFromX) >> 1, (nNextY + nFromY) >> 1, ((nTo + nAt) >> 1) + nDrop, 16, nRow * 8);
            aGrid[nRow][2] = At(nNextX, nNextY, nTo + nDrop, 32, nRow * 8);
            aGrid[nRow][0].nLight = n0;
            aGrid[nRow][1].nLight = (uint8_t)((n0 + n2) >> 1);
            aGrid[nRow][2].nLight = n2;
            aGrid[nRow][0].nTint = h0;
            aGrid[nRow][1].nTint = h1;
            aGrid[nRow][2].nTint = h2;
            for (Corner& c : aGrid[nRow]) {
                c.nX += nShift;
            }
        }
        Grid(pSub, aGrid, fnQuad);
        bDrawn = true;
    }
    return bDrawn;
}

bool ShadowTile(D2TileLibraryEntryStrc* pTile, int nX, int nY, int nScreenPanels, const BlockFn& fnQuad) {
    float fMinX, fMaxX;
    int nShift;
    Panel(nScreenPanels, &fMinX, &fMaxX, &nShift);
    bool bDrawn = false;
    for (int i = 0; i < pTile->nSubTiles; i++) {
        const D2GroundSubTileStrc* pSub = &pTile->pSubTiles[i];
        int nBlockY = (pSub->nOffsetY + 0x60) >> 5;
        int nBlockX = (int)pSub->nOffsetX >> 5;
        int nAlong = (nBlockX * 2 + nBlockY * 4) * 0x8000;
        int nAcross = (nBlockY * 4 + nBlockX * -2) * 0x8000;
        int nWorldX = nX * 0x2000 - 0x38000 + nAlong;
        int nWorldY = nY * 0x2000 + 0x18000 + nAcross;
        Corner aEdge[4] = {At(nWorldX, nWorldY, 0, 0, 0),
                           At(nX * 0x2000 - 0x18000 + nAlong, nY * 0x2000 + 0x38000 + nAcross, 0, 0, 32),
                           At(nX * 0x2000 - 0x8000 + nAlong, nY * 0x2000 + 0x28000 + nAcross, 0, 32, 32),
                           At(nAlong + nX * 0x2000 - 0x28000, (nAcross | 0x8000) + nY * 0x2000, 0, 32, 0)};
        if (!(Inside(aEdge[0], fMinX, fMaxX) || Inside(aEdge[1], fMinX, fMaxX) || Inside(aEdge[2], fMinX, fMaxX) ||
              Inside(aEdge[3], fMinX, fMaxX))) {
            continue;
        }
        Corner aGrid[5][3];
        for (int nRow = 0; nRow < 5; nRow++) {
            for (int nColumn = 0; nColumn < 3; nColumn++) {
                aGrid[nRow][nColumn] = At(nWorldX + nColumn * 0x8000 + nRow * 0x8000,
                                          nWorldY - nColumn * 0x8000 + nRow * 0x8000, 0, nColumn * 16, nRow * 8);
                aGrid[nRow][nColumn].nX += nShift;
            }
        }
        Grid(pSub, aGrid, fnQuad);
        bDrawn = true;
    }
    return bDrawn;
}

}  // namespace D2WebGpu::Persp

#endif  // defined(__EMSCRIPTEN__)
