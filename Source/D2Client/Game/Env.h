#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DataArrayStrc;
struct D2SeedStrc;
struct DC6;
typedef uint32_t eD2LevelId;

struct D2WeatherBubbleStrc {
    short nFlags; // Alive flag; 0=dead/free slot
    short _pad0; // Padding
    int nPosX; // Screen X position
    int nPosY; // Screen Y position
    int nDC6Index; // Index into pDC6Table for sprite selection
    int nFrameNumber; // DC6 animation frame number
    int _pad1; // Padding to 24 bytes
};

#ifndef D2_DEFINED_D2WeatherLineOffsetStrc
#define D2_DEFINED_D2WeatherLineOffsetStrc
struct D2WeatherLineOffsetStrc {
    int nStartX;
    int nStartY;
    int nEndX;
    int nEndY;
};

#endif // D2_DEFINED_D2WeatherLineOffsetStrc
struct D2WeatherParticleStrc {
    short nFlags; // Alive flag; 0=dead/free slot
    short _pad0; // Padding
    int nPosX; // Current screen X position
    int nPosY; // Current screen Y position (updated each tick by vertical drift)
    int nMaxY; // Y boundary; particle dies when nPosY exceeds this
    int nLineIndex; // Act5 snow: wind line index (0-7); rain: speed tier
    int32_t nSpeed; // Low short of speed/line-length int at +20 (Act5: 8-roll, rain: 15-roll)
    int nSinPhaseOffset; // Per-particle sin-table phase offset for lateral drift
    int nDying; // Dying/fade flag; 1=particle reached boundary, counting down
    int nFadeCountdown; // Fade countdown; decremented each tick until 0 then freed
    uint8_t nColor; // Palette color index
    uint8_t nAlpha; // Alpha/transparency (0x7f=half, 0xff=full)
    short _pad1; // Padding to 40 bytes
};

namespace D2Client::Draw::Weather {

void __stdcall Init();
void __stdcall Free();
void __stdcall LoadCustomSettingsPerAreaAct5();
void __stdcall InitRngParams();
void __fastcall PrepareWeatherOverlay(eD2LevelId eLevel);
void __stdcall FreeDC6Graphics();
void __fastcall ClearParticleArrays(int bUpdateAct5);
void __fastcall InitBlizzardState(int nSpellId);
void __fastcall UpdateSplashes(struct D2SeedStrc * pSeed);
void __fastcall UpdateBubbles(struct D2SeedStrc * pSeed);
void __fastcall SpawnSplash(int nScreenX, int nScreenY, int nWorldX, int nWorldY);
void __fastcall SpawnBubble(int nScreenX, int nScreenY, int nWorldX, int nWorldY);
void __stdcall UpdateParticles(struct D2SeedStrc * pSeed);
void __stdcall DrawParticles();
uint32_t __stdcall GetCurrentLevelWeatherFlags();
void __stdcall OverlayWeather();
void __fastcall DrawBubbles(struct D2DataArrayStrc * pBubbleArray, struct DC6 * * pDC6Table);
void __stdcall RainEffectOnFloor();
uint32_t __stdcall CanHaveRain();
float __stdcall FloatPassthrough();
void __fastcall SetGlobalFlag(int nValue);
void __fastcall ReceiveIgnored1(char * pBytes);
void __fastcall ReceiveIgnored2(char * pBytes);
void __fastcall ReceiveIgnored3(char * pBytes);
void __stdcall EnvInitClientSide2();
void __stdcall EnvFreeClientSide();
void __fastcall TransitionState(uint32_t nState);
void __stdcall UpdateTransition(struct D2SeedStrc * pSeed);
void __stdcall WeatherEffects();
int __fastcall ApproximateDistance(int nDeltaX, int nDeltaY);
// 5 internal functions (defined in .cpp)

} // namespace D2Client::Draw::Weather