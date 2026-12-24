#include "Source/D2Sound/DSoundInterfaces.h"
#include "Source/D2Sound/Src/D2SoundSmp.h"
#include "Source/D2Client/Sound/Sound.h"
#include "Source/D2Sound/D2SoundRoot.h"
#include "Source/D2Sound/D2SoundUntil.h"
#include "Source/D2Sound/Sound.h"
#include "Source/D2Sound/Src/D2SoundFast.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Sound/D2Sound.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Sound/Sound.data.h"
#include "Source/D2Sound/Src/D2SoundSmp.data.h"
#if defined(__EMSCRIPTEN__)
#include "Source/Win32Posix/Win32PosixLockstep.h"
#endif

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_AT
#define D2_NEW_AT(T, szFile, nLine) ((T*)D2_ALLOC_AT(sizeof(T), (szFile), (nLine)))
#endif

static uint8_t gEAXPropertyGuid_Obstruction[16] = {
    0xa7,
    0xa6,
    0x6,
    0x3,
    0x24,
    0xb2,
    0xd2,
    0x11,
    0x99,
    0xe5,
    0x0,
    0x0,
    0xe8,
    0xd8,
    0xc7,
    0x22
};
uint8_t gEAXPropertyGuid_Reserved1[16] = {
    0xc1,
    0x6f,
    0x4e,
    0x4a,
    0x41,
    0xc3,
    0xd1,
    0x11,
    0xb7,
    0x3a,
    0x44,
    0x45,
    0x53,
    0x54,
    0x0,
    0x0
};
static uint8_t gaEAXPropertyGuid_ObstructionParams[9] = {
    0xc0,
    0x6f,
    0x4e,
    0x4a,
    0x41,
    0xc3,
    0xd1,
    0x11,
    0xb7
};
float gnSoundQuality_Low = 100;
static int32_t gnSoundGlobalVolume = 0xff;
static uint32_t g_nSoundSampleParam = 0;
static D2SoundListNodeStrc * gpSoundSampleList = 0;
// SetEvent(it) and CloseHandle.
static HANDLE ghSoundThreadStopEvent = 0;
static HANDLE ghSoundThread = 0;

namespace D2Sound::Sound {

void __stdcall StopSoundThread() {
    if (!(ghSoundThread && ghSoundThreadStopEvent)) {
      return;
    }

#if defined(__EMSCRIPTEN__)
    Win32Posix::Lockstep::SetFrameStep(Win32Posix::Lockstep::kStepSounds, nullptr);
#endif
    SetEvent(ghSoundThreadStopEvent);
    WaitForSingleObject(ghSoundThread, -1);
    CloseHandle(ghSoundThreadStopEvent);
    CloseHandle(ghSoundThread);
    ghSoundThreadStopEvent = nullptr;
    ghSoundThread = nullptr;
}

} // namespace D2Sound::Sound

namespace D2Sound::Src::D2SoundSmp {

BOOL __fastcall WriteToBuffer(D2SoundSmpStrc * pSoundSmp, uint32_t nSrcPos, uint32_t nLockOffset, uint32_t nBytesToWrite) {
    uint8_t* pLocked = nullptr;
    if (!pSoundSmp || !pSoundSmp->pDSBuffer || !pSoundSmp->pPcmData || !nBytesToWrite) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xdd);
      exit(-1);
    }

    EnterCriticalSection(&gSoundSmpCs);
    DWORD nLockedBytes = nBytesToWrite;
    if (pSoundSmp->pDSBuffer->Lock(nLockOffset, nBytesToWrite, (void**)&pLocked, &nLockedBytes, nullptr, nullptr, 0) < 0) {
      LeaveCriticalSection(&gSoundSmpCs);
      return FALSE;
    }

    uint8_t* pDst = pLocked;
    do {
      const uint32_t nPcmEnd = pSoundSmp->nPcmSize;
      if (nSrcPos >= nPcmEnd) {
        nSrcPos = pSoundSmp->nMinBufSize + (nSrcPos - pSoundSmp->nMinBufSize) % (nPcmEnd - pSoundSmp->nMinBufSize);
      }

      const uint32_t nChunk = nBytesToWrite < nPcmEnd - nSrcPos ? nBytesToWrite : nPcmEnd - nSrcPos;
      memcpy(pDst, pSoundSmp->pPcmData + nSrcPos, nChunk);
      pSoundSmp->nWritePos += nChunk;
      pDst += nChunk;
      nLockOffset += nChunk;
      nBytesToWrite -= nChunk;
      nSrcPos += nChunk;
    } while (pSoundSmp->bLooping && nBytesToWrite);

    if (nBytesToWrite) {
      if (pSoundSmp->nLoopEnd != (uint32_t)-1) {
        nBytesToWrite = nLockOffset < pSoundSmp->nLoopEnd ? pSoundSmp->nLoopEnd - nLockOffset : 0;
      }
      if (nBytesToWrite) {
        memset(pDst, 0, nBytesToWrite);
      }
    }

    pSoundSmp->pDSBuffer->Unlock(pLocked, nLockedBytes, nullptr, 0);
    if (!pSoundSmp->bLooping && pSoundSmp->nWritePos >= pSoundSmp->nPcmSize) {
      pSoundSmp->bAtEnd = 1;
    }

    LeaveCriticalSection(&gSoundSmpCs);
    return TRUE;
}

BOOL __fastcall ClearBuffer(IDirectSoundBuffer * pSoundSmp, DWORD dwWriteOffset, uint32_t nBytesToClear) {
    void* pLockedBuf = 0;
    if (!pSoundSmp) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x14b);
      exit(-1);
    }

    EnterCriticalSection(&gSoundSmpCs);
    HRESULT nHResult = pSoundSmp->Lock(dwWriteOffset, nBytesToClear, &pLockedBuf, (DWORD*)&nBytesToClear, nullptr, nullptr, 0);
    if (nHResult < 0) {
      LeaveCriticalSection(&gSoundSmpCs);
      return 0;
    }

    memset(pLockedBuf, 0, nBytesToClear);
    pSoundSmp->Unlock(pLockedBuf, nBytesToClear, nullptr, 0);
    LeaveCriticalSection(&gSoundSmpCs);
    return 1;
}

static BOOL __stdcall sCreateSoundBuffer(uint32_t nFlags, D2SoundSmpStrc * pSoundSmp) {
    WAVEFORMATEX tWaveFormat;
    InitWaveFormat(&tWaveFormat, (nFlags & 1) ? 2 : 1);

    const uint32_t nBufSize = (nFlags & 1) ? 0x40000 : 0x20000;
    DSBUFFERDESC tBufferDesc;
    memset(&tBufferDesc, 0, sizeof(tBufferDesc));
    tBufferDesc.dwSize = sizeof(tBufferDesc);
    tBufferDesc.dwFlags = g_nSoundSampleParam ? 0x80a0 : 0xa0;
    if (nFlags & 2) {
      tBufferDesc.dwFlags |= 0x14;
    } else {
      tBufferDesc.dwFlags |= 0x40;
    }
    tBufferDesc.dwBufferBytes = nBufSize;
    tBufferDesc.lpwfxFormat = &tWaveFormat;

    if (GetDirectSoundDevice()->CreateSoundBuffer(&tBufferDesc, (void**)&pSoundSmp->pDSBuffer, nullptr) < 0) {
      return 0;
    }

    if (nFlags & 2) {
      if (pSoundSmp->pDSBuffer->QueryInterface((GUID*)&Sound::gIID_IDirectSound3DBuffer, (void**)&pSoundSmp->pDS3DBuffer) < 0) {
        pSoundSmp->pDSBuffer->Release();
        return 0;
      }
    }

    if ((nFlags & 2) && GetSound3DFlag()) {
      if (pSoundSmp->pDS3DBuffer->QueryInterface((GUID*)&Sound::gIID_IKsPropertySet, (void**)&pSoundSmp->pEaxInterface) < 0) {
        pSoundSmp->pDSBuffer->Release();
        return 0;
      }

      uint32_t dwEaxCapabilities = 0;
      if (GetSoundQualityFlag() == 1) {
        if (pSoundSmp->pEaxInterface->QuerySupport(gaEAXPropertyGuid_ObstructionParams, 1, (ULONG*)&dwEaxCapabilities) < 0 || (dwEaxCapabilities & 3) != 3) {
          pSoundSmp->pEaxInterface->Release();
          pSoundSmp->pDSBuffer->Release();
          return 0;
        }
      } else {
        if (pSoundSmp->pEaxInterface->QuerySupport(gEAXPropertyGuid_Obstruction, 1, (ULONG*)&dwEaxCapabilities) < 0 || (dwEaxCapabilities & 3) != 3) {
          pSoundSmp->pEaxInterface->Release();
          pSoundSmp->pDSBuffer->Release();
          return 0;
        }
      }
    }

    pSoundSmp->nBufSize = nBufSize;
    pSoundSmp->nHalfBufSize = nBufSize >> 1;
    pSoundSmp->dwFlags = nFlags;
    pSoundSmp->nLoopEnd = -1;
    return 1;
}

D2SoundSmpStrc * __fastcall CallSounds(uint32_t nSoundFlags, uint32_t dwSampleParam) {
    g_nSoundSampleParam = dwSampleParam;
    if (nSoundFlags & 2) {
      DWORD dwDSInitFlag;
      dwDSInitFlag = GetPrimaryBufferModeFlag();
      if (!dwDSInitFlag) {
        return nullptr;
      }
    }
    if (!(!(nSoundFlags & 2) || !(nSoundFlags & 1))) {
      return nullptr;
    }

    D2SoundSmpStrc* pSoundSmp = D2_NEW_AT(D2SoundSmpStrc, ".\\Src\\D2SoundSmp.cpp", 0x1d9);
    memset(pSoundSmp, 0, sizeof(*pSoundSmp));
    BOOL bCreated = sCreateSoundBuffer(nSoundFlags, pSoundSmp);
    if (!bCreated) {
      D2_FREE_AT(pSoundSmp, ".\\Src\\D2SoundSmp.cpp", 0x1e0);
      return nullptr;
    }

    EnterCriticalSection(&gSoundSmpCs);
    D2SoundUntil::D2SoundSmpAlloc(&gpSoundSampleList, (intptr_t)pSoundSmp);
    LeaveCriticalSection(&gSoundSmpCs);
    return pSoundSmp;
}

BOOL __fastcall LoadWavDataIntoBuffer(D2SoundSmpStrc * ppSoundSmp, int * pWavData, uint32_t nWavDataSize) {
    WAVEFORMATEX waveFormat;
    if (!(ppSoundSmp && ppSoundSmp->pDSBuffer && pWavData && nWavDataSize)) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 599);
      exit(-1);
    }

    {
      uint8_t* pPcmData;
      EnterCriticalSection(&gSoundSmpCs);
      uint32_t nInputSize = nWavDataSize;
      pPcmData = (uint8_t*)ParseWavHeader(pWavData, &nInputSize, &waveFormat);
      if (!(ppSoundSmp->nMinBufSize < nInputSize)) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x25f);
        exit(-1);
      }

      ppSoundSmp->nPcmSize = nInputSize;
      ppSoundSmp->pPcmData = pPcmData;
      WriteToBuffer(ppSoundSmp, 0, 0, ppSoundSmp->nBufSize);
      ppSoundSmp->bLoaded = 1;
      if (!ppSoundSmp->bLooping && ppSoundSmp->nPcmSize < ppSoundSmp->nBufSize) {
        ppSoundSmp->nLoopEnd = ppSoundSmp->nPcmSize;
      } else {
        ppSoundSmp->nLoopEnd = -1;
      }

      LeaveCriticalSection(&gSoundSmpCs);
      return 1;
    }
}

BOOL __fastcall Play(D2SoundSmpStrc * ppSoundSmp) {
    if (!ppSoundSmp) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x279);
      exit(-1);
    }

    EnterCriticalSection(&gSoundSmpCs);
    HRESULT nHResult = ppSoundSmp->pDSBuffer->Play(0, 0, 1);
    if (nHResult < 0) {
      LeaveCriticalSection(&gSoundSmpCs);
      return 0;
    }

    ppSoundSmp->bIsPlaying = 1;
    LeaveCriticalSection(&gSoundSmpCs);
    return 1;
}

int32_t __fastcall IsPlaying(D2SoundSmpStrc * pSound) {
    if (pSound && pSound->pDSBuffer) {
      return pSound->bIsPlaying;
    }

    Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x2a5);
    exit(-1);
}

uint32_t __fastcall GetStatus(D2SoundSmpStrc * ppSoundSmp) {
    DWORD dwStatus;
    if (ppSoundSmp && ppSoundSmp->pDSBuffer) {
      EnterCriticalSection(&gSoundSmpCs);
      if (ppSoundSmp->pDSBuffer->GetStatus(&dwStatus) < 0) {
        LeaveCriticalSection(&gSoundSmpCs);
        return 0;
      }

      LeaveCriticalSection(&gSoundSmpCs);
      return (uint8_t)dwStatus & 1;
    }

    Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x2b0);
    exit(-1);
}

void __fastcall SetVolume(D2SoundSmpStrc * ppSoundSmp, int nVolume) {
    if (!ppSoundSmp || !ppSoundSmp->pDSBuffer) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x2cb);
      exit(-1);
    }

    int nScaledVolume = nVolume * gnSoundGlobalVolume;
    ppSoundSmp->nVolume = nVolume;
    nScaledVolume /= 0xff;
    if (!(ppSoundSmp->dwFlags & 4) || GetSoundQualityFlag() != 2) {
      nScaledVolume = (int)((1.0f - ppSoundSmp->fEaxObstruction) * nScaledVolume);
    }

    const int nAttenuation = (int)ClampVolume(0.0, 255.0, (float)nScaledVolume);
    ppSoundSmp->pDSBuffer->SetVolume(nAttenuation);
}

// Returns pSoundSmp->nVolume, the value SetVolume stores; halts on NULL.
int __fastcall GetVolume(D2SoundSmpStrc * pSoundSmp) {
    if (!pSoundSmp) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x2e4);
      exit(-1);
    }

    return pSoundSmp->nVolume;
}

void __fastcall SetPan(D2SoundSmpStrc * ppSoundSmp, int32_t nPan) {
    if (!ppSoundSmp) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x2ef);
      exit(-1);
    }
    LONG nDSPan;
    if (nPan > 0x80) {
      nDSPan = (int)-ClampVolume(0.0, 127.0, (float)(0xff - nPan));
    } else if (nPan < 0x80) {
      nDSPan = (int)ClampVolume(0.0, 127.0, (float)nPan);
    } else {
      nDSPan = 0;
    }

    ppSoundSmp->pDSBuffer->SetPan(nDSPan);
}

void __thiscall Set3DPosition(D2SoundSmpStrc * pThis, float nSoundHandle, float fY, float pD2SoundsTxt) {
    if (pThis && pThis->pDSBuffer) {
      if (!(pThis->dwFlags & 2)) {
        return;
      }

      pThis->pDS3DBuffer->SetPosition(nSoundHandle, fY, pD2SoundsTxt, 0);
      return;
    }

    Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x302);
    exit(-1);
}

uint32_t __fastcall GetStreamProgress(D2SoundSmpStrc * pSound) {
    BOOL bStreamInfoOk;
    uint32_t nStreamSizeBytes;
    uint32_t nByteOffset;
    if (!pSound) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x310);
      exit(-1);
    }

    EnterCriticalSection(&gSoundSmpCs);
    if (pSound->pStreamFile) {
      bStreamInfoOk = Storm::Source::SFile::SFileDdaGetPos(pSound->pStreamFile, &nByteOffset, &nStreamSizeBytes);
      if (bStreamInfoOk) {
        LeaveCriticalSection(&gSoundSmpCs);
        return nByteOffset >> 2;
      }

      LeaveCriticalSection(&gSoundSmpCs);
      return 0;
    }

    LeaveCriticalSection(&gSoundSmpCs);
    return 0;
}

void __fastcall SetFrequency(D2SoundSmpStrc * pSound, BOOL bLoop) {
    if (!pSound) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x32f);
      exit(-1);
    }

    pSound->bLooping = bLoop;
}

void __fastcall SetMinDistance(D2SoundSmpStrc * pSound, uint32_t nMinBufSize) {
    if (!pSound) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x33a);
      exit(-1);
    }

    pSound->nMinBufSize = nMinBufSize;
}

void __fastcall SetEaxObstruction(D2SoundSmpStrc * pSoundSmp, float fObstruction) {
    if (!pSoundSmp) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x345);
      exit(-1);
    }

    pSoundSmp->fEaxObstruction = fObstruction;
    if (pSoundSmp->pEaxInterface && GetSoundQualityFlag() == 2) {
      if ((pSoundSmp->dwFlags & 4) || fObstruction == 0.0f) {
        fObstruction = 1.0f - fObstruction;
        int nEaxLevel = (int)ClampVolume(0.0f, 1.0f, fObstruction);
        pSoundSmp->pEaxInterface->Set(gEAXPropertyGuid_Obstruction, 7, nullptr, 0, &nEaxLevel, 4);
      }
    }
}

void __fastcall SetEaxRoomLevel(D2SoundSmpStrc * pSoundSmp, float fReverbLevel) {
    if (!pSoundSmp) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x359);
      exit(-1);
    }

    DWORD dwFlag = GetEAXEnabledFlag();
    if (dwFlag) {
      fReverbLevel = 0.0;
    }
    if (!pSoundSmp->pEaxInterface) {
      return;
    }

    dwFlag = GetSoundQualityFlag();
    if (dwFlag == 1) {
      if (fReverbLevel != 0.0) {
        fReverbLevel = -1.0;
      }

      pSoundSmp->pEaxInterface->Set(gaEAXPropertyGuid_ObstructionParams, 1, nullptr, 0, &fReverbLevel, 4);
      return;
    }

    float fLevel = ClampVolume(0.0, 1.0, fReverbLevel);
    int nEaxLevel = (int)fLevel;
    pSoundSmp->pEaxInterface->Set(gEAXPropertyGuid_Obstruction, 5, nullptr, 0, &nEaxLevel, 4);
    pSoundSmp->pEaxInterface->Set(gEAXPropertyGuid_Obstruction, 4, nullptr, 0, &nEaxLevel, 4);
}

uint32_t __fastcall IsStreaming(D2SoundSmpStrc * pSound) {
    if (!pSound) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x37a);
      exit(-1);
    }

    return (uint32_t)(pSound->pStreamFile != 0);
}

void __fastcall StartFade(D2SoundSmpStrc * pSoundSmp, uint32_t dwTargetVolume, int32_t nFadeDuration) {
    if (!pSoundSmp) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x39e);
      exit(-1);
    }

    IDirectSound* pDirectSound = GetDirectSoundDevice();
    if (!pDirectSound) {
      return;
    }

    EnterCriticalSection(&gSoundSmpCs);
    pSoundSmp->bFadeActive = 1;
    pSoundSmp->nFadeStartVolume = pSoundSmp->nVolume;
    pSoundSmp->nFadeTargetVolume = dwTargetVolume;
    DWORD dwTickNow = GetTickCount();
    pSoundSmp->nFadeStartTick = dwTickNow;
    pSoundSmp->nFadeEndTick = dwTickNow + nFadeDuration;
    LeaveCriticalSection(&gSoundSmpCs);
}

void __fastcall SetGlobalVolume(uint32_t nVolume) {
    D2SoundListNodeStrc* pNode;
    IDirectSound* nErrLineOrFlag = GetDirectSoundDevice();
    if (!(nErrLineOrFlag && nVolume != gnSoundGlobalVolume)) {
      return;
    }
    if (nVolume <= 0xff) {
      EnterCriticalSection(&gSoundSmpCs);
      gnSoundGlobalVolume = nVolume;
      for (pNode = gpSoundSampleList; pNode; pNode = pNode->pNext) {
        D2SoundSmpStrc* ppSoundSmp;
        ppSoundSmp = (D2SoundSmpStrc*)pNode->nItemKey;
        if (!ppSoundSmp) {
          Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x2e4);
          exit(-1);
        }

        SetVolume(ppSoundSmp, ppSoundSmp->nVolume);
      }

      LeaveCriticalSection(&gSoundSmpCs);
      return;
    }

    Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x3b9);
    exit(-1);
}

uint32_t __stdcall GetEffectiveVolume() {
    IDirectSound* dwSpeakerFlag = GetDirectSoundDevice();
    return dwSpeakerFlag ? gnSoundGlobalVolume : 0;
}

BOOL __fastcall OpenAndStreamFile(struct D2SoundSmpStrc * pSoundSmp, char * szText, int32_t nStreamStartPos, int32_t bIsLooping) {
    int32_t nLine;
    D2MPQFileStrc* pArchive;
    if (!pSoundSmp) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x3db);
      exit(-1);
    }

    nLine = Fog::Source::SFile::SFileOpenFileThunk(szText, &pArchive);
    if (!nLine) {
      return 0;
    }

    EnterCriticalSection(&gSoundSmpCs);
    BOOL pStreamHandle = Storm::Source::SFile::SFileDdaBeginEx(pArchive, pSoundSmp->nBufSize, bIsLooping ? 0x40000 : 0, nStreamStartPos * 4, 0x7fffffff, 0x7fffffff, pSoundSmp->pDSBuffer);
    if (!pStreamHandle) {
      Fog::Source::SFile::ErrorManagerFCloseFile(pArchive);
      LeaveCriticalSection(&gSoundSmpCs);
      return 0;
    }

    pSoundSmp->pStreamFile = pArchive;
    pSoundSmp->bIsPlaying = 0x1;
    pSoundSmp->nLoopEnd = -1;
    LeaveCriticalSection(&gSoundSmpCs);
    return 1;
}

void __fastcall CancelStream(D2SoundSmpStrc * pSoundSmp) {
    if (pSoundSmp && pSoundSmp->pDSBuffer) {
      EnterCriticalSection(&gSoundSmpCs);
      if (pSoundSmp->pStreamFile) {
        Storm::Source::SFile::SFileDdaEnd(pSoundSmp->pStreamFile);
        pSoundSmp->pDSBuffer->Stop();
        Fog::Source::SFile::ErrorManagerFCloseFile(pSoundSmp->pStreamFile);
        pSoundSmp->pStreamFile = 0;
        pSoundSmp->bIsPlaying = 0;
      }

      LeaveCriticalSection(&gSoundSmpCs);
      return;
    }

    Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x400);
    exit(-1);
}

void __fastcall Stop(D2SoundSmpStrc * pSoundSmp) {
    if (pSoundSmp && pSoundSmp->pDSBuffer) {
      EnterCriticalSection(&gSoundSmpCs);
      if (pSoundSmp->pStreamFile) {
        CancelStream(pSoundSmp);
      }

      pSoundSmp->pDSBuffer->Stop();
      pSoundSmp->bIsPlaying = 0;
      LeaveCriticalSection(&gSoundSmpCs);
      return;
    }

    Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x292);
    exit(-1);
}

void __fastcall FreeSoundBuffer(uint32_t nFadeTimeMs) {
    IDirectSound* dwSpeakerFlag = GetDirectSoundDevice();
    if (!dwSpeakerFlag) {
      return;
    }
    if ((int)nFadeTimeMs <= 0) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x387);
      exit(-1);
    }

    dwSpeakerFlag = GetDirectSoundDevice();
    uint32_t nCurrentVolume;
    if (dwSpeakerFlag) {
      nCurrentVolume = gnSoundGlobalVolume;
    } else {
      nCurrentVolume = 0;
    }

    uint32_t nVolumeStep = (uint32_t)(nCurrentVolume / (nFadeTimeMs / 0x14));
    while (nCurrentVolume) {
      /* Patch self out */ Sleep(0x14);
      if (nCurrentVolume > nVolumeStep) {
        nCurrentVolume -= nVolumeStep;
      } else {
        nCurrentVolume = 0;
      }

      SetGlobalVolume(nCurrentVolume);
    }
}

BOOL __fastcall CheckBufferLost(D2SoundSmpStrc * pSoundSmp) {
    const DWORD dwBufferLostFlag = 0x2;
    const HRESULT nBufferLost = -0x7787ff6a;
    if (!pSoundSmp->pDSBuffer) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x122);
      exit(-1);
    }

    EnterCriticalSection(&gSoundSmpCs);
    DWORD dwBufferStatus;
    HRESULT nHResult = pSoundSmp->pDSBuffer->GetStatus(&dwBufferStatus);
    if (nHResult < 0) {
      LeaveCriticalSection(&gSoundSmpCs);
      return FALSE;
    }
    if (dwBufferStatus & dwBufferLostFlag) {
      do {
        nHResult = pSoundSmp->pDSBuffer->Restore();
        if (nHResult == nBufferLost) {
          Sleep(10);
        }
      } while (nHResult < 0);

      Stop(pSoundSmp);
    }

    LeaveCriticalSection(&gSoundSmpCs);
    return TRUE;
}

static void sReleaseInterfaces(D2SoundSmpStrc * pSoundSmp) {
    Stop(pSoundSmp);
    IKsPropertySet* pInterface = pSoundSmp->pEaxInterface;
    if (pInterface) {
      pInterface->Release();
      pSoundSmp->pEaxInterface = 0;
    }

    IDirectSound3DBuffer* This = pSoundSmp->pDS3DBuffer;
    if (This) {
      This->Release();
      pSoundSmp->pDS3DBuffer = 0;
    }

    IDirectSoundBuffer* This_00 = pSoundSmp->pDSBuffer;
    if (This_00) {
      This_00->Release();
      pSoundSmp->pDSBuffer = 0;
    }

    memset(pSoundSmp, 0, sizeof(*pSoundSmp));
}

void __fastcall Free(D2SoundSmpStrc * pSoundSmp) {
    if (!pSoundSmp) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x211);
      exit(-1);
    }

    EnterCriticalSection(&gSoundSmpCs);
    sReleaseInterfaces(pSoundSmp);
    D2SoundUntil::D2SoundSmpFree(&gpSoundSampleList, (intptr_t)pSoundSmp);
    LeaveCriticalSection(&gSoundSmpCs);
    D2_FREE_AT(pSoundSmp, ".\\Src\\D2SoundSmp.cpp", 0x21d);
}

void __fastcall D2SoundSmpReset(D2SoundSmpStrc * pSoundSmp) {
    IDirectSound3DBuffer* This;
    DWORD dwFlag;
    if (!pSoundSmp || !pSoundSmp->pDSBuffer) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x226);
      exit(-1);
    } else {
      uint32_t nFlags;
      if (pSoundSmp->pStreamFile) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x227);
        exit(-1);
      }

      EnterCriticalSection(&gSoundSmpCs);
      dwFlag = GetHardwareAccelerationFlag();
      if (dwFlag) {
        pSoundSmp->pPcmData = 0;
        pSoundSmp->nPcmSize = 0;
        pSoundSmp->field_08 = 0;
        pSoundSmp->nWritePos = 0;
        pSoundSmp->bAtEnd = 0;
        pSoundSmp->bLooping = 0;
        pSoundSmp->nMinBufSize = 0;
      } else {
        nFlags = pSoundSmp->dwFlags;
        sReleaseInterfaces(pSoundSmp);
        sCreateSoundBuffer(nFlags, pSoundSmp);
      }

      pSoundSmp->pDSBuffer->SetCurrentPosition(0);
      This = pSoundSmp->pDS3DBuffer;
      if (This) {
        This->SetMaxDistance(100.0, 0);
        pSoundSmp->pDS3DBuffer->SetMinDistance(2.0, 0);
      }
      if (pSoundSmp->dwFlags & 2) {
        Set3DPosition(pSoundSmp, 0.0, 0.0, 0.0);
      } else {
        pSoundSmp->pDSBuffer->SetPan(0);
      }

      SetEaxObstruction(pSoundSmp, 0.0);
      SetVolume(pSoundSmp, 0xff);
      LeaveCriticalSection(&gSoundSmpCs);
      return;
    }
}

// One pass of the sound thread's loop, a function of its own for the lockstep run below.
static void sSoundUpdatePass() {
    static uint32_t gbWindowIsMinimized;

    DWORD dwPlayCursor;
      EnterCriticalSection(&gSoundSmpCs);
      const uint32_t bWasMinimized = gbWindowIsMinimized;
      gbWindowIsMinimized = IsIconic(D2gfx::D2GFX::GetHwnd());
      if (D2SoundFast::GetMusicEnabled() && !D2SoundFast::IsAmbientStreaming()) {
        D2SoundFast::PlayNextAmbientSound();
      }

      for (D2SoundListNodeStrc* pNode = gpSoundSampleList; pNode; pNode = pNode->pNext) {
        D2SoundSmpStrc* pSoundSmp = (D2SoundSmpStrc*)pNode->nItemKey;
        CheckBufferLost(pSoundSmp);
        if (gbWindowIsMinimized != bWasMinimized) {
          SetVolume(pSoundSmp, pSoundSmp->nVolume);
        }
        if (pSoundSmp->bFadeActive) {
          const int nTick = GetTickCount();
          if (nTick >= pSoundSmp->nFadeStartTick && nTick <= pSoundSmp->nFadeEndTick) {
            SetVolume(pSoundSmp, (pSoundSmp->nFadeTargetVolume - pSoundSmp->nFadeStartVolume) * (nTick - pSoundSmp->nFadeStartTick) / (pSoundSmp->nFadeEndTick - pSoundSmp->nFadeStartTick) + pSoundSmp->nFadeStartVolume);
          } else {
            SetVolume(pSoundSmp, pSoundSmp->nFadeTargetVolume);
            if (!pSoundSmp->nFadeTargetVolume) {
              Stop(pSoundSmp);
            }

            pSoundSmp->bFadeActive = 0;
          }
        }
        if (pSoundSmp->pStreamFile) {
          uint32_t nStreamPos;
          uint32_t nStreamEnd;
          if (!Storm::Source::SFile::SFileDdaGetPos(pSoundSmp->pStreamFile, &nStreamPos, &nStreamEnd)) {
            Stop(pSoundSmp);
          }
        } else if (pSoundSmp->bIsPlaying) {
          DWORD dwWriteCursor;
          if (pSoundSmp->pDSBuffer->GetCurrentPosition(&dwPlayCursor, &dwWriteCursor) >= 0) {
            const uint32_t nBufMask = pSoundSmp->nBufSize - 1;
            const uint32_t nOffset = pSoundSmp->field_08 & nBufMask;
            uint32_t nPosition = pSoundSmp->field_08 - nOffset;
            if (dwPlayCursor < nOffset) {
              nPosition += pSoundSmp->nBufSize;
            }

            pSoundSmp->field_08 = nPosition + dwPlayCursor;
            if (!pSoundSmp->bAtEnd) {
              const uint32_t* const pnPlayPos = &pSoundSmp->field_08;
              if (pSoundSmp->nWritePos - *pnPlayPos < pSoundSmp->nHalfBufSize || *pnPlayPos > pSoundSmp->nWritePos) {
                const uint32_t nFillOffset = pSoundSmp->nWritePos & nBufMask;
                WriteToBuffer(pSoundSmp, pSoundSmp->nWritePos, nFillOffset, pSoundSmp->nHalfBufSize);
                pSoundSmp->nLoopEnd = -1;
                pSoundSmp->bLoaded = nFillOffset != 0;
              }
            } else if (!pSoundSmp->bLooping) {
              if (dwPlayCursor < pSoundSmp->nHalfBufSize && !pSoundSmp->bLoaded) {
                ClearBuffer(pSoundSmp->pDSBuffer, pSoundSmp->nHalfBufSize, pSoundSmp->nHalfBufSize);
                pSoundSmp->bLoaded = 1;
              }
              if (dwPlayCursor >= pSoundSmp->nHalfBufSize && pSoundSmp->bLoaded == 1) {
                ClearBuffer(pSoundSmp->pDSBuffer, 0, pSoundSmp->nHalfBufSize);
                pSoundSmp->bLoaded = 0;
              }
              if (pSoundSmp->field_08 > pSoundSmp->nPcmSize) {
                pSoundSmp->pDSBuffer->Stop();
                pSoundSmp->bIsPlaying = 0;
              }
            }
          }
        }
      }

      LeaveCriticalSection(&gSoundSmpCs);
}

#if defined(__EMSCRIPTEN__)
// A lockstep run: the game thread makes the passes, one for each 50 ms of its own clock (at
// most one a frame), and the thread makes none.
static uint64_t gnNextSoundPassMs = 0;

static void SOUNDSMP_LockstepStep(uint64_t nNowMs) {
    if (nNowMs >= gnNextSoundPassMs) {
      gnNextSoundPassMs = gnNextSoundPassMs ? gnNextSoundPassMs + 50 : nNowMs + 50;
      sSoundUpdatePass();
    }
}
#endif

// lpStartAddress parameter of CreateThread
DWORD __stdcall SoundUpdateThreadProc(void * lpThreadParam) {
    while (WaitForSingleObject(ghSoundThreadStopEvent, 0x32) == WAIT_TIMEOUT) {
#if defined(__EMSCRIPTEN__)
      if (Win32Posix::Lockstep::On()) {
        continue;
      }
#endif
      sSoundUpdatePass();
    }

    return 0;
}

// exit() runs the C runtime's exit handlers while this thread
// still runs, and Fog's ExitAtExit (registered at Fog's start, so run after this one) frees the
// memory pools gpSoundSampleList and the music sample live in (Memory::FreeMemoryPool): the
// thread then reads freed memory (SIGSEGV in IsAmbientStreaming on a fatal exit(-1)).
// The original game has the same order (its CRT is in the exe; ExitProcess ends the other threads only after
// the handlers), the window is just short there. Suspending every thread before the handlers
// instead would stall them: ExitAtExit waits up to 30 s for Fog's log writer thread
// (StopLogWriterThread). So this thread alone is stopped first, as StopSoundThread does,
// unless exit() came from this thread itself; the wait is bounded, since an exit() made while
// the main thread holds gSoundSmpCs would keep this thread from finishing its pass.
static DWORD gdwSoundThreadId = 0;

static void SOUNDSMP_StopSoundThreadAtExit() {
    if (!(ghSoundThread && ghSoundThreadStopEvent) || GetCurrentThreadId() == gdwSoundThreadId) {
        return;
    }

    SetEvent(ghSoundThreadStopEvent);
    WaitForSingleObject(ghSoundThread, 2000);
}

void __stdcall CreateSoundThread() {
    DWORD dwThreadId;
    if (ghSoundThread) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xbc);
      exit(-1);
    }

    ghSoundThreadStopEvent = CreateEventA((LPSECURITY_ATTRIBUTES)0x0, 1, 0, (LPCSTR)0x0);
    ghSoundThread = CreateThread((LPSECURITY_ATTRIBUTES)0x0, 0, (LPTHREAD_START_ROUTINE)SoundUpdateThreadProc, (LPVOID)0x0, 0, &dwThreadId);
    static bool bStopAtExitRegistered = false;
    gdwSoundThreadId = dwThreadId;
    if (!bStopAtExitRegistered) {
      bStopAtExitRegistered = true;
      atexit(SOUNDSMP_StopSoundThreadAtExit);
    }
#if defined(__EMSCRIPTEN__)
    if (Win32Posix::Lockstep::On()) {
      gnNextSoundPassMs = 0;
      Win32Posix::Lockstep::SetFrameStep(Win32Posix::Lockstep::kStepSounds, SOUNDSMP_LockstepStep);
    }
#endif
}

} // namespace D2Sound::Src::D2SoundSmp
