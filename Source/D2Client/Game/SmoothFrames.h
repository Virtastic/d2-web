// Extra frames between game ticks, for the display only (D2_SMOOTH=1): see SmoothFrames.cpp.
#pragma once

#include "Source/D2Headers/d2_platform.h"
#include "Source/Win32Posix/SmoothPresenter.h"

#include <stdint.h>

struct D2UnitStrc;

namespace D2Client::GAME::SmoothFrames {

// What a draw belongs to, which says how it moves in an extra frame. Units are 0 and up.
constexpr int kScreen = -1;  // the panels: they stay
constexpr int kWorld = -2;   // the ground and walls: they move with the camera
constexpr int kCursor = -3;  // follows the mouse

// Whether frames are drawn between ticks at all.
bool IsOn();
// Whether a draw that no tick came before (the game is behind, or paused) goes the way a tick's does,
// with nothing in it moving: a renderer that keeps the frame draws the light and the shadows of no other.
bool KeepsEveryDraw();
// Around the one draw of a game tick: everything it sends the renderer is kept.
void BeginTickFrame();
void EndTickFrame();
// The kept frame may no longer be drawn: something it points to can go away.
void Invalidate();
// Nor does the next tick move on from it: the places on the screen are of another width.
void Reset();
// The same, but the next tick may still move on from it. Before a packet is handled or the
// client's tick runs: both free rooms, tiles and units, and a loop that is late draws nothing
// after them.
void Stale();
// Every message the game's loop takes: a key or a button can free what the kept frame draws.
void Message(uint32_t uMsg);
#if defined(__EMSCRIPTEN__)
// Once a tick of a game on a server, of which dwBeat (GetTickCount) is the time it was due: what to
// add to it, so that the ticks come just after the server's messages (TickPhase.h).
int FollowServer(uint32_t dwBeat);
#endif
// Takes the place of the loop's Sleep(nMs): the same time passes, with frames drawn in it.
// False when there is nothing to draw; the caller then sleeps as before.
bool Idle(uint32_t nMs);

void Camera(int32_t nCenterX, int32_t nCenterY, int32_t nLeft, int32_t nTop, int32_t nRight, int32_t nBottom);
int SetLayer(int nLayer);  // returns the layer before
int SetUnitLayer(D2UnitStrc* pUnit);
// A label placed on the screen for a unit (ground item names): it is kept inside the screen and
// off other labels, so it moves by its own place, not with the camera.
int SetLabelLayer(D2UnitStrc* pUnit, int nX, int nY);
// A drop of rain or a flake of snow, which came this far since the tick before, the camera's own
// movement in it.
int SetWeatherLayer(Win32Posix::Weather eWeather, int nIndex, int nStepX, int nStepY);
// Told to the renderer: the lines that follow are this, until told None.
void TellWeather(Win32Posix::Weather eWeather);
// The world is drawn and the panels follow: told to the page, in this frame and in the extra ones.
void WorldDrawn();
// The world's first draw is next: the same for D2WebGpu, which places the world in perspective
// between the two.
void WorldBegins();

struct LayerScope {
    int nBefore;
    explicit LayerScope(int nLayer) : nBefore(SetLayer(nLayer)) {}
    ~LayerScope() { SetLayer(nBefore); }
};

struct UnitScope {
    int nBefore;
    explicit UnitScope(D2UnitStrc* pUnit) : nBefore(SetUnitLayer(pUnit)) {}
    ~UnitScope() { SetLayer(nBefore); }
};

struct LabelScope {
    int nBefore;
    LabelScope(D2UnitStrc* pUnit, int nX, int nY) : nBefore(SetLabelLayer(pUnit, nX, nY)) {}
    ~LabelScope() { SetLayer(nBefore); }
};

struct WeatherScope {
    int nBefore;
    WeatherScope(Win32Posix::Weather eWeather, int nIndex, int nStepX, int nStepY)
        : nBefore(SetWeatherLayer(eWeather, nIndex, nStepX, nStepY)) {
        TellWeather(eWeather);
    }
    ~WeatherScope() {
        TellWeather(Win32Posix::Weather::None);
        SetLayer(nBefore);
    }
};

}  // namespace D2Client::GAME::SmoothFrames

