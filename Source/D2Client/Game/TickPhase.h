// In a game on a server, what the server sends waits for the client's next tick. This says which
// way to move the client's beat, a millisecond a tick, so that the ticks come just after the
// server's messages usually do: the mean of when they arrive within the beat, and a margin for how
// late they can be. A link whose arrivals are spread too widely has no such time, and the beat is
// then left alone.
#pragma once

#include <math.h>

#include <algorithm>

namespace D2Client::GAME {

class TickPhase {
public:
    static constexpr double kBeatMs = 40.0;
    static constexpr int kSamples = 128;
    static constexpr int kEnough = 48;
    static constexpr double kGuardMs = 3.0;    // for a tick that runs a little early
    static constexpr double kLockMs = 8.0;     // arrivals no later than this past their mean: follow
    static constexpr double kLetGoMs = 12.0;   // later than this: let go

    // A message came fOffset ms after the beat (before it: negative), any number of beats off.
    void Add(double fOffset) {
        m_aOffset[m_nNext] = fOffset;
        m_nNext = (m_nNext + 1) % kSamples;
        m_nCount = std::min(m_nCount + 1, kSamples);
    }

    // What to add to this tick's beat: -1, 0 or 1 ms, and no more than nMaxLater: a beat moved past
    // the clock would have the next tick come at once.
    int Step(int nMaxLater) {
        if (m_nCount < kEnough) {
            m_bLocked = false;
            return 0;
        }
        double fCos = 0.0, fSin = 0.0;
        for (int i = 0; i < m_nCount; i++) {
            const double fAngle = m_aOffset[i] * (2.0 * M_PI / kBeatMs);
            fCos += cos(fAngle);
            fSin += sin(fAngle);
        }
        const double fMean = atan2(fSin, fCos) * (kBeatMs / (2.0 * M_PI));
        double aLate[kSamples];
        for (int i = 0; i < m_nCount; i++) {
            aLate[i] = Wrap(m_aOffset[i] - fMean);
        }
        const int nLate = (m_nCount - 1) * 95 / 100;
        std::nth_element(aLate, aLate + nLate, aLate + m_nCount);
        const double fLate = std::max(aLate[nLate], 0.0);
        m_bLocked = fLate <= (m_bLocked ? kLetGoMs : kLockMs);
        if (!m_bLocked) {
            return 0;
        }
        // The beat belongs this long after the mean arrival.
        const double fError = Wrap(fMean + fLate + kGuardMs);
        const int nStep = std::min(fError > 1.0 ? 1 : fError < -1.0 ? -1 : 0, nMaxLater);
        // What is kept is measured from the beat, which moves.
        for (int i = 0; i < m_nCount; i++) {
            m_aOffset[i] -= nStep;
        }
        return nStep;
    }

    bool IsLocked() const {
        return m_bLocked;
    }

    void Clear() {
        m_nCount = m_nNext = 0;
        m_bLocked = false;
    }

private:
    // Into half a beat either way.
    static double Wrap(double fMs) {
        return fMs - kBeatMs * floor(fMs / kBeatMs + 0.5);
    }

    double m_aOffset[kSamples] = {};
    int m_nCount = 0;
    int m_nNext = 0;
    bool m_bLocked = false;
};

}  // namespace D2Client::GAME
