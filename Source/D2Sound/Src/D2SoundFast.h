#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

namespace D2Sound::Src::D2SoundFast {

BOOL __stdcall IsAmbientStreaming();
void __fastcall SetMusicEnabled(int32_t nEnabled);
void __stdcall StopMusic();
void __stdcall FadeOutMusic();
int32_t __stdcall GetSoundMixer();
int32_t __fastcall SetSoundMixer(int32_t nMixerType);
int __stdcall GetMasterVolume();
int32_t __fastcall SetMasterVolume(int32_t nVolume);
int __stdcall GetMusicVolume();
int32_t __fastcall SetMusicVolume(int32_t nVolume);
int __stdcall GetPositionalBias();
int32_t __fastcall SetPositionalBias(int32_t nBias);
int __stdcall GetNpcSpeech();
int32_t __fastcall SetNpcSpeech(int32_t nNpcSpeech);
int __stdcall GetOptionsMusic();
int32_t __fastcall SetOptionsMusic(int32_t nOptionsMusic);
void __stdcall InitSoundEffectBuffers();
void __fastcall LoadWavFile(char * szText);
void __fastcall PlaySoundEffect(uint8_t * szSoundFile);
BOOL __stdcall IsAnySoundEffectPlaying();
void __stdcall FadeOutAllSoundEffects();
int __stdcall IsSoundEffectsInitialized();
void __stdcall FreeSoundEffectBuffers();
void __stdcall ResetAmbientSoundFlags();
BOOL __stdcall GetMusicEnabled();
int __stdcall PlayNextAmbientSound();
void __stdcall LoadRegistrySettings();
void Unknown1();
// 1 internal function (defined in .cpp)

} // namespace D2Sound::Src::D2SoundFast