#include "Source/D2Client/Game/Rendering.h"
#include "Source/D2CMP/D2CMP.h"
#include "Source/D2Client/Engine/Gfx.h"
#include "Source/D2Client/Game/Game.h"
#include "Source/D2Client/Sound/SoundHdr.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include <stdlib.h>

static uint32_t gbFPSStatsEnabled = 0;
static uint32_t gbHideExtendedFPSStats = 0;

namespace D2Client::GAME::Rendering {

void __fastcall InitGamma(DWORD dwGamma) {
    D2gfx::D2GFX::SetGamma(dwGamma);
}

void __stdcall SetCurrentEngineToOne() {
    CurrentRendingEngine = 1;
    gnCurrentEngineIndex = 1;
}

// The wall and roof fades and the own character's state colours of the original game's hardware modes, which the
// WebGPU renderer takes from them though it keeps the software engine's number. The software picture
// it is checked against is given the same calls.
bool HardwareLook() {
#if defined(__EMSCRIPTEN__)
    static const bool bWebGpu = getenv("D2_WEBGPU") != nullptr;
    if (bWebGpu) {
      return true;
    }
#endif
    return false;
}

// The alpha to hand a wall or roof draw while it fades. With WebGPU the software engine blends it
// in three steps, and takes 0xc0 and up for 25% opaque and 0x40 to 0x7f for 75%: a fade handed
// over as it is goes solid, faint, solid, gone. No retail software frame shows this, as software
// never draws an alpha between the two ends. Swap the outer steps so that the fade only goes one
// way; 0xff (opaque) and 0x80 to 0xbf (50%, where a wall comes to rest) stay as they are.
uint8_t FadeAlpha(uint8_t nAlpha) {
    if (!HardwareLook() || nAlpha == 0xff) {
      return nAlpha;
    }
    if (nAlpha >= 0xc0) {
      return 0x40;
    }
    if (nAlpha >= 0x80) {
      return nAlpha;
    }
    return nAlpha >= 0x40 ? 0xc0 : 0;
}

// Debug overlay that queries sprite-cache and floor/subtile/sprite-cache render statistics and prints them as
// formatted strings to the screen via DrawString. Displays tile cache KB size, miss rate, and percent
// utilization; floor cache, subtile cache, and three sprite cache tiers if their sizes are nonzero.
void __stdcall DrawRenderStats() {
    char szStatLine[1024];
    size_t nCacheSize;
    uint32_t nPercentUtilized;
    int nMisses;
    ULONG_PTR nAccesses;
    D2CMP::SRC::SpriteCache::GetStats(&nCacheSize, &nMisses, &nAccesses, &nPercentUtilized);
    if ((int)nAccesses > 0) {
      float fMissRate = (float)nMisses * 100.0 / (float)(int)nAccesses;
      sprintf(szStatLine, "Tile Cache: (%.2fK) %3.2f%%, Misses: %d, %d percent utilized\n", (double)((float)nCacheSize * 0.0009765625), (double)fMissRate, nMisses, nPercentUtilized);
      D2gfx::D2GFX::DrawString(10, 0x30, szStatLine);
    }

    DWORD* pRenderStats = D2gfx::D2GFX::GetRenderStatistics();
    if (!pRenderStats) {
      return;
    }

    uint32_t nCacheBytes;
    nCacheBytes = pRenderStats[0];
    if (nCacheBytes) {
      sprintf(szStatLine, "Floor Cache: (%.2fK) Misses: %d\n", (float)nCacheBytes * 0.0009765625, pRenderStats[2]);
      D2gfx::D2GFX::DrawString(10, 0x3c, szStatLine);
    }

    nCacheBytes = pRenderStats[3];
    if (nCacheBytes) {
      sprintf(szStatLine, "Subtile Cache: (%.2fK) Misses: %d\n", (float)nCacheBytes * 0.0009765625, pRenderStats[5]);
      D2gfx::D2GFX::DrawString(10, 0x48, szStatLine);
    }

    nCacheBytes = pRenderStats[6];
    if (nCacheBytes) {
      sprintf(szStatLine, "Sprite Cache 1: (%.2fK) Misses: %d, Accesses Per Frame: %d\n", (float)nCacheBytes * 0.0009765625, pRenderStats[0xc], pRenderStats[0x12]);
      D2gfx::D2GFX::DrawString(10, 0x54, szStatLine);
    }

    nCacheBytes = pRenderStats[7];
    if (nCacheBytes) {
      sprintf(szStatLine, "Sprite Cache 2: (%.2fK) Misses: %d, Accesses Per Frame: %d\n", (float)nCacheBytes * 0.0009765625, pRenderStats[0xd], pRenderStats[0x13]);
      D2gfx::D2GFX::DrawString(10, 0x60, szStatLine);
    }

    nCacheBytes = pRenderStats[8];
    if (!nCacheBytes) {
      return;
    }

    sprintf(szStatLine, "Sprite Cache 3: (%.2fK) Misses: %d, Accesses Per Frame: %d\n", (float)nCacheBytes * 0.0009765625, pRenderStats[0xe], pRenderStats[0x14]);
    D2gfx::D2GFX::DrawString(10, 0x6c, szStatLine);
}

// Renders the in-game FPS and diagnostic stats overlay (toggled by gbFPSStatsEnabled). Maintains a per-second
// frame counter (fps global) and a cumulative frame accumulator. When enabled, draws: FPS + skip count, ping,
// physical/page memory usage (via GlobalMemoryStatus), renderer name, and optionally COF memory, sprite
// cache, async file count, and CelData cache stats. Called each render frame from the game rendering path.
void __stdcall DrawUIFPSStats() {
    static unsigned int gdwFPSLastSecondTick;
    static uint32_t gnFPSFrameCounter;
    static uint32_t gdwFPSStatsStartTick;

    int32_t nStatValue;
    int nMemory;
    uint32_t dwSpriteCacheSize;
    int32_t nCacheTotal;
    int32_t nAsyncFiles;
    int32_t nCelCacheCurrent;
    char szVideoMode[32];
    DWORD dwTick = GetTickCount();
    DWORD dwElapsed = dwTick - gdwFPSLastSecondTick;
    if (gbFPSStatsEnabled && !gdwFPSStatsStartTick) {
      gdwFPSStatsStartTick = dwTick;
    }
    if (dwElapsed <= 0x3e8) {
      gnFPSFrameCounter++;
    } else {
      gdwFPSLastSecondTick = dwTick;
      fps = gnFPSFrameCounter;
      gnFPSFrameCounter = 0;
    }
    if (!gbFPSStatsEnabled) {
      gdwFPSStatsStartTick = gbFPSStatsEnabled;
      return;
    }

    int32_t nStat;
    nStat = Game::GetFPSSkip();
    D2gfx::D2GFX::DrawString(10, 2, "%d FPS  %d Skip", fps, nStat);
    nStatValue = Game::GetPing();
    D2gfx::D2GFX::DrawString(0xa0, 2, "Ping: %d", nStatValue);
    sprintf(szVideoMode, HardwareLook() ? "WebGPU" : "Software");

    D2gfx::D2GFX::DrawString(500, 2, "Video: %s", szVideoMode);
    if (gbHideExtendedFPSStats) {
      return;
    }

    nMemory = Engine::Gfx::GetGfxMemory();
    D2gfx::D2GFX::DrawString(10, 0x78, "GFX Memory->%i", nMemory);
    nMemory = Engine::Gfx::GetCofCacheMemLimit();
    D2gfx::D2GFX::DrawString(10, 0x84, "COF Memory->%i of %i", Engine::Gfx::GetCofCacheMemUsage(), nMemory);
    dwSpriteCacheSize = D2CMP::SRC::SpriteCache::GetCacheSize();
    nCacheTotal = D2CMP::SRC::SpriteCache::GetMemUsage();
    D2gfx::D2GFX::DrawString(10, 0x90, "Sprite Cache Memory->%i of %i", nCacheTotal, dwSpriteCacheSize);
    nAsyncFiles = Fog::GetAsyncFileCount();
    D2gfx::D2GFX::DrawString(10, 0x9c, "Async Files->%i", nAsyncFiles);
    nCelCacheCurrent = D2CMP::SRC::SpriteCache::CelDataCacheGetMemLimit();
    D2gfx::D2GFX::DrawString(10, 0xa8, "CelData Cache Memory->%i of %i", D2CMP::SRC::SpriteCache::CelDataCacheGetMemUsage(), nCelCacheCurrent);
    D2Client::Sound::SoundHdr::Unknown1();
    DrawRenderStats();
    return;
}

void __stdcall ResetStats() {
    gbHideExtendedFPSStats = 0;
    gbFPSStatsEnabled = (uint32_t)!gbFPSStatsEnabled;
    if (!gbFPSStatsEnabled) {
      return;
    }

    DWORD* pRenderStats = D2gfx::D2GFX::GetRenderStatistics();
    if (pRenderStats) {
      pRenderStats[1] = 0;
      pRenderStats[2] = 0;
      pRenderStats[4] = 0;
      pRenderStats[5] = 0;
      memset(pRenderStats + 9, 0, 6 * sizeof(pRenderStats[0]));
      memset(pRenderStats + 0x12, 0, 3 * sizeof(pRenderStats[0]));
      memset(pRenderStats + 0x18, 0, 3 * sizeof(pRenderStats[0]));
    }

    D2CMP::SRC::SpriteCache::Lock();
}

void __stdcall StatListResetIfNotUpdating() {
    if (gbHideExtendedFPSStats || !gbFPSStatsEnabled) {
      ResetStats();
    }

    gbHideExtendedFPSStats = 1;
}

} // namespace D2Client::GAME::Rendering