#include "Source/D2Sound/D2SoundUntil.h"
#include "Source/D2Sound/Src/D2SoundSmp.h"
#include "Source/D2Client/Sound/Sound.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_AT
#define D2_NEW_AT(T, szFile, nLine) ((T*)D2_ALLOC_AT(sizeof(T), (szFile), (nLine)))
#endif

extern float gnSoundQuality_Low;

namespace D2Sound::Src::D2SoundSmp {

float __stdcall ClampVolume(float fValue, float fMax, float fInput) {
    long double dValue = (long double)fInput;
    if (dValue <= (long double)fValue + (long double)9.999999747378752e-05) {
      return -10000.0;
    }

    long double fUpper = (long double)fMax;
    long double fThreshold = fUpper - (long double)9.999999747378752e-05;
    if (dValue >= fThreshold) {
      return 0.0;
    }

    long double fRatio;
    if (dValue != 0.0) {
      fRatio = (fUpper + (long double)fValue) / dValue;
    } else {
      fRatio = (fUpper + (long double)fValue) / fUpper;
    }
    dValue = log10((double)fRatio);
    return (float)(dValue * (long double)-2000.0);
}

float __stdcall ClampAttenuation(float fMillibels) {
    long double dMillibels = (long double)fMillibels;
    if ((long double)0.0 < dMillibels + (long double)9.999999747378752e-05) {
      return 1.0;
    }
    if (dMillibels - (long double)9.999999747378752e-05 < (long double)-10000.0) {
      return 0.0;
    }

    long double fLinearGain = pow((double)10.0, (double)(dMillibels / (long double)2000.0));
    return (float)fLinearGain;
}

static int * __stdcall sFindWavChunk(int * pChunkHeader, uint32_t * pRemainingSize, int32_t nChunkId, uint32_t * pChunkSize) {
    while (*pRemainingSize >= 8) {
      *pRemainingSize -= 8;
      uint32_t dwRemainingSize = *pRemainingSize;
      int* pHeader = pChunkHeader;
      pChunkHeader += 2;
      uint32_t dwChunkDataSize = pHeader[1];
      if (*pHeader == nChunkId) {
        *pChunkSize = dwChunkDataSize;
        return pChunkHeader;
      }
      if (dwRemainingSize < dwChunkDataSize) {
        return nullptr;
      }

      *pRemainingSize = dwRemainingSize - dwChunkDataSize;
      pChunkHeader = (int*)((char*)pChunkHeader + dwChunkDataSize);
    }

    return nullptr;
}

void __fastcall InitWaveFormat(WAVEFORMATEX * pWaveFormat, WORD nChannels) {
    memset(pWaveFormat, 0, sizeof(*pWaveFormat));
    pWaveFormat->nBlockAlign = nChannels * 2;
    pWaveFormat->wFormatTag = 1;
    pWaveFormat->nChannels = nChannels;
    pWaveFormat->nSamplesPerSec = 0x5622;
    pWaveFormat->wBitsPerSample = 0x10;
    pWaveFormat->nAvgBytesPerSec = (uint32_t)(uint16_t)(nChannels * 2) * 0x5622;
}

int * __fastcall ParseWavHeader(int * pWavData, uint32_t * pDataSize, WAVEFORMATEX * pWavFormat) {
    if (*pDataSize < 0x20) {
      return nullptr;
    }

    *pDataSize -= 0xc;
    if (pWavData[0] != 0x46464952 || pWavData[2] != 0x45564157) {
      return nullptr;
    }

    uint32_t nChunkSize = 0;
    int* pChunk = sFindWavChunk(pWavData + 3, pDataSize, 0x20746d66, &nChunkSize);
    if (!pChunk) {
      return nullptr;
    }
    if (nChunkSize < 0x10) {
      return nullptr;
    }
    if (*pDataSize < nChunkSize) {
      return nullptr;
    }

    WAVEFORMATEX* pChunkFormat = (WAVEFORMATEX*)pChunk;
    *pDataSize -= nChunkSize;
    pChunk = (int*)((char*)pChunk + nChunkSize);
    pWavFormat->wFormatTag = pChunkFormat->wFormatTag;
    pWavFormat->nChannels = pChunkFormat->nChannels;
    pWavFormat->nSamplesPerSec = pChunkFormat->nSamplesPerSec;
    pWavFormat->nAvgBytesPerSec = pChunkFormat->nAvgBytesPerSec;
    pWavFormat->nBlockAlign = pChunkFormat->nBlockAlign;
    pWavFormat->wBitsPerSample = pChunkFormat->wBitsPerSample;
    pWavFormat->cbSize = 0;
    pChunk = sFindWavChunk(pChunk, pDataSize, 0x61746164, &nChunkSize);
    if (pChunk && *pDataSize >= nChunkSize) {
      *pDataSize = nChunkSize;
      return pChunk;
    }

    return nullptr;
}

static D2_FORCEINLINE float SOUNDSMP_SqrtF(float fValue) {
    return (float)sqrt((double)fValue);
}

static D2_FORCEINLINE float SOUNDSMP_LogF(float fValue) {
    return log(fValue);
}

static D2_FORCEINLINE float SOUNDSMP_Log2F(float fValue) {
    return SOUNDSMP_LogF(fValue) / 0.6931472f;
}

static D2_FORCEINLINE float SOUNDSMP_PowF(float fBase, float fExponent) {
    return pow(fBase, fExponent);
}

static D2_FORCEINLINE float SOUNDSMP_GetDistance(float fDeltaX, float fDeltaY, float fDeltaZ) {
    return SOUNDSMP_SqrtF(fDeltaX * fDeltaX + fDeltaY * fDeltaY + fDeltaZ * fDeltaZ);
}

static D2_FORCEINLINE float SOUNDSMP_GetAttenuation(float fDistance) {
    if (fDistance > 100.0) {
      fDistance = gnSoundQuality_Low;
    }
    if (fDistance < 2.0f) {
      return 0.0f;
    }

    return SOUNDSMP_Log2F(fDistance * 0.5f) * 6.0f;
}

void __fastcall CalcVolumeAndPan(uint32_t * pnVolume, uint32_t * pnPan, float fDeltaX, float fDeltaY, float fDeltaZ) {
    *(volatile float*)&fDeltaY = SOUNDSMP_GetDistance(fDeltaX, fDeltaY, fDeltaZ);
    const float fAttenuation = SOUNDSMP_GetAttenuation(*(volatile float*)&fDeltaY);

    int nVolume = (int)(255.0f / SOUNDSMP_PowF(10.0f, fAttenuation / 20.0f));
    nVolume = nVolume > 0 ? nVolume : 0;
    if (nVolume >= 0xff) {
      nVolume = 0xff;
    }

    *(volatile float*)&fDeltaX = fDeltaX * 127.0f / 1.25f + 128.0f;
    int nPan = (int)*(volatile float*)&fDeltaX;
    nPan = nPan > 0 ? nPan : 0;
    if (nPan >= 0xff) {
      nPan = 0xff;
    }

    *pnVolume = nVolume;
    *pnPan = nPan;
}

} // namespace D2Sound::Src::D2SoundSmp

namespace D2Sound::D2SoundUntil {

void __fastcall D2SoundSmpAlloc(void * pListHead, intptr_t pItem) {
    intptr_t* pNewNode = (intptr_t*)D2_ALLOC_AT(sizeof(D2SoundListNodeStrc), ".\\Src\\D2SoundUtil.cpp", 0xd5);
    memset(pNewNode, 0, sizeof(D2SoundListNodeStrc));
    intptr_t dwOldHead = *(intptr_t*)pListHead;
    *pNewNode = pItem;
    pNewNode[1] = dwOldHead;
    *(intptr_t**)pListHead = (intptr_t*)pNewNode;
}

void __fastcall D2SoundSmpFree(D2SoundListNodeStrc * * ppListHead, intptr_t nSearchValue) {
    D2SoundListNodeStrc* pPrev = nullptr;
    for (D2SoundListNodeStrc* pNode = *ppListHead; pNode; pNode = pNode->pNext) {
      if (pNode && pNode->nItemKey == nSearchValue) {
        if (*ppListHead == pNode) {
          *ppListHead = pNode->pNext;
        }
        if (pPrev) {
          pPrev->pNext = pNode->pNext;
        }

        D2_FREE_AT(pNode, ".\\Src\\D2SoundUtil.cpp", 0xf1);
        return;
      }

      pPrev = pNode;
    }
}

BOOL __fastcall FindInLinkedList(D2SoundListNodeStrc * pNode, intptr_t nSearchValue) {
    while (true) {
      if (!pNode) {
        return 0;
      }
      if (pNode->nItemKey == nSearchValue) {
        break;
      }

      pNode = pNode->pNext;
    }

    return 1;
}

void __fastcall FreeLinkedList(D2SoundListNodeStrc * * ppListHead) {
    while (*ppListHead) {
      D2SoundSmpFree(ppListHead, (intptr_t)(*ppListHead)->nItemKey);
    }
}

void __fastcall AppendToLinkedList(D2SoundListNodeStrc * * ppListHead, intptr_t dwNodeValue) {
    D2SoundListNodeStrc* pNewNode = D2_NEW_AT(D2SoundListNodeStrc, ".\\Src\\D2SoundUtil.cpp", 0x120);
    memset(pNewNode, 0, sizeof(*pNewNode));
    pNewNode->nItemKey = dwNodeValue;
    for (D2SoundListNodeStrc* pNode = *ppListHead; pNode; pNode = pNode->pNext) {
      if (!pNode->pNext) {
        pNode->pNext = pNewNode;
        return;
      }
    }

    *ppListHead = pNewNode;
}

} // namespace D2Sound::D2SoundUntil