// Streaming PCM output for the video shims, on waveOut.
//
// The originals played their audio through DirectSound (BinkOpenDirectSound,
// Smacker's SmackSoundUseDirectSound). What the game observes of that is only
// that the sound plays in step with the frames; the device route is private to
// the DLL. waveOut gives the shim the one thing it needs for that - a sample
// clock (waveOutGetPosition) the frame pacing can follow - with far less state
// than a DirectSound streaming buffer, and it mixes with the game's own
// DirectSound output on every Windows since XP.
//
// SDL's audio subsystem stays up from the first stream to the process's exit (d2_pcmout.cpp).
#pragma once

#include <stdint.h>
struct SDL_AudioStream;

class D2PcmOut {
public:
    D2PcmOut() = default;
    ~D2PcmOut() { Close(); }
    D2PcmOut(const D2PcmOut&) = delete;
    D2PcmOut& operator=(const D2PcmOut&) = delete;

    // 16-bit signed interleaved PCM at this rate and channel count.
    bool Open(int nSampleRate, int nChannels);
    void Close();
#if defined(__EMSCRIPTEN__)
    bool IsOpen() const { return m_bOpen; }
#else
    bool IsOpen() const { return m_pStream != nullptr; }
#endif

    // Queues a block; returns false when the device refused it.
    bool Write(const int16_t* pSamples, int nFrames);

    // Samples played so far, as milliseconds; -1 when nothing has been queued
    // or the device is closed.
    double PositionMs() const;
    // True while queued blocks are still playing.
    bool IsPlaying() const;
#if defined(__EMSCRIPTEN__)
    void End();  // the last block has been written
#endif

private:
#if defined(__EMSCRIPTEN__)
    bool m_bOpen = false;
    int m_nChannels = 0;
    uint64_t m_nQueuedFrames = 0;
#else
    SDL_AudioStream* m_pStream = nullptr;
    int m_nRate = 0;
    int m_nChannels = 0;
    uint64_t m_nQueuedFrames = 0;
#endif
};
