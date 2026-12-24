#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgActStrc;
struct D2DrlgEnvironmentStrc;
struct D2PoolManagerStrc;
struct D2RoomStrc;
typedef uint32_t eD2LevelId;

namespace D2Common::Environment {

// Advances the day/night environment cycle for an act's DRLG environment by one tick
// and updates lighting. Increments nTicks (with act-specific bias for acts 2/3 and eclipse handling), wraps
// at nTimeRate*360, and when the tick threshold for the next time-index entry (from aENVIRONMENTDATA1/2/3
// tables, chosen by eclipse flag and act) is passed, advances nTimeIndex and stores the new nEnvironmentData.
// Then recomputes global light intensity and color; forces a fixed sky-blue tint for level 0x78. Returns
// nonzero (TRUE) if the environment-data value changed this tick, signaling callers to refresh.
BOOL __stdcall DrlgEnvUpdatePeriodOfDay(struct D2DrlgActStrc * pDrlgAct, struct D2RoomStrc * pRoom);
BOOL __stdcall DrlgEnvUpdateCycleIndex(struct D2DrlgActStrc * pDrlgAct, int32_t nActNo);
void __stdcall DrlgEnvGetLightColorFromAct(struct D2DrlgActStrc * pDrlgAct, uint8_t * nRed, uint8_t * nGreen, uint8_t * nBlue);
int32_t __stdcall DrlgEnvGetIntensityFromAct(struct D2DrlgActStrc * pDrlgAct);
int32_t __stdcall DrlgEnvGetPeriodOfDayFromAct(struct D2DrlgActStrc * pDrlgAct, int32_t * pBaseTime);
int32_t __stdcall DrlgEnvGetCycleIndexFromAct(struct D2DrlgActStrc * pDrlgAct);
void __stdcall DrlgEnvInitEnvironment(struct D2DrlgActStrc * pDrlgAct, struct D2RoomStrc * pRoom, int32_t nIndex, int32_t nAngle, BOOL bEclipse);
void __stdcall DrlgEnvGetCycleIndexTicksEclipseFromAct(struct D2DrlgActStrc * pDrlgAct, int * pTimeIndex, int * pTicks, BOOL * pEclipse);
void __stdcall DrlgEnvTaintedSunBegin(struct D2DrlgActStrc * pDrlgAct);
void __stdcall DrlgEnvTaintedSunEnd(struct D2DrlgActStrc * pDrlgAct);
struct D2DrlgEnvironmentStrc * __fastcall DrlgEnvAllocEnvironment(struct D2PoolManagerStrc * pMemory);
void __fastcall DrlgEnvFreeEnvironment(struct D2PoolManagerStrc * pMemory, struct D2DrlgEnvironmentStrc * pDrlgEnvironment);
int32_t __stdcall DrlgEnvGetUnusedMember(struct D2DrlgActStrc * pDrlgAct);
void __stdcall DrlgEnvNextEnvCycle(struct D2DrlgActStrc * pDrlgAct, struct D2RoomStrc * pRoom);
void __stdcall DrlgEnvGetStatistics(struct D2DrlgActStrc * pDrlgAct, float * pCos, float * pLast, float * pSin, int * pnZeroedOut);
int32_t __stdcall DrlgEnvGetTimeRateFromAct(struct D2DrlgActStrc * pDrlgAct);
void __stdcall DrlgEnvSetNextTimeRate(struct D2DrlgActStrc * pDrlgAct, struct D2RoomStrc * pRoom);
// 4 internal functions (defined in .cpp)

} // namespace D2Common::Environment