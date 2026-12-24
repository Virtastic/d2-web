#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SoundEnvironTxt;
struct D2SoundsTxt;
typedef uint32_t eD2LevelId;
typedef uint32_t eD2Sounds;

namespace D2Client::Sound::SoundHdr {

eD2LevelId __stdcall GetCurrentLevelId();
uint32_t __stdcall GetSoundEnv();
int __stdcall GetGlobal0();
int __stdcall GetGlobal1();
int * __stdcall GetGlobal2();
uint32_t __stdcall GetGlobal3();
void __stdcall Shutdown();
void __fastcall SetGlobal4(uint32_t nMaxBytes);
void __stdcall Unknown1();
struct D2SoundsTxt * __fastcall SoundsGetLineBySoundId(int32_t nSoundId);
int __fastcall GetSoundGroupStartIndex(int32_t nSoundId);
uint8_t __fastcall GetSoundGroupSize(int32_t nSoundId);
uint32_t __fastcall GetSoundLoopFlag(int32_t nSoundId);
struct D2SoundEnvironTxt * __fastcall GetSoundEnvironLine(int32_t nSoundEnviron);
void __stdcall AllocTxtSoundsSoundenviron();
void __fastcall Init(BOOL bBackgroundActive);
void __fastcall AdjustReferenceCount(int32_t nSoundId, int32_t nDelta);
void __fastcall ClearReferenceCounts(eD2Sounds eSound);
void __fastcall FreeSoundBuffer(int32_t nSoundId);
BOOL __stdcall EvictLeastRecentlyUsed(int32_t nBytesNeeded, int32_t bMultiPass, int32_t bRespectRecency);
float __fastcall GetFalloffMin(int32_t nSoundId);
float __fastcall GetFalloffMax(int32_t nSoundId);
int32_t __fastcall RandomizeSoundFromGroup(int32_t nSoundId);
void __fastcall BuildSoundPath(int32_t nSoundId, char * pszOutPath);
void __fastcall UpdateLRUTimestamp(int32_t nSoundId);
void __stdcall Shutdown2();
void __stdcall ShutdownCleanup();
void __fastcall LoadSoundFile(int32_t nSoundId, int32_t bForceSync, int32_t bRespectRecency);
void __fastcall ProcessAsyncLoads(int32_t dwTick);
void __stdcall DrawAfterDraw();
void __fastcall UpdateRegistryVersion(int32_t nSoundHeaderIndex);
// 1 internal function (defined in .cpp)

} // namespace D2Client::Sound::SoundHdr