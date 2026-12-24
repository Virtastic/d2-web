// Win32Posix in the browser (WebAudio.cpp): the sound output. The mixer runs on a thread of its
// own and fills a ring in shared memory; an AudioWorklet (web/audio-worklet.js) drains it. Neither
// the page's thread nor the game's is on the path, so a busy page or a slow archive read cannot
// break the sound.
#pragma once

#if defined(__EMSCRIPTEN__)

#include <stdint.h>

// Fills pOut with nFrames stereo float frames, at the rate last given.
typedef void (*WebAudioMix)(void* pUser, float* pOut, int nFrames);

// Starts the mixer thread. One device at a time.
bool WebAudio_Open(int nRate, WebAudioMix pfnMix, void* pUser);
// The rate the mix is made at from here on.
void WebAudio_SetRate(int nRate);
// Paused, the thread calls pfnMix no more (a call in progress ends first): the DirectSound test
// mixes by hand then.
void WebAudio_Pause(bool bPause);
// Stops the thread; pfnMix is not called again once this returns.
void WebAudio_Close(void);

// A video's own sound (OpenD2/x64/d2_pcmout.cpp), 16-bit at its own rate, which the worklet
// reads itself and plays over the device's: a late mixer or game thread cannot stop it while
// some is queued. Called from the game's thread; one video at a time. With no device open the
// mixer thread is started for it.
bool WebAudio_MovieOpen(int nRate);
void WebAudio_MovieWrite(const int16_t* pSamples, int nFrames, int nChannels);
// The last of it has been written.
void WebAudio_MovieEnd(void);
// Times the output found none before that.
uint32_t WebAudio_MovieUnderruns(void);
// How much of it has been heard, in milliseconds; -1 with no video open.
double WebAudio_MovieMs(void);
bool WebAudio_MoviePlaying(void);
void WebAudio_MovieClose(void);

#endif  // __EMSCRIPTEN__
