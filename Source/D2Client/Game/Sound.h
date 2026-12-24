#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientSoundChannelStrc;
struct D2SoundChannelStrc;
struct D2UnitStrc;

#ifndef D2_DEFINED_D2NpcGreetingSoundsStrc
#define D2_DEFINED_D2NpcGreetingSoundsStrc
struct D2NpcGreetingSoundsStrc {
    int nGreetingSoundId; // <npc>_greeting_1 (Sounds.txt), the default pick.
    int nInactiveSoundId; // <npc>_greeting_inactive_1, picked 1 in 2 when nMode is 0.
    int nTimeOfDaySoundId; // <npc>_greeting_time_1; +0/+1/+2 by DrlgEnvGetCycleIndexFromAct.
    int nReturnSoundId; // <npc>_greeting_return, returned directly for nMode 2.
    int nLastSoundId;
    int nLastRecordingIdx;
};

#endif // D2_DEFINED_D2NpcGreetingSoundsStrc
#ifndef D2_DEFINED_D2SoundEaxEnvironStrc
#define D2_DEFINED_D2SoundEaxEnvironStrc
struct D2SoundEaxEnvironStrc {
    int32_t nEnvironment;
    float fEnvSize;
    float fEnvDiffusion;
    int32_t nRoom;
    int32_t nRoomHF;
    float fDecayTime;
    float fDecayHFRatio;
    int32_t nReflections;
    float fReflectionsDelay;
    int32_t nReverb;
    float fReverbDelay;
    float fRoomRolloff;
    float fAirAbsorptionHF;
};

#endif // D2_DEFINED_D2SoundEaxEnvironStrc
#ifndef D2_DEFINED_D2SoundStringKeyStrc
#define D2_DEFINED_D2SoundStringKeyStrc
struct D2SoundStringKeyStrc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint16_t nSoundId;
    uint16_t nStringKey;
};

#endif // D2_DEFINED_D2SoundStringKeyStrc
#ifndef D2_DEFINED_D2SoundsTxt
#define D2_DEFINED_D2SoundsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2SoundsTxt {
    char Filename[60];
    uint8_t Volume;
    uint8_t Group_Size;
    uint8_t Loop;
    uint8_t Fade_In;
    uint8_t Fade_Out;
    uint8_t Defer_Inst;
    uint8_t Stop_Inst;
    short Duration;
    short Compound;
    int Falloff;
    uint8_t Reverb;
    uint8_t Cache;
    uint8_t Async_Only;
    uint8_t Priority;
    uint8_t Stream;
    uint8_t Stereo;
    uint8_t Tracking;
    uint8_t Solo;
    uint8_t Music_Vol;
    int Block[3];
    int32_t nGroupStartIndex; // Index of first sound in group
    int32_t aRecentSoundHistory[2]; // Recent sound indices for group randomization dedup
    void * pSoundDataBuffer; // Loaded WAV data pointer (FreeClientMemory)
    int32_t nSoundDataBytes; // Loaded buffer size in bytes
    int * pWavData; // Unknown
    int32_t nWavDataSize;
    uint32_t nLRUTimestamp; // LRU eviction tick (gnCurrentGameAudioVolume)
    uint8_t nBlockCount; // Unknown
    uint8_t bFileNotFound; // Set to 1 when file open fails
    void * pAsyncData; // struct D2AsyncData_Line0x128* while async load in flight
    int32_t nLoadState; // 0=unloaded 1=async-loading 2=loaded
    int32_t nRefCount; // Active channel reference count
}; D2_PACKED_END

#endif // D2_DEFINED_D2SoundsTxt
#ifndef D2_DEFINED_D2SoundWavCacheEntryStrc
#define D2_DEFINED_D2SoundWavCacheEntryStrc
struct D2SoundWavCacheEntryStrc {
    char szFileName[80];
    int * pWavData;
    uint32_t nDataSize;
    uint32_t bStereo;
    struct D2SoundWavCacheEntryStrc * pNext;
};

#endif // D2_DEFINED_D2SoundWavCacheEntryStrc
union SOUND_UpdateChannelParams_Slotm0c {
    int nVolume;
    float fPosX;
};

union SOUND_UpdateChannelParams_Slotm14 {
    struct D2SoundsTxt * pLife0;
    float fPosZ;
};

namespace D2Client::GAME::Sound {

BOOL __stdcall IsInitializedForSoundOptionsItem();
BOOL __stdcall IsInitializedForSoundVolumeItem();
BOOL __stdcall IsInitializedForMusicVolumeItem();
BOOL __stdcall Is3DMixerActiveFor3DBiasItem();
BOOL __stdcall IsInitializedForNpcSpeechItem();
BOOL __fastcall ParseStreamWavHeader(struct D2SoundsTxt * pSoundStream);
// Updates gnCurrentEaxEnvironmentId.
void __fastcall SetEaxEnvironment(int32_t nEnvId);
void __fastcall StopAndDetach(struct D2ClientSoundChannelStrc * pChannel);
void __stdcall CleanUpGame();
BOOL __stdcall IsInitialized();
BOOL __stdcall IsInitialized2();
void __stdcall UpdateNonLoopingStreams();
uint32_t __fastcall GetStreamProgress(struct D2ClientSoundChannelStrc * pChannel);
BOOL __stdcall Is3DMixerActive();
uint32_t __stdcall IsEaxMixerActive();
struct D2ClientSoundChannelStrc * __fastcall SoundChannelFind(int32_t nId);
uint32_t __fastcall GetPlaybackStatus(int * * ppSoundSmp);
void __stdcall ShutdownAudio();
void __fastcall UpdateChannelParams(struct D2ClientSoundChannelStrc * pSoundChannel);
BOOL __fastcall SetSoundMixer(int32_t nMixer);
void __fastcall SetBackgroundSoundsActive(BOOL bActive);
void __stdcall ShutdownAudioThunk();
struct D2ClientSoundChannelStrc * __fastcall PlaySoundWithPanning(struct D2SoundChannelStrc * pMemory);
int32_t __fastcall SelectNpcGreetingSound(struct D2UnitStrc * pUnit, int32_t nMode);
// 3 internal functions (defined in .cpp)

} // namespace D2Client::GAME::Sound