// The perspective view: what a sprite, tile or light becomes on the tilted ground. Integer arithmetic throughout.
#pragma once

#if defined(__EMSCRIPTEN__)

#include <stdint.h>

#include <functional>

struct D2TileLibraryEntryStrc;
struct D2GroundSubTileStrc;
struct D2GfxLightExStrc;

namespace D2WebGpu::Persp {

// Four corners as a triangle strip (triangles A B C and B C D), in screen pixels, with the
// picture's texel and the light's intensity at each.
struct Quad {
    int nX[4], nY[4];
    int nU[4], nV[4];
    uint8_t aLight[4];
    uint16_t aTint[4];  // the light's colour (wgStream.h, Tint16)
};

// The view's size, the point it looks at, and the scale of the unit being drawn (256: none).
void SetView(int nWidth, int nHeight);
void SetOrigin(int nX, int nY);
void Project(int nX, int nY, int nBias, int* pnX, int* pnY);
void ScalePosition(int nX, int nY, int* pnX, int* pnY, bool bOrder);
void SetDefaultScale();
// Finer than a pixel, for the frames between ticks: the corners come out, and a floor's light
// points go in, in eighths. Off, everything is whole pixels, rounded as the game rounds it.
void SetFine(bool bOn);
int Unit();  // corners' units to a pixel: 1 or 8
void ProjectFine(int nX, int nY, int nBias, double* pX, double* pY);
void ScalePositionFine(int nX, int nY, int nBias, double* pX, double* pY);

// A kept frame's draw (wgTable.cpp) is worked out twice, where it is and where it was a tick ago,
// and the page draws it anywhere between. Both have to come to the same quads: what the first
// leaves out as off the screen is written down, and the second goes by that.
enum class Pose { None, Now, Before };
// nMargin: how far, in pixels, the draw may be from where it is now; what comes no nearer than that
// to the screen is left out.
void SetPose(Pose ePose, int nMargin);
Pose GetPose();
int Margin();
// Whether to leave a draw out, by the test bOut made with Margin().
bool Cull(bool bOut);

struct Cel {
    int nWidth, nHeight, nOffsetX, nOffsetY;
    bool bFlip;
};

bool Image(const Cel& tCel, int nX, int nY, bool bScale, Quad* pOut);
bool CropImage(const Cel& tCel, int nX, int nY, int nSkipLines, int nDrawLines, bool bScale, Quad* pOut);
bool ClippedImage(const Cel& tCel, int nX, int nY, const int* pCrop, bool bScale, Quad* pOut);
bool Shadow(const Cel& tCel, int nX, int nY, bool bScale, Quad* pOut);
bool PerspectiveImage(const Cel& tCel, int nWorldX, int nWorldY, int nScreenMode, Quad* pOut);

typedef std::function<void(const Quad&)> QuadFn;
typedef std::function<void(const D2GroundSubTileStrc*, const Quad&)> BlockFn;

// The floor's grid: the picture is the 160 x 80 image of the tile's blocks.
void Floor(const D2GfxLightExStrc* pLight, bool bLowQuality, const QuadFn& fnQuad);
// The blocks of a wall or roof (pColumns: the light of each column) and of a shadow (null).
bool Wall(D2TileLibraryEntryStrc* pTile, int nX, int nY, const uint32_t* pColumns, int nScreenPanels,
          const BlockFn& fnQuad);
bool ShadowTile(D2TileLibraryEntryStrc* pTile, int nX, int nY, int nScreenPanels, const BlockFn& fnQuad);

}  // namespace D2WebGpu::Persp

#endif
