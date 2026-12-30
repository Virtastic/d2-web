// What a renderer that presents frames gives the drawing of frames between game ticks
// (D2Client/Game/SmoothFrames.cpp). A renderer sets gpSmoothPresenter when it starts; with none,
// there are no extra frames.
#pragma once

namespace Win32Posix {

enum class Weather { None, Rain, Snow };

struct SmoothPresenter {
    // Whether the page is ready: a frame presented now would not wait.
    bool (*fpReady)();
    // A tick's own picture is drawn: take its shot and its lockstep record, as presenting it
    // would, without showing it.
    void (*fpRecordTick)();
    // While on, what is drawn is in no record.
    void (*fpUnrecorded)(bool bOn);
    // Show what is drawn, with no shot and no record.
    void (*fpPresentExtra)();

    // The rest a renderer may leave out.

    // A tick's own picture begins or ends. A renderer that has no use for it (no shot, check or
    // record) draws nothing in between; its calls answer as ever.
    void (*fpTick)(bool bBegins) = nullptr;

    // A renderer that keeps a tick's frame itself, and draws it at each refresh of the display with
    // everything on its way from where it was a tick ago to where it is. It is given the frame
    // once, each draw where it is and where it was, and none of the above presents a frame then.

    // The frame begins. Whether the renderer wants places finer than a pixel.
    bool (*fpKeepBegin)() = nullptr;
    // From here to the off, a floor's light points are in eighths of a pixel.
    void (*fpBeginFine)(bool bOn) = nullptr;
    // What the draws that follow stand further right and down, 0 to 7 eighths of a pixel.
    void (*fpNudge)(int nX, int nY) = nullptr;
    // nfpAdjustPerspectivePosition and nfpPerspectiveScalePosition without the rounding.
    void (*fpProject)(int nX, int nY, int nBias, bool bScaled, double* pX, double* pY) = nullptr;
    // The draws that follow move, by at most nMargin pixels.
    void (*fpKeepDraw)(int nMargin) = nullptr;
    // The same draws follow, where they were a tick ago. False: there is no need of them.
    bool (*fpKeepAgain)() = nullptr;
    // They are done: they were this much further right and down, in eighths of a pixel. What was
    // drawn again goes by that instead.
    enum class How { Any, Whole, Pointer };  // Whole: on whole pixels only (text); Pointer: with the mouse
    void (*fpKeepDrawn)(int nMoveX, int nMoveY, How eHow) = nullptr;
    // The frame is done. fAgoMs: how long ago its tick was; the mouse as it was drawn.
    void (*fpKeepEnd)(double fAgoMs, bool bFine, int nMouseX, int nMouseY) = nullptr;
    // Where the mouse is now, between ticks.
    void (*fpMouse)(int nX, int nY) = nullptr;
    // What the lines that follow are.
    void (*fpWeather)(Weather eWeather) = nullptr;
};

inline const SmoothPresenter* gpSmoothPresenter = nullptr;

}  // namespace Win32Posix
