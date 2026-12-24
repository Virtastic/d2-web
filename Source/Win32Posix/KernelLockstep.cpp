// Win32Posix: the lockstep clock (Win32PosixLockstep.h). Ours.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <atomic>

#include "Source/Win32Posix/Win32PosixKernelPriv.h"
#include "Source/Win32Posix/Win32PosixLockstep.h"

namespace Win32Posix {
namespace Lockstep {

namespace {

constexpr uint64_t kFrameMs = 40;
constexpr uint32_t kStallReads = 4096;

std::atomic<uint64_t> gnNowMs{kStartMs};
thread_local bool tbGameThread = false;
uint32_t gnReads = 0;    // the game thread's reads since its last pump
uint32_t gnStalls = 0;   // milliseconds given to a waiting loop
std::atomic<void (*)(uint64_t)> gapfnStep[kSteps];

}  // namespace

void ForcedDelay() {
    static const int nMs = [] {
        const char * sz = getenv("D2_SOUND_JITTER");
        return sz ? atoi(sz) : 0;
    }();
    if (nMs <= 0) {
        return;
    }
    static std::atomic<uint32_t> nSeed{(uint32_t)time(nullptr)};
    const uint32_t n = nSeed.fetch_add(0x9E3779B9u) * 1664525u + 1013904223u;
    const uint32_t nSleep = (n >> 16) % (uint32_t)(nMs + 1);
    struct timespec t = {(time_t)(nSleep / 1000), (long)(nSleep % 1000) * 1000000L};
    nanosleep(&t, nullptr);
}

void SetFrameStep(FrameStep eStep, void (*pfn)(uint64_t nNowMs)) {
    gapfnStep[eStep].store(pfn);
}

void (*gpfnFrameState)(char * sz, size_t nSize) = nullptr;

bool On() {
    static const bool bOn = [] {
        const char * sz = getenv("D2_LOCKSTEP");
        return sz && *sz == '1';
    }();
    return bOn;
}

uint64_t NowMs() {
    return gnNowMs.load();
}

uint64_t ReadMs() {
    if (tbGameThread && ++gnReads >= kStallReads) {
        gnReads = 0;
        gnNowMs++;
        if (++gnStalls <= 16 || gnStalls % 1000 == 0) {
            fprintf(stderr, "lockstep: stall %u at %llu ms\n", gnStalls, (unsigned long long)gnNowMs.load());
        }
    }
    return gnNowMs.load();
}

uint64_t ReadCounter() {
    static uint64_t nLast = 0;  // the game thread's
    const uint64_t n = ReadMs() * 10000;
    if (!tbGameThread) {
        return n;
    }
    nLast = n > nLast ? n : nLast + 1;
    return nLast;
}

void Pump() {
    if (!On()) {
        return;
    }
    tbGameThread = true;
    gnReads = 0;
    gnNowMs += kFrameMs;
    static bool bStepping = false;  // a step that looks for a message must not start the next
    if (bStepping) {
        return;
    }
    bStepping = true;
    for (auto & pfnStep : gapfnStep) {
        if (auto pfn = pfnStep.load()) {
            pfn(gnNowMs.load());
        }
    }
    bStepping = false;
}

void Present(const void * pPixels, size_t nRowBytes, size_t nRows, size_t nPitch, const void * pPalette, size_t nPaletteBytes) {
    if (!On()) {
        return;
    }
    static FILE * pFile = [] {
        const char * sz = getenv("D2_LOCKSTEP_FRAMES");
        return sz && *sz ? fopen(sz, "w") : nullptr;
    }();
    if (!pFile) {
        return;
    }
    constexpr uint64_t kFnvBasis = 14695981039346656037ULL;
    auto Hash = [](uint64_t h, const void * p, size_t n) {
        for (size_t i = 0; i < n; i++) {
            h = (h ^ ((const uint8_t *)p)[i]) * 1099511628211ULL;
        }
        return h;
    };
    uint64_t hPixels = kFnvBasis;
    for (size_t i = 0; i < nRows; i++) {
        hPixels = Hash(hPixels, (const uint8_t *)pPixels + i * nPitch, nRowBytes);
    }
    static uint32_t nFrame = 0;
    // D2_LOCKSTEP_DUMP=<first>-<last>: those frames' pixels too, to <frames file>.<n>, to look at
    // a frame the hashes say differs.
    static unsigned nFirst = 1, nLast = 0;
    static const bool bDump = [] {
        const char * sz = getenv("D2_LOCKSTEP_DUMP");
        return sz && sscanf(sz, "%u-%u", &nFirst, &nLast) == 2;
    }();
    if (bDump && nFrame >= nFirst && nFrame <= nLast) {
        char szPath[1024];
        snprintf(szPath, sizeof(szPath), "%s.%u", getenv("D2_LOCKSTEP_FRAMES"), nFrame);
        if (FILE * pDump = fopen(szPath, "wb")) {
            for (size_t i = 0; i < nRows; i++) {
                fwrite((const uint8_t *)pPixels + i * nPitch, 1, nRowBytes, pDump);
            }
            fclose(pDump);
        }
        snprintf(szPath, sizeof(szPath), "%s.%u.pal", getenv("D2_LOCKSTEP_FRAMES"), nFrame);
        if (FILE * pDump = fopen(szPath, "wb")) {
            fwrite(pPalette, 1, nPaletteBytes, pDump);
            fclose(pDump);
        }
    }
    char szState[128] = "";
    if (gpfnFrameState) {
        gpfnFrameState(szState, sizeof(szState));
    }
    fprintf(pFile,"%u %llu %016llx %016llx%s\n", nFrame++, (unsigned long long)NowMs(), (unsigned long long)hPixels,
        (unsigned long long)Hash(kFnvBasis, pPalette, nPaletteBytes), szState);
    fflush(pFile);
}

}  // namespace Lockstep
}  // namespace Win32Posix

