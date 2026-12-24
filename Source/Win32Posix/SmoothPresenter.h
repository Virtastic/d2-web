// What a renderer that presents frames gives the drawing of frames between game ticks
// (D2Client/Game/SmoothFrames.cpp). A renderer sets gpSmoothPresenter when it starts; with none,
// there are no extra frames.
#pragma once

namespace Win32Posix {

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
};

inline const SmoothPresenter* gpSmoothPresenter = nullptr;

}  // namespace Win32Posix
