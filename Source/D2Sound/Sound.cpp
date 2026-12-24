#include "Source/D2Sound/DSoundInterfaces.h"
#include "Source/D2Sound/Sound.h"
#include "Source/D2Client/Game/Sound.h"
#include "Source/D2Client/Sound/Sound.h"
#include "Source/D2Sound/D2SoundRoot.h"
#include "Source/D2Sound/D2SoundUntil.h"
#include "Source/D2Sound/Src/D2SoundFast.h"
#include "Source/D2Sound/Src/D2SoundSmp.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/Fog/Fog.h"
#include "Source/globals/globals.h"
#include "Source/D2Sound/D2Sound.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Sound/Sound.data.h"
#include "Source/D2Sound/Src/D2SoundSmp.data.h"

static BOOL gbSoundInBackground = 0;
static IDirectSound3DBuffer * gpEAXInterface1 = 0;
static IDirectSoundBuffer * gpEAXInterface2 = 0;
static IDirectSoundBuffer * gpDSoundPrimaryBuffer = 0;
_RTL_CRITICAL_SECTION gSoundSmpCs = {};
static uint32_t gnDirectSoundInitialized = 0;
IDirectSound * gpDirectSound = 0;
BOOL gbDSoundPrimaryBufferMode = 0;
BOOL gbSound3DEnabled = 0;
int gnSoundQualityMode = 0;
uint32_t g_bEAXEnabled = 0;
static uint32_t gbDirectSoundCritSecInitialized = 0;
static uint32_t gbDirectSoundDelayWorkaround = 0;

namespace D2Sound::Sound {

// Part of DirectSound shutdown sequence.
void __stdcall ReleaseEAXInterfaces() {
    if (gpDirectSoundEAXInterface) {
      gpDirectSoundEAXInterface->Release();
      gpDirectSoundEAXInterface = 0;
    }
    if (gpEAXInterface1) {
      gpEAXInterface1->Release();
      gpEAXInterface1 = 0;
    }
    if (!gpEAXInterface2) {
      return;
    }

    gpEAXInterface2->Release();
    gpEAXInterface2 = 0;
}

// Two modes: gnSoundQualityMode==1 (simple: vol/distance/flags), ==2 (full: 14 reverb properties including
// decay, reflections, room size).
void __fastcall ApplyEAXEnvironment(D2SoundEaxEnvironStrc * pEnviron) {
    float fAttenuation;
    int nFlags;
    if (!(gbSound3DEnabled && gpDirectSoundEAXInterface)) {
      return;
    }
    if (gnSoundQualityMode == 1) {
      fAttenuation = Src::D2SoundSmp::ClampAttenuation((float)pEnviron->nRoom);
      gpDirectSoundEAXInterface->Set(gEAXPropertyGuid_Reserved1, 1, nullptr, 0, pEnviron, 4);
      gpDirectSoundEAXInterface->Set(gEAXPropertyGuid_Reserved1, 2, nullptr, 0, &fAttenuation, 4);
      gpDirectSoundEAXInterface->Set(gEAXPropertyGuid_Reserved1, 3, nullptr, 0, &pEnviron->fDecayTime, 4);
    }
#define SOUND_EAX_SET_IS_EAX2 (gnSoundQualityMode == 2)
    if (SOUND_EAX_SET_IS_EAX2) {
      nFlags = 0x20;
      gpDirectSoundEAXInterface->Set(gEAXPropertyGuid_Reserved2, 0xb, nullptr, 0, pEnviron, 4);
      gpDirectSoundEAXInterface->Set(gEAXPropertyGuid_Reserved2, 0xf, nullptr, 0, &nFlags, 4);
      gpDirectSoundEAXInterface->Set(gEAXPropertyGuid_Reserved2, 0xb, nullptr, 0, pEnviron, 4);
      gpDirectSoundEAXInterface->Set(gEAXPropertyGuid_Reserved2, 0xc, nullptr, 0, &pEnviron->fEnvSize, 4);
      gpDirectSoundEAXInterface->Set(gEAXPropertyGuid_Reserved2, 0xd, nullptr, 0, &pEnviron->fEnvDiffusion, 4);
      gpDirectSoundEAXInterface->Set(gEAXPropertyGuid_Reserved2, 2, nullptr, 0, &pEnviron->nRoom, 4);
      gpDirectSoundEAXInterface->Set(gEAXPropertyGuid_Reserved2, 3, nullptr, 0, &pEnviron->nRoomHF, 4);
      gpDirectSoundEAXInterface->Set(gEAXPropertyGuid_Reserved2, 5, nullptr, 0, &pEnviron->fDecayTime, 4);
      gpDirectSoundEAXInterface->Set(gEAXPropertyGuid_Reserved2, 6, nullptr, 0, &pEnviron->fDecayHFRatio, 4);
      gpDirectSoundEAXInterface->Set(gEAXPropertyGuid_Reserved2, 7, nullptr, 0, &pEnviron->nReflections, 4);
      gpDirectSoundEAXInterface->Set(gEAXPropertyGuid_Reserved2, 8, nullptr, 0, &pEnviron->fReflectionsDelay, 4);
      gpDirectSoundEAXInterface->Set(gEAXPropertyGuid_Reserved2, 9, nullptr, 0, &pEnviron->nReverb, 4);
      gpDirectSoundEAXInterface->Set(gEAXPropertyGuid_Reserved2, 10, nullptr, 0, &pEnviron->fReverbDelay, 4);
      gpDirectSoundEAXInterface->Set(gEAXPropertyGuid_Reserved2, 4, nullptr, 0, &pEnviron->fRoomRolloff, 4);
      gpDirectSoundEAXInterface->Set(gEAXPropertyGuid_Reserved2, 0xe, nullptr, 0, &pEnviron->fAirAbsorptionHF, 4);
    }

    g_bEAXEnabled = (uint32_t)(pEnviron->nRoom == -10000);
}

void __stdcall ShutdownDirectSound() {
    gnDirectSoundInitialized = 0;
    Src::D2SoundSmp::SetGlobalVolume(0);
    FreeMusicBuffer();
    StopSoundThread();
    ReleaseEAXInterfaces();
    if (gpDSoundPrimaryBuffer) {
      gpDSoundPrimaryBuffer->Release();
      gpDSoundPrimaryBuffer = 0;
    }
    if (gpDirectSound) {
      gpDirectSound->Release();
      gpDirectSound = 0;
    }
    if (!gbDirectSoundCritSecInitialized) {
      return;
    }

    DeleteCriticalSection(&gSoundSmpCs);
    gbDirectSoundCritSecInitialized = 0;
}

void __stdcall InitDirectSound() {
    static DSCAPS gDSoundCapsBuffer = {};

    char* szErrorMsg;
    if (gbDSoundPrimaryBufferMode && gbDirectSoundDelayWorkaround) {
      return;
    }
    if (gbDirectSoundCritSecInitialized) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x53);
      exit(-1);
    }

    InitializeCriticalSection(&gSoundSmpCs);
    gbDirectSoundCritSecInitialized = 1;
    int hResultCall = DirectSoundCreate(0, &gpDirectSound, 0);
    if (hResultCall < 0) {
      szErrorMsg = GetDirectSoundErrorString(hResultCall);
      Fog::Src::LogManager::LogFileWriteStringToFile("DirectSound error: %s returned on DirectSoundCreate", szErrorMsg);
      ShutdownDirectSound();
      return;
    }

    HRESULT hResultDSCall = gpDirectSound->SetCooperativeLevel(D2gfx::D2GFX::GetHwnd(), 2);
    if (hResultDSCall < 0) {
      szErrorMsg = GetDirectSoundErrorString(hResultDSCall);
      Fog::Src::LogManager::LogFileWriteStringToFile("DirectSound error: %s returned on SetCooperativeLevel", szErrorMsg);
      ShutdownDirectSound();
      return;
    }

    DSBUFFERDESC tPrimaryBufferDesc;
    memset(&tPrimaryBufferDesc, 0, sizeof(tPrimaryBufferDesc));
    tPrimaryBufferDesc.dwSize = sizeof(tPrimaryBufferDesc);
    tPrimaryBufferDesc.dwFlags = 1;
    if (gbDSoundPrimaryBufferMode) {
      tPrimaryBufferDesc.dwFlags = 0x11;
    }

    tPrimaryBufferDesc.dwBufferBytes = 0;
    tPrimaryBufferDesc.lpwfxFormat = 0;
    hResultDSCall = gpDirectSound->CreateSoundBuffer(&tPrimaryBufferDesc, (void**)&gpDSoundPrimaryBuffer, nullptr);
    if (hResultDSCall < 0) {
      szErrorMsg = GetDirectSoundErrorString(hResultDSCall);
      Fog::Src::LogManager::LogFileWriteStringToFile("........DirectSound progress: %s returned on failed CreateSoundBuffer", szErrorMsg);
      ShutdownDirectSound();
      return;
    }

    gDSoundCapsBuffer.dwSize = 0x60;
    hResultDSCall = gpDirectSound->GetCaps(&gDSoundCapsBuffer);
    if (hResultDSCall < 0) {
      szErrorMsg = GetDirectSoundErrorString(hResultDSCall);
      Fog::Src::LogManager::LogFileWriteStringToFile("........DirectSound progress: %s returned on failed GetCaps", szErrorMsg);
      ShutdownDirectSound();
      return;
    }
    if (gbDSoundPrimaryBufferMode && gDSoundCapsBuffer.dwMaxHw3DAllBuffers < 0x10) {
      Fog::Src::LogManager::LogFileWriteStringToFile("........DirectSound progress: %d buffers available is less than min needed %d buffers for 3d sound", gDSoundCapsBuffer.dwMaxHw3DAllBuffers, 0x10);
      ShutdownDirectSound();
      return;
    }

    WAVEFORMATEX tPrimaryFormat;
    memset(&tPrimaryFormat, 0, sizeof(tPrimaryFormat));
    tPrimaryFormat.wFormatTag = 1;
    tPrimaryFormat.nChannels = 2;
    tPrimaryFormat.nSamplesPerSec = 0x5622;
    tPrimaryFormat.wBitsPerSample = 0x10;
    tPrimaryFormat.nBlockAlign = 4;
    tPrimaryFormat.nAvgBytesPerSec = 0x15888;
    hResultDSCall = gpDSoundPrimaryBuffer->SetFormat(&tPrimaryFormat);
    if (hResultDSCall < 0) {
      szErrorMsg = GetDirectSoundErrorString(hResultDSCall);
      Fog::Src::LogManager::LogFileWriteStringToFile("........DirectSound progress: %s returned on failed SetFormat", szErrorMsg);
      gpDSoundPrimaryBuffer->Release();
      ShutdownDirectSound();
      return;
    }

    gnSoundQualityMode = 0;
    if (gbSound3DEnabled) {
      WAVEFORMATEX tSecondaryFormat;
      Src::D2SoundSmp::InitWaveFormat(&tSecondaryFormat, 1);
      DSBUFFERDESC tEaxBufferDesc;
      memset(&tEaxBufferDesc, 0, sizeof(tEaxBufferDesc));
      tEaxBufferDesc.dwSize = sizeof(tEaxBufferDesc);
      tEaxBufferDesc.dwBufferBytes = 0x400;
      tEaxBufferDesc.dwFlags = 0x12;
      tEaxBufferDesc.lpwfxFormat = &tSecondaryFormat;
      ULONG nEAXSupport;
      if (!gnSoundQualityMode) {
        if (gpDirectSound->CreateSoundBuffer(&tEaxBufferDesc, (void**)&gpEAXInterface2, nullptr) >= 0
            && gpEAXInterface2->QueryInterface((GUID*)&gIID_IDirectSound3DBuffer, (void**)&gpEAXInterface1) >= 0
            && gpEAXInterface1->QueryInterface((GUID*)&gIID_IKsPropertySet, (void**)&gpDirectSoundEAXInterface) >= 0
            && gpDirectSoundEAXInterface->QuerySupport(gEAXPropertyGuid_Reserved2, 1, &nEAXSupport) >= 0
            && (nEAXSupport & 3) == 3
            && ToggleEAXEnvironmentPreset(2)) {
          gnSoundQualityMode = 2;
        } else {
          ReleaseEAXInterfaces();
        }
      }
      if (!gnSoundQualityMode) {
        if (gpDirectSound->CreateSoundBuffer(&tEaxBufferDesc, (void**)&gpEAXInterface2, nullptr) >= 0
            && gpEAXInterface2->QueryInterface((GUID*)&gIID_IDirectSound3DBuffer, (void**)&gpEAXInterface1) >= 0
            && gpEAXInterface1->QueryInterface((GUID*)&gIID_IKsPropertySet, (void**)&gpDirectSoundEAXInterface) >= 0
            && gpDirectSoundEAXInterface->QuerySupport(gEAXPropertyGuid_Reserved1, 0, &nEAXSupport) >= 0
            && (nEAXSupport & 3) == 3
            && ToggleEAXEnvironmentPreset(1)) {
          gnSoundQualityMode = 1;
        } else {
          ReleaseEAXInterfaces();
        }
      }
      if (!gnSoundQualityMode) {
        Fog::Src::LogManager::LogFileWriteStringToFile("........DirectSound progress: Unsupported EAX or EAX emulation");
        ShutdownDirectSound();
        return;
      }
    }

    DSBCAPS sPrimaryBufferCaps;
    memset(&sPrimaryBufferCaps, 0, sizeof(sPrimaryBufferCaps));
    sPrimaryBufferCaps.dwSize = sizeof(sPrimaryBufferCaps);
    gpDSoundPrimaryBuffer->GetCaps(&sPrimaryBufferCaps);
    Src::D2SoundSmp::ClearBuffer(gpDSoundPrimaryBuffer, 0, sPrimaryBufferCaps.dwBufferBytes);
    gpDSoundPrimaryBuffer->Play(0, 0, 1);
    Src::D2SoundSmp::CreateSoundThread();
    InitMusicBuffer(gbSoundInBackground);
    Src::D2SoundFast::LoadRegistrySettings();
    Src::D2SoundSmp::SetGlobalVolume(0xff);
    gnDirectSoundInitialized = 1;
}

void __fastcall Init(uint32_t dwLanguageCode, BOOL bSoundInBackground) {
    LanguageCode = dwLanguageCode;
    gbSoundInBackground = bSoundInBackground;
    if (gnDirectSoundInitialized) {
      return;
    }

    gbDSoundPrimaryBufferMode = 1;
    gbSound3DEnabled = 1;
    InitDirectSound();
    if (gnDirectSoundInitialized) {
      return;
    }

    gbDSoundPrimaryBufferMode = 1;
    gbSound3DEnabled = 0;
    InitDirectSound();
    if (gnDirectSoundInitialized) {
      return;
    }

    gbDSoundPrimaryBufferMode = 0;
    gbSound3DEnabled = 0;
    InitDirectSound();
    if (gnDirectSoundInitialized) {
      return;
    }

    Fog::Src::LogManager::LogFileWriteStringToFile("\tCouldn\'t initialize DirectSound");
}

} // namespace D2Sound::Sound