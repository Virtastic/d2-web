// See d2_pcmout.h.
#include "d2_pcmout.h"

#include <stdlib.h>
#include <string.h>

#if defined(__EMSCRIPTEN__)
// The browser build has no SDL device: the video's sound goes into the game's own mixer thread
// (Win32Posix/WebAudio.cpp).
#include "Source/Win32Posix/WebAudio.h"

bool D2PcmOut::Open(int nSampleRate, int nChannels) {
    Close();
    if (nChannels <= 0 || !WebAudio_MovieOpen(nSampleRate)) return false;
    m_bOpen = true;
    m_nChannels = nChannels;
    m_nQueuedFrames = 0;
    return true;
}

void D2PcmOut::Close() {
    if (m_bOpen) WebAudio_MovieClose();
    m_bOpen = false;
    m_nQueuedFrames = 0;
}

bool D2PcmOut::Write(const int16_t* pSamples, int nFrames) {
    if (!m_bOpen || nFrames <= 0) return false;
    WebAudio_MovieWrite(pSamples, nFrames, m_nChannels);
    m_nQueuedFrames += (uint64_t)nFrames;
    return true;
}

double D2PcmOut::PositionMs() const {
    return m_bOpen && m_nQueuedFrames ? WebAudio_MovieMs() : -1.0;
}

bool D2PcmOut::IsPlaying() const {
    return m_bOpen && WebAudio_MoviePlaying();
}

void D2PcmOut::End() {
    if (m_bOpen) WebAudio_MovieEnd();
}

#else
#include <SDL3/SDL.h>

// SDL's audio subsystem is taken once, on the first stream, and held until the process exits.
// A hold per stream let the last movie's close shut the subsystem down whenever the game's own
// device (Win32Posix's DirectSound) was not up yet - the intro movies play before D2Sound opens
// it - and the next movie brought it straight back up: a full CoreAudio teardown and restart
// between two movies, with the skipped movie's audio still queued. The movies run on the game's
// thread only, so the flag needs no lock.
static bool sHoldAudio() {
    static bool s_bHeld = false;
    if (!s_bHeld) s_bHeld = SDL_InitSubSystem(SDL_INIT_AUDIO);
    return s_bHeld;
}

bool D2PcmOut::Open(int nSampleRate, int nChannels) {
    Close();
    if (nSampleRate <= 0 || nChannels <= 0) return false;
    if (!sHoldAudio()) return false;
    SDL_AudioSpec spec;
    spec.format = SDL_AUDIO_S16;
    spec.channels = nChannels;
    spec.freq = nSampleRate;
    m_pStream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);
    if (!m_pStream) {
        Close();
        return false;
    }
    m_nRate = nSampleRate;
    m_nChannels = nChannels;
    m_nQueuedFrames = 0;
    SDL_ResumeAudioStreamDevice(m_pStream);
    return true;
}

// A closed-early movie still has seconds of audio queued: the device is paused and the queue
// dropped before the stream goes. The stream is not unbound first - it came from
// SDL_OpenAudioDeviceStream, so destroying it is what closes its device, through that binding.
void D2PcmOut::Close() {
    if (m_pStream) {
        SDL_PauseAudioStreamDevice(m_pStream);
        SDL_ClearAudioStream(m_pStream);
        SDL_DestroyAudioStream(m_pStream);
    }
    m_pStream = nullptr;
    m_nQueuedFrames = 0;
}

bool D2PcmOut::Write(const int16_t* pSamples, int nFrames) {
    if (!m_pStream || nFrames <= 0) return false;
    int nBytes = nFrames * m_nChannels * (int)sizeof(int16_t);
    if (!SDL_PutAudioStreamData(m_pStream, pSamples, nBytes)) return false;
    m_nQueuedFrames += (uint64_t)nFrames;
    return true;
}

// What has left the stream for the device. The device's own buffer (a few ms) is not
// subtracted: SDL does not report it.
double D2PcmOut::PositionMs() const {
    if (!m_pStream || !m_nQueuedFrames) return -1.0;
    int nQueued = SDL_GetAudioStreamQueued(m_pStream);
    if (nQueued < 0) return -1.0;
    uint64_t nLeft = (uint64_t)nQueued / ((uint64_t)m_nChannels * sizeof(int16_t));
    uint64_t nPlayed = m_nQueuedFrames > nLeft ? m_nQueuedFrames - nLeft : 0;
    return (double)nPlayed * 1000.0 / m_nRate;
}

bool D2PcmOut::IsPlaying() const {
    return m_pStream && SDL_GetAudioStreamQueued(m_pStream) > 0;
}

#endif
