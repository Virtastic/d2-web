// Win32Posix: the lockstep clock, for running one session in two builds (ours).
//
// Off unless D2_LOCKSTEP=1. On, no clock reads the machine: time starts at a fixed value and moves
// by one game frame (40 ms) each time the game thread looks for a window message, so a run is a
// function of its script and its seed alone. The script's times are read from the same clock,
// which makes them frame numbers times 40 ms.
#pragma once

#include <stddef.h>
#include <stdint.h>

namespace Win32Posix {
namespace Lockstep {

bool On();
// The virtual monotonic clock. A read by the game thread counts towards the stall rule: a loop that
// reads the clock this often without pumping is waiting for time, and gets a millisecond.
uint64_t ReadMs();
uint64_t NowMs();  // without counting
// The performance counter (100 ns): the virtual time, and at least a tick more at each read by the
// game thread, so that work timed by two reads never takes 0 (the client's frame runs only when the
// server's took time).
uint64_t ReadCounter();
// The real-time clock of a lockstep run, seconds from 1970 at NowMs() == start.
constexpr int64_t kEpochSeconds = 946684800;  // 2000-01-01 00:00:00 UTC
constexpr uint64_t kStartMs = 1000000;
// The game thread looks for a message: one frame passes.
void Pump();
// nReal, or the virtual time in a lockstep run.
inline uint64_t Ticks(uint64_t nReal) {
    return On() ? NowMs() : nReal;
}
// The sound that ordinary play moves on threads of its own, by the machine's clock. A lockstep run
// moves it on the game thread instead, at each frame, in this order: whether a sound is still
// playing is something the game reads, and rolls the client's seed by. Each registers its step here
// (null takes it away), and its own thread then leaves that work alone.
enum FrameStep { kStepMix, kStepStreams, kStepSounds, kSteps };
void SetFrameStep(FrameStep eStep, void (*pfn)(uint64_t nNowMs));
// A test's forced timing, D2_SOUND_JITTER=<ms>: the calling thread sleeps up to that long, at
// random. The sound's threads call it at each turn: two lockstep runs must not depend on them.
void ForcedDelay();
// State of the game the frames are compared with besides: written at the end of each frame's line.
// Set by ReplayLockstep.cpp; null where that is not linked.
extern void (*gpfnFrameState)(char * sz, size_t nSize);
// A presented frame: its number, time, the hashes of its visible pixels and its palette, and the
// frame state are appended to D2_LOCKSTEP_FRAMES.
void Present(const void * pPixels, size_t nRowBytes, size_t nRows, size_t nPitch, const void * pPalette, size_t nPaletteBytes);

}  // namespace Lockstep
}  // namespace Win32Posix
