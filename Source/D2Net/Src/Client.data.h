#pragma once

#include "Source/D2Headers/d2_platform.h"

extern HANDLE hClientConnectionThread;
extern HANDLE SERVER_THREAD;
// lpCriticalSection parameter of DeleteCriticalSection
// lpCriticalSection parameter of InitializeCriticalSection
// lpCriticalSection parameter of LeaveCriticalSection
// lpCriticalSection parameter of EnterCriticalSection
extern _RTL_CRITICAL_SECTION gNetClientCritSect;
