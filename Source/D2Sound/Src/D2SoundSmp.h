#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SoundSmpStrc;
struct IDirectSoundBuffer;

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
BOOL __fastcall WriteToBuffer(struct D2SoundSmpStrc * pSoundSmp, uint32_t nSrcPos, uint32_t nLockOffset, uint32_t nBytesToWrite);
BOOL __fastcall ClearBuffer(struct IDirectSoundBuffer * pSoundSmp, DWORD dwWriteOffset, uint32_t nBytesToClear);
// Returns pSoundSmp->nVolume, the value SetVolume stores; halts on NULL.
int __fastcall GetVolume(struct D2SoundSmpStrc * pSoundSmp);
void __fastcall StartFade(struct D2SoundSmpStrc * pSoundSmp, uint32_t dwTargetVolume, int32_t nFadeDuration);
uint32_t __stdcall GetEffectiveVolume();
void __fastcall CancelStream(struct D2SoundSmpStrc * pSoundSmp);
BOOL __fastcall CheckBufferLost(struct D2SoundSmpStrc * pSoundSmp);
// lpStartAddress parameter of CreateThread
DWORD __stdcall SoundUpdateThreadProc(void * lpThreadParam);
void __stdcall CreateSoundThread();
float __stdcall ClampVolume(float fValue, float fMax, float fInput);
float __stdcall ClampAttenuation(float fMillibels);
void __fastcall InitWaveFormat(WAVEFORMATEX * pWaveFormat, WORD nChannels);
// 3 internal functions (defined in .cpp)

} // namespace D2Sound::Src::D2SoundSmp