#include "Source/D2Sound/Src/D2SoundFast.h"
#include "Source/D2Client/Game/Sound.h"
#include "Source/D2Client/Sound/Sound.h"
#include "Source/D2Hell/D2Hell.h"
#include "Source/D2Sound/D2SoundRoot.h"
#include "Source/D2Sound/Src/D2SoundSmp.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Sound/D2Sound.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Sound/Sound.data.h"
#include "Source/D2Sound/Src/D2SoundFast.data.h"

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_AT
#define D2_NEW_AT(T, szFile, nLine) ((T*)D2_ALLOC_AT(sizeof(T), (szFile), (nLine)))
#endif

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

namespace D2Sound::Src::D2SoundFast {
static int gnAmbientSoundEntryCount = 0x8;
D2AmbientSoundEntryStrc gAmbientSoundTable[8] = {
    { (char*)"data\\global\\music\\common\\options.wav", 0x0 },
    { (char*)"data\\global\\music\\act1\\caves.wav", 0x0 },
    { (char*)"data\\global\\music\\act1\\monastery.wav", 0x0 },
    { (char*)"data\\global\\music\\act1\\crypt.wav", 0x0 },
    { (char*)"data\\global\\music\\act2\\harem.wav", 0x0 },
    { (char*)"data\\global\\music\\act2\\tombs.wav", 0x0 },
    { (char*)"data\\global\\music\\act3\\spider.wav", 0x0 },
    { (char*)"data\\global\\music\\act3\\kurastsewer.wav", 0x0 }
};
D2AmbientSoundEntryStrc gaAmbientSoundEntryTable[8] = {
    { (char*)"data\\global\\music\\introedit.wav", 0x0 },
    { (char*)"data\\global\\music\\act5\\icecaves.wav", 0x0 },
    { (char*)"data\\global\\music\\act5\\xtemple.wav", 0x0 },
    { (char*)"data\\global\\music\\act2\\desert.wav", 0x0 },
    { (char*)"data\\global\\music\\act2\\sewer.wav", 0x0 },
    { (char*)"data\\global\\music\\act3\\kurast.wav", 0x0 },
    { (char*)"data\\global\\music\\act3\\kurastsewer.wav", 0x0 },
    { (char*)"data\\global\\music\\act4\\diablo.wav", 0x0 }
};
uint32_t gnAmbientSoundCount = 0x8;
static D2SoundSmpStrc * gpMusicStreamBuffer = 0;
} // namespace D2Sound::Src::D2SoundFast
static uint32_t gnMusicEnabled = 0;
static uint32_t gbSoundFastPathActive = 0;
namespace D2Sound::Src::D2SoundFast {
uint32_t gnAmbientSoundLanguageCode = 0;
uint32_t gbAmbientSoundLangInitialized = 0;
} // namespace D2Sound::Src::D2SoundFast
static uint32_t g_nSoundMixerType = 0;
static uint32_t g_nSoundMasterVolume = 0;
static uint32_t g_nSoundMusicVolume = 0;
static uint32_t g_nSoundPositionalBias = 0;
static uint32_t g_nSoundNpcSpeech = 0;
static uint32_t g_nSoundOptionsMusic = 0;
static _RTL_CRITICAL_SECTION gSoundEffectCritSect = {};
static D2SoundSmpStrc * gpaSoundEffectBuffers[8] = {};
static uint32_t gnSoundEffectSampleCount = 0;
static D2SoundWavCacheEntryStrc * gpWavFileCacheListHead = 0;

namespace D2Sound::Src::D2SoundFast {

static D2AmbientSoundEntryStrc * sGetAmbientSoundEntry(int32_t nIndex) {
    if (!gbAmbientSoundLangInitialized) {
      gbAmbientSoundLangInitialized = 1;
      gnAmbientSoundLanguageCode = GetLanguageCode();
    }
    if (gnAmbientSoundEntryCount != gnAmbientSoundCount) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x52);
      exit(-1);
    }

    {
      D2AmbientSoundEntryStrc* pAmbientEntry;
      if (!(nIndex < gnAmbientSoundEntryCount)) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x53);
        exit(-1);
      }

      pAmbientEntry = gaAmbientSoundEntryTable + nIndex;
      if (gnAmbientSoundLanguageCode) {
        return pAmbientEntry;
      }

      pAmbientEntry = gAmbientSoundTable + nIndex;
      return pAmbientEntry;
    }
}

} // namespace D2Sound::Src::D2SoundFast
namespace D2Sound::Sound {

void __fastcall InitMusicBuffer(BOOL bSoundInBackground) {
    static uint32_t gnMusicBufferSize;

    gnMusicBufferSize = bSoundInBackground;
    IDirectSound* pArchive = GetDirectSoundDevice();
    Storm::Source::SFile::SFileDdaInitialize(pArchive);
    Src::D2SoundFast::gpMusicStreamBuffer = Src::D2SoundSmp::CallSounds(1, gnMusicBufferSize);
}

void __stdcall FreeMusicBuffer() {
    if (Src::D2SoundFast::gpMusicStreamBuffer) {
      Src::D2SoundSmp::Free(Src::D2SoundFast::gpMusicStreamBuffer);
      Src::D2SoundFast::gpMusicStreamBuffer = 0;
    }

    Storm::Source::SFile::SFileDdaDestroy();
}

} // namespace D2Sound::Sound
namespace D2Sound::Src::D2SoundFast {

// The music stream's play step.
inline BOOL __fastcall PlayMusicFile(char * szFile, int32_t bIsLooping) {
    if (gpMusicStreamBuffer && D2SoundSmp::GetEffectiveVolume() && !D2SoundSmp::IsStreaming(gpMusicStreamBuffer) && szFile) {
      D2SoundSmp::D2SoundSmpReset(gpMusicStreamBuffer);
      D2SoundSmp::SetVolume(gpMusicStreamBuffer, 0x6e);
      if (D2SoundSmp::OpenAndStreamFile(gpMusicStreamBuffer, szFile, 0, bIsLooping)) {
        return 1;
      }
    }

    return 0;
}

BOOL __stdcall IsAmbientStreaming() {
    if (gpMusicStreamBuffer) {
      uint32_t bIsStreaming;
      bIsStreaming = D2SoundSmp::IsStreaming(gpMusicStreamBuffer);
      if (bIsStreaming) {
        return 1;
      }
    }

    return 0;
}

void __stdcall ResetAmbientSoundFlags() {
    int i = 0;
    if (gnAmbientSoundEntryCount <= 0) {
      return;
    }

    DWORD dwLangCode = gnAmbientSoundLanguageCode;

    do {
      D2AmbientSoundEntryStrc* pEntry;
      if (!gbAmbientSoundLangInitialized) {
        gbAmbientSoundLangInitialized = 1;
        dwLangCode = GetLanguageCode();
        gnAmbientSoundLanguageCode = dwLangCode;
      }
      if (gnAmbientSoundEntryCount != gnAmbientSoundCount) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x52);
        exit(-1);
      }
      if (i >= gnAmbientSoundEntryCount) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x53);
        exit(-1);
      }

      pEntry = gaAmbientSoundEntryTable + i;
      if (!dwLangCode) {
        pEntry = gAmbientSoundTable + i;
      }

      i++;
      pEntry->bPlayed = 0;
    } while (i < gnAmbientSoundEntryCount);
}

void __fastcall SetMusicEnabled(int32_t nEnabled) {
    if (nEnabled && !gnMusicEnabled) {
      ResetAmbientSoundFlags();
      gbSoundFastPathActive = 1;
    }

    gnMusicEnabled = nEnabled;
}

BOOL __stdcall GetMusicEnabled() {
    return gnMusicEnabled;
}

void __stdcall StopMusic() {
    if (!gpMusicStreamBuffer) {
      return;
    }

    gnMusicEnabled = 0;
    uint32_t bIsStreaming = D2SoundSmp::IsStreaming(gpMusicStreamBuffer);
    if (!bIsStreaming) {
      return;
    }

    D2SoundSmp::Stop(gpMusicStreamBuffer);
}

void __stdcall FadeOutMusic() {
    if (!gpMusicStreamBuffer) {
      return;
    }

    gnMusicEnabled = 0;
    uint32_t bIsStreaming = D2SoundSmp::IsStreaming(gpMusicStreamBuffer);
    if (!bIsStreaming) {
      return;
    }

    D2SoundSmp::StartFade(gpMusicStreamBuffer, 0, 200);
}

int __stdcall PlayNextAmbientSound() {
    D2AmbientSoundEntryStrc* pAmbientEntry;
    int32_t nAmbientIdx;
    EnterCriticalSection(&gSoundSmpCs);
    if (!gpMusicStreamBuffer || !D2SoundSmp::GetEffectiveVolume() || gpMusicStreamBuffer && D2SoundSmp::IsStreaming(gpMusicStreamBuffer)) {
      LeaveCriticalSection(&gSoundSmpCs);
      return 0;
    }

    BOOL bResetDone = FALSE;
    while (true) {
      for (nAmbientIdx = 0; nAmbientIdx < gnAmbientSoundEntryCount; nAmbientIdx++) {
        pAmbientEntry = sGetAmbientSoundEntry(nAmbientIdx);
        if (!pAmbientEntry->bPlayed) {
          goto play_unplayed_track;
        }
      }
      if (bResetDone) {
        gnMusicEnabled = 0;
        LeaveCriticalSection(&gSoundSmpCs);
        return 0;
      }

      ResetAmbientSoundFlags();
      bResetDone = TRUE;
      play_unplayed_track:
      if (gbSoundFastPathActive) {
        pAmbientEntry = sGetAmbientSoundEntry(0);
        gbSoundFastPathActive = 0;
      } else {
        int nRandIdx = rand() % gnAmbientSoundEntryCount;
        while (true) {
          if (!gbAmbientSoundLangInitialized) {
            gbAmbientSoundLangInitialized = 1;
            gnAmbientSoundLanguageCode = GetLanguageCode();
          }
          if (gnAmbientSoundEntryCount != gnAmbientSoundCount) {
            Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x52);
            exit(-1);
          }
          if (nRandIdx >= gnAmbientSoundEntryCount) {
            Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x53);
            exit(-1);
          }
          if (gnAmbientSoundLanguageCode) {
            pAmbientEntry = &gaAmbientSoundEntryTable[nRandIdx];
          } else {
            pAmbientEntry = &gAmbientSoundTable[nRandIdx];
          }
          if (!pAmbientEntry->bPlayed) {
            break;
          }
          if (++nRandIdx >= gnAmbientSoundEntryCount) {
            nRandIdx = 0;
          }
        }
      }

      pAmbientEntry->bPlayed = 1;
      if (PlayMusicFile(pAmbientEntry->szFilename, 0)) {
        LeaveCriticalSection(&gSoundSmpCs);
        return 1;
      }
    }
}

void __stdcall LoadRegistrySettings() {
    uint32_t dwRegValue;
    g_nSoundMusicVolume = 0x32;
    g_nSoundPositionalBias = 0x32;
    g_nSoundMixerType = 0;
    g_nSoundMasterVolume = 100;
    g_nSoundNpcSpeech = 2;
    g_nSoundOptionsMusic = 1;
    int bReadMasterVol = Storm::Source::SReg::SRegLoadValue("Diablo II", "Sound Mixer", 0, (int32_t*)&dwRegValue);
#define SOUND_MIXER_TYPE_COUNT 3
    if (bReadMasterVol && dwRegValue < SOUND_MIXER_TYPE_COUNT) {
      g_nSoundMixerType = dwRegValue;
    }

    bReadMasterVol = Storm::Source::SReg::SRegLoadValue("Diablo II", "Master Volume", 0, (int32_t*)&dwRegValue);
    if (bReadMasterVol && dwRegValue <= 0x64) {
      g_nSoundMasterVolume = dwRegValue;
    }

    bReadMasterVol = Storm::Source::SReg::SRegLoadValue("Diablo II", "Music Volume", 0, (int32_t*)&dwRegValue);
    if (bReadMasterVol && dwRegValue <= 0x64) {
      g_nSoundMusicVolume = dwRegValue;
    }

    bReadMasterVol = Storm::Source::SReg::SRegLoadValue("Diablo II", "Positional Bias", 0, (int32_t*)&dwRegValue);
    if (bReadMasterVol && dwRegValue <= 0x64) {
      g_nSoundPositionalBias = dwRegValue;
    }

    bReadMasterVol = Storm::Source::SReg::SRegLoadValue("Diablo II", "NPC Speech", 0, (int32_t*)&dwRegValue);
    if (bReadMasterVol && dwRegValue < 3) {
      g_nSoundNpcSpeech = dwRegValue;
    }

    bReadMasterVol = Storm::Source::SReg::SRegLoadValue("Diablo II", "Options Music", 0, (int32_t*)&dwRegValue);
    if (!(bReadMasterVol && dwRegValue <= 1)) {
      return;
    }

    g_nSoundOptionsMusic = dwRegValue;
}

int32_t __stdcall GetSoundMixer() {
    return g_nSoundMixerType;
}

int32_t __fastcall SetSoundMixer(int32_t nMixerType) {
    Storm::Source::SReg::SRegSaveValue("Diablo II", "Sound Mixer", 0, nMixerType);
    g_nSoundMixerType = nMixerType;
    return nMixerType;
}

int __stdcall GetMasterVolume() {
    return g_nSoundMasterVolume;
}

int32_t __fastcall SetMasterVolume(int32_t nVolume) {
    Storm::Source::SReg::SRegSaveValue("Diablo II", "Master Volume", 0, nVolume);
    g_nSoundMasterVolume = nVolume;
    return nVolume;
}

int __stdcall GetMusicVolume() {
    return g_nSoundMusicVolume;
}

int32_t __fastcall SetMusicVolume(int32_t nVolume) {
    Storm::Source::SReg::SRegSaveValue("Diablo II", "Music Volume", 0, nVolume);
    g_nSoundMusicVolume = nVolume;
    return nVolume;
}

int __stdcall GetPositionalBias() {
    return g_nSoundPositionalBias;
}

int32_t __fastcall SetPositionalBias(int32_t nBias) {
    Storm::Source::SReg::SRegSaveValue("Diablo II", "Positional Bias", 0, nBias);
    g_nSoundPositionalBias = nBias;
    return nBias;
}

int __stdcall GetNpcSpeech() {
    return g_nSoundNpcSpeech;
}

int32_t __fastcall SetNpcSpeech(int32_t nNpcSpeech) {
    Storm::Source::SReg::SRegSaveValue("Diablo II", "NPC Speech", 0, nNpcSpeech);
    g_nSoundNpcSpeech = nNpcSpeech;
    return nNpcSpeech;
}

int __stdcall GetOptionsMusic() {
    return g_nSoundOptionsMusic;
}

int32_t __fastcall SetOptionsMusic(int32_t nOptionsMusic) {
    Storm::Source::SReg::SRegSaveValue("Diablo II", "Options Music", 0, nOptionsMusic);
    g_nSoundOptionsMusic = nOptionsMusic;
    return nOptionsMusic;
}

void __stdcall InitSoundEffectBuffers() {
    IDirectSound* dwSpeakerFlag = GetDirectSoundDevice();
    if (!(dwSpeakerFlag && !gnSoundEffectSampleCount)) {
      return;
    }

    InitializeCriticalSection(&gSoundEffectCritSect);
    D2SoundSmp::SetGlobalVolume(0xff);
    int nBufferIdx = 0;
    do {
      int* pSoundBuffer;
      pSoundBuffer = (int*)D2SoundSmp::CallSounds((uint32_t)(nBufferIdx < 4), 0);
      gpaSoundEffectBuffers[nBufferIdx] = (D2SoundSmpStrc*)pSoundBuffer;
      nBufferIdx++;
    } while (nBufferIdx < 8);

    gnSoundEffectSampleCount = 1;
}

void __fastcall LoadWavFile(char * szText) {
    WAVEFORMATEX sWaveFormat;
    uint32_t nAllocSize;
    if (!gnSoundEffectSampleCount) {
      return;
    }

    int* pArchive = (int*)D2Hell::D2FileAllocAndLoadD2File(nullptr, szText, &nAllocSize, ".\\Src\\D2SoundFast.cpp", 0x77);
    if (!pArchive) {
      return;
    }

    uint32_t nRawSize = nAllocSize;
    D2SoundSmp::ParseWavHeader(pArchive, &nRawSize, &sWaveFormat);
    if (sWaveFormat.nSamplesPerSec != 0x5622) {
      return;
    }

    D2SoundWavCacheEntryStrc* pWavEntry = D2_NEW_AT(D2SoundWavCacheEntryStrc, ".\\Src\\D2SoundFast.cpp", 0x85);
    pWavEntry->pNext = gpWavFileCacheListHead;
    pWavEntry->pWavData = pArchive;
    pWavEntry->nDataSize = nAllocSize;
    gpWavFileCacheListHead = pWavEntry;
    pWavEntry->bStereo = (uint32_t)(sWaveFormat.nChannels == 2);
    strcpy((char*)pWavEntry, szText);
}

void __fastcall PlaySoundEffect(uint8_t * szSoundFile) {
    if (!gnSoundEffectSampleCount) {
      return;
    }

    EnterCriticalSection(&gSoundEffectCritSect);
    for (D2SoundWavCacheEntryStrc* pEntry = gpWavFileCacheListHead; pEntry; pEntry = pEntry->pNext) {
      if (!strcmp(pEntry->szFileName, (char*)szSoundFile)) {
        int i;
        for (i = 0; i < (int)_countof(gpaSoundEffectBuffers); i++) {
          if (gpaSoundEffectBuffers[i]->dwFlags == pEntry->bStereo && !D2SoundSmp::IsPlaying(gpaSoundEffectBuffers[i])) {
            break;
          }
        }

        if (i < 8) {
          D2SoundSmpStrc* pSoundBuffer = gpaSoundEffectBuffers[i];
          D2SoundSmp::D2SoundSmpReset(pSoundBuffer);
          D2SoundSmp::LoadWavDataIntoBuffer(pSoundBuffer, pEntry->pWavData, pEntry->nDataSize);
          D2SoundSmp::SetVolume(pSoundBuffer, 0xff);
          D2SoundSmp::Play(pSoundBuffer);
        }

        break;
      }
    }

    LeaveCriticalSection(&gSoundEffectCritSect);
}

BOOL __stdcall IsAnySoundEffectPlaying() {
    if (!gnSoundEffectSampleCount) {
      return 0;
    }

    int** ppSoundBuffer = (int**)gpaSoundEffectBuffers;
    do {
      int32_t bIsPlaying;
      bIsPlaying = D2SoundSmp::IsPlaying((D2SoundSmpStrc*)*ppSoundBuffer);
      if (bIsPlaying) {
        return 1;
      }

      ppSoundBuffer++;
    } while ((intptr_t)ppSoundBuffer < (intptr_t)((char*)&gpaSoundEffectBuffers + sizeof(gpaSoundEffectBuffers)));

    return 0;
}

void __stdcall FadeOutAllSoundEffects() {
    if (!gnSoundEffectSampleCount) {
      return;
    }

    D2SoundSmpStrc** ppSoundBuffer = gpaSoundEffectBuffers;
    do {
      int32_t bIsPlaying;
      bIsPlaying = D2SoundSmp::IsPlaying(*ppSoundBuffer);
      if (bIsPlaying) {
        D2SoundSmp::StartFade(*ppSoundBuffer, 0, 200);
      }

      ppSoundBuffer++;
    } while ((intptr_t)ppSoundBuffer < (intptr_t)((char*)&gpaSoundEffectBuffers + sizeof(gpaSoundEffectBuffers)));
}

int __stdcall IsSoundEffectsInitialized() {
    return gnSoundEffectSampleCount;
}

void __stdcall FreeSoundEffectBuffers() {
    if (!gnSoundEffectSampleCount) {
      return;
    }

    D2SoundSmpStrc** ppSoundBuffer = gpaSoundEffectBuffers;
    do {
      D2SoundSmp::Stop(*ppSoundBuffer);
      ppSoundBuffer++;
    } while ((intptr_t)ppSoundBuffer < (intptr_t)((char*)&gpaSoundEffectBuffers + sizeof(gpaSoundEffectBuffers)));

    ppSoundBuffer = gpaSoundEffectBuffers;
    do {
      D2SoundSmp::Free(*ppSoundBuffer);
      *ppSoundBuffer = 0;
      ppSoundBuffer++;
    } while ((intptr_t)ppSoundBuffer < (intptr_t)((char*)&gpaSoundEffectBuffers + sizeof(gpaSoundEffectBuffers)));

    while (gpWavFileCacheListHead) {
      D2SoundWavCacheEntryStrc* nNextCacheEntry;
      nNextCacheEntry = gpWavFileCacheListHead->pNext;
      if (gpWavFileCacheListHead->pWavData) {
        D2_FREE_AT(gpWavFileCacheListHead->pWavData, ".\\Src\\D2SoundFast.cpp", 0x62);
      }

      D2_FREE_AT(gpWavFileCacheListHead, ".\\Src\\D2SoundFast.cpp", 99);
      gpWavFileCacheListHead = nNextCacheEntry;
    }

    gnSoundEffectSampleCount = 0;
    DeleteCriticalSection(&gSoundEffectCritSect);
}

void Unknown1() {

}

} // namespace D2Sound::Src::D2SoundFast