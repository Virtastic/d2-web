// Win32Posix in the browser: see WebAudio.h.
//
// The ring is stereo float at the mix rate, one writer (this thread) and one reader (the page's
// AudioWorklet, web/audio-worklet.js, which reads the same layout). The two indices count frames
// and wrap at 2^32. The reader notifies the read index after each take, which wakes the writer.
//
// Until the page has a running audio context (a browser starts sound only after a click or a
// key) nothing reads. The mix then advances on the clock and is dropped, as it would on a muted
// device: the play cursors the game watches keep moving, nothing piles up, and the sound that
// starts with the first gesture is the sound of that moment.
#if defined(__EMSCRIPTEN__)

#include <emscripten.h>
#include <emscripten/threading.h>
#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <atomic>

#include "Source/Win32Posix/WebAudio.h"
#include "Source/Win32Posix/Win32PosixLockstep.h"

namespace {

constexpr uint32_t kRingFrames = 8192;  // a power of two
constexpr int kChunkFrames = 256;
// How far the mix runs ahead of the output: what a late wake-up of this thread may take.
constexpr int kLeadMs = 50;
// The same while a video plays: its picture is timed on its own sound, not on this ring.
constexpr int kVideoLeadMs = 300;
// A video's sound, at its own rate: one writer (the game's thread) and one reader, the worklet, or
// this file's thread while the page has no sound yet. It holds some seconds.
constexpr uint32_t kMovieFrames = 1 << 18;  // a power of two

struct Ring {
    std::atomic<uint32_t> nRate;
    uint32_t nFrames;                 // kRingFrames
    std::atomic<uint32_t> nWrite;     // frames written
    std::atomic<uint32_t> nRead;      // frames taken
    std::atomic<uint32_t> nRunning;   // the page: its audio context is running
    std::atomic<uint32_t> nUnderruns; // the worklet: quanta it had no whole mix for
    std::atomic<int32_t> nLatencyUs;   // the page: from the worklet to the ear, less the time its
                                       // screen takes (web/video-sync.mjs)
    std::atomic<uint32_t> nMovieRate;  // a video's sound; 0: no video
    std::atomic<uint32_t> nMovieWrite; // its frames written
    std::atomic<uint32_t> nMovieRead;  // its whole frames taken
    std::atomic<uint32_t> nMovieEnd;   // the game has written the last: running dry is the end
    std::atomic<uint32_t> nMovieUnderruns;  // quanta in which it was dry before that
    uint32_t aReserved[4];
    float aSamples[kRingFrames * 2];
    int16_t aMovie[kMovieFrames * 2];
};
static_assert(offsetof(Ring, aSamples) == 64, "web/audio-worklet.js reads this layout");

alignas(64) Ring s_tRing;
pthread_t s_tThread;
std::atomic<bool> s_bQuit;
std::atomic<bool> s_bPaused;
bool s_bOpen;
WebAudioMix s_pfnMix;
void* s_pUser;

bool s_bOwnThread;  // the thread was started for a video, with no device open
float s_fMoviePhase;  // the mixing thread's: between frame nMovieRead and the next

// With no running output, a video's sound passes on the clock and is heard by nobody, as the
// device's does.
void DropMovie(int nFrames) {
    uint32_t nMovieRate = s_tRing.nMovieRate.load();
    uint32_t nRate = s_tRing.nRate.load();
    if (!nMovieRate || !nRate) {
        return;
    }
    uint32_t nRead = s_tRing.nMovieRead.load(std::memory_order_relaxed);
    uint32_t nHeld = s_tRing.nMovieWrite.load(std::memory_order_acquire) - nRead;
    s_fMoviePhase += (float)nFrames * (float)nMovieRate / (float)nRate;
    uint32_t nWhole = (uint32_t)s_fMoviePhase;
    s_fMoviePhase -= (float)nWhole;
    s_tRing.nMovieRead.store(nRead + (nWhole < nHeld ? nWhole : nHeld), std::memory_order_release);
}

// bDropMovie: what is not kept takes a video's sound with it (the mixing thread's to say: a
// lockstep run's game thread, which mixes then, leaves that to the thread).
void Mix(int nFrames, bool bKeep, bool bDropMovie = true) {
    float aChunk[kChunkFrames * 2];
    while (nFrames > 0) {
        int n = nFrames < kChunkFrames ? nFrames : kChunkFrames;
        if (s_pfnMix) {
            s_pfnMix(s_pUser, aChunk, n);
        } else {
            memset(aChunk, 0, sizeof(aChunk));
        }
        nFrames -= n;
        if (!bKeep) {
            if (bDropMovie) {
                DropMovie(n);
            }
            continue;
        }
        uint32_t nWrite = s_tRing.nWrite.load(std::memory_order_relaxed);
        for (int i = 0; i < n; i++) {
            uint32_t nAt = (nWrite + (uint32_t)i) & (kRingFrames - 1);
            s_tRing.aSamples[2 * nAt] = aChunk[2 * i];
            s_tRing.aSamples[2 * nAt + 1] = aChunk[2 * i + 1];
        }
        s_tRing.nWrite.store(nWrite + (uint32_t)n, std::memory_order_release);
    }
}

// A lockstep run: the device's sound is mixed on the game thread, each frame's worth at that frame,
// so where each sound stands, and when it ends, is the same in every run. The output takes what it
// has room for and the rest is dropped.
uint64_t s_nMixedToMs;  // the game thread's, as is s_dStepOwed
double s_dStepOwed;

void MixStep(uint64_t nNowMs) {
    uint32_t nRate = s_tRing.nRate.load();
    if (!s_bPaused.load()) {
        s_dStepOwed += (double)(nNowMs - s_nMixedToMs) * nRate / 1000.0;
        int nFrames = (int)s_dStepOwed;
        s_dStepOwed -= nFrames;
        while (nFrames > 0) {
            int n = nFrames < kChunkFrames ? nFrames : kChunkFrames;
            uint32_t nHeld = s_tRing.nWrite.load(std::memory_order_relaxed) - s_tRing.nRead.load(std::memory_order_acquire);
            Mix(n, s_tRing.nRunning.load() && nHeld + (uint32_t)n <= kRingFrames, false);
            nFrames -= n;
        }
    }
    s_nMixedToMs = nNowMs;
}

void* Run(void*) {
    // The device's mix is MixStep's in a lockstep run: this thread only drops an unheard video's.
    const bool bStepped = Win32Posix::Lockstep::On() && s_pfnMix;
    double dLast = emscripten_get_now();
    double dOwed = 0.0;
    while (!s_bQuit.load()) {
        Win32Posix::Lockstep::ForcedDelay();
        double dNow = emscripten_get_now();
        uint32_t nRate = s_tRing.nRate.load();
        uint32_t nRead = s_tRing.nRead.load(std::memory_order_acquire);
        if (bStepped) {
            if (!s_tRing.nRunning.load()) {
                dOwed += (dNow - dLast) * nRate / 1000.0;
                DropMovie((int)dOwed);
                dOwed -= (int)dOwed;
            }
        } else if (s_bPaused.load()) {
            dOwed = 0.0;
        } else if (s_tRing.nRunning.load()) {
            int nTarget = (int)(nRate * (s_tRing.nMovieRate.load() ? kVideoLeadMs : kLeadMs) / 1000);
            if (nTarget > (int)kRingFrames - kChunkFrames) {
                nTarget = (int)kRingFrames - kChunkFrames;
            }
            int nHeld = (int)(s_tRing.nWrite.load(std::memory_order_relaxed) - nRead);
            Mix(nTarget - nHeld, true);
            dOwed = 0.0;
        } else {
            dOwed += (dNow - dLast) * nRate / 1000.0;
            if (dOwed > nRate) {
                dOwed = nRate;
            }
            Mix((int)dOwed, false);
            dOwed -= (int)dOwed;
        }
        dLast = dNow;
        emscripten_futex_wait(&s_tRing.nRead, nRead, 10.0);
    }
    return nullptr;
}

}  // namespace

namespace {

bool StartThread(int nRate, WebAudioMix pfnMix, void* pUser) {
    s_tRing.nFrames = kRingFrames;
    s_tRing.nRate.store((uint32_t)nRate);
    s_pfnMix = pfnMix;
    s_pUser = pUser;
    s_bQuit.store(false);
    pthread_attr_t tAttr;
    pthread_attr_init(&tAttr);
    pthread_attr_setstacksize(&tAttr, 256 * 1024);
    s_bOpen = pthread_create(&s_tThread, &tAttr, Run, nullptr) == 0;
    pthread_attr_destroy(&tAttr);
    return s_bOpen;
}

void StopThread() {
    s_bQuit.store(true);
    pthread_join(s_tThread, nullptr);
    s_tRing.nRate.store(0);  // the game has closed the device: what follows is not an underrun
    s_bOpen = false;
}

}  // namespace

bool WebAudio_Open(int nRate, WebAudioMix pfnMix, void* pUser) {
    if (s_bOwnThread) {
        StopThread();
        s_bOwnThread = false;
    }
    if (s_bOpen || !StartThread(nRate, pfnMix, pUser)) {
        return false;
    }
    if (Win32Posix::Lockstep::On()) {
        s_nMixedToMs = Win32Posix::Lockstep::NowMs();
        s_dStepOwed = 0.0;
        Win32Posix::Lockstep::SetFrameStep(Win32Posix::Lockstep::kStepMix, MixStep);
    }
    return true;
}

void WebAudio_SetRate(int nRate) {
    s_tRing.nRate.store((uint32_t)nRate);
}

void WebAudio_Pause(bool bPause) {
    s_bPaused.store(bPause);
}

void WebAudio_Close(void) {
    Win32Posix::Lockstep::SetFrameStep(Win32Posix::Lockstep::kStepMix, nullptr);
    if (s_bOpen) {
        StopThread();
    }
}

bool WebAudio_MovieOpen(int nRate) {
    if (nRate <= 0) {
        return false;
    }
    if (!s_bOpen) {
        if (!StartThread(nRate, nullptr, nullptr)) {
            return false;
        }
        s_bOwnThread = true;
    }
    s_tRing.nMovieRate.store(0);
    s_tRing.nMovieWrite.store(0);
    s_tRing.nMovieRead.store(0);
    s_tRing.nMovieEnd.store(0);
    s_tRing.nMovieUnderruns.store(0);
    s_fMoviePhase = 0.0f;
    s_tRing.nMovieRate.store((uint32_t)nRate);
    return true;
}

void WebAudio_MovieWrite(const int16_t* pSamples, int nFrames, int nChannels) {
    uint32_t nWrite = s_tRing.nMovieWrite.load(std::memory_order_relaxed);
    uint32_t nRoom = kMovieFrames - (nWrite - s_tRing.nMovieRead.load(std::memory_order_acquire));
    int n = (uint32_t)nFrames < nRoom ? nFrames : (int)nRoom;
    for (int i = 0; i < n; i++) {
        uint32_t nAt = (nWrite + (uint32_t)i) & (kMovieFrames - 1);
        s_tRing.aMovie[2 * nAt] = pSamples[i * nChannels];
        s_tRing.aMovie[2 * nAt + 1] = pSamples[i * nChannels + nChannels - 1];
    }
    s_tRing.nMovieWrite.store(nWrite + (uint32_t)n, std::memory_order_release);
}

void WebAudio_MovieEnd(void) {
    s_tRing.nMovieEnd.store(1);
}

double WebAudio_MovieMs(void) {
    uint32_t nRate = s_tRing.nMovieRate.load();
    if (!nRate) {
        return -1.0;
    }
    double dMs = s_tRing.nMovieRead.load() * 1000.0 / nRate;
    // What the worklet has taken is not yet at the ear.
    if (s_tRing.nRunning.load()) {
        dMs -= s_tRing.nLatencyUs.load() / 1000.0;
    }
    return dMs > 0.0 ? dMs : 0.0;
}

bool WebAudio_MoviePlaying(void) {
    return s_tRing.nMovieRate.load() && s_tRing.nMovieRead.load() != s_tRing.nMovieWrite.load();
}

uint32_t WebAudio_MovieUnderruns(void) {
    return s_tRing.nMovieUnderruns.load();
}

void WebAudio_MovieClose(void) {
    s_tRing.nMovieRate.store(0);
    if (s_bOwnThread) {
        StopThread();
        s_bOwnThread = false;
    }
}

extern "C" EMSCRIPTEN_KEEPALIVE void* WebAudio_Shared(void) {
    return &s_tRing;
}

#endif  // __EMSCRIPTEN__
