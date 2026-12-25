#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2EscMenuItemStrc;
struct D2MPQFileStrc;
struct D2UIMouseMsgStrc;
struct D2UnitStrc;
struct IDirectSoundBuffer;
typedef uint32_t eD2Sounds;

struct D2SoundSmpStrc;
struct D2SoundChannelStrc;
struct D2SoundListNodeStrc;
struct IDirectSound3DBuffer;
struct IKsPropertySet;
struct IDirectSound3DBufferVtbl;
struct IKsPropertySetVtbl;

#ifndef D2_DEFINED_D2SoundPositionStrc
#define D2_DEFINED_D2SoundPositionStrc
struct D2SoundPositionStrc {
    float fX;
    float fY;
    float fZ;
};
#endif // D2_DEFINED_D2SoundPositionStrc
#ifndef D2_DEFINED_D2ClientSoundChannelStrc
#define D2_DEFINED_D2ClientSoundChannelStrc
struct D2ClientSoundChannelStrc {
    struct D2SoundSmpStrc * pSoundSmp; // sample instance
    int32_t nChannelType; // 0/1/2/6 speaker-config channel type
    struct D2SoundChannelStrc * pActiveSound; // active sound request: sound id, state, priority, stream progress
    struct D2SoundPositionStrc sLastPosition; // position the mix was last computed for
    int32_t nLastVolume;
    float dwLastEaxObstruction;
};

#endif // D2_DEFINED_D2ClientSoundChannelStrc
#ifndef D2_DEFINED_D2SoundChannelNodeStrc
#define D2_DEFINED_D2SoundChannelNodeStrc
struct D2SoundChannelNodeStrc {
    struct D2SoundChannelStrc * pChannel; // the channel record this node holds
    struct D2SoundChannelNodeStrc * pNext; // next node in the active-channel list
};

#endif // D2_DEFINED_D2SoundChannelNodeStrc
#ifndef D2_DEFINED_D2SoundChannelStrc
#define D2_DEFINED_D2SoundChannelStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SoundChannelStrc {
    int * pListNode; // linked-list node ptr (dereferenced as *pChannel = channel data)
    int nSoundId; // eD2Sounds id
    int nChannelHandle; // sound system channel handle
    struct D2SoundPositionStrc sPosition; // 3D position
    float fPanResult; // calculated pan/hypotenuse
    int nPriority; // channel priority (set by SetChannelPriority)
    float fUnitDistance; // unit distance (pChannel[8])
    int nStreamStartPos; // stream start offset (pChannel[9])
    struct D2SoundListNodeStrc * pUnitList; // ptr to global3 timing struct (checked non-null + [4]!=0)
    struct D2ClientSoundChannelStrc * pClientChannel; // unknown
    int nPlayMode; // 1=streaming
    uint32_t nScheduledTime; // global3+delay scheduled start time (pChannel[0xd])
    int nVolume; // volume (pChannel[0xe])
    uint8_t nPriorityByte; // priority byte from sounds.txt (pChannel[0xf] byte)
    int bStopFlag; // set to 1 to request stop/fade-out
    uint8_t undefined_0x41[4]; // unknown
    int bFadeActive; // fade-out in progress
    int nFadeInitialVolume; // volume snapshot at fade start (copy of nPriority)
    int nFadeDir; // fade direction
    int nFadeStartTime; // global3 time when fade started
    uint32_t nFadeEndTime; // global3+fadeOutMs target end time
}; D2_PACKED_END

#endif // D2_DEFINED_D2SoundChannelStrc
#ifndef D2_DEFINED_D2SoundEnvironTxt
#define D2_DEFINED_D2SoundEnvironTxt
struct D2SoundEnvironTxt {
    int Song;
    int Day_Ambience;
    int Night_Ambience;
    int Day_Event;
    int Night_Event;
    int Event_Delay;
    int Indoors;
    int Material_1;
    int Material_2;
    int EAX_Environ;
    int EAX_Env_Size;
    int EAX_Env_Diff;
    int EAX_Room_Vol;
    int EAX_Room_HF;
    int EAX_Decay_Time;
    int EAX_Decay_HF;
    int EAX_Reflect;
    int EAX_Reflect_Delay;
    int EAX_Reverb;
    int EAX_Rev_Delay;
    int EAX_Room_Roll;
    int EAX_Air_Absorb;
};

#endif // D2_DEFINED_D2SoundEnvironTxt
#ifndef D2_DEFINED_D2SoundListNodeStrc
#define D2_DEFINED_D2SoundListNodeStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SoundListNodeStrc {
    intptr_t nItemKey;
    struct D2SoundListNodeStrc * pNext;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SoundListNodeStrc
#ifndef D2_DEFINED_D2SoundSmpStrc
#define D2_DEFINED_D2SoundSmpStrc
struct D2SoundSmpStrc {
    struct IDirectSoundBuffer * pDSBuffer; // IDirectSoundBuffer
    uint32_t nBufSize; // total DirectSound buffer size in bytes
    uint32_t nHalfBufSize; // half buffer size
    struct IDirectSound3DBuffer * pDS3DBuffer; // IDirectSound3DBuffer (stereo only)
    struct IKsPropertySet * pEaxInterface;
    uint8_t * pPcmData; // pointer to PCM source data
    uint32_t nPcmSize; // PCM data size in bytes
    int32_t bIsPlaying; // non-zero if buffer is currently playing
    uint32_t field_08; // unknown
    uint32_t nWritePos; // current write position
    int32_t bLoaded; // non-zero if wav data loaded into buffer
    int32_t bAtEnd; // non-zero if playback reached end
    uint32_t nLoopEnd; // loop end offset (0xFFFFFFFF = no loop)
    int32_t dwFlags;
    int32_t nVolume; // current volume level
    float fEaxObstruction;
    int bLooping; // was pDS3DBufferAlt
    uint32_t nMinBufSize; // minimum buffer size threshold
    struct D2MPQFileStrc * pStreamFile; // SFile async-stream handle; SFILE_CancelAsyncRequestsForHandle/CloseFileWrapper/GetStreamInfo
    uint32_t bFadeActive; // size 0x60 established by memset(this,0,0x60) in sReleaseInterfaces
    int32_t nFadeStartVolume; // size 0x60 established by memset(this,0,0x60) in sReleaseInterfaces
    int32_t nFadeTargetVolume; // size 0x60 established by memset(this,0,0x60) in sReleaseInterfaces
    int32_t nFadeStartTick; // size 0x60 established by memset(this,0,0x60) in sReleaseInterfaces
    int32_t nFadeEndTick; // size 0x60 established by memset(this,0,0x60) in sReleaseInterfaces
};

#endif // D2_DEFINED_D2SoundSmpStrc
#ifndef D2_DEFINED_IDirectSound3DBuffer
#define D2_DEFINED_IDirectSound3DBuffer
struct IDirectSound3DBuffer {
    struct IDirectSound3DBufferVtbl * lpVtbl;
};

#endif // D2_DEFINED_IDirectSound3DBuffer
#ifndef D2_DEFINED_IDirectSound3DBufferVtbl
#define D2_DEFINED_IDirectSound3DBufferVtbl
struct IDirectSound3DBufferVtbl {
    HRESULT (__stdcall *QueryInterface)(void *, GUID *, void * *);
    ULONG (__stdcall *AddRef)(void *);
    ULONG (__stdcall *Release)(void *);
    void * GetAllParameters;
    void * GetConeAngles;
    void * GetConeOrientation;
    void * GetConeOutsideVolume;
    void * GetMaxDistance;
    void * GetMinDistance;
    void * GetMode;
    void * GetPosition;
    void * GetVelocity;
    void * SetAllParameters;
    void * SetConeAngles;
    void * SetConeOrientation;
    void * SetConeOutsideVolume;
    HRESULT (__stdcall *SetMaxDistance)(void *, float, DWORD);
    HRESULT (__stdcall *SetMinDistance)(void *, float, DWORD);
    void * SetMode;
    HRESULT (__stdcall *SetPosition)(void *, float, float, float, DWORD);
    void * SetVelocity;
};

#endif // D2_DEFINED_IDirectSound3DBufferVtbl
#ifndef D2_DEFINED_IKsPropertySet
#define D2_DEFINED_IKsPropertySet
struct IKsPropertySet {
    struct IKsPropertySetVtbl * lpVtbl;
};

#endif // D2_DEFINED_IKsPropertySet
#ifndef D2_DEFINED_IKsPropertySetVtbl
#define D2_DEFINED_IKsPropertySetVtbl
struct IKsPropertySetVtbl {
    HRESULT (__stdcall *QueryInterface)(void *, GUID *, void * *);
    ULONG (__stdcall *AddRef)(void *);
    ULONG (__stdcall *Release)(void *);
    void * Get;
    HRESULT (__stdcall *Set)(void *, void *, ULONG, void *, ULONG, void *, ULONG);
    HRESULT (__stdcall *QuerySupport)(void *, void *, ULONG, ULONG *);
};

#endif // D2_DEFINED_IKsPropertySetVtbl
namespace D2Client::Sound {

BOOL __stdcall IsDirectSoundAvailableFor3DSoundItem();
void __fastcall ToggleSoundMixerBinaryFor3DSoundItem(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
int32_t __fastcall ToggleSoundMixerBinary();
BOOL __stdcall IsEaxAvailableForEaxItem();
void __fastcall CycleSoundMixerModeForEaxItem(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
int32_t __fastcall CycleSoundMixerMode();
float __stdcall CalcPanning(float fValue, float fMin, float fMax);
struct D2SoundChannelStrc * __stdcall GetChannelArray();
uint32_t __fastcall GetSoundId(int32_t nChannelHandle);
int __fastcall GetSoundByIndex(int32_t nChannelHandle);
int __fastcall StopSound(int32_t nSoundId);
struct D2SoundChannelStrc * __stdcall SetChannelProperties(int32_t nSoundGroup, intptr_t pListKey, struct D2SoundChannelStrc * nExcludeChannel);
struct D2SoundChannelStrc * __thiscall CalcDistance(int32_t pThis, struct D2SoundChannelStrc * nExcludeChannel);
void __fastcall PlayEnvironmentSound(int32_t nSoundId, int32_t nPosX, int32_t nPosY, int32_t nPosZ);
int __fastcall SoundPlaySound(eD2Sounds nSoundId, struct D2UnitStrc * pUnit, int32_t nDelay, int32_t nVolume, int32_t nStreamStartPos);
int __fastcall SetMasterVolume(int32_t nSoundId);
void __fastcall SetChannelPriority(int32_t nSoundId, int32_t nPriority);
int __fastcall GetSoundChannel(int32_t nSoundId);
int __stdcall IsMusicPlaying();
BOOL __stdcall GetAmbientMusicState();
int __fastcall GetSoundIdByChannelHandle(int32_t nChannelHandle);
void __stdcall PauseAll();
void __stdcall ResumeAll();
uint32_t __fastcall GetCurrentMusic(int32_t nSoundId);
BOOL __fastcall IsChannelAvailable(struct D2SoundChannelStrc * pChanA, struct D2SoundChannelStrc * pChanB, int32_t bComparePan, int32_t bCompareTime);
uint32_t __fastcall FindChannelForSound(struct D2UnitStrc * pUnit);
void PlayRandomSound();
void __fastcall StopChannelGracefully(int32_t nSoundId, int32_t nFadeTarget, int32_t nFadeDelay, uint32_t nFadeDuration);
void __fastcall UpdateAllChannels(uint32_t nFrameTime);
void __fastcall StopUnitSoundByIndex(int32_t nChannelHandle, struct D2UnitStrc * pUnit, int32_t bForceStop);
void __fastcall StopById(int32_t nChannelHandle);
void __fastcall FadeOutMusic(int32_t nSoundId);
void __stdcall StopMusic();
void __fastcall SetLeftVolume(int32_t nKeepGroup1, int32_t nKeepGroup2);
void __fastcall SetRightVolume(int32_t nKeepGroup1, int32_t nKeepGroup2);
void __stdcall DebugPrintChannels();
void __stdcall ShutdownSystem();
void __stdcall SoundChaosDebug();
BOOL __stdcall IsDirectSoundAvailable();
BOOL __stdcall IsEaxAvailable();
int32_t __fastcall PlayFootstepSound(uint32_t nFrame, uint32_t nFootstepFrame, int nModulus);
int IsCycleIndexOutside1To3();
void __stdcall TogglePauseAll();
void __fastcall UpdateEnvironmentAmbience(int32_t nTick);
// 7 internal functions (defined in .cpp)

} // namespace D2Client::Sound