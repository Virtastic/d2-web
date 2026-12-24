// Public interface of D2Sound: the functions, globals and types the other modules use.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SoundEaxEnvironStrc;
struct D2SoundListNodeStrc;
struct D2SoundSmpStrc;
struct IDirectSound;
struct IDirectSoundVtbl;

#ifndef D2_DEFINED_IDirectSound
#define D2_DEFINED_IDirectSound
struct IDirectSound {
    struct IDirectSoundVtbl * lpVtbl;
};
#endif // D2_DEFINED_IDirectSound
#ifndef D2_DEFINED_IDirectSoundVtbl
#define D2_DEFINED_IDirectSoundVtbl
struct IDirectSoundVtbl {
    HRESULT (__stdcall *QueryInterface)(void *, GUID *, void * *);
    ULONG (__stdcall *AddRef)(void *);
    ULONG (__stdcall *Release)(void *);
    HRESULT (__stdcall *CreateSoundBuffer)(void *, void *, void * *, void *);
    HRESULT (__stdcall *GetCaps)(void *, void *);
    void * DuplicateSoundBuffer;
    HRESULT (__stdcall *SetCooperativeLevel)(void *, HWND, DWORD);
    void * Compact;
    void * GetSpeakerConfig;
    void * SetSpeakerConfig;
    void * Initialize;
};
#endif // D2_DEFINED_IDirectSoundVtbl

// Functions
namespace D2Sound {
struct IDirectSound * __stdcall GetDirectSoundDevice();
DWORD __stdcall GetPrimaryBufferModeFlag();
DWORD __stdcall GetSound3DFlag();
} // namespace D2Sound
namespace D2Sound::D2SoundUntil {
void __fastcall D2SoundSmpAlloc(void * pListHead, intptr_t pItem);
void __fastcall D2SoundSmpFree(struct D2SoundListNodeStrc * * ppListHead, intptr_t nSearchValue);
BOOL __fastcall FindInLinkedList(struct D2SoundListNodeStrc * pNode, intptr_t nSearchValue);
void __fastcall FreeLinkedList(struct D2SoundListNodeStrc * * ppListHead);
void __fastcall AppendToLinkedList(struct D2SoundListNodeStrc * * ppListHead, intptr_t dwNodeValue);
} // namespace D2Sound::D2SoundUntil
namespace D2Sound::Sound {
void __fastcall ApplyEAXEnvironment(struct D2SoundEaxEnvironStrc * pEnviron);
void __stdcall ShutdownDirectSound();
void __fastcall Init(uint32_t dwLanguageCode, BOOL bSoundInBackground);
} // namespace D2Sound::Sound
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
} // namespace D2Sound::Src::D2SoundFast
namespace D2Sound::Src::D2SoundSmp {
struct D2SoundSmpStrc * __fastcall CallSounds(uint32_t nSoundFlags, uint32_t dwSampleParam);
BOOL __fastcall LoadWavDataIntoBuffer(struct D2SoundSmpStrc * ppSoundSmp, int * pWavData, uint32_t nWavDataSize);
BOOL __fastcall Play(struct D2SoundSmpStrc * ppSoundSmp);
int32_t __fastcall IsPlaying(struct D2SoundSmpStrc * pSound);
uint32_t __fastcall GetStatus(struct D2SoundSmpStrc * ppSoundSmp);
void __fastcall SetVolume(struct D2SoundSmpStrc * ppSoundSmp, int nVolume);
void __fastcall SetPan(struct D2SoundSmpStrc * ppSoundSmp, int32_t nPan);
void __thiscall Set3DPosition(struct D2SoundSmpStrc * pThis, float nSoundHandle, float fY, float pD2SoundsTxt);
uint32_t __fastcall GetStreamProgress(struct D2SoundSmpStrc * pSound);
void __fastcall SetFrequency(struct D2SoundSmpStrc * pSound, BOOL bLoop);
void __fastcall SetMinDistance(struct D2SoundSmpStrc * pSound, uint32_t nMinBufSize);
void __fastcall SetEaxObstruction(struct D2SoundSmpStrc * pSoundSmp, float fObstruction);
void __fastcall SetEaxRoomLevel(struct D2SoundSmpStrc * pSoundSmp, float fReverbLevel);
uint32_t __fastcall IsStreaming(struct D2SoundSmpStrc * pSound);
void __fastcall SetGlobalVolume(uint32_t nVolume);
BOOL __fastcall OpenAndStreamFile(struct D2SoundSmpStrc * pSoundSmp, char * szText, int32_t nStreamStartPos, int32_t bIsLooping);
void __fastcall Stop(struct D2SoundSmpStrc * pSoundSmp);
void __fastcall FreeSoundBuffer(uint32_t nFadeTimeMs);
void __fastcall Free(struct D2SoundSmpStrc * pSoundSmp);
void __fastcall D2SoundSmpReset(struct D2SoundSmpStrc * pSoundSmp);
int * __fastcall ParseWavHeader(int * pWavData, uint32_t * pDataSize, WAVEFORMATEX * pWavFormat);
void __fastcall CalcVolumeAndPan(uint32_t * pnVolume, uint32_t * pnPan, float fDeltaX, float fDeltaY, float fDeltaZ);
} // namespace D2Sound::Src::D2SoundSmp
