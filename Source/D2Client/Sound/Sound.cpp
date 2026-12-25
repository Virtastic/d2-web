#include "Source/D2Client/Sound/Sound.h"
#include "Source/D2Client/Game/Env.h"
#include "Source/D2Client/Game/Game.h"
#include "Source/D2Client/Game/Sound.h"
#include "Source/D2Client/Sound/SoundHdr.h"
#include "Source/D2Client/UI/ui.h"
#include "Source/D2Client/Unit/Player.h"
#include "Source/D2Client/Unit/UnitSnd.h"
#include "Source/D2Client/Utils.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Sound/D2Sound.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/Sound/Sound.data.h"
#include "Source/D2Client/Sound/SoundInst.data.h"

#ifndef min
#define min(a, b) (((a) < (b)) ? (a) : (b))
#endif
#ifndef max
#define max(a, b) (((a) > (b)) ? (a) : (b))
#endif

static LONG gnSoundMixerBusy = 0;
int pAudioDeviceContext = 0;
static uint32_t gnSoundChannelIndex = 0;
static uint32_t gnSoundChannelPlaybackState = 0;
static int32_t gnAmbientEventSoundId = 0;
static unsigned int gnAmbientEventDelay = {};
int32_t gnAmbientEventLastTick = 0;

namespace D2Client::Sound {

BOOL __stdcall IsDirectSoundAvailableFor3DSoundItem() {
    return ::D2Client::Sound::IsDirectSoundAvailable();
}

void __fastcall ToggleSoundMixerBinaryFor3DSoundItem(D2EscMenuItemStrc * pItem, D2UIMouseMsgStrc * pMsg) {
    ToggleSoundMixerBinary();
}

BOOL __stdcall IsEaxAvailableForEaxItem() {
    return ::D2Client::Sound::IsEaxAvailable();
}

void __fastcall CycleSoundMixerModeForEaxItem(D2EscMenuItemStrc * pItem, D2UIMouseMsgStrc * pMsg) {
    CycleSoundMixerMode();
}

float __stdcall CalcPanning(float fValue, float fMin, float fMax) {
    float fLow = max(fValue, fMin); // windef.h min/max macros
    return min(fLow, fMax); // windef.h min/max macros
}

void __stdcall SoundChaosDebug() {
    gbSoundChaosEnabled = (uint32_t)!gbSoundChaosEnabled;
    if (gbSoundChaosEnabled) {
      return;
    }

    DebugPrintChannels();
}

int32_t __fastcall ToggleSoundMixerBinary() {
    if (!GAME::Sound::pAudioMixerInterface || gnSoundMixerBusy) {
      return 0;
    }

    InterlockedIncrement(&gnSoundMixerBusy);
    int32_t nMixer = D2Sound::Src::D2SoundFast::GetSoundMixer();
    int32_t nNewMixer;
    if (!nMixer) {
      nNewMixer = 1;
    } else {
      nNewMixer = 0;
    }
    D2Sound::Src::D2SoundSmp::FreeSoundBuffer(0xb4);
    BOOL bResult = GAME::Sound::SetSoundMixer(nNewMixer);
    if (!bResult) {
      GAME::Sound::SetSoundMixer(nMixer);
    }

    D2Sound::Src::D2SoundSmp::SetGlobalVolume(0xff);
    InterlockedDecrement(&gnSoundMixerBusy);
    return bResult;
}

int32_t __fastcall CycleSoundMixerMode() {
    if (!GAME::Sound::pAudioMixerInterface || gnSoundMixerBusy) {
      return 0;
    }

    InterlockedIncrement(&gnSoundMixerBusy);
    int32_t nMixer = D2Sound::Src::D2SoundFast::GetSoundMixer();
    int32_t nNewMixer;
    if (nMixer == 2) {
      nNewMixer = 1;
    } else {
      nNewMixer = 2;
    }
    D2Sound::Src::D2SoundSmp::FreeSoundBuffer(0xb4);
    BOOL bResult = GAME::Sound::SetSoundMixer(nNewMixer);
    if (!bResult) {
      GAME::Sound::SetSoundMixer(nMixer);
    }

    D2Sound::Src::D2SoundSmp::SetGlobalVolume(0xff);
    InterlockedDecrement(&gnSoundMixerBusy);
    return bResult;
}

int32_t __fastcall PlayFootstepSound(uint32_t nFrame, uint32_t nFootstepFrame, int nModulus) {
    uint32_t nMod1;
    uint32_t nMod2 = nModulus - 1;
    if (!(nModulus & nMod2)) {
      nMod1 = nMod2 & nFrame;
      nMod2 &= nFootstepFrame;
    } else {
      nMod1 = (int)nFrame % nModulus;
      nMod2 = (int)nFootstepFrame % nModulus;
    }

    int nDist = nMod2 - nMod1;
    int nForwardDist = nDist < 0 ? -nDist : nDist;
    nDist -= nModulus;
    int nBackDist = nDist < 0 ? -nDist : nDist;
    nDist = nMod1 - nMod2 - nModulus;
    int nWrapDist = nDist < 0 ? -nDist : nDist;
    return min(min(nForwardDist, nBackDist), nWrapDist);
}

int IsCycleIndexOutside1To3() {
    int32_t nCycleIndex = D2Common::Environment::DrlgEnvGetCycleIndexFromAct(GAME::Game::sgpDrlgAct);
    return (uint32_t)(nCycleIndex < 1 || nCycleIndex > 3);
}

static void sSetVolumeForChannel(int32_t nChannelIndex) {
    int nSoundHdrOffset = nChannelIndex * 4 + 0xa9c;
    int nCount = 3;
    do {
      SoundHdr::AdjustReferenceCount(nSoundHdrOffset, 1);
      SoundHdr::AdjustReferenceCount(nSoundHdrOffset + 0x18, 1);
      nSoundHdrOffset += 0x30;
      nCount--;
    } while (nCount);
}

void __stdcall TogglePauseAll() {
    gnAmbienceLevelId = 0;
    gnAmbientEventSoundId = 0;
    gnAmbientEventDelay = 0;
    gnAmbientEventLastTick = 0;
    if (gnActiveSoundChannelCount) {
      StopById(gnActiveSoundChannelCount);
      gnActiveSoundChannelCount = 0;
    }

    gnSoundChannelIndex = 0;
    if (pAudioDeviceContext) {
      StopById(pAudioDeviceContext);
      pAudioDeviceContext = 0;
    }

    gnSoundChannelPlaybackState = 0;
}

void __fastcall UpdateEnvironmentAmbience(int32_t nTick) {
    if (!GAME::Sound::IsInitialized()) {
      return;
    }

    eD2LevelId eLevelId = SoundHdr::GetCurrentLevelId();
    if (eLevelId == LEVEL_None) {
      return;
    }

    eD2Sounds eAmbience = SOUND_NONE;
    int32_t nEventSoundId = 0;
    int nRainVolume = 0;
    BOOL bNight;
    switch (D2Common::Environment::DrlgEnvGetCycleIndexFromAct(GAME::Game::sgpDrlgAct)) {
      case 1:
      case 2:
      case 3:
        bNight = FALSE;
        break;
      default:
        bNight = TRUE;
        break;
    }

    uint32_t nSoundEnvIndex = SoundHdr::GetSoundEnv();
    D2SoundEnvironTxt* pSoundEnvLine = SoundHdr::GetSoundEnvironLine(nSoundEnvIndex);
    if (pSoundEnvLine) {
      if (bNight) {
        nEventSoundId = pSoundEnvLine->Night_Event;
        eAmbience = pSoundEnvLine->Night_Ambience;
      } else {
        nEventSoundId = pSoundEnvLine->Day_Event;
        eAmbience = pSoundEnvLine->Day_Ambience;
      }
    }

    uint32_t nRainState = Draw::Weather::CanHaveRain() ? 0x40 : 0;
    if ((Draw::Weather::CanHaveRain() ? Draw::Weather::FloatPassthrough() : 0.0f) != 0.0f) {
      float fRain = !Draw::Weather::CanHaveRain() ? 0.0f : Draw::Weather::FloatPassthrough();
      nRainVolume = (int)(fRain * 255.0);
    }

    if (eAmbience != gnSoundChannelIndex) {
      BOOL bCrossFade = FALSE;
      if (eAmbience == pSoundEnvLine->Day_Ambience && gnSoundChannelIndex == pSoundEnvLine->Night_Ambience) {
        bCrossFade = TRUE;
      }
      if (eAmbience == pSoundEnvLine->Night_Ambience && gnSoundChannelIndex == pSoundEnvLine->Day_Ambience) {
        bCrossFade = TRUE;
      }

      if (bCrossFade) {
        StopChannelGracefully(gnActiveSoundChannelCount, 0, 0, 0xfa);
      } else {
        SetLeftVolume(eAmbience, nRainState);
        SetRightVolume(nEventSoundId, 0);
      }

      if (eAmbience != gnSoundChannelIndex) {
        if (eAmbience) {
          gnActiveSoundChannelCount = SoundPlaySound(eAmbience, nullptr, 0, 0, 0);
          if (bCrossFade) {
            SetChannelPriority(gnActiveSoundChannelCount, 0);
            StopChannelGracefully(gnActiveSoundChannelCount, 0xff, 0, 0xfa);
          }
          gnSoundChannelIndex = eAmbience;
        } else {
          gnActiveSoundChannelCount = 0;
          gnSoundChannelIndex = SOUND_NONE;
        }
      }
    }

    if (nRainState) {
      if (nRainVolume && !pAudioDeviceContext) {
        pAudioDeviceContext = SoundPlaySound(gnSoundChannelPlaybackState, nullptr, 0, 0, 0);
        if (pAudioDeviceContext) {
          SetChannelPriority(pAudioDeviceContext, nRainVolume);
        }
      }

      if (pAudioDeviceContext) {
        int nCurrentVolume = Sound::SetMasterVolume(pAudioDeviceContext);
        int nNextVolume;
        if (nRainVolume > nCurrentVolume) {
          nNextVolume = nRainVolume < nCurrentVolume + 6 ? nRainVolume : nCurrentVolume + 6;
        } else {
          nNextVolume = nRainVolume > nCurrentVolume - 6 ? nRainVolume : nCurrentVolume - 6;
        }

        if (nNextVolume) {
          SetChannelPriority(pAudioDeviceContext, nNextVolume);
        } else {
          StopById(pAudioDeviceContext);
          pAudioDeviceContext = 0;
        }
      }

      gnSoundChannelPlaybackState = nRainState;
    } else {
      StopById(pAudioDeviceContext);
      pAudioDeviceContext = 0;
      gnSoundChannelPlaybackState = 0;
    }

    GAME::Sound::SetEaxEnvironment(nSoundEnvIndex);
    if (nEventSoundId) {
      if (nEventSoundId != gnAmbientEventSoundId) {
        gnAmbientEventDelay = _Utils::RollRandomNumberTimesTwo((uint32_t)pSoundEnvLine->Event_Delay / 3) + pSoundEnvLine->Event_Delay;
        gnAmbientEventLastTick = nTick - _Utils::RollRandomNumerUpToArgument(gnAmbientEventDelay);
        gnAmbientEventSoundId = nEventSoundId;
      }

      if ((uint32_t)(nTick - gnAmbientEventLastTick) >= gnAmbientEventDelay) {
        int nSoundHandle = SoundPlaySound(gnAmbientEventSoundId, nullptr, 0, 0, 0);
        if (nSoundHandle) {
          int nSign = _Utils::RollRandomNumerUpToArgument(2) ? 1 : -1;
          int nPanX = _Utils::RollRandomNumber(0x1c2, 0x2ee) * nSign;
          int nPanY = _Utils::RollRandomNumberTimesTwo(100);
          PlayEnvironmentSound(nSoundHandle, nPanX, nPanY, 0);
          gnAmbientEventLastTick = nTick;
          gnAmbientEventDelay = _Utils::RollRandomNumberTimesTwo((uint32_t)pSoundEnvLine->Event_Delay / 3) + pSoundEnvLine->Event_Delay;
        }
      }
    }

    if (eLevelId != gnAmbienceLevelId) {
      int nMaterial1 = pSoundEnvLine->Material_1;
      int nMaterial2 = pSoundEnvLine->Material_2;
      for (int nSound = SOUND_ALKOR_ACT3_Q5_EARLY_VA; nSound < 0xb3d; nSound += 4) {
        SoundHdr::ClearReferenceCounts(nSound);
      }

      if (nMaterial1) {
        sSetVolumeForChannel(nMaterial1);
      }

      if (nMaterial2) {
        sSetVolumeForChannel(nMaterial2);
      }

      gnAmbienceLevelId = eLevelId;
    }
}

} // namespace D2Client::Sound

