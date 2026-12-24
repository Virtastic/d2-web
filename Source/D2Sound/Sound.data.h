#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct IDirectSound;

// lpCriticalSection parameter of DeleteCriticalSection
// lpCriticalSection parameter of InitializeCriticalSection
// lpCriticalSection parameter of LeaveCriticalSection
// lpCriticalSection parameter of EnterCriticalSection
extern _RTL_CRITICAL_SECTION gSoundSmpCs;
extern IDirectSound * gpDirectSound;
extern BOOL gbDSoundPrimaryBufferMode;
extern BOOL gbSound3DEnabled;
extern int gnSoundQualityMode;
extern uint32_t g_bEAXEnabled;
