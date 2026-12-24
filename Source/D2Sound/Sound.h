#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SoundEaxEnvironStrc;

struct DSBCAPS {
    DWORD dwSize;
    DWORD dwFlags;
    DWORD dwBufferBytes;
    DWORD dwUnlockTransferRate;
    DWORD dwPlayCpuOverhead;
};

#ifndef D2_DEFINED_DSBUFFERDESC
#define D2_DEFINED_DSBUFFERDESC
struct DSBUFFERDESC {
    DWORD dwSize;
    DWORD dwFlags;
    DWORD dwBufferBytes;
    DWORD dwReserved;
    WAVEFORMATEX * lpwfxFormat;
};
#endif // D2_DEFINED_DSBUFFERDESC

namespace D2Sound::Sound {

void __fastcall ApplyEAXEnvironment(struct D2SoundEaxEnvironStrc * pEnviron);
void __stdcall ShutdownDirectSound();
void __fastcall Init(uint32_t dwLanguageCode, BOOL bSoundInBackground);
// Part of DirectSound shutdown sequence.
void __stdcall ReleaseEAXInterfaces();
void __stdcall InitDirectSound();
void __fastcall InitMusicBuffer(BOOL bSoundInBackground);
void __stdcall FreeMusicBuffer();
void __stdcall StopSoundThread();

} // namespace D2Sound::Sound