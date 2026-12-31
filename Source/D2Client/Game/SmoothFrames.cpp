// Extra frames between game ticks, for the display only. Retail draws once a tick, 25 times a
// second; D2_SMOOTH=1 draws again in between.
//
// An extra frame runs no game code (drawing does change state: tile fades, the automap flags,
// the cursor's animation, the screen shake's rolls on the player's seed). Instead, the tick's
// own draw is kept as the calls it made to the renderer, with their arguments copied, and an
// extra frame makes those calls again with some of them moved:
//   the ground and walls by what is left of the camera's last step,
//   each unit by that less what is left of its own,
//   the cursor by how far the mouse has gone since,
//   the panels not at all.
// A frame is at most one tick behind the game and never ahead of it. A unit that is new or has
// jumped is not interpolated; nor is anything when the camera has.
//
// With perspective on (retail's default in its hardware modes) a shift on the screen is wrong: the ground,
// walls and units are projected about the player's position. So the projections the tick asked
// the renderer for are kept too, with their world points, and an extra frame makes them again:
// the projection's origin moved back by what is left of its step, each unit's points by what is
// left of the unit's. The floor's light points and every sprite move by the difference of the
// two projections, a sprite is scaled as the projection says, and the walls, which the renderer
// projects itself, only need the origin. The origin is put back after each frame.
//
// A renderer may draw the extra frames itself (SmoothPresenter.h, fpKeepBegin; D2WebGpu does). The
// kept calls are then made once a tick, each for where the draw is and for where it was, and
// nothing here draws until the next tick. What the calls point to can then go away without
// harm, so a click or a packet does not stop the movement.
//
// D2_SMOOTH=check also draws each tick's kept calls unmoved over an emptied back buffer and counts
// the pixels that differ; while the camera moves it also draws them a whole step back and counts
// against the tick before's picture, next to the count between the two ticks: a moved frame that is
// right is much nearer.

#include "Source/D2Client/Game/SmoothFrames.h"

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <algorithm>
#include <chrono>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

#include "Source/D2Client/D2Client.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Client/D2GfxDataStrc.h"
#include "Source/D2Client/Engine/Cursor.h"
#include "Source/D2Client/Game/Draw.h"
#include "Source/D2Client/Game/Rendering.h"
#include "Source/D2Client/Unit/CUnit.h"
#include "Source/D2Client/Unit/Player.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2gfx/D2gfx.public.h"

// D2Uni's back buffer, for the check; its own header does not go with the game's.
extern BYTE* gpUniBackBuffer;
extern int gnUniBackBufferWidth, gnUniBackBufferHeight, gnUniBackBufferDepth;

#include "Source/Win32Posix/SmoothPresenter.h"
#if defined(__EMSCRIPTEN__)
#include "Source/D2Client/Game/TickPhase.h"
#include "Source/Win32Posix/WebArrivals.h"
#include "Source/Win32Posix/WebHost.h"
#include "Source/D2WebGpu/D2WebGpu.h"
#include <emscripten.h>
#endif

namespace D2Client::GAME::SmoothFrames {
namespace {

constexpr double kTickMs = 40.0;
constexpr double kMinFrameMs = 15.0;  // 60 a second and a little over
constexpr int kMaxStep = 64;          // pixels a tick: more is a jump, not a movement
constexpr int kMaxWorldStep = 3 << 16;  // the same for world positions, with perspective on
constexpr int kPointerMargin = 4096;    // the mouse can be anywhere on the screen by the next frame

// Forced is a test's: after each tick its four frames at once, a quarter of a step apart, whatever
// the clock says, and every draw of a unit and of the floor written to /shots/smooth.txt.
enum class Mode { Off, On, Check, Forced };
constexpr int kForcedFrames = 4;  // the tick's own and three between it and the next
constexpr int kHoldMs = 4000;     // D2_SMOOTH_HOLD=<tick>: each frame of one tick stays this long

struct Command {
    int nLayer;
    int nAnchor;      // perspective: the projection this draw's place came from, or -1
    int nScale;       // perspective: the one that set the sprite scale, or -1 for the default
    bool bWorldArgs;  // perspective: its x and y are a world position
    bool bFlat;       // made with perspective switched off for it, as the player is drawn
    std::function<void(int, int)> fnDraw;  // moved by this much
    // For the forced mode's log.
    const char* szKind = nullptr;  // null: not logged
    int nAtX = 0, nAtY = 0;        // where the tick drew it
    int nLogAnchor = -1;           // the floor with perspective on: its first light point
    uint32_t nTile = 0;            // the floor: which tile
};

// A projection the tick asked the renderer for (perspective only).
struct Projection {
    int nLayer;
    int nX, nY, nZ;  // the world point
    BOOL bOrder;
    bool bScaled;  // the kind that also sets the sprite scale
    int nOutX, nOutY;
};

// World positions with perspective on, else screen positions.
struct Unit {
    uint64_t nKey;
    int nX, nY;
    int nStepX, nStepY;  // since the tick before
    bool bScreen = false;  // a label or the weather: a screen position, whatever the camera does
    Win32Posix::Weather eWeather = Win32Posix::Weather::None;
};

constexpr uint64_t kLabelKey = 1ull << 63;  // a unit's label, beside the unit
constexpr uint64_t kWeatherKey = 1ull << 62;

struct State {
    std::vector<Command> aCommands;
    std::vector<Unit> aUnits;
    std::unordered_map<uint64_t, std::pair<int, int>> mapBefore;
    D2RendererFunctionsStrc* pReal = nullptr;  // while recording
    D2RendererFunctionsStrc tRecording = {};
    D2RendererFunctionsStrc* pDrawn = nullptr;  // the table the kept frame was drawn with
    int nLayer = kScreen;
    bool bSent = false;       // the renderer has it, and draws the frames between ticks
    bool bValid = false;      // the kept frame may be drawn
    bool bPresented = true;   // the kept frame has been on the screen
    bool bBefore = false;     // there is a tick before to move from
    int nCenterX = 0, nCenterY = 0;
    int aView[4] = {};
    int nStepX = 0, nStepY = 0;
    bool bJumped = true;
    int nMouseX = 0, nMouseY = 0;
    D2UnitStrc* pPlayer = nullptr;
    int nLevel = 0;
    double fTick = 0.0;     // when the kept frame's tick was
    double fPresent = 0.0;  // when a frame was last shown
    double fWake = 0.0;     // a server game's next tick, while the beat follows the server
    std::vector<int> aShown, aMoves;  // what that frame's draws were moved by (Moves)
    // perspective
    bool bPerspective = false;
    std::vector<Projection> aProjections;
    std::unordered_map<const void*, int> mapPoint;  // where a projection was written, within one tile
    int nAnchor = -1, nScale = -1;  // while recording
    int nOriginX = 0, nOriginY = 0;
    int nOriginStepX = 0, nOriginStepY = 0;
    double fLeft = 0.0;  // while drawing: how much of the step is still to go
    bool bFine = false;  // while sending: moves are in eighths of a pixel, not whole ones
    bool bOutdoors = false;
    int nPlaceX = 0, nPlaceY = 0;  // the world's place at the screen's (0, 0)
    int nShift = 0;                // the view's left edge: a panel moves the world's middle
    bool bEnded = false;  // the recorded tick ended its scene
    // the forced mode
    int nTick = 0;
    int nHold = 0;            // the tick to hold, 0 once held
    int nForced = -1;         // the frame being drawn, or -1
    FILE* pLog = nullptr;
    // check: the back buffer as the tick found it
    std::vector<BYTE> aFound;
    // for the log
    double fLogged = 0.0;
    double fSpent = 0.0;
    int nFrames = 0, nTicks = 0;
};

State s_t;

Mode GetMode() {
    static const Mode eMode = [] {
        const char* szValue = getenv("D2_SMOOTH");
        if (!szValue || !*szValue || !strcmp(szValue, "0")) {
            return Mode::Off;
        }
        if (!strcmp(szValue, "forced")) {
            return Mode::Forced;
        }
        return !strcmp(szValue, "check") ? Mode::Check : Mode::On;
    }();
    return eMode;
}

const Win32Posix::SmoothPresenter& Presenter() {
    return *Win32Posix::gpSmoothPresenter;
}

// Whether the renderer draws the frames between ticks itself, from what it is given once a tick. The
// check and the forced mode compare and log the frames drawn here.
bool RendererKeeps() {
    return GetMode() == Mode::On && Presenter().fpKeepBegin;
}

double Now() {
    return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

int LevelOfPlayer(D2UnitStrc* pPlayer) {
    D2RoomStrc* pRoom = pPlayer ? UNIT::CUnit::GetCurrentRoom() : nullptr;
    return pRoom ? (int)D2Common::DUNGEON::Dungeon::DrlgRoomGetLevelIdFromRoom(pRoom) : -1;
}

// ---- recording: each entry makes the real call and keeps it

template <class F>
void Keep(F&& fnDraw, bool bWorldArgs = false) {
    bool bFlat = s_t.bPerspective && !D2gfx::D2GFX::IsPerspectiveActive();
    s_t.aCommands.push_back({s_t.nLayer, s_t.nAnchor, s_t.nScale, bWorldArgs, bFlat, std::forward<F>(fnDraw)});
}

// What the last kept draw is and where it went, for the log.
void At(const char* szKind, int nX, int nY) {
    Command& tCommand = s_t.aCommands.back();
    tCommand.szKind = szKind;
    tCommand.nAtX = nX;
    tCommand.nAtY = nY;
}

const char* ImageKind(const D2GfxDataStrc* pData) {
    return pData->nOverlayId ? "overlay" : "image";
}

// ---- perspective

// What is left of a step.
int Part(double fLeft, int nStep) {
    return (int)lround(fLeft * nStep);
}

// The same projection again, for a frame with s_t.fLeft of the step to go. The origin has been
// moved already.
void Reproject(const Projection& t, int* pX, int* pY) {
    int nX = t.nX, nY = t.nY;
    if (t.nLayer >= 0) {
        const Unit& tUnit = s_t.aUnits[t.nLayer];
        nX -= Part(s_t.fLeft, tUnit.nStepX);
        nY -= Part(s_t.fLeft, tUnit.nStepY);
    }
    if (t.bScaled) {
        s_t.pDrawn->nfpPerspectiveScalePosition(nX, nY, t.nZ, pX, pY, t.bOrder);
    } else {
        s_t.pDrawn->nfpAdjustPerspectivePosition(nX, nY, t.nZ, pX, pY);
    }
}

// The same, not rounded.
void ReprojectFine(const Projection& t, double* pX, double* pY) {
    int nX = t.nX, nY = t.nY;
    if (t.nLayer >= 0) {
        const Unit& tUnit = s_t.aUnits[t.nLayer];
        nX -= Part(s_t.fLeft, tUnit.nStepX);
        nY -= Part(s_t.fLeft, tUnit.nStepY);
    }
    Presenter().fpProject(nX, nY, t.nZ, t.bScaled, pX, pY);
}

void __fastcall RecSetPerspectiveScale(int nCenterX, int nCenterY) {
    s_t.nOriginStepX = nCenterX - s_t.nOriginX;
    s_t.nOriginStepY = nCenterY - s_t.nOriginY;
    s_t.nOriginX = nCenterX;
    s_t.nOriginY = nCenterY;
    s_t.pReal->nfpSetPerspectiveScale(nCenterX, nCenterY);
}

void __fastcall RecAdjustPerspectivePosition(int nX, int nY, int nBias, int* pX, int* pY) {
    s_t.pReal->nfpAdjustPerspectivePosition(nX, nY, nBias, pX, pY);
    s_t.nAnchor = (int)s_t.aProjections.size();
    s_t.mapPoint[pX] = s_t.nAnchor;
    s_t.aProjections.push_back({s_t.nLayer, nX, nY, nBias, 0, false, *pX, *pY});
}

void __fastcall RecPerspectiveScalePosition(int nX, int nY, int nAngle, int* pX, int* pY, BOOL bOrder) {
    s_t.pReal->nfpPerspectiveScalePosition(nX, nY, nAngle, pX, pY, bOrder);
    s_t.nAnchor = s_t.nScale = (int)s_t.aProjections.size();
    s_t.aProjections.push_back({s_t.nLayer, nX, nY, nAngle, bOrder, true, *pX, *pY});
}

void __fastcall RecSetDefaultPerspectiveFactor() {
    s_t.nScale = -1;
    s_t.pReal->nfpSetDefaultPerspectiveFactor();
}

// A sprite's description, copied: the caller's is on its stack.
struct Sprite {
    D2GfxDataStrc tData;
    std::string sFile;
    bool bFile;

    explicit Sprite(const D2GfxDataStrc* pData) : tData(*pData), bFile(pData->szFilename != nullptr) {
        if (bFile) {
            sFile = pData->szFilename;
        }
    }
    D2GfxDataStrc Get() {
        D2GfxDataStrc tCopy = tData;  // the renderer writes into it
        tCopy.szFilename = bFile ? sFile.data() : nullptr;
        return tCopy;
    }
};

BOOL __fastcall RecBeginScene(BOOL bClear, BYTE nRed, BYTE nGreen, BYTE nBlue) {
    Keep([=](int, int) { s_t.pDrawn->nfpBeginScene(bClear, nRed, nGreen, nBlue); });
    return s_t.pReal->nfpBeginScene(bClear, nRed, nGreen, nBlue);
}

// The tick's own picture is not shown: the frame drawn from what was kept is, at once or at the
// next refresh.
BOOL __fastcall RecEndScene2() {
    s_t.bEnded = true;
    return 1;
}

void __fastcall RecUpdateScaleFactor(int nFactor) {
    Keep([=](int, int) { s_t.pDrawn->nfpUpdateScaleFactor(nFactor); });
    s_t.pReal->nfpUpdateScaleFactor(nFactor);
}

void __fastcall RecSetPalette(LPPALETTEENTRY pPalette) {
    std::vector<PALETTEENTRY> aCopy(pPalette, pPalette + 256);
    Keep([aCopy](int, int) mutable { s_t.pDrawn->nfpSetPalette(aCopy.data()); });
    s_t.pReal->nfpSetPalette(pPalette);
}

void __fastcall RecSetGlobalLight(int nRed, int nGreen, int nBlue) {
    Keep([=](int, int) { s_t.pDrawn->nfpSetGlobalLight(nRed, nGreen, nBlue); });
    s_t.pReal->nfpSetGlobalLight(nRed, nGreen, nBlue);
}

void __fastcall RecDrawGroundTile(D2TileLibraryEntryStrc* pTile, D2GfxLightExStrc* pLight, int nX, int nY, int nWorldX,
                                  int nWorldY, BYTE nAlpha, int nScreenPanels, void* pTileData) {
    // The light grid: 8 x 8 points, of which the perspective view uses 6 x 6 (dFloor.cpp).
    int nLights = 64;
    std::vector<D2GfxLightExStrc> aLight(pLight, pLight + nLights);
    // With perspective each of the light grid's points is a projection the tick made.
    std::vector<int> aPoint;
    if (s_t.bPerspective) {
        aPoint.assign(nLights, -1);
        for (int i = 0; i < nLights; i++) {
            auto it = s_t.mapPoint.find((const char*)&pLight[i] + offsetof(D2GfxLightExStrc, nX));
            if (it != s_t.mapPoint.end()) {
                aPoint[i] = it->second;
            }
        }
        s_t.mapPoint.clear();
        s_t.nAnchor = -1;
    }
    int nLogAnchor = aPoint.empty() ? -1 : aPoint[0];
    Keep([=](int dx, int dy) mutable {
        std::vector<D2GfxLightExStrc> aMoved = aLight;
        for (size_t i = 0; i < aMoved.size(); i++) {
            D2GfxLightExStrc& tLight = aMoved[i];
            int nMoveX = dx, nMoveY = dy;
            if (s_t.bFine && s_t.bPerspective) {
                // In eighths of a pixel: neighbouring tiles project the same point, and so still meet.
                double fX = tLight.nX, fY = tLight.nY;
                if (aPoint[i] >= 0) {
                    ReprojectFine(s_t.aProjections[aPoint[i]], &fX, &fY);
                }
                tLight.nX = (int)lround(fX * 8.0);
                tLight.nY = (int)lround(fY * 8.0);
                continue;
            }
            if (i < aPoint.size() && aPoint[i] >= 0) {
                const Projection& t = s_t.aProjections[aPoint[i]];
                int nNewX, nNewY;
                Reproject(t, &nNewX, &nNewY);
                nMoveX += nNewX - t.nOutX;
                nMoveY += nNewY - t.nOutY;
            }
            tLight.nX = (int)((uint32_t)tLight.nX + (uint32_t)nMoveX);
            tLight.nY = (int)((uint32_t)tLight.nY + (uint32_t)nMoveY);
        }
        s_t.pDrawn->nfpDrawGroundTile(pTile, aMoved.data(), nX + dx, nY + dy, nWorldX, nWorldY, nAlpha,
                                      nScreenPanels, pTileData);
    });
    At("floor", nX, nY);
    s_t.aCommands.back().nLogAnchor = nLogAnchor;
    s_t.aCommands.back().nTile = (uint32_t)nWorldX << 16 ^ (uint32_t)nWorldY;
    s_t.pReal->nfpDrawGroundTile(pTile, pLight, nX, nY, nWorldX, nWorldY, nAlpha, nScreenPanels, pTileData);
}

// The two entries with a table of 256 colours, which may be nothing.
struct Remap {
    BYTE aTable[256];
    bool bTable;
    explicit Remap(const BYTE* pTable) : bTable((uintptr_t)pTable > 0x1000) {
        if (bTable) {
            memcpy(aTable, pTable, sizeof(aTable));
        }
    }
    BYTE* Get(BYTE* pOriginal) { return bTable ? aTable : pOriginal; }
};

void __fastcall RecDrawPerspectiveImage(D2GfxDataStrc* pData, int nX, int nY, DWORD dwGamma, int nDrawMode,
                                        int nScreenMode, BYTE* pPalette) {
    Keep([tSprite = Sprite(pData), tRemap = Remap(pPalette), nX, nY, dwGamma, nDrawMode, nScreenMode,
          pPalette](int dx, int dy) mutable {
        D2GfxDataStrc tData = tSprite.Get();
        s_t.pDrawn->nfpDrawPerspectiveImage(&tData, nX + dx, nY + dy, dwGamma, nDrawMode, nScreenMode,
                                            tRemap.Get(pPalette));
    }, true);
    At(ImageKind(pData), nX, nY);
    s_t.pReal->nfpDrawPerspectiveImage(pData, nX, nY, dwGamma, nDrawMode, nScreenMode, pPalette);
}

BOOL __fastcall RecDrawImage(D2GfxDataStrc* pData, int nX, int nY, DWORD dwGamma, int nDrawMode, BYTE* pPalette) {
    Keep([tSprite = Sprite(pData), tRemap = Remap(pPalette), nX, nY, dwGamma, nDrawMode,
          pPalette](int dx, int dy) mutable {
        D2GfxDataStrc tData = tSprite.Get();
        s_t.pDrawn->nfpDrawImage(&tData, nX + dx, nY + dy, dwGamma, nDrawMode, tRemap.Get(pPalette));
    });
    At(ImageKind(pData), nX, nY);
    return s_t.pReal->nfpDrawImage(pData, nX, nY, dwGamma, nDrawMode, pPalette);
}

void __fastcall RecDrawShiftedImage(D2GfxDataStrc* pData, int nX, int nY, DWORD dwGamma, DRAWMODE eMode,
                                    GLOBALPALLETE eShift) {
    Keep([tSprite = Sprite(pData), nX, nY, dwGamma, eMode, eShift](int dx, int dy) mutable {
        D2GfxDataStrc tData = tSprite.Get();
        s_t.pDrawn->nfpDrawShiftedImage(&tData, nX + dx, nY + dy, dwGamma, eMode, eShift);
    });
    At(ImageKind(pData), nX, nY);
    s_t.pReal->nfpDrawShiftedImage(pData, nX, nY, dwGamma, eMode, eShift);
}

void __fastcall RecDrawVerticalCropImage(D2GfxDataStrc* pData, int nX, int nY, int nHide, int nShow, int nDrawMode) {
    Keep([tSprite = Sprite(pData), nX, nY, nHide, nShow, nDrawMode](int dx, int dy) mutable {
        D2GfxDataStrc tData = tSprite.Get();
        s_t.pDrawn->nfpDrawVerticalCropImage(&tData, nX + dx, nY + dy, nHide, nShow, nDrawMode);
    });
    At("crop", nX, nY);
    s_t.pReal->nfpDrawVerticalCropImage(pData, nX, nY, nHide, nShow, nDrawMode);
}

void __fastcall RecDrawShadow(D2GfxDataStrc* pData, int nX, int nY) {
    Keep([tSprite = Sprite(pData), nX, nY](int dx, int dy) mutable {
        D2GfxDataStrc tData = tSprite.Get();
        s_t.pDrawn->nfpDrawShadow(&tData, nX + dx, nY + dy);
    });
    At("shadow", nX, nY);
    s_t.pReal->nfpDrawShadow(pData, nX, nY);
}

void __fastcall RecDrawImageFast(D2GfxDataStrc* pData, int nX, int nY, BYTE nColor) {
    Keep([tSprite = Sprite(pData), nX, nY, nColor](int dx, int dy) mutable {
        D2GfxDataStrc tData = tSprite.Get();
        s_t.pDrawn->nfpDrawImageFast(&tData, nX + dx, nY + dy, nColor);
    });
    At("fast", nX, nY);
    s_t.pReal->nfpDrawImageFast(pData, nX, nY, nColor);
}

void __fastcall RecDrawClippedImage(D2GfxDataStrc* pData, int nX, int nY, void* pClip, int nDrawMode) {
    RECT tClip = {};
    bool bClip = pClip != nullptr;
    if (bClip) {
        memcpy(&tClip, pClip, sizeof(tClip));
    }
    Keep([tSprite = Sprite(pData), nX, nY, tClip, bClip, nDrawMode](int dx, int dy) mutable {
        D2GfxDataStrc tData = tSprite.Get();
        s_t.pDrawn->nfpDrawClippedImage(&tData, nX + dx, nY + dy, bClip ? &tClip : nullptr, nDrawMode);
    });
    At("clipped", nX, nY);
    s_t.pReal->nfpDrawClippedImage(pData, nX, nY, pClip, nDrawMode);
}

// The eight corner colours of a wall tile (Draw.cpp).
struct Corners {
    uint32_t aColor[8];
    bool bSet;
    explicit Corners(const D2GfxLightStrc* pLight) : bSet(pLight != nullptr) {
        if (bSet) {
            memcpy(aColor, pLight, sizeof(aColor));
        }
    }
    D2GfxLightStrc* Get() { return bSet ? (D2GfxLightStrc*)aColor : nullptr; }
};

BOOL __fastcall RecDrawWallTile(D2TileLibraryEntryStrc* pTile, int nX, int nY, D2GfxLightStrc* pLight, int nPanels) {
    Keep([pTile, nX, nY, tLight = Corners(pLight), nPanels](int dx, int dy) mutable {
        s_t.pDrawn->nfpDrawWallTile(pTile, nX + dx, nY + dy, tLight.Get(), nPanels);
    });
    return s_t.pReal->nfpDrawWallTile(pTile, nX, nY, pLight, nPanels);
}

BOOL __fastcall RecDrawTransWallTile(D2TileLibraryEntryStrc* pTile, int nX, int nY, D2GfxLightStrc* pLight,
                                     int nPanels, BYTE nAlpha) {
    Keep([pTile, nX, nY, tLight = Corners(pLight), nPanels, nAlpha](int dx, int dy) mutable {
        s_t.pDrawn->nfpDrawTransWallTile(pTile, nX + dx, nY + dy, tLight.Get(), nPanels, nAlpha);
    });
    return s_t.pReal->nfpDrawTransWallTile(pTile, nX, nY, pLight, nPanels, nAlpha);
}

BOOL __fastcall RecDrawShadowTile(D2TileLibraryEntryStrc* pTile, int nX, int nY, int nDrawMode, int nPanels) {
    Keep([=](int dx, int dy) { s_t.pDrawn->nfpDrawShadowTile(pTile, nX + dx, nY + dy, nDrawMode, nPanels); });
    return s_t.pReal->nfpDrawShadowTile(pTile, nX, nY, nDrawMode, nPanels);
}

RECT Moved(const RECT& tRect, int dx, int dy) {
    RECT tOut = tRect;
    tOut.left += dx;
    tOut.right += dx;
    tOut.top += dy;
    tOut.bottom += dy;
    return tOut;
}

#define D2_SMOOTH_REC_RECT(Name)                                                \
    void __fastcall Rec##Name(RECT* pRect, BYTE nColor) {                       \
        Keep([tRect = *pRect, nColor](int dx, int dy) {                         \
            RECT tMoved = Moved(tRect, dx, dy);                                 \
            s_t.pDrawn->nfp##Name(&tMoved, nColor);                             \
        });                                                                     \
        At("rect", pRect->left, pRect->top);                                    \
        s_t.pReal->nfp##Name(pRect, nColor);                                    \
    }
D2_SMOOTH_REC_RECT(DrawRect)
D2_SMOOTH_REC_RECT(DrawRectEx)
D2_SMOOTH_REC_RECT(DrawSolidRect)
#undef D2_SMOOTH_REC_RECT

void __fastcall RecDrawSolidSquare(POINT* pPoint, BYTE nSize, BYTE nColor) {
    Keep([tPoint = *pPoint, nSize, nColor](int dx, int dy) {
        POINT tMoved = {tPoint.x + dx, tPoint.y + dy};
        s_t.pDrawn->nfpDrawSolidSquare(&tMoved, nSize, nColor);
    });
    s_t.pReal->nfpDrawSolidSquare(pPoint, nSize, nColor);
}

void __fastcall RecDrawSolidRectEx(int nX0, int nY0, int nX1, int nY1, BYTE nColor, DRAWMODE eMode) {
    Keep([=](int dx, int dy) { s_t.pDrawn->nfpDrawSolidRectEx(nX0 + dx, nY0 + dy, nX1 + dx, nY1 + dy, nColor, eMode); });
    At("rect", nX0, nY0);
    s_t.pReal->nfpDrawSolidRectEx(nX0, nY0, nX1, nY1, nColor, eMode);
}

void __fastcall RecDrawSolidRectAlpha(int nX0, int nY0, int nX1, int nY1, DWORD dwColor, BYTE nAlpha) {
    Keep([=](int dx, int dy) { s_t.pDrawn->nfpDrawSolidRectAlpha(nX0 + dx, nY0 + dy, nX1 + dx, nY1 + dy, dwColor, nAlpha); });
    At("rect", nX0, nY0);
    s_t.pReal->nfpDrawSolidRectAlpha(nX0, nY0, nX1, nY1, dwColor, nAlpha);
}

void __fastcall RecDrawLine(int nX0, int nY0, int nX1, int nY1, BYTE nColor, BYTE nAlpha) {
    Keep([=](int dx, int dy) { s_t.pDrawn->nfpDrawLine(nX0 + dx, nY0 + dy, nX1 + dx, nY1 + dy, nColor, nAlpha); });
    s_t.pReal->nfpDrawLine(nX0, nY0, nX1, nY1, nColor, nAlpha);
}

void __fastcall RecClearScreen(BOOL bPartial) {
    Keep([=](int, int) { s_t.pDrawn->nfpClearScreen(bPartial); });
    s_t.pReal->nfpClearScreen(bPartial);
}

// The renderer's printf takes its arguments as a list, which is good for one reading.
void DrawFormatted(D2RendererFunctionsStrc* pTable, int nX, int nY, const char* szFormat, ...) {
    va_list tArgs;
    va_start(tArgs, szFormat);
    pTable->nfpDrawString(nX, nY, (char*)szFormat, tArgs);
    va_end(tArgs);
}

void __fastcall RecDrawString(int nX, int nY, char* szFormat, va_list tArgs) {
    char szText[1024];
    va_list tCopy;
    va_copy(tCopy, tArgs);
    vsnprintf(szText, sizeof(szText), szFormat, tCopy);
    va_end(tCopy);
    Keep([sText = std::string(szText), nX, nY](int dx, int dy) {
        DrawFormatted(s_t.pDrawn, nX + dx, nY + dy, "%s", sText.c_str());
    });
    At("string", nX, nY);
    s_t.pReal->nfpDrawString(nX, nY, szFormat, tArgs);
}

void __fastcall RecDebugFillBackBuffer(int nX, int nY) {
    Keep([=](int dx, int dy) { s_t.pDrawn->nfpDebugFillBackBuffer(nX + dx, nY + dy); });
    s_t.pReal->nfpDebugFillBackBuffer(nX, nY);
}

D2RendererFunctionsStrc RecordingTable(const D2RendererFunctionsStrc& tReal) {
    D2RendererFunctionsStrc t = tReal;
    t.nfpBeginScene = &RecBeginScene;
    t.fpEndScene2 = &RecEndScene2;
    t.nfpUpdateScaleFactor = &RecUpdateScaleFactor;
    t.nfpSetPalette = &RecSetPalette;
    t.nfpSetGlobalLight = &RecSetGlobalLight;
    t.nfpDrawGroundTile = &RecDrawGroundTile;
    t.nfpDrawPerspectiveImage = &RecDrawPerspectiveImage;
    t.nfpDrawImage = &RecDrawImage;
    t.nfpDrawShiftedImage = &RecDrawShiftedImage;
    t.nfpDrawVerticalCropImage = &RecDrawVerticalCropImage;
    t.nfpDrawShadow = &RecDrawShadow;
    t.nfpDrawImageFast = &RecDrawImageFast;
    t.nfpDrawClippedImage = &RecDrawClippedImage;
    t.nfpDrawWallTile = &RecDrawWallTile;
    t.nfpDrawTransWallTile = &RecDrawTransWallTile;
    t.nfpDrawShadowTile = &RecDrawShadowTile;
    t.nfpDrawRect = &RecDrawRect;
    t.nfpDrawRectEx = &RecDrawRectEx;
    t.nfpDrawSolidRect = &RecDrawSolidRect;
    t.nfpDrawSolidSquare = &RecDrawSolidSquare;
    t.nfpDrawSolidRectEx = &RecDrawSolidRectEx;
    t.nfpDrawSolidRectAlpha = &RecDrawSolidRectAlpha;
    t.nfpDrawLine = &RecDrawLine;
    t.nfpClearScreen = &RecClearScreen;
    t.nfpDrawString = &RecDrawString;
    t.nfpDebugFillBackBuffer = &RecDebugFillBackBuffer;
    if (s_t.bPerspective) {
        t.nfpSetPerspectiveScale = &RecSetPerspectiveScale;
        t.nfpAdjustPerspectivePosition = &RecAdjustPerspectivePosition;
        t.nfpPerspectiveScalePosition = &RecPerspectiveScalePosition;
        t.nfpSetDefaultPerspectiveFactor = &RecSetDefaultPerspectiveFactor;
    }
    return t;
}

// ---- drawing the kept frame again

// The forced mode's log: where this draw of a unit, or the floor, is in the frame being drawn.
//   T <tick> <jumped> <camera step x> <y>     U <tick> <type> <guid> <step x> <y>
//   D <tick> <frame> <type> <guid> <kind> <ordinal> <x> <y>    F <tick> <frame> <x> <y>
//   P <tick> <frame> <type> <guid> <x> <y>    the floor under the unit
void LogDraw(const Command& tCommand, int dx, int dy, std::unordered_map<std::string, int>& mapOrdinal) {
    int x = tCommand.nAtX + dx, y = tCommand.nAtY + dy;
    if (tCommand.nLayer == kWorld && !strcmp(tCommand.szKind, "floor")) {
        if (s_t.bPerspective) {
            if (tCommand.nLogAnchor < 0) {
                return;
            }
            Reproject(s_t.aProjections[tCommand.nLogAnchor], &x, &y);
        }
        // Every tile, by its place in the world.
        fprintf(s_t.pLog, "F %d %d %u %d %d\n", s_t.nTick, s_t.nForced, tCommand.nTile, x, y);
        return;
    }
    if (tCommand.nLayer < 0) {
        return;
    }
    if (s_t.bPerspective && tCommand.bWorldArgs && !tCommand.bFlat) {
        s_t.pDrawn->nfpAdjustPerspectivePosition(tCommand.nAtX + dx, tCommand.nAtY + dy, 0, &x, &y);
    }
    uint64_t nKey = s_t.aUnits[tCommand.nLayer].nKey;
    int nOrdinal = mapOrdinal[std::to_string(tCommand.nLayer) + tCommand.szKind]++;
    fprintf(s_t.pLog, "D %d %d %u %u %s %d %d %d\n", s_t.nTick, s_t.nForced, (unsigned)(nKey >> 32), (unsigned)nKey,
            tCommand.szKind, nOrdinal, x, y);
}

void LogFloorUnderUnits() {
    for (const Unit& tUnit : s_t.aUnits) {
        int x = Part(s_t.fLeft, s_t.nStepX), y = Part(s_t.fLeft, s_t.nStepY);
        if (s_t.bPerspective) {
            s_t.pDrawn->nfpAdjustPerspectivePosition(tUnit.nX, tUnit.nY, 0, &x, &y);
        }
        fprintf(s_t.pLog, "P %d %d %u %u %d %d\n", s_t.nTick, s_t.nForced, (unsigned)(tUnit.nKey >> 32),
                (unsigned)tUnit.nKey, x, y);
    }
}

// The frames drawn from here on have fLeft of the last step still to go (1: where the tick before had
// everything).
void SetLeft(double fLeft) {
    s_t.fLeft = fLeft;
    if (s_t.bPerspective) {
        s_t.pDrawn->nfpSetPerspectiveScale(s_t.nOriginX - Part(fLeft, s_t.nOriginStepX),
                                           s_t.nOriginY - Part(fLeft, s_t.nOriginStepY));
    }
}

// How much further right and down a kept draw goes than the tick had it: in whole pixels, or
// (s_t.bFine) in eighths of one. For the world's own places it is what its call takes.
struct Move {
    int nX = 0, nY = 0;
};

Move MoveOf(const Command& tCommand) {
    const Unit* pUnit = tCommand.nLayer >= 0 ? &s_t.aUnits[tCommand.nLayer] : nullptr;
    const double fLeft = s_t.fLeft;
    const int nUnit = s_t.bFine ? 8 : 1;
    if (pUnit && (pUnit->bScreen || (s_t.bPerspective && tCommand.bWorldArgs))) {
        return {-Part(fLeft, pUnit->nStepX) * nUnit, -Part(fLeft, pUnit->nStepY) * nUnit};
    }
    if (!s_t.bPerspective) {
        if (tCommand.nLayer != kWorld && !pUnit) {
            return {};
        }
        Move tMove = {Part(fLeft * nUnit, s_t.nStepX), Part(fLeft * nUnit, s_t.nStepY)};
        if (pUnit) {
            tMove.nX -= Part(fLeft * nUnit, pUnit->nStepX);
            tMove.nY -= Part(fLeft * nUnit, pUnit->nStepY);
        }
        return tMove;
    }
    if (tCommand.bWorldArgs || tCommand.nLayer == kScreen || tCommand.nLayer == kCursor || tCommand.nAnchor < 0) {
        return {};
    }
    // Off its projection by as much as the tick had it, so that what rounding did to the tick's own
    // place does not move it from one tick to the next.
    const Projection& t = s_t.aProjections[tCommand.nAnchor];
    if (s_t.bFine) {
        double fX, fY;
        ReprojectFine(t, &fX, &fY);
        return {(int)lround((fX - t.nOutX) * 8.0), (int)lround((fY - t.nOutY) * 8.0)};
    }
    int nX, nY;
    Reproject(t, &nX, &nY);
    return {nX - t.nOutX, nY - t.nOutY};
}

// A kept draw again, moved.
void DrawMoved(Command& tCommand, Move tMove) {
    if (s_t.bPerspective) {
        // The sprite scale the tick had at this call.
        if (tCommand.nScale >= 0) {
            int nX, nY;
            Reproject(s_t.aProjections[tCommand.nScale], &nX, &nY);
        } else {
            s_t.pDrawn->nfpSetDefaultPerspectiveFactor();
        }
    }
    if (tCommand.bFlat) {
        D2gfx::D2GFX::SetPerspectiveCapable(FALSE);
    }
    if (s_t.bFine) {
        // The whole pixels of the move are the draw's, the eighths left over the renderer's.
        Presenter().fpNudge(tMove.nX & 7, tMove.nY & 7);
        tMove = {tMove.nX >> 3, tMove.nY >> 3};
    }
    using Win32Posix::Weather;
    const Weather eWeather = tCommand.nLayer >= 0 ? s_t.aUnits[tCommand.nLayer].eWeather : Weather::None;
    if (eWeather != Weather::None) {
        TellWeather(eWeather);
    }
    tCommand.fnDraw(tMove.nX, tMove.nY);
    if (eWeather != Weather::None) {
        TellWeather(Weather::None);
    }
    if (tCommand.bFlat) {
        D2gfx::D2GFX::SetPerspectiveCapable(TRUE);
    }
}

// The game picks with these projections between ticks: leave them as the tick did.
void RestoreProjection() {
    if (s_t.bPerspective) {
        s_t.pDrawn->nfpSetPerspectiveScale(s_t.nOriginX, s_t.nOriginY);
        s_t.pDrawn->nfpSetDefaultPerspectiveFactor();
    }
}

// The page's atmosphere lays its mist on the ground by the camera's place (D2WebGpu.h), outdoors only:
// in pixels, or for the perspective view as a point on the ground, in the pixels that are across and
// twice down at the screen's middle.
void TellPlace(double fX, double fY, bool bPerspective, double fBeforeX, double fBeforeY) {
#if defined(__EMSCRIPTEN__)
    if (s_t.bOutdoors) {
        WebGpu_Place((int32_t)lround(fX * 8.0), (int32_t)lround(fY * 8.0), bPerspective ? 2 : 1, s_t.nShift,
                     (int32_t)lround(fBeforeX * 8.0), (int32_t)lround(fBeforeY * 8.0));
    }
#endif
}

struct Ground {
    double fX, fY;
};

// A world point (16.16) as such a place.
Ground OnGround(double fWorldX, double fWorldY) {
    constexpr double kGround = 24.0 / 65536.0 * 0.70710678;  // wgPerspective.cpp's diagonals
    return {(fWorldX - fWorldY) * kGround, (fWorldX + fWorldY) * kGround};
}

// The kept frame's, fLeft of the last step still to go.
void TellKeptPlace(double fLeft) {
    const bool b = s_t.bPerspective;
    const Ground tStep = b ? OnGround(s_t.nOriginStepX, s_t.nOriginStepY) : Ground{(double)s_t.nStepX, (double)s_t.nStepY};
    const Ground t = b ? OnGround(s_t.nOriginX, s_t.nOriginY) : Ground{(double)s_t.nPlaceX, (double)s_t.nPlaceY};
    const double fStep = s_t.bJumped ? 0.0 : 1.0;
    TellPlace(t.fX - fLeft * tStep.fX, t.fY - fLeft * tStep.fY, b, -fStep * tStep.fX, -fStep * tStep.fY);
}

// The kept frame, fLeft of the last step still to go.
void Draw(double fLeft, bool bMouse) {
    s_t.pDrawn = RENDERER_CurrentRenderedFunctions;
    SetLeft(s_t.bJumped ? 0.0 : fLeft);
    TellKeptPlace(s_t.fLeft);
    const Move tMouse = {bMouse ? D2Client::Cursor::GetMouseX() - s_t.nMouseX : 0,
                         bMouse ? D2Client::Cursor::GetMouseY() - s_t.nMouseY : 0};
    const bool bLog = s_t.pLog && s_t.nForced >= 0;
    std::unordered_map<std::string, int> mapOrdinal;
    if (bLog) {
        LogFloorUnderUnits();
    }
    for (Command& tCommand : s_t.aCommands) {
        const Move tMove = tCommand.nLayer == kCursor ? tMouse : MoveOf(tCommand);
        if (bLog && tCommand.szKind) {
            LogDraw(tCommand, tMove.nX, tMove.nY, mapOrdinal);
        }
        DrawMoved(tCommand, tMove);
    }
    RestoreProjection();
}

// How far a draw can be from where the tick has it, in pixels; a little more than that.
int MarginOf(const Command& tCommand) {
    int nFar = std::max(abs(s_t.nStepX), abs(s_t.nStepY));
    if (tCommand.nLayer >= 0) {
        const Unit& tUnit = s_t.aUnits[tCommand.nLayer];
        // A world position is in 65536ths of a square, 16 pixels wide and 8 high to either side.
        nFar += s_t.bPerspective && !tUnit.bScreen ? (abs(tUnit.nStepX) + abs(tUnit.nStepY)) >> 12
                                                   : std::max(abs(tUnit.nStepX), abs(tUnit.nStepY));
    }
    return 2 * nFar + 2;  // the perspective view brings the near closer
}

// The kept frame for a renderer that draws the frames between ticks itself: every draw where the tick
// has it, and what it is to come from to get there.
void Send() {
    using How = Win32Posix::SmoothPresenter::How;
    const Win32Posix::SmoothPresenter& tPresenter = Presenter();
    tPresenter.fpUnrecorded(true);
    s_t.pDrawn = RENDERER_CurrentRenderedFunctions;
    s_t.bFine = tPresenter.fpKeepBegin();
    tPresenter.fpBeginFine(s_t.bFine && s_t.bPerspective);
    SetLeft(0.0);
    for (Command& tCommand : s_t.aCommands) {
        const bool bPointer = tCommand.nLayer == kCursor;
        const Move tNow = MoveOf(tCommand);
        if (!bPointer && (s_t.bJumped || (tCommand.nLayer == kScreen && !tCommand.bWorldArgs))) {
            DrawMoved(tCommand, tNow);
            continue;
        }
        tPresenter.fpKeepDraw(bPointer ? kPointerMargin : MarginOf(tCommand));
        DrawMoved(tCommand, tNow);
        Move tBefore = tNow;
        if (!bPointer) {
            SetLeft(1.0);
            tBefore = MoveOf(tCommand);
            if (tPresenter.fpKeepAgain()) {
                DrawMoved(tCommand, tBefore);
            }
            SetLeft(0.0);
        }
        const int nEighths = s_t.bFine ? 1 : 8;
        const Unit* pUnit = tCommand.nLayer >= 0 ? &s_t.aUnits[tCommand.nLayer] : nullptr;
        const bool bLabel = pUnit && pUnit->bScreen && pUnit->eWeather == Win32Posix::Weather::None;
        tPresenter.fpKeepDrawn((tBefore.nX - tNow.nX) * nEighths, (tBefore.nY - tNow.nY) * nEighths,
                               bPointer ? How::Pointer : bLabel ? How::Whole : How::Any);
    }
    tPresenter.fpNudge(0, 0);
    tPresenter.fpBeginFine(false);
    const bool bFine = s_t.bFine;
    s_t.bFine = false;
    RestoreProjection();
    RENDERER_CurrentRenderedFunctions->fpEndScene1();
    TellKeptPlace(0.0);
    tPresenter.fpKeepEnd(Now() - s_t.fTick, bFine, s_t.nMouseX, s_t.nMouseY);
    tPresenter.fpUnrecorded(false);
}

// One extra frame on the screen. Returns when it was drawn, before it was presented.
double Present(double fLeft, bool bMouse) {
    Presenter().fpUnrecorded(true);
    Draw(fLeft, bMouse);
    RENDERER_CurrentRenderedFunctions->fpEndScene1();
    double fDrawn = Now();
    Presenter().fpPresentExtra();  // waits when the page is behind
    Presenter().fpUnrecorded(false);
    return fDrawn;
}

// The forced mode: the tick's frames at once, evenly spaced over the step.
void ShowForced() {
    if (!s_t.pLog) {
        s_t.pLog = fopen("/shots/smooth.txt", "w");
        const char* szHold = getenv("D2_SMOOTH_HOLD");
        s_t.nHold = szHold ? atoi(szHold) : 0;
    }
    bool bMoved = s_t.bPerspective ? s_t.nOriginStepX || s_t.nOriginStepY : s_t.nStepX || s_t.nStepY;
    bool bHold = s_t.nHold && s_t.nTick >= s_t.nHold && bMoved && !s_t.bJumped;
    if (s_t.pLog) {
        fprintf(s_t.pLog, "T %d %d %d %d\n", s_t.nTick, (int)s_t.bJumped, s_t.nStepX, s_t.nStepY);
        for (const Unit& tUnit : s_t.aUnits) {
            fprintf(s_t.pLog, "U %d %u %u %d %d\n", s_t.nTick, (unsigned)(tUnit.nKey >> 32), (unsigned)tUnit.nKey,
                    tUnit.nStepX, tUnit.nStepY);
        }
    }
    for (int i = 0; i < kForcedFrames; i++) {
        s_t.nForced = i;
        Present(1.0 - (double)i / kForcedFrames, false);
        s_t.nForced = -1;
        if (bHold) {
            fprintf(stderr, "smooth: held %d of tick %d\n", i, s_t.nTick);
            usleep(kHoldMs * 1000);
        }
    }
    if (bHold) {
        s_t.nHold = 0;
    }
    if (s_t.pLog) {
        fflush(s_t.pLog);
    }
    s_t.bPresented = true;
}

// Everything an extra frame moves the kept draws by. Two frames of one tick with the same of these
// are the same picture: what animates (the cursor, fades, the panels) does so in the tick's draw.
void Moves(double fLeft, std::vector<int>& aOut) {
    if (s_t.bJumped) {
        fLeft = 0.0;
    }
    aOut.clear();
    aOut.push_back(D2Client::Cursor::GetMouseX());
    aOut.push_back(D2Client::Cursor::GetMouseY());
    aOut.push_back(Part(fLeft, s_t.nStepX));
    aOut.push_back(Part(fLeft, s_t.nStepY));
    if (s_t.bPerspective) {
        aOut.push_back(Part(fLeft, s_t.nOriginStepX));
        aOut.push_back(Part(fLeft, s_t.nOriginStepY));
    }
    for (const Unit& tUnit : s_t.aUnits) {
        aOut.push_back(Part(fLeft, tUnit.nStepX));
        aOut.push_back(Part(fLeft, tUnit.nStepY));
    }
}

// Draws and shows the kept frame, unless it is on the screen already just as it would be drawn.
void Show() {
#if defined(__EMSCRIPTEN__)
    if (WebHost_PageHidden()) {
        return;  // it stays unshown, and so is drawn as soon as the tab is back
    }
#endif
    double fBegan = Now();
    double fLeft = 1.0 - (fBegan - s_t.fTick) / kTickMs;
    fLeft = fLeft < 0.0 ? 0.0 : fLeft > 1.0 ? 1.0 : fLeft;
    Moves(fLeft, s_t.aMoves);
    if (s_t.bPresented && s_t.aMoves == s_t.aShown) {
        return;
    }
    s_t.aShown.swap(s_t.aMoves);
    double fDrawn = Present(fLeft, true);
    s_t.bPresented = true;
    s_t.fPresent = fBegan;
    s_t.nFrames++;
    s_t.fSpent += fDrawn - fBegan;
    if (fBegan - s_t.fLogged >= 5000.0) {
        if (s_t.fLogged > 0.0) {
            fprintf(stderr, "smooth: %d frames and %d ticks in %.0f ms, %.2f ms to draw a frame, %zu calls\n",
                    s_t.nFrames, s_t.nTicks, fBegan - s_t.fLogged, s_t.fSpent / s_t.nFrames, s_t.aCommands.size());
        }
        s_t.fLogged = fBegan;
        s_t.fSpent = 0.0;
        s_t.nFrames = 0;
        s_t.nTicks = 0;
    }
}

// The picture drawn so far: D2Uni's back buffer.
void Grab(std::vector<BYTE>& aOut) {
    size_t nBytes = (size_t)gnUniBackBufferWidth * gnUniBackBufferHeight * (gnUniBackBufferDepth / 8);
    aOut.assign(gpUniBackBuffer, gpUniBackBuffer + nBytes);
}

// The kept frame drawn again over the buffer as the tick found it: the game does not draw every
// pixel every tick (the panel's top row keeps the frame before), so over an emptied buffer a
// correct redraw would differ there.
void Redraw(double fLeft, std::vector<BYTE>& aOut) {
    memcpy(gpUniBackBuffer, s_t.aFound.data(), s_t.aFound.size());
    Draw(fLeft, false);
    RENDERER_CurrentRenderedFunctions->fpEndScene1();
    Grab(aOut);
}

// Pixels of two pictures that differ.
size_t Differ(const std::vector<BYTE>& aOne, const std::vector<BYTE>& aOther, size_t nPixel) {
    size_t nDiffer = 0;
    for (size_t i = 0; i + nPixel <= aOne.size() && i + nPixel <= aOther.size(); i += nPixel) {
        nDiffer += memcmp(&aOne[i], &aOther[i], nPixel) != 0;
    }
    return nDiffer;
}

void Check() {
    if (!gpUniBackBuffer) {
        return;
    }
    static std::vector<BYTE> aTick, aAgain, aBefore;
    static int nChecked, nBad, nMoving;
    static uint64_t nBack, nBetween;
    size_t nPixel = gnUniBackBufferDepth / 8;
    Grab(aTick);
    Redraw(0.0, aAgain);
    size_t nDiffer = Differ(aTick, aAgain, nPixel);
    nChecked++;
    nBad += nDiffer != 0;
    if (nDiffer) {
        fprintf(stderr, "smooth check: tick frame %d, %zu pixels differ\n", nChecked, nDiffer);
        if (nPixel == 1) {
            // Where, and what each draw left there (palette indices).
            int nLeft = 1 << 30, nTop = 1 << 30, nRight = 0, nBottom = 0;
            std::string sBytes;
            for (size_t i = 0; i < aTick.size() && i < aAgain.size(); i++) {
                if (aTick[i] == aAgain[i]) {
                    continue;
                }
                int x = (int)(i % gnUniBackBufferWidth), y = (int)(i / gnUniBackBufferWidth);
                nLeft = x < nLeft ? x : nLeft;
                nRight = x > nRight ? x : nRight;
                nTop = y < nTop ? y : nTop;
                nBottom = y > nBottom ? y : nBottom;
                if (sBytes.size() < 120) {
                    sBytes += " " + std::to_string(x) + "," + std::to_string(y) + ":" + std::to_string(aTick[i]) +
                              ">" + std::to_string(aAgain[i]);
                }
            }
            fprintf(stderr, "smooth check: in %d,%d to %d,%d;%s\n", nLeft, nTop, nRight, nBottom, sBytes.c_str());
        }
    }
    bool bMoved = s_t.bPerspective ? s_t.nOriginStepX || s_t.nOriginStepY : s_t.nStepX || s_t.nStepY;
    if (!s_t.bJumped && bMoved && aBefore.size() == aTick.size()) {
        Redraw(1.0, aAgain);
        nBack += Differ(aBefore, aAgain, nPixel);        nBetween += Differ(aBefore, aTick, nPixel);
        nMoving++;
    }
    aBefore = aTick;
    if (nChecked % 100 == 0) {
        fprintf(stderr,
                "smooth check: %d frames of %d differ, perspective %d; camera moving %d: a whole step back %llu "
                "pixels from the tick before, the tick itself %llu\n",
                nBad, nChecked, (int)s_t.bPerspective, nMoving,
                (unsigned long long)(nMoving ? nBack / nMoving : 0),
                (unsigned long long)(nMoving ? nBetween / nMoving : 0));
    }
}

// With perspective a unit's draws need a projection to be moved by; one whose draw asks for none
// of its own (a label, overhead text) gets the unit's place.
int EnterUnit(int nUnit) {
    int nBefore = SetLayer(nUnit);
    if (s_t.bPerspective) {
        const Unit& tUnit = s_t.aUnits[nUnit];
        Projection t = {nUnit, tUnit.nX, tUnit.nY, 0, 0, false, 0, 0};
        s_t.pReal->nfpAdjustPerspectivePosition(t.nX, t.nY, 0, &t.nOutX, &t.nOutY);
        s_t.nAnchor = (int)s_t.aProjections.size();
        s_t.aProjections.push_back(t);
    }
    return nBefore;
}

}  // namespace

void Invalidate() {
    s_t.bSent = false;
    s_t.bValid = false;
    s_t.bBefore = false;
}

void Reset() {
    Invalidate();
}

void Stale() {
    s_t.bValid = false;
}

void Message(uint32_t uMsg) {
    // WM_SIZE, the keys (0x100 to 0x109), WM_COMMAND, the buttons and wheel (0x201 to 0x20e);
    // the mouse's movement (0x200) is not one.
    if (uMsg == 0x0005 || (uMsg >= 0x0100 && uMsg <= 0x0109) || uMsg == 0x0111 || (uMsg > 0x0200 && uMsg <= 0x020e)) {
        s_t.bValid = false;
    }
}

bool IsOn() {
    return GetMode() != Mode::Off && Win32Posix::gpSmoothPresenter;
}

bool KeepsEveryDraw() {
    return IsOn() && RendererKeeps();
}

void BeginTickFrame() {
    if (!IsOn()) {
        return;
    }
    s_t.bEnded = false;
    if (GetMode() == Mode::Check && gpUniBackBuffer) {
        Grab(s_t.aFound);
    }
    bool bPerspective = D2gfx::D2GFX::IsPerspectiveActive() != 0;
    if (bPerspective != s_t.bPerspective) {
        s_t.bPerspective = bPerspective;
        s_t.bBefore = false;  // the positions kept are of the other kind
    }
    s_t.aCommands.clear();
    s_t.aProjections.clear();
    s_t.mapPoint.clear();
    s_t.nAnchor = -1;
    s_t.nScale = -1;
    s_t.mapBefore.clear();
    if (s_t.bBefore) {
        for (const Unit& tUnit : s_t.aUnits) {
            s_t.mapBefore[tUnit.nKey] = {tUnit.nX, tUnit.nY};
        }
    }
    s_t.aUnits.clear();
    s_t.nLayer = kScreen;
    s_t.bValid = false;
    s_t.bJumped = true;
    s_t.pReal = RENDERER_CurrentRenderedFunctions;
    s_t.tRecording = RecordingTable(*s_t.pReal);
    RENDERER_CurrentRenderedFunctions = &s_t.tRecording;
    // Checked and forced frames stand beside the tick's own picture, which is then wanted.
    if (GetMode() == Mode::On && Presenter().fpTick) {
        Presenter().fpTick(true);
    }
}

void EndTickFrame() {
    if (!s_t.pReal) {
        return;
    }
    RENDERER_CurrentRenderedFunctions = s_t.pReal;
    s_t.pReal = nullptr;
    if (GetMode() == Mode::On && Presenter().fpTick) {
        Presenter().fpTick(false);
    }

    double fNow = Now();
    // Ticks come every 40 ms, seen a few late: keep their own beat.
    double fDue = s_t.fTick + kTickMs;
    s_t.fTick = fNow - fDue < 10.0 && fNow - fDue > -10.0 ? fDue : fNow;
    s_t.nMouseX = D2Client::Cursor::GetMouseX();
    s_t.nMouseY = D2Client::Cursor::GetMouseY();
    s_t.pPlayer = UNIT::Player::GetPlayerUnitUI();
    s_t.nLevel = LevelOfPlayer(s_t.pPlayer);
    s_t.nTicks++;
    s_t.nTick++;
    // The tick's own picture, for the script's shot and a lockstep run's record: what presenting
    // it would have taken, before anything draws over it.
    if (s_t.bEnded) {
        Presenter().fpRecordTick();
    }
    if (s_t.aCommands.empty()) {
        s_t.bBefore = false;
        return;
    }
    s_t.bValid = true;
    s_t.bBefore = true;
    if (GetMode() == Mode::Check) {
        Presenter().fpUnrecorded(true);
        Check();
        Presenter().fpUnrecorded(false);
    }
    if (GetMode() == Mode::Forced) {
        ShowForced();
        return;
    }
    s_t.bSent = RendererKeeps();
    if (s_t.bSent) {
        Send();
        return;
    }
    bool bOwed = !s_t.bPresented;  // the tick before was never shown
    s_t.bPresented = false;
    if (bOwed || (Presenter().fpReady() && fNow - s_t.fPresent >= kMinFrameMs)) {
        Show();
    }
}

// The end of a wait of nMs: sooner when a server game's next tick is due sooner, which a whole
// wait would run late, and what the server sent wait that much longer.
static double EndOfWait(uint32_t nMs) {
    const double fNow = Now();
    return s_t.fWake > fNow && s_t.fWake < fNow + nMs ? s_t.fWake : fNow + nMs;
}

// The renderer has the frame, whatever has come of it here since: it only wants the mouse. A key, a
// button or the mouse's next move ends the wait.
static void IdleSent(uint32_t nMs) {
    const double fEnd = EndOfWait(nMs);
    MSG tMessage;
    do {
        Presenter().fpMouse(D2Client::Cursor::GetMouseX(), D2Client::Cursor::GetMouseY());
        usleep(1000);
    } while (Now() < fEnd && !PeekMessageA(&tMessage, nullptr, 0, 0, 0));
}

#if defined(__EMSCRIPTEN__)
int FollowServer(uint32_t dwBeat) {
    static TickPhase s_tPhase;
    static uint32_t s_uSeen;
    if (!IsOn()) {
        return 0;
    }
    const double fNow = emscripten_get_now();
    // No tick for seconds: another game, perhaps, whose server has a beat of its own or is none.
    static double s_fLast;
    if (fNow - s_fLast > 3000.0) {
        s_tPhase.Clear();
        s_uSeen = Win32PosixBsd::WebArrivalCount();
    }
    s_fLast = fNow;
    const int nLate = (int)(GetTickCount() - dwBeat);
    const uint32_t nCount = Win32PosixBsd::WebArrivalCount();
    if (nCount - s_uSeen > 64) {
        s_uSeen = nCount - 64;
    }
    for (; s_uSeen != nCount; s_uSeen++) {
        const double fAge = fNow - Win32PosixBsd::WebArrivalAt(s_uSeen);
        if (fAge < 200.0) {  // older is from before a level's loading
            s_tPhase.Add(nLate - fAge);
        }
    }
    const int nStep = s_tPhase.Step(std::max(nLate, 0));
    s_t.fTick += nStep;  // the beat the movement between ticks goes by (EndTickFrame)
    // A millisecond past due: GetTickCount counts whole ones.
    s_t.fWake = s_tPhase.IsLocked() ? Now() + kTickMs + nStep - nLate + 1.0 : 0.0;
    return nStep;
}
#endif

bool Idle(uint32_t nMs) {
    if (s_t.bSent) {
        IdleSent(nMs);
        return true;
    }
    if (!s_t.bValid) {
        return false;
    }
    D2UnitStrc* pPlayer = UNIT::Player::GetPlayerUnitUI();
    if (pPlayer != s_t.pPlayer || LevelOfPlayer(pPlayer) != s_t.nLevel) {
        Invalidate();
        return false;
    }
    double fEnd = EndOfWait(nMs);
    for (;;) {
        double fNow = Now();
        if (GetMode() != Mode::Forced && fNow - s_t.fPresent >= kMinFrameMs && Presenter().fpReady()) {
            Show();
            fNow = Now();
        }
        if (fNow >= fEnd) {
            return true;
        }
        usleep(1000);
    }
}

void Camera(int32_t nCenterX, int32_t nCenterY, int32_t nLeft, int32_t nTop, int32_t nRight, int32_t nBottom) {
    int nLevel = LevelOfPlayer(UNIT::Player::GetPlayerUnitUI());
    D2LevelsTxt* pLevel = nLevel > 0 ? D2Common::DATATBLS::LvlTbls::LevelsGetLine((eD2LevelId)nLevel) : nullptr;
    s_t.bOutdoors = pLevel && !pLevel->IsInside;
    s_t.nPlaceX = nCenterX - nLeft;
    s_t.nPlaceY = nCenterY - nTop;
    s_t.nShift = nLeft;
    if (!s_t.pReal) {
        // No frames between: the tick's own is shown. The perspective view looks at the player.
        D2UnitStrc* pPlayer = UNIT::Player::GetPlayerUnitUI();
        if (D2gfx::D2GFX::IsPerspectiveActive() && pPlayer) {
            const Ground t = OnGround(D2Common::Units::GetPrecisionX(pPlayer), D2Common::Units::GetPrecisionY(pPlayer));
            TellPlace(t.fX, t.fY, true, 0.0, 0.0);
        } else {
            TellPlace(s_t.nPlaceX, s_t.nPlaceY, false, 0.0, 0.0);
        }
        return;
    }
    int aView[4] = {nLeft, nTop, nRight, nBottom};
    s_t.nStepX = nCenterX - s_t.nCenterX;
    s_t.nStepY = nCenterY - s_t.nCenterY;
    s_t.bJumped = !s_t.bBefore || memcmp(aView, s_t.aView, sizeof(aView)) != 0 || abs(s_t.nStepX) > kMaxStep ||
                  abs(s_t.nStepY) > kMaxStep;
    s_t.nCenterX = nCenterX;
    s_t.nCenterY = nCenterY;
    memcpy(s_t.aView, aView, sizeof(aView));
}

void WorldBegins() {
#if defined(__EMSCRIPTEN__)
    WebGpu_WorldBegins();
    if (s_t.pReal) {
        Keep([](int, int) { WebGpu_WorldBegins(); });
    }
#endif
}

void WorldDrawn() {
#if defined(__EMSCRIPTEN__)
    auto Told = [](int, int) {
        WebHost_WorldDrawn();
        WebGpu_WorldDrawn();
    };
    Told(0, 0);
    if (s_t.pReal) {
        Keep(Told);
    }
#endif
}

int SetLayer(int nLayer) {
    int nBefore = s_t.nLayer;
    s_t.nLayer = nLayer;
    s_t.nAnchor = -1;  // a projection places only what its own layer draws after it
    return nBefore;
}

int SetUnitLayer(D2UnitStrc* pUnit) {
    if (!s_t.pReal || !pUnit) {
        return SetLayer(s_t.nLayer);
    }
    uint64_t nKey = (uint64_t)pUnit->eUnitType << 32 | pUnit->nUnitGUID;
    for (size_t i = 0; i < s_t.aUnits.size(); i++) {
        if (s_t.aUnits[i].nKey == nKey) {
            return EnterUnit((int)i);
        }
    }
    bool bPerspective = s_t.bPerspective;
    Unit tUnit = {nKey, bPerspective ? D2Common::Units::GetPrecisionX(pUnit) : D2Common::Units::GetScreenX(pUnit),
                  bPerspective ? D2Common::Units::GetPrecisionY(pUnit) : D2Common::Units::GetScreenY(pUnit), 0, 0};
    int nMax = bPerspective ? kMaxWorldStep : kMaxStep;
    auto it = s_t.mapBefore.find(nKey);
    if (it != s_t.mapBefore.end()) {
        int nStepX = tUnit.nX - it->second.first;
        int nStepY = tUnit.nY - it->second.second;
        if (abs(nStepX) <= nMax && abs(nStepY) <= nMax) {
            tUnit.nStepX = nStepX;
            tUnit.nStepY = nStepY;
        }
    }
    s_t.aUnits.push_back(tUnit);
    return EnterUnit((int)s_t.aUnits.size() - 1);
}

int SetLabelLayer(D2UnitStrc* pUnit, int nX, int nY) {
    if (!s_t.pReal || !pUnit) {
        return SetLayer(s_t.nLayer);
    }
    uint64_t nKey = kLabelKey | (uint64_t)pUnit->eUnitType << 32 | pUnit->nUnitGUID;
    Unit tLabel = {nKey, nX, nY, 0, 0, true};
    auto it = s_t.mapBefore.find(nKey);
    if (it != s_t.mapBefore.end() && abs(nX - it->second.first) <= kMaxStep && abs(nY - it->second.second) <= kMaxStep) {
        tLabel.nStepX = nX - it->second.first;
        tLabel.nStepY = nY - it->second.second;
    }
    s_t.aUnits.push_back(tLabel);
    return SetLayer((int)s_t.aUnits.size() - 1);
}

int SetWeatherLayer(Win32Posix::Weather eWeather, int nIndex, int nStepX, int nStepY) {
    if (!s_t.pReal) {
        return SetLayer(s_t.nLayer);
    }
    s_t.aUnits.push_back({kWeatherKey | (uint64_t)nIndex, 0, 0, nStepX, nStepY, true, eWeather});
    return SetLayer((int)s_t.aUnits.size() - 1);
}

void TellWeather(Win32Posix::Weather eWeather) {
    if (Win32Posix::gpSmoothPresenter && Win32Posix::gpSmoothPresenter->fpWeather) {
        Win32Posix::gpSmoothPresenter->fpWeather(eWeather);
    }
}

}  // namespace D2Client::GAME::SmoothFrames

